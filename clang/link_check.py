#!/usr/bin/env python3
"""Can the objects clang/build.py --out wrote be linked by address?  usage: python clang/link_check.py FOLDER [--source
ROOT]

build/units gives the address behind each name a file uses. For every object: which of its functions are there under the
expected name, and what each name it needs leads to: a function that has source, something only the game's executable
has (data, imports, code without source), or nothing known. """
import argparse, collections, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('folder')
    a.add_argument('--source', default=str(ROOT))
    a = a.parse_args()
    root = Path(a.source)
    sys.path.insert(0, str(root / 'tools'))
    from build_and_match import Obj
    units = [
        u for p in sorted((root / 'build/units').glob('*.json'))
        for u in json.loads(p.read_text(encoding='utf-8'))['units']
    ]
    code = {f['address'].lower() for u in units for f in u['functions']}
    c = collections.Counter()
    unknown = collections.Counter()
    games = set()
    short = lambda n: re.sub(r'__\d+(?=@|$)', '', n.removeprefix('f4fit$')).replace('f4_unnamed@', '?A0x@')
    # build.py may compile individual functions into numbered retry objects.
    # Group them even when the primary object did not compile.
    files = collections.defaultdict(list)
    for p in sorted(Path(a.folder).glob('*.obj')):
        files[re.sub(r'\.\d+$', '', p.stem)].append(p)
    for u in units:
        paths = files.get(u['source'].replace('/', '__'))
        if not paths:
            continue
        symbols = [symbol for p in paths for symbol in Obj(p.read_bytes()).symbols.values()]
        c['objects'] += len(paths)
        have = {short(n) for n, v, s, k in symbols if s > 0 and k in (2, 3)}
        know = {f['symbol']: f['address'] for f in u['functions']}
        know.update(u['symbols'])
        for f in u['functions']:
            c['functions found' if f['symbol'] in have else 'functions missing'] += 1
        for n, v, s, k in symbols:
            if s != 0 or k != 2 or v:
                continue
            # both from calls.py
            x = know.get(n) or know.get(short(n)) or (n.startswith('f4at$') and '0x' + n[5:]) or None
            c['names needed'] += 1
            if x is None:
                c['  nothing known'] += 1
                unknown[n] += 1
                continue
            x = x if isinstance(x, str) else x[0]
            if x.lower() in code:
                c['  function with source'] += 1
            else:
                c['  only in the executable'] += 1
                games.add(x.lower())
    for k, v in c.items():
        print('%8d %s' % (v, k))
    print('different addresses only the executable has:', len(games))
    print('commonest unknown names:', unknown.most_common(25))


if __name__ == '__main__':
    main()
