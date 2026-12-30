#!/usr/bin/env python3
"""Finds the classes that Clang lays out differently from Visual C++ 2012, for build.py, and checks its cure.

usage: python3 clang/layouts.py find [--jobs N] [--list FILE] [--shard K/N] --out part.json
       python3 clang/layouts.py merge part.json ... --out clang/layouts.json
       python3 clang/layouts.py check [--jobs N] [--list FILE | --all] [--shard K/N]      compares each class of the
       files in layouts.json with cl.exe's own layout

A class that is the first of its line with virtual functions gets a pointer to its table at 0. When something in the
class is aligned to 16, Clang does as Visual C++ 2013 does and starts the first member at 16. Visual C++ 2012 starts it
at its own alignment, mostly at 8. The game was built with 2012, so in Clang's code every member up to the first aligned
one is 8 bytes off, and often all that follow.

With the table pointer in a base class there is no difference. build.py gives such a class a base that declares its
first virtual function (based()), which leaves the order of the table alone. layouts.json says which classes need it, by
source file and header. 'check' needs Visual C++ 2012 (cl /d1reportAllClassLayout)."""
import argparse, collections, json, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'clang')]
import build, msvc
HEAD = re.compile(r'^(?:class|struct|union) (.*)\tsize\((\d+)\):\s*$')
LIST = ROOT / 'clang/layouts.json'


def plain(name):
    return re.sub(
        r'\s+', '', re.sub(r'\b(?:class|struct|union|enum) ', '', name)
    ).replace('f4_unnamed::', '').replace("`anonymous-namespace'::", '')


def last(name):
    """A::B<C::D> -> B<C::D>"""
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        depth += (name[i] in '>)') - (name[i] in '<(')
        if not depth and name[i - 1:i + 1] == '::':
            return name[i + 1:]
    return name


def theirs(text):
    """{class: [(size, {member: offset})]} from cl.exe. It leaves the namespaces out, so a name can stand for several
    classes."""
    out = collections.defaultdict(list)
    now = None
    for x in text.splitlines():
        m = HEAD.match(x)
        if m:
            now = (int(m.group(2)), {})
            out[last(plain(m.group(1)))].append(now)
            continue
        if '$vf' in x or '$vb' in x:
            now = None
        m = re.match(r'\s*(\d+)\t\| (?![|+{<])(.*\S)', x) if now else None
        if m:
            now[1][re.sub(r'\s*\(bitstart.*', '', m.group(2)).split()[-1]] = int(m.group(1))
    return out


def ours(text):
    """[(class, size, alignment, whether it starts with a table pointer of its own, {member: offset})] from Clang"""
    for block in text.split('*** Dumping AST Record Layout')[1:]:
        rows = block.split('\n')
        m = re.match(r'\s*0 \| (?:class|struct|union) (.*?)(?: \(empty\))?\s*$', rows[1])
        members = {}
        own = False
        if not m:
            continue
        for x in rows[2:]:
            z = re.search(r'\[sizeof=(\d+), align=(\d+)', x)
            if z:
                yield plain(m.group(1)), int(z.group(1)), int(z.group(2)), own, members
                break
            z = re.match(r'\s*(\d+)(?::[\d-]+)? \|   (\S.*?)(?: \(empty\))?$', x)
            if not z:
                continue
            if z.group(2).endswith('vftable pointer)'):
                own = True
            elif not re.search(r'\((?:primary |virtual )*base\)$|^\(', z.group(2)):
                members[z.group(2).split()[-1]] = int(z.group(1))


def start(cured):
    """Each process: the adapted headers, and the command lines."""
    global TOP, CL, ENV, CLANG, FACTS
    TOP = Path(tempfile.mkdtemp(prefix='f4lay'))
    FACTS = json.loads(LIST.read_text()) if cured else {}
    inc = TOP / 'include'
    kit = Path(os.environ['F4_MSVC_ROOT']).resolve()
    _, folder, _, sdk = msvc.COMPILERS['vs2012']
    system = [kit / folder / 'VC/include'] + [kit / x for x in sdk]
    build.headers(ROOT, inc, system, FACTS)
    CL = msvc.prepare('vs2012') if cured else None
    ENV = {k: v for k, v in os.environ.items() if k.upper() != 'INCLUDE'}
    CLANG = [
        build.CLANG, '--driver-mode=cl', '--target=x86_64-pc-windows-msvc', '-fsyntax-only', '/nologo', '-msse4.1',
        '-Xclang', '-fno-access-control', '-fmsc-version=1700', '-Wno-everything', '-ferror-limit=0',
        '/FI' + str(ROOT / 'clang/windows/first.h'), '/X', *['/imsvc' + str(x) for x in system], '/I' + str(inc),
        '-Xclang', '-fdump-record-layouts-complete', *(build.overlay(system, TOP / 'case.json') if os.name != 'nt' else [])
    ]


def one(u):
    src = ROOT / u['source']
    d = Path(tempfile.mkdtemp(dir=TOP))
    extra = [str(ROOT / x) for x in u.get('include', [])]
    try:
        f = d / src.name
        f.write_bytes(
            build.LINE.sub(
                '//',
                ''.join(
                    build.part(
                        build.BLOCK.split(
                            build.adapt(build.based(build.text_of(src), FACTS.get(u['source'], [])))
                        )
                    )
                )
            ).encode('latin-1')
        )
        done = subprocess.run(
            [*CLANG, *u['flags'], *['/I' + x for x in extra], '/I' + str(src.parent), '--', str(f)], env=ENV,
            capture_output=True, cwd=d
        )
        text = done.stdout.decode('latin-1')
        # Clang stops reading at a header it does not find: no class after it would be seen
        stop = re.search(r'fatal error: .*', text + done.stderr.decode('latin-1'))
        if stop:
            raise SystemExit('layouts.py: %s: %s' % (u['source'], stop.group()))
        if not CL:
            return u['source'], sorted({n for n, _, align, own, members in ours(text) if own and align > 8}), 0
        r = msvc.run(
            *CL,
            [
                '/nologo', '/c', '/Zs', '/w', '/d1reportAllClassLayout', *u['flags'],
                *['/I' + x for x in [str(ROOT / 'include'), *extra]], str(src)
            ],
            cwd=d
        )[1]
        t = theirs(r)
        bad = []
        n = 0
        for name, size, align, _, members in ours(text):
            same = [x for x in t.get(last(name), []) if set(x[1]) == set(members)]
            n += bool(same)
            if same and not any(x[1] == members and -(-x[0] // align) * align == size for x in same):
                bad.append(
                    (name, size, same[0][0], {k: (v, same[0][1][k]) for k, v in members.items() if same[0][1][k] != v})
                )
        return u['source'], bad, n
    finally:
        shutil.rmtree(d, ignore_errors=True)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('what', choices=('find', 'merge', 'check'))
    a.add_argument('parts', nargs='*')
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a.add_argument('--list')
    a.add_argument('--all', action='store_true', help='check: every file, not only those in layouts.json')
    a.add_argument('--shard', default='0/1')
    a.add_argument('--out')
    a = a.parse_args()
    if a.what == 'merge':
        found = {}
        [found.update(json.loads(Path(p).read_text())) for p in a.parts]
        heads = collections.defaultdict(set)
        texts = {
            p.relative_to(ROOT).as_posix(): build.text_of(p) for p in (ROOT / 'include').rglob('*')
            if p.is_file()
        }
        out = {}
        lost = collections.Counter()
        for s, names in sorted(found.items()):
            t = build.text_of(ROOT / s)
            names = sorted({build.TEMPLATE.sub('', build.TEMPLATE.sub('', build.TEMPLATE.sub('', n))) for n in names})
            for n in names:
                if build.based(t, [n]) != t:
                    out.setdefault(s, []).append(n)
                    continue
                where = [h for h, x in texts.items() if build.based(x, [n]) != x]
                [heads[h].add(n) for h in where]
                lost[n] += not where
        out.update({h: sorted(x) for h, x in sorted(heads.items())})
        Path(a.out).write_text(json.dumps(out, indent=0) + '\n')
        print(
            '%d classes in %d files and headers; not found in the text: %s' % (
                sum(map(len, out.values())), len(out), {k: v for k, v in lost.items() if v}
            )
        )
        return
    units = [
        u for p in sorted((ROOT / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units'] if u['compiler'] == 'vs2012'
    ]
    k, n = map(int, a.shard.split('/'))
    if a.list:
        w = set(Path(a.list).read_text().split('\n'))
        units = [u for u in units if u['source'] in w]
    elif a.what == 'find':
        # the classes of the headers turn up in one of these too
        units = [u for u in units if 'virtual' in (ROOT / u['source']).read_text('latin-1')]
    elif a.what == 'check' and not a.all:
        w = json.loads(LIST.read_text())
        units = [u for u in units if u['source'] in w]
    with ProcessPoolExecutor(a.jobs, initializer=start, initargs=(a.what == 'check',)) as e:
        R = list(e.map(one, units[k::n], chunksize=8))
    if a.what == 'find':
        Path(a.out).write_text(json.dumps({s: x for s, x, _ in R if x}))
        print(len(R), 'files,', sum(len(x) for _, x, _ in R), 'classes')
    else:
        for s, bad, _ in R:
            for name, size, theirs_, diff in bad:
                print('%s  %s  size %d, cl %d  %s' % (s, name, size, theirs_, dict(list(diff.items())[:4])))
        print(
            '%d files, %d classes compared, %d differ' % (len(R), sum(n for *_, n in R), sum(len(b) for _, b, _ in R))
        )


if __name__ == '__main__':
    main()
