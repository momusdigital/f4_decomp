#!/usr/bin/env python3
"""Finds the calls that Clang makes directly and Visual C++ through the object's table.

usage: python3 clang/through.py REPORT ...      adds what the reports of clang/build.py (--report) name to
clang/through.json

A call of a virtual function on a member that is an object, a.b.f(), goes straight to the function of b's declared class
with Clang: b can be of no other. Visual C++ 2012 looks into b's table. The source declares a base class there where the
game has one derived from it, so with Clang the wrong function runs: every limb of the player counted as crippled that
way. build.py writes such calls as (&(a.b))->f(). Build once, run this on the report, and build the files it names
again."""
import json, sys
from pathlib import Path
OUT = Path(__file__).resolve().parent / 'through.json'


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    all = json.loads(OUT.read_text()) if OUT.exists() else {}
    new = set()
    for p in sys.argv[1:]:
        for source, said in json.loads(Path(p).read_text(encoding='utf-8'))['mended'].items():
            for x in said:
                if x[0] != 'through':
                    continue
                own = all.setdefault(source, {}).setdefault(x[1], [])
                if x[2] not in own:
                    own.append(x[2])
                    own.sort()
                    new.add(source)
    OUT.write_text(json.dumps(all, indent=1, sort_keys=True) + '\n')
    print('%d files, %d of them with something new' % (len(all), len(new)))
    for s in sorted(new):
        print(s)


if __name__ == '__main__':
    main()
