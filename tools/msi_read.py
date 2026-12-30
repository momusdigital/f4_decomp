"""MSI and 7-Zip helpers, from f3_decomp's tools/get_vs2005.py (unchanged): read an .msi's File, Component and
Directory tables (as unpacked by 7-Zip) to give every packaged file its real name and folder."""
import os, shutil, struct, subprocess, sys

def sevenzip():
    for n in ('7z', '7zz', '7za', r'C:\Program Files\7-Zip\7z.exe'):
        if shutil.which(n) or os.path.isfile(n): return shutil.which(n) or n
    sys.exit('7-Zip not found: install it (Windows: 7-zip.org; macOS: brew install sevenzip; Linux: p7zip-full) and run again')


def run7(*args):
    r = subprocess.run([sevenzip(), *args], capture_output=True, text=True)
    if r.returncode: sys.exit('7-Zip failed: %s\n%s' % (' '.join(args[:3]), (r.stdout + r.stderr)[-600:]))


def msi_paths(streams):
    """File key -> install path, from the File, Component and Directory tables of an .msi unpacked by 7-Zip."""
    rd = lambda n: open(os.path.join(streams, n), 'rb').read()
    pool, data = rd('!_StringPool'), rd('!_StringData')
    big = bool(struct.unpack_from('<I', pool, 0)[0] & 0x80000000)
    strs, o, i = [None], 0, 4
    while i < len(pool):
        ln, rc = struct.unpack_from('<HH', pool, i); i += 4
        if ln == 0 and rc != 0: ln, = struct.unpack_from('<I', pool, i); i += 4
        strs.append(data[o:o + ln].decode('cp1252', 'replace')); o += ln
    sw = 3 if big else 2
    def table(name, cols):
        raw = rd('!' + name); w = sum(sw if k == 's' else 2 if k == 'i2' else 4 for _, k in cols)
        n = len(raw) // w; rows = [dict() for _ in range(n)]; off = 0
        for cname, k in cols:
            sz = sw if k == 's' else 2 if k == 'i2' else 4
            for r in range(n):
                v = int.from_bytes(raw[off + r * sz: off + (r + 1) * sz], 'little')
                rows[r][cname] = (strs[v] if v else None) if k == 's' else ((v - (0x8000 if sz == 2 else 0x80000000)) if v else None)
            off += n * sz
        return rows
    schema = {}
    for r in table('_Columns', [('Table', 's'), ('Number', 'i2'), ('Name', 's'), ('Type', 'i2')]):
        t = (r['Type'] + 0x8000) & 0x7fff if r['Type'] is not None else 0
        schema.setdefault(r['Table'], []).append((r['Number'], r['Name'], 's' if t & 0x800 else ('i4' if (t & 0xff) == 4 else 'i2')))
    load = lambda t: table(t, [(n, k) for _, n, k in sorted(schema[t])])
    comps = {c['Component']: c for c in load('Component')}; dirs = {d['Directory']: d for d in load('Directory')}
    def dpath(d):
        p = []
        while d and d in dirs:
            e = dirs[d]; nm = (e['DefaultDir'] or '').split(':')[-1].split('|')[-1]
            if nm not in ('.', 'SourceDir', 'SOURCEDIR', ''): p.append(nm)
            if e['Directory_Parent'] == d: break
            d = e['Directory_Parent']
        return '/'.join(reversed(p))
    return {f['File']: dpath(comps[f['Component_']]['Directory_']) + '/' + f['FileName'].split('|')[-1] for f in load('File') if f['Component_'] in comps}
