#!/usr/bin/env python3
"""Compile the units of this source tree and compare every function with your own copy of the game.

usage: python3 tools/build_and_match.py --image <your Fallout4.exe> [--only TEXT] [--every K] [--jobs N] [--out results.json]

build/units/*.json list every unit: its source file, compiler and flags, the functions it must reproduce (original address, decorated name,
size) and the original address of every other name its code refers to. For each function the code bytes must be the game's, and every reference
must lead to the same address as in the game. The exception tables and cleanup code that belong to the matching functions are compared too and
counted apart: a function can have the game's code and still describe its cleanup differently.

The image must be Fallout 4 for PC, version 1.10.163, from your own copy, with plain code. It is checked first against the fingerprints in
build/image_check.json. Nothing of it is printed or written: results hold names, addresses and counts only. Keep the image and any object files
you produce private.

Exit code 0 when the code of every function matches, 1 when one does not, 3 when the image is not the expected one."""
import argparse, bisect, collections, hashlib, json, os, re, struct, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import msvc
ROOT = Path(__file__).resolve().parent.parent
ANON = re.compile(r'\?A0x[0-9a-f]{8}@'); LAMBDA = re.compile(r'<lambda_([0-9a-f]{32})>')


def steady():
    """Names without what changes from compile to compile: an unnamed namespace's id goes, a lambda's becomes its order in the symbol table."""
    seen = {}
    def plain(n):
        if '?A0x' in n: n = ANON.sub('?A0x@', n)
        return LAMBDA.sub(lambda m: '<lambda_%d>' % seen.setdefault(m.group(1), len(seen) + 1), n) if '<lambda_' in n else n
    return plain


class Image:
    """The game's executable, read by address."""
    def __init__(self, path):
        d = self.data = Path(path).read_bytes()
        if d[:2] != b'MZ': raise SystemExit('build_and_match: %s is not a Windows executable' % path)
        pe = struct.unpack_from('<I', d, 60)[0]; n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<Q', d, pe + 48)[0]; self.sections = []
        for i in range(n):
            vs, va, rs, ro = struct.unpack_from('<IIII', d, pe + 24 + opt + 40 * i + 8); self.sections.append((va, rs, ro))
        rva, size = struct.unpack_from('<II', d, pe + 24 + 112 + 24); t = self.read(self.base + rva, size)   # the exception directory
        self.unwind = {self.base + b: (e - b, self.base + u) for b, e, u in struct.iter_unpack('<III', t[:len(t) // 12 * 12])}

    def read(self, address, size):
        rva = address - self.base
        for va, rs, ro in self.sections:
            if va <= rva and rva + size <= va + rs: return self.data[ro + rva - va:ro + rva - va + size]
        return b''


class Obj:
    """An object file: sections with their relocations, and symbols by name."""
    def __init__(self, d):
        n, _, at, count, opt = struct.unpack_from('<HIIIH', d, 2); text = at + 18 * count
        self.symbols = {}; self.by_name = collections.defaultdict(list); self.sections = [None]; self.names = ['']; i = 0; plain = steady()
        while i < count:
            o = at + 18 * i; raw = d[o:o + 8]
            if raw[:4] == b'\0\0\0\0': p = text + struct.unpack('<I', raw[4:])[0]; nm = d[p:d.index(b'\0', p)]
            else: nm = raw.rstrip(b'\0')
            v, sec, _, storage, aux = struct.unpack_from('<IhHBB', d, o + 8); nm = plain(nm.decode('latin-1'))
            self.symbols[i] = (nm, v, sec, storage); self.by_name[nm].append((v, sec)); i += 1 + aux
        for s in range(n):
            o = 20 + opt + 40 * s; self.names.append(d[o:o + 8].rstrip(b'\0').decode('latin-1')); size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', d, o + 16); first = 0
            if flags & 0x01000000 and nrel == 0xffff: nrel = struct.unpack_from('<I', d, rel)[0]; first = 1   # more than 65,535 relocations
            self.sections.append((d[raw:raw + size] if raw else b'', [struct.unpack_from('<IIH', d, rel + 10 * j) for j in range(first, nrel)]))


def compare(unit, obj, image):
    """{address: why} for the unit's functions that do not match."""
    own = {f['symbol']: int(f['address'], 16) for f in unit['functions']}; bad = {}
    for f in unit['functions']:
        at, size = int(f['address'], 16), f['size']; here = [x for x in obj.by_name.get(f['symbol'], []) if x[1] > 0]
        if len(here) != 1: bad[f['address']] = 'not in the object' if not here else 'defined more than once'; continue
        start, sec = here[0]; data, rels = obj.sections[sec]; mine = data[start:start + size]; game = image.read(at, size)
        if len(mine) != size or len(game) != size: bad[f['address']] = 'size differs'; continue
        skip = set(); why = None
        for off, sym, kind in rels:
            o = off - start
            if not 0 <= o < size: continue
            if o + (8 if kind == 1 else 4) > size: why = 'a reference runs past the end of the function'; break
            skip.update(range(o, o + (8 if kind == 1 else 4)))
            if kind == 1: to = struct.unpack_from('<Q', game, o)[0] - struct.unpack_from('<q', mine, o)[0]                       # 64-bit address
            elif kind == 3: to = image.base + struct.unpack_from('<I', game, o)[0] - struct.unpack_from('<i', mine, o)[0]        # image-relative
            elif 4 <= kind <= 9: to = at + o + kind + struct.unpack_from('<i', game, o)[0] - struct.unpack_from('<i', mine, o)[0]  # relative
            elif kind == 11: continue                                                                                            # offset in a section (thread locals)
            else: why = 'relocation type %d is not handled' % kind; break
            name, value, section, storage = obj.symbols[sym]
            if storage == 3 or name.startswith('$'):   # a label or data of the unit itself: a jump table's entries must stay in the function
                if section == sec and to != at + value - start: why = 'a jump inside the function leads elsewhere'
                continue
            want = own.get(name, unit['symbols'].get(name)); want = [want] if isinstance(want, int) else [int(x, 16) for x in ([want] if isinstance(want, str) else want or [])]
            if to not in want: why = '%s: the game refers to %#x here' % (name[:120], to)
        if not why and any(a != b for i, (a, b) in enumerate(zip(mine, game)) if i not in skip): why = 'code differs'
        if why: bad[f['address']] = why
    return bad


def inner(image, base, size):
    """The game's exception entries that begin inside a function, after its start."""
    if not hasattr(image, 'starts'): image.starts = sorted(image.unwind)
    return image.starts[bisect.bisect_right(image.starts, base):bisect.bisect_left(image.starts, base + size)]


def tables(unit, obj, image, found=None):
    """{address: what} for the functions whose exception data is not the game's. Follows, in the object and in the game side by side, each
    function's exception entry to its unwind codes, handler, cleanup tables and cleanup code. Every piece must have the game's bytes, and every
    name must stand for the address the recipe gives, or, when the recipe does not have it, for one address in the whole unit (found collects these)."""
    entry = {}; bad = {}; met = {}; found = {} if found is None else found; own = {f['symbol']: int(f['address'], 16) for f in unit['functions']}
    for n in range(1, len(obj.sections)):
        if not obj.names[n].startswith('.pdata'): continue
        data, rels = obj.sections[n]; at = {off: sym for off, sym, _ in rels}
        for o in range(0, len(data) - 11, 12):
            if not all(o + j in at for j in (0, 4, 8)): continue
            b, e, u = struct.unpack_from('<iii', data, o); s, x = obj.symbols[at[o]], obj.symbols[at[o + 8]]
            entry[s[2], s[1] + b] = (e - b, x[2], x[1] + u)
    for f in unit['functions']:
        here = [x for x in obj.by_name.get(f['symbol'], []) if x[1] > 0]
        if len(here) != 1: continue
        why = note = None; start, sec = here[0]; base = int(f['address'], 16); todo = [(sec, start, base, 'function')]
        for (s, v), (n, xs, xv) in ((k, e) for k, e in entry.items() if k[0] == sec and start < k[1] < start + f['size']):   # a function split in parts has one entry for each
            game = image.unwind.get(base + v - start)
            if not game: why = 'a part of the function has an exception entry only in the source'
            else: todo.append((xs, xv, game[1], 'unwind data'))
        if sum(base < a < base + f['size'] for a in inner(image, base, f['size'])) != sum(k[0] == sec and start < k[1] < start + f['size'] for k in entry): why = 'the function has another number of exception entries'
        while todo and not why:
            sec, lo, at, what = todo.pop()
            if (sec, lo) in met:
                if met[sec, lo] != at: why = 'one %s stands for two in the game' % what
                continue
            met[sec, lo] = at; data, rels = obj.sections[sec]; code = obj.names[sec].startswith('.text')
            if code:
                mine, game = entry.get((sec, lo)), image.unwind.get(at)
                if not mine and not game:
                    if what == 'function': continue
                    hi = min([v for _, v, s, _ in obj.symbols.values() if s == sec and v > lo] + [len(data)])   # a cleanup piece that needs no entry
                elif not mine or not game: why = 'the %s has an exception entry only in %s' % (what, 'the game' if game else 'the source'); continue
                else:
                    todo.append((mine[1], mine[2], game[1], 'unwind data'))
                    if what == 'function': continue   # its own code is compare()'s work
                    hi = lo + game[0]
            else: hi = len(data)
            a, g = data[lo:hi], image.read(at, hi - lo); skip = set()
            if len(a) != len(g): why = 'the size of the %s differs' % what; continue
            for off, sym, kind in rels:
                if not lo <= off < hi: continue
                if off + (8 if kind == 1 else 4) > hi: why = 'the %s differs' % what; break
                o = off - lo; skip.update(range(o, o + (8 if kind == 1 else 4)))
                if kind == 1: to = struct.unpack_from('<Q', g, o)[0] - struct.unpack_from('<q', a, o)[0]
                elif kind == 3: to = image.base + struct.unpack_from('<I', g, o)[0] - struct.unpack_from('<i', a, o)[0]
                elif 4 <= kind <= 9: to = at + o + kind + struct.unpack_from('<i', g, o)[0] - struct.unpack_from('<i', a, o)[0]
                else: continue
                name, value, section, storage = obj.symbols[sym]
                want = own.get(name, unit['symbols'].get(name)) if storage != 3 else None
                if want is not None:
                    if to not in ([want] if isinstance(want, int) else [int(x, 16) for x in ([want] if isinstance(want, str) else want)]): why = '%s: the game refers to %#x here' % (name[:120], to)
                elif storage != 3 and not name.startswith(('$', '??_C@', '__real@', '__xmm@')) and found.setdefault(name, to) != to: why = '%s stands for two addresses' % name[:120]
                if section > 0 and not code and name not in own and not name.startswith('??_7') and not (section == here[0][1] and value < here[0][0] + f['size']):   # not labels in the function itself
                    todo.append((section, value, to, 'cleanup code' if obj.names[section].startswith('.text') else 'cleanup table'))
            d = [i for i, (x, y) in enumerate(zip(a, g)) if x != y and i not in skip]
            if d == [0] and what == 'unwind data' and a[0] & 7 == g[0] & 7: note = 'handler flag'
            elif d and not why: why = 'the %s differs' % what
        if why or note: bad[f['address']] = why or note
    return bad


def compile_unit(unit, root, compiler):
    """(object file or None, compiler output) for one unit of the source tree at root; compiler is msvc.prepare()'s answer."""
    with tempfile.TemporaryDirectory() as t:
        out = Path(t) / 'u.obj'; inc = ['/I' + msvc.native(root / x) for x in ['include'] + unit.get('include', [])]
        code, log = msvc.run(*compiler, ['/c', '/nologo', '/W3', '/Gy'] + unit['flags'] + inc + [msvc.native(root / unit['source']), '/Fo' + msvc.native(out)], cwd=t)
        return (None if code or not out.exists() else Obj(out.read_bytes())), log


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--image', required=True); ap.add_argument('--only', help='units whose path contains this text'); ap.add_argument('--every', type=int, default=1, help='every Kth unit')
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 4); ap.add_argument('--out'); a = ap.parse_args(); image = Image(a.image)
    spec = json.loads((ROOT / 'build/image_check.json').read_text())
    if sum(hashlib.sha256(image.read(int(p['address'], 16), p['size'])).hexdigest() == p['sha256'] for p in spec['probes']) < spec['need']:
        print('build_and_match: this is not Fallout 4 1.10.163 with plain code; see README.md'); return 3
    units = [u for p in sorted((ROOT / 'build/units').glob('*.json')) for u in json.loads(p.read_text())['units'] if not a.only or a.only in u['source']][::a.every]
    if not units: raise SystemExit('build_and_match: no unit matches')
    ready = {c: msvc.prepare(c) for c in sorted({u['compiler'] for u in units})}

    def one(u):
        obj, log = compile_unit(u, ROOT, ready[u['compiler']])
        if not obj: return u, {f['address']: 'does not compile' for f in u['functions']}, log[-800:], {}
        bad = compare(u, obj, image)
        return u, bad, '', {a: w for a, w in tables(u, obj, image).items() if a not in bad}

    t0 = time.time(); total = good = size = 0; failed = {}; eh = {}; flag = 0
    with ThreadPoolExecutor(a.jobs) as pool:
        for n, (u, bad, log, other) in enumerate(pool.map(one, units), 1):
            total += len(u['functions']); good += len(u['functions']) - len(bad); size += sum(f['size'] for f in u['functions'] if f['address'] not in bad)
            flag += sum(w == 'handler flag' for w in other.values()); eh.update({a: w for a, w in other.items() if w != 'handler flag'})
            if bad:
                failed[u['source']] = bad; print(u['source']); [print('  %s  %s' % x) for x in list(bad.items())[:10]]
                if log: print(log)
            if n % 1000 == 0: print('%d of %d units, %d s' % (n, len(units), time.time() - t0), flush=True)
    print('%d units, %d of %d functions match, %d bytes, %d s' % (len(units), good, total, size, time.time() - t0))
    print('exception data like the game\'s: %d of the %d matching functions (%d more differ only in a handler flag)' % (good - len(eh) - flag, good, flag))
    if a.out: Path(a.out).write_text(json.dumps(dict(units=len(units), functions=total, matching=good, bytes=size, failed=failed, exception_data_differs=eh), indent=1))
    return 1 if failed else 0


if __name__ == '__main__':
    raise SystemExit(main())
