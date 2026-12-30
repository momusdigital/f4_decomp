#!/usr/bin/env python3
"""Finds the addresses of names that build/units does not have. Writes clang/names.json, which clang_exe.py of
f4_decomp_exe uses.

usage: python3 clang/names.py <Fallout4.exe> [--list FILE] [--jobs N]      needs the original compilers (F4_MSVC_ROOT
and so on, see README.md)

The recipes in build/units say what the code of each function refers to. What only the clean-up after an exception calls
is not there: mostly destructors that the source declares and never defines. The original compiler's object and the game
are followed side by side (tables() in tools/build_and_match.py), which gives the address behind each such name. Neither
is where the game has a file's own static data, which the code beside it tells just as well.
names.json: {source file: {name: address}}. --list FILE: only these files; the others keep what they have."""
import argparse, collections, json, os, re, struct, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import build_and_match as B, msvc
OUT = ROOT / 'clang/names.json'


def statics(unit, obj, image):
    """{name: address} of the static data of a file, as the code of its functions refers to it"""
    met = collections.defaultdict(set)
    bad = B.compare(unit, obj, image)
    for f in unit['functions']:
        here = [x for x in obj.by_name.get(f['symbol'], []) if x[1] > 0]
        if f['address'] in bad or len(here) != 1:
            continue
        at = int(f['address'], 16)
        start, sec = here[0]
        mine = obj.sections[sec][0][start:start + f['size']]
        game = image.read(at, f['size'])
        for off, sym, kind in obj.sections[sec][1]:
            o = off - start
            name, value, section, storage = obj.symbols[sym]
            if (
                0 <= o < f['size'] and 4 <= kind <= 9 and storage == 3 and section > 0 and name[:1] not in '$.'
                and not name.startswith('??_C') and obj.names[section][:5] in ('.data', '.bss', '.rdat')
            ):
                met[name].add(
                    at + o + kind + struct.unpack_from('<i', game, o)[0] - struct.unpack_from('<i', mine, o)[0]
                )
    found = {k: min(v) for k, v in met.items() if len(v) == 1}
    like = collections.defaultdict(list)
    # the bits that tell which of a function's statics are ready: Visual C++ numbers them through the file, Clang
    # through the function
    for k in found:
        m = re.match(r'\?\$S\d+(@\?.*)', k)
        if m:
            like[m.group(1)].append(k)
    for rest, names in like.items():
        if len(names) == 1:
            found['?$S1' + rest] = found[names[0]]
    return found


def bodies(unit, obj, image):
    """{name: address} of the functions that a file defines for itself and calls, where the game has other code: the
    body in the source is a guess that nobody compared, and Clang would put it into its callers."""
    met = collections.defaultdict(set)
    bad = B.compare(unit, obj, image)
    own = {f['symbol'] for f in unit['functions']}
    out = {}
    for f in unit['functions']:
        here = [x for x in obj.by_name.get(f['symbol'], []) if x[1] > 0]
        if f['address'] in bad or len(here) != 1:
            continue
        at = int(f['address'], 16)
        start, sec = here[0]
        mine = obj.sections[sec][0][start:start + f['size']]
        game = image.read(at, f['size'])
        for off, sym, kind in obj.sections[sec][1]:
            o = off - start
            name, _, section, _ = obj.symbols[sym]
            if (
                0 <= o < f['size'] and 4 <= kind <= 9 and section > 0 and obj.names[section].startswith('.text')
                and name not in own and name[:1] not in '$.'
            ):
                met[name].add(
                    at + o + kind + struct.unpack_from('<i', game, o)[0] - struct.unpack_from('<i', mine, o)[0]
                )
    for name, where in met.items():
        here = [x for x in obj.by_name.get(name, []) if x[1] > 0]
        if len(where) != 1 or len(here) != 1:
            continue
        at = min(where)
        start, sec = here[0]
        data, rels = obj.sections[sec]
        hi = min([v for _, v, s, _ in obj.symbols.values() if s == sec and v > start] + [len(data)])
        skip = {o - start + i for o, _, k in rels if start <= o < hi for i in range(8 if k == 1 else 4)}
        game = image.read(at, hi - start)
        if (
            len(game) != hi - start
            or any(a != b for i, (a, b) in enumerate(zip(data[start:hi], game)) if i not in skip)
        ):
            out[name] = at
    return out


def further(unit, obj, image, found):
    """{name: address} of what the small functions refer to that the file has a copy of and the game, too: where both
    have the same code, it leads to the same places."""
    known = {**{k: int(v, 16) for k, v in unit['symbols'].items() if isinstance(v, str)}, **found}
    own = {f['symbol'] for f in unit['functions']}
    met = collections.defaultdict(set)
    done = set()
    todo = list(known)
    while todo:
        n = todo.pop()
        here = [x for x in obj.by_name.get(n, []) if x[1] > 0 and obj.names[x[1]].startswith('.text')]
        if n in done or n in own or len(here) != 1:
            continue
        done.add(n)
        start, sec = here[0]
        at = known[n]
        hi = min([v for _, v, s, _ in obj.symbols.values() if s == sec and v > start] + [len(obj.sections[sec][0])])
        mine = obj.sections[sec][0][start:hi]
        rels = [(o - start, s, k) for o, s, k in obj.sections[sec][1] if start <= o < hi]
        # the source put a step in between
        if len(mine) == 5 and mine[0] == 0xe9 and len(rels) == 1 and image.read(at, 1) != b'\xe9':
            new = {obj.symbols[rels[0][1]][0]: at}
        else:
            game = image.read(at, len(mine))
            skip = {o + i for o, _, k in rels for i in range(8 if k == 1 else 4)}
            if len(game) != len(mine) or any(a != b for i, (a, b) in enumerate(zip(mine, game)) if i not in skip):
                continue
            new = {
                obj.symbols[s][0]: at + o + k + struct.unpack_from(
                    '<i', game, o
                )[0] - struct.unpack_from('<i', mine, o)[0]
                for o, s, k in rels if 4 <= k <= 9 and obj.symbols[s][3] == 2
            }
        for m, a in new.items():
            if m[:1] == '$' or m.startswith('??_C'):
                continue
            met[m].add(a)
            if m not in known:
                known[m] = a
                todo.append(m)
    return {k: min(v) for k, v in met.items() if len(v) == 1}


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('image')
    a.add_argument('--list')
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a = a.parse_args()
    image = B.Image(a.image)
    units = [
        u for p in sorted((ROOT / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units']
    ]
    out = json.loads(OUT.read_text()) if OUT.exists() else {}
    if a.list:
        chosen = set(Path(a.list).read_text(encoding="utf-8").splitlines())
        units = [u for u in units if u['source'] in chosen]
    ready = {}
    for c in sorted({u['compiler'] for u in units}):
        try:
            ready[c] = msvc.prepare(c)
        except SystemExit as e:
            print(e, '- its files are left out')
    units = [u for u in units if u['compiler'] in ready]
    B.inner(image, image.base, 0)

    def one(u):
        o, log = B.compile_unit(u, ROOT, ready[u['compiler']])
        found = {}
        if not o:
            return u['source'], None
        bad = B.tables(u, o, image, found)
        found.update(statics(u, o, image))
        found.update(bodies(u, o, image))
        found = {**further(u, o, image, found), **found}
        own = {f['symbol'] for f in u['functions']}
        return (
            u['source'],
            {
                k: hex(v) for k, v in sorted(found.items())
                if k not in u['symbols'] and k not in own and image.base + 0x1000 <= v < image.base + 0x7000000
            },
            len(bad)
        )

    failed = 0
    with ThreadPoolExecutor(a.jobs) as pool:
        for r in pool.map(one, units):
            out.pop(r[0], None)
            if r[1] is None:
                failed += 1
                print('does not compile:', r[0])
            elif r[1]:
                out[r[0]] = r[1]
    OUT.write_bytes(
        (
            '{\n'
            + ',\n'.join(
                '%s: %s' % (json.dumps(k), json.dumps(v, separators=(',', ':'))) for k, v in sorted(out.items())
            )
            + '\n}\n'
        ).encode()
    )
    print(len(units), 'files read,', failed, 'failed;', len(out), 'files with', sum(map(len, out.values())), 'names')


if __name__ == '__main__':
    main()
