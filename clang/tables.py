#!/usr/bin/env python3
"""What the game's code holds in the argument registers where it calls through a table. Writes clang/tables.json, which
clang/calls.py uses.

usage: python3 clang/tables.py <Fallout4.exe> [--jobs N] [--again REPORT] [--out clang/tables.json]      needs `pip
install iced-x86`

The source sometimes declares a virtual function without an argument that is in its register anyway; registers.py says
more about that, and mends the direct calls. Which function a call through a table leads to is not known, so neither is
what it reads. But all that the original has in a register there can be passed on: what is not an argument does no harm.
With --again, the report of a clang/build.py run that had all of it, only what that run used is kept.

tables.json: {source file: {caller: {place in the table: {position: value}}}}, with values and positions as in
registers.json."""
import argparse, collections, json, os, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'clang')]
import registers as G


def calls(O):
    """{caller: {place: {position: value}}}: what all calls through one place of a table have in common"""
    out = {}
    for a, (_, sites, _, _) in O.items():
        by = collections.defaultdict(list)
        for to, held in sites.values():
            if 'slot' in held:
                by[held['slot'][1]].append(held)
        rows = {}
        for d, h in by.items():
            row = {}
            for p in ('1', '2', '3', '1f', '2f', '3f'):
                # only there to find the function
                if any(x.get(p) and x.get(p) == x['table'] for x in h):
                    continue
                v = [G.plain(x.get(p), sites) for x in h]
                if v[0] and all(x == v[0] for x in v) and 'result' not in json.dumps(v[0]):
                    row[p] = v[0]
            for p in '123':   # one of the two: a float only where nothing else is
                if p in row:
                    row.pop(p + 'f', None)
            if row:
                rows[str(d)] = row
        if rows:
            out[a] = rows
    return out


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('image')
    a.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a.add_argument('--again')
    a.add_argument('--out', default=str(ROOT / 'clang/tables.json'))
    a = a.parse_args()
    from build_and_match import Image
    image = Image(a.image)
    units = [
        u for p in sorted((ROOT / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units'] if u['compiler'] == 'vs2012'
    ]
    todo = [
        (int(f['address'], 16), image.read(int(f['address'], 16), f['size'])) for u in units for f in u['functions']
    ]
    quiet = {
        int(v, 16): G.HELPERS[k] for u in units
        for k, v in [*u['symbols'].items(), *((f['symbol'], f['address']) for f in u['functions'])]
        if k in G.HELPERS and isinstance(v, str)
    }
    rows = {}
    with ProcessPoolExecutor(a.jobs) as pool:
        for r in pool.map(part, [(quiet, todo[i:i + 400]) for i in range(0, len(todo), 400)]):
            rows.update(r)
    used = None
    if a.again:
        used = {
            (x, t) for v in json.loads(Path(a.again).read_text())['mended'].values() for what, x, t in v
            if what == 'table'
        }
    out = {}
    for u in units:
        own = {
            f['address']: r for f in u['functions']
            if (
                r := {
                    d: x for d, x in rows.get(int(f['address'], 16), {}).items()
                    if used is None or (f['address'], d) in used
                }
            )
        }
        if own:
            out[u['source']] = own
    Path(a.out).write_bytes(
        (
            '{\n'
            + ',\n'.join(
                '%s: %s' % (json.dumps(k), json.dumps(v, separators=(',', ':'))) for k, v in sorted(out.items())
            )
            + '\n}\n'
        ).encode()
    )
    print(
        '%d functions, %d places in tables, in %d files' % (
            sum(map(len, out.values())), sum(len(d) for v in out.values() for d in v.values()), len(out)
        )
    )


def part(x):
    return calls({k: v for k, v in G.many(x).items() if not isinstance(v, str)})


if __name__ == '__main__':
    main()
