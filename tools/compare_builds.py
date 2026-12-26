#!/usr/bin/env python3
"""Check a change against the tree it starts from, without the game: the automatic check on pull requests.

main has the game's code in every function; tools/build_and_match.py proves that with your own executable. A change keeps it true when every
function it can affect still compiles to what main compiles to: the same bytes, every reference to the same original address, and the same
exception data. Renaming a function, a parameter or a type therefore passes, as long as build/units/*.json binds the new decorated names to the
same addresses. Changing what a function compiles to fails.

  plan    BASE HEAD --out plan.json     what changed, whether the change keeps to what this check can vouch for, and the units to build, split
                                        into shards; BASE and HEAD are clean git checkouts
  shard   REPO --plan plan.json --shard N --out result.json     build the shard's units at both commits in one folder (REPO, a git clone; what it
                                        has checked out is replaced) and compare them
  report  --plan plan.json RESULT... [--summary FILE] [--only-shard N]     the verdict; exit 0 only when the rules hold and all is the same

The rules: only src/, include/, build/units/*.json and Markdown files may change; --trusted (a push to main, or the owner's own pull request) also
allows .github/, tools/ and LICENSE, which the owner checks with a full build_and_match.py run. In build/units, units may be added, removed or
reordered, use any compiler and option main already uses, bind names and give functions to each other. Every function keeps its address and size
and is listed once. Anything else needs a maintainer.

A file whose change is only in comments or spacing, with no code moved to another line, cannot change any function, so nothing is built for it.
tools/exception_data.json (main's, never the change's) lists the functions whose exception data is not the game's at main either; that data may
change. Object files stay in a temporary folder and are deleted; results hold names, addresses and counts only."""
import argparse, collections, hashlib, json, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import msvc                                      # noqa: E402
from build_and_match import compile_unit         # noqa: E402

TOOLS = Path(__file__).resolve().parent
PART = re.compile(r'build/units/[0-9]{3}\.json'); CODE = ('.c', '.cpp', '.h', '.hpp', '.inl', '.inc')
# a unit's source: every part of the path starts with a letter, digit or _ (never an option, an absolute path, . or ..)
SOURCE = re.compile(r'(?:src|third_party)/(?:\w[\w .+-]*/)*\w[\w .+-]*\.(?:c|cpp)', re.A)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"\n]+)[>"]', re.M)
ODD_INCLUDE = re.compile(r'^[ \t]*(?:#|%:|\?\?=)[ \t]*(?:include[ \t]*[^ \t<"]|import\b|include_next\b|using\b)|^[ \t]*(?:%:|\?\?=)|#[ \t]*pragma[ \t]+include_alias', re.M)


# -- plan ------------------------------------------------------------------------------------------------------------

def files(root):
    """path -> hash of every file of a checkout; None for a symlink or special file."""
    out = {}
    for folder, dirs, names in os.walk(root):
        dirs[:] = [d for d in dirs if d != '.git']
        for n in names + [d for d in dirs if Path(folder, d).is_symlink()]:
            p = Path(folder, n)
            if n != '.git': out[p.relative_to(root).as_posix()] = None if p.is_symlink() or not p.is_file() else hashlib.sha256(p.read_bytes()).hexdigest()
    return out


def text(root, name): return Path(root, name).read_text(encoding='latin-1')


def code_only(s):
    """The text without comments and with every run of spaces as one, line by line (string and character literals stay as they are)."""
    out = []; i, n = 0, len(s)
    while i < n:
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < n and s[j] != c and s[j] != '\n': j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1]); i = j + 1
        elif s.startswith('//', i):
            while i < n and s[i] != '\n':   # a backslash at the end of the line continues the comment
                m = re.compile(r'\\\r?\n').match(s, i)
                if m: out.append('\n'); i = m.end()
                else: i += 1
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2); j = n if j < 0 else j + 2; out.append(' ' + '\n' * s.count('\n', i, j)); i = j
        elif c in ' \t\f\v\r': out.append(' '); i += 1
        else: out.append(c); i += 1
    return [re.sub(' +', ' ', line).strip() if '"' not in line and "'" not in line else line.strip() for line in ''.join(out).rstrip().split('\n')]


def users(root, names, hit):
    """Every file that includes one of `hit`, directly or not. An include counts for every file whose path ends with it, whatever the case: more
    than the compiler picks, never less."""
    tails = collections.defaultdict(set); back = collections.defaultdict(set)
    for f in names:
        parts = f.lower().split('/')
        for k in range(1, len(parts) + 1): tails['/'.join(parts[-k:])].add(f)
    for f in names:
        if not f.lower().endswith(CODE): continue
        for x in INCLUDE.findall(text(root, f)):
            for g in tails.get('/'.join(p for p in x.replace('\\', '/').lower().split('/') if p not in ('', '.', '..')), ()): back[g].add(f)
    seen, todo = set(hit), list(hit)
    while todo:
        for f in back.get(todo.pop(), ()):
            if f not in seen: seen.add(f); todo.append(f)
    return seen


def recipe(root, names):
    """source -> unit, from build/units/*.json, checked field by field: the compiler is run with what they say."""
    out = {}; seen = set()
    for p in sorted(n for n in names if PART.fullmatch(n)):
        d = json.loads(Path(root, p).read_text())
        if not isinstance(d, dict) or set(d) != {'units'} or not isinstance(d['units'], list): raise ValueError('%s: not {"units": [...]}' % p)
        for u in d['units']:
            if not isinstance(u, dict) or not isinstance(u.get('source'), str): raise ValueError('%s: a unit without a source' % p)
            s = u['source']; bad = lambda why: ValueError('unit %s: %s' % (s[:200], why))
            if not SOURCE.fullmatch(s) or s not in names: raise bad('the source is not a .c or .cpp file of the tree')
            if s in out: raise bad('listed twice')
            if set(u) - {'source', 'compiler', 'flags', 'include', 'functions', 'symbols'}: raise bad('unknown fields')
            if not all(isinstance(u.get(k), t) for k, t in (('compiler', str), ('flags', list), ('functions', list), ('symbols', dict))) or not u['functions']: raise bad('a field is missing')
            if not all(isinstance(x, str) for x in u['flags'] + u.get('include', [])): raise bad('flags and include are lists of strings')
            for f in u['functions']:
                if set(f) != {'address', 'symbol', 'size'} or not re.fullmatch('0x[0-9a-f]{9}', str(f['address'])) or not isinstance(f['symbol'], str) or type(f['size']) is not int: raise bad('a function entry is not {address, symbol, size}')
                if f['address'] in seen: raise bad('%s is listed twice' % f['address'])
                seen.add(f['address'])
            for k, v in u['symbols'].items():
                if not all(isinstance(x, str) and re.fullmatch('0x[0-9a-f]{1,16}', x) for x in (v if isinstance(v, list) and v else [v])): raise bad('%s: not an address' % k[:200])
            out[s] = u
    if not out: raise ValueError('build/units: no units')
    return out


def commit(root):
    run = lambda *a: subprocess.run(['git', '-C', str(root), *a], capture_output=True, text=True, check=True).stdout.strip()
    if Path(run('rev-parse', '--show-toplevel')).resolve() != Path(root).resolve() or run('status', '--porcelain', '--untracked-files=all', '--ignored'):
        raise SystemExit('%s: not a clean git checkout' % root)
    return run('rev-parse', '--verify', 'HEAD^{commit}')


def plan(base, head, size, most, trusted):
    out = dict(base=commit(base), head=commit(head), problems=[], build=[], comments=[], entries=0, shards=[], compilers=[]); fa, fb = files(base), files(head); bad = out['problems']
    changed = out['changed'] = sorted(f for f in set(fa) | set(fb) if fa.get(f, 0) != fb.get(f, 0))
    for f in sorted(f for f in fb if fb[f] is None): bad.append('%s: a symlink or special file' % f)
    for f in changed:
        if not (f.startswith(('src/', 'include/')) or PART.fullmatch(f) or f.endswith('.md') and not f.startswith('.') or trusted and (f.startswith(('.github/', 'tools/')) or f == 'LICENSE')):
            bad.append('%s: outside src/, include/, build/units/*.json and *.md' % f)
    if bad: return out
    for f in changed:
        if f.startswith(('src/', 'include/')) and f in fb and ODD_INCLUDE.search(re.sub(r'\\\r?\n', '', text(head, f))): bad.append('%s: an include this check cannot follow' % f)
    ra = recipe(base, fa)
    try: rb = recipe(head, fb)
    except (ValueError, KeyError, TypeError) as e: bad.append(str(e)); return out
    for what, get in (('compiler', lambda u: [u['compiler']]), ('option', lambda u: u['flags']), ('include folder', lambda u: u.get('include', []))):
        for x in sorted({x for u in rb.values() for x in get(u)} - {x for u in ra.values() for x in get(u)}): bad.append('build/units: the %s %s, which main does not use' % (what, x[:200]))
    la, lb = ({(f['address'], f['size']) for u in r.values() for f in u['functions']} for r in (ra, rb))
    if la != lb: bad.append('build/units: %d functions added and %d removed or resized (each keeps its address and size)' % (len(lb - la), len(la - lb)))
    if bad: return out
    hit = []
    for f in changed:
        if not f.startswith(('src/', 'include/')): continue
        if f in fa and f in fb and f.endswith(CODE) and code_only(text(base, f)) == code_only(text(head, f)): out['comments'].append(f)
        else: hit.append(f)
    entries = {s for s in set(ra) | set(rb) if ra.get(s) != rb.get(s)}; out['entries'] = len(entries); out['code'] = len(hit)
    touched = users(base, fa, hit) | users(head, fb, hit) if hit else set()
    todo = sorted(entries | {s for s in touched if s in ra or s in rb})
    # units that give functions to each other are compared together
    group = {s: s for s in todo}; first = {}
    def top(s):
        while group[s] != s: group[s] = group[group[s]]; s = group[s]
        return s
    for s in todo:
        for r in (ra, rb):
            for f in r.get(s, {}).get('functions', ()): group[top(s)] = top(first.setdefault(f['address'], s))
    sets = collections.defaultdict(list)
    for s in todo: sets[top(s)].append(s)
    out['build'] = todo; out['shards'] = [[] for _ in range(min(most, -(-len(todo) // size)))]
    for g in sorted(sets.values(), key=lambda g: (-len(g), g)): min(out['shards'], key=len).extend(g)
    out['compilers'] = sorted({r[s]['compiler'] for s in todo for r in (ra, rb) if s in r})
    return out


# -- shard -----------------------------------------------------------------------------------------------------------

def digest(x): return hashlib.sha256(repr(x).encode()).hexdigest()


def describe(unit, obj):
    """address -> (code, exception data, names): digests of what the function is at its original address, every reference as the address it leads
    to, and the names only the exception data uses, in the order met (they are bound to no address, so only their pattern can be compared).
    The code is taken as build_and_match.py's compare() takes it, so a change that keeps the game's code passes here too: keep the two alike."""
    own = {f['symbol']: f['address'] for f in unit['functions']}; text_ = lambda n: obj.names[n].startswith('.text'); out = {}
    def bound(name):
        v = own.get(name, unit['symbols'].get(name)); return None if v is None else sorted(int(x, 16) for x in ([v] if isinstance(v, str) else v))
    def content(n, depth=0):
        """Data of the unit itself: its bytes, and where its references lead."""
        data, rels = obj.sections[n]; data = bytearray(data); refs = []
        for off, sym, kind in rels:
            name, value, section, storage = obj.symbols[sym]; b = bound(name) if storage != 3 else None
            refs.append((off, kind, b or (content(section, depth + 1) if section > 0 and not text_(section) and depth < 4 else None), value if storage == 3 else 0))
        return digest((obj.names[n], bytes(data), refs))
    entry = {}
    for n in range(1, len(obj.sections)):
        if not obj.names[n].startswith('.pdata'): continue
        data, rels = obj.sections[n]; at = {off: sym for off, sym, _ in rels}
        for o in range(0, len(data) - 11, 12):
            if all(o + j in at for j in (0, 4, 8)):
                b, e, u = struct.unpack_from('<iii', data, o); s, x = obj.symbols[at[o]], obj.symbols[at[o + 8]]; entry[s[2], s[1] + b] = (e - b, x[2], x[1] + u)
    starts = collections.defaultdict(list)
    for s in own:
        for v, n in obj.by_name.get(s, ()): starts[n].append(v)
    for f in unit['functions']:
        here = [x for x in obj.by_name.get(f['symbol'], ()) if x[1] > 0]
        if len(here) != 1: raise ValueError('%s: %s' % (f['symbol'][:200], 'defined more than once' if here else 'not in the object'))
        start, sec = here[0]; data, rels = obj.sections[sec]; end = min([v for v in starts[sec] if v > start] + [len(data)]); refs = []
        cap = start + f['size']   # the function ends here; int3 bytes the compiler adds after it are padding, anything else there counts
        if end > cap and not data[cap:end].strip(b'\xcc') and not any(start <= off < end and off + (8 if kind == 1 else 4) > cap for off, _, kind in rels):
            end = cap
        body = bytearray(data[start:end])
        for off, sym, kind in rels:
            if not start <= off < end: continue
            o = off - start; name, value, section, storage = obj.symbols[sym]
            if storage == 3 or name.startswith('$'): to = ('here', value - start) if section == sec else ('data', value, content(section) if section > 0 and not text_(section) else None)
            else:
                b = bound(name); w = 8 if kind == 1 else 4 if kind == 3 or 4 <= kind <= 9 else 0
                if b and w and o + w <= len(body):   # name + offset is one address, however it is written; the other kinds keep their bytes, which is stricter
                    add = struct.unpack_from('<q' if w == 8 else '<i', data, off)[0]
                    b = [a + add for a in b]; body[o:o + w] = bytes(w)
                to = (b or name, content(section) if section > 0 and not text_(section) and not name.startswith(('??_7', '??_8', '??_R', '_TI', '_CT')) else None)
            refs.append((o, kind, to))
        code = digest((f['size'], bytes(body), refs)); names = []; seen = {}; pieces = []
        todo = [(sec, start, 'function')] + [(e[1], e[2], v - start) for (s, v), e in sorted(entry.items()) if s == sec and start < v < start + f['size']]
        while todo:
            sec2, lo, what = todo.pop()
            if (sec2, lo) in seen: pieces.append(('again', seen[sec2, lo], what)); continue
            seen[sec2, lo] = len(seen); data2, rels2 = obj.sections[sec2]; mine = entry.get((sec2, lo)) if text_(sec2) else None; piece = []
            if mine: todo.append((mine[1], mine[2], 'unwind data'))
            if what == 'function': pieces.append((what, mine and mine[0])); continue   # its code is compared above
            hi = lo + mine[0] if mine else min([v for _, v, s, _ in obj.symbols.values() if s == sec2 and v > lo] + [len(data2)]) if text_(sec2) else len(data2)
            for off, sym, kind in rels2:
                if not lo <= off < hi: continue
                name, value, section, storage = obj.symbols[sym]; b = bound(name) if storage != 3 else None
                if section == sec and start <= value < start + f['size'] and (storage == 3 or name == f['symbol'] or name.startswith('$')): to = ('function', value - start)
                elif b: to = b
                elif storage == 3 or name.startswith('$'): to = 'own'
                elif name.startswith(('??_C@', '__real@', '__xmm@')): to = name
                else:
                    if name not in names: names.append(name)
                    to = ('name', names.index(name))
                piece.append((off - lo, kind, to))
                if section > 0 and not text_(sec2) and name not in own and not name.startswith('??_7') and not (section == sec and value < start + f['size']): todo.append((section, value, 'cleanup'))
            pieces.append((what, data2[lo:hi], piece))
        out[f['address']] = (code, digest(pieces), names)
    return out


def side(repo, sha, sources, jobs):
    """(source -> unit, address -> (source, description), source -> what went wrong) at one commit."""
    git = lambda *a: subprocess.run(['git', '-C', str(repo), *a], check=True, capture_output=True)
    git('checkout', '--quiet', '--force', '--detach', sha); git('clean', '-qfdx'); units = recipe(repo, files(repo)); units = {s: units[s] for s in sources if s in units}
    ready = {c: msvc.prepare(c) for c in sorted({u['compiler'] for u in units.values()})}; got, errors = {}, {}
    def one(s):
        try:
            obj, log = compile_unit(units[s], repo, ready[units[s]['compiler']])
            return s, (describe(units[s], obj) if obj else None), log[-3000:]
        except (ValueError, IndexError, struct.error, subprocess.TimeoutExpired) as e: return s, None, str(e)[:3000]
    with ThreadPoolExecutor(jobs) as pool:
        for s, d, log in pool.map(one, units):
            if d is None: errors[s] = log or 'does not compile'
            else: got.update({a: (s, x) for a, x in d.items()})
    return units, got, errors


def shard(repo, p, n, jobs):
    if p['problems']: raise SystemExit('the plan has problems: nothing to build')
    repo = Path(repo).resolve(); known = TOOLS / 'exception_data.json'; known = set(json.loads(known.read_text())['functions']) if known.exists() else set()
    _, a, ea = side(repo, p['base'], p['shards'][n], jobs); units, b, eb = side(repo, p['head'], p['shards'][n], jobs); differ = {}; meant = {}
    for address, (s, (code, eh, names)) in b.items():
        if address not in a: continue   # its unit does not build at main: reported below
        t, (code0, eh0, names0) = a[address]
        if code != code0: differ[address] = (s, 'code')
        elif address in known: continue
        elif eh != eh0: differ[address] = (s, 'exception data')
        elif any(meant.setdefault((s, t, x), y) != y for x, y in zip(names, names0)): differ[address] = (s, 'exception data: a name stands for two')
    for address in set(a) - set(b):
        if not any(a[address][0] == s for s in eb): differ.setdefault(address, (a[address][0], 'missing'))
    return dict(shard=n, plan=digest(json.dumps(p, sort_keys=True)), sources=p['shards'][n], functions=len(b), differ=differ, main_fails=ea, fails=eb)


# -- report ----------------------------------------------------------------------------------------------------------

def report(p, results, only=None):
    own = digest(json.dumps(p, sort_keys=True)); results = {r['shard']: r for r in results if r['plan'] == own}; want = range(len(p['shards'])) if only is None else [only]
    missing = [n for n in want if n not in results]; got = [results[n] for n in want if n in results]; ok = not p['problems'] and not missing and not any(r['differ'] or r['fails'] or r['main_fails'] for r in got)
    L = ['## ' + ('Identical to main: this change keeps every function matching' if ok else 'Not verified'), '',
         '- Files changed: %d (%d with code changes, %d only in comments or spacing)' % (len(p['changed']), p.get('code', 0), len(p['comments'])), '- Unit entries changed in build/units: %d' % p['entries'],
         '- Units built at both commits: %d of %d%s; functions compared: %d' % (sum(len(r['sources']) for r in got), sum(len(p['shards'][n]) for n in want), '' if only is None else ' in shard %d of %d' % (only + 1, len(p['shards'])), sum(r['functions'] for r in got))]
    if p['problems']: L += ['', '### Needs a maintainer', '', 'Nothing was built. See "Contributing" in README.md.', ''] + ['- `%s`' % x.replace('`', "'") for x in p['problems'][:50]]
    if missing: L += ['', '%d build jobs gave no result.' % len(missing)]
    for key, title in (('fails', 'Does not compile, or a listed function is missing'), ('main_fails', 'Does not compile at main either: tell a maintainer')):
        rows = [x for r in got for x in sorted(r[key].items())]
        if rows: L += ['', '### ' + title, '']
        for s, log in rows[:20]: L += ['- `%s`' % s, '', '```'] + log.replace('```', "'''").split('\n')[-12:] + ['```']
    rows = [(a, *x) for r in got for a, x in sorted(r['differ'].items())]
    if rows: L += ['', '### Functions that no longer compile to the same thing: %d' % len(rows), '', '| Function | Unit | What differs |', '|---|---|---|'] + ['| %s | %s | %s |' % x for x in rows[:100]]
    return ok, '\n'.join(L) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); sub = ap.add_subparsers(dest='do', required=True)
    x = sub.add_parser('plan'); x.add_argument('base'); x.add_argument('head'); x.add_argument('--out', required=True); x.add_argument('--trusted', action='store_true')
    x.add_argument('--shard-size', type=int, default=700); x.add_argument('--max-shards', type=int, default=40)
    x = sub.add_parser('shard'); x.add_argument('repo'); x.add_argument('--plan', required=True); x.add_argument('--shard', type=int, required=True); x.add_argument('--out', required=True); x.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    x = sub.add_parser('report'); x.add_argument('results', nargs='*'); x.add_argument('--plan', required=True); x.add_argument('--summary'); x.add_argument('--only-shard', type=int)
    a = ap.parse_args()
    if a.do == 'plan':
        p = plan(a.base, a.head, a.shard_size, a.max_shards, a.trusted); Path(a.out).write_text(json.dumps(p, indent=1))
        print('%d files changed, %d units to build in %d shards, %d problems' % (len(p['changed']), len(p['build']), len(p['shards']), len(p['problems']))); [print('  ' + x) for x in p['problems'][:50]]; return 0
    p = json.loads(Path(a.plan).read_text())
    if a.do == 'shard':
        r = shard(a.repo, p, a.shard, a.jobs); Path(a.out).write_text(json.dumps(r, indent=1)); print('%d functions compared, %d differ, %d units do not build' % (r['functions'], len(r['differ']), len(r['fails']))); return 0
    ok, s = report(p, [json.loads(Path(r).read_text()) for r in a.results], a.only_shard)
    if a.summary: Path(a.summary).write_text(s)
    print(s); return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
