#!/usr/bin/env python3
"""Unpack the Visual C++ 2012 compiler (Update 5, cl 17.00.61030) and the Windows 8 SDK headers and libraries from
Microsoft's free images, without installing anything (Windows, Linux or macOS; needs Python 3 and 7-Zip):

  https://download.microsoft.com/download/1/7/A/17A8493D-BB25-4811-8242-CCCB74EF982E/VS2012.5.iso   (Update 5)
  https://download.microsoft.com/download/1/F/5/1F519CC5-0B90-4EA3-8159-33BFB97EF4D9/VS2012_WDX_ENU.iso (Express)

  python3 get_vs2012.py VS2012.5.iso VS2012_WDX_ENU.iso OUT

Every package's installer database (.msi) gives each file its real name and folder (the MSI reader is the one of
f3_decomp's get_vs2005.py). OUT gets the Program Files layout: "Microsoft Visual Studio 11.0/VC/..." and
"Windows Kits/8.0/...", plus a summary of what came out. Then the compilers' runtime (the x86 VC110 CRT, mspdb110)
is copied next to VC/bin/cl.exe and VC/bin/x86_amd64/cl.exe, as an installed Visual Studio has them on PATH."""
import os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from msi_read import msi_paths, run7

PACKAGES = [   # (image, package folder): the x86-hosted compilers (incl. x86_amd64), the CRT/C++ libraries, the SDK
    (0, 'packages/vc_compilercore86'), (0, 'packages/vc_compilercore'), (0, 'packages/vc_librarycore86'),
    (0, 'packages/vc_librarycore'), (0, 'packages/vc_compilercore86res/enu'), (1, 'packages/Windows_SDK'),
]
# the desktop SDK, and (21 Nov 2026, contributor report K400/G600) its sibling package that holds Windows.h, winnt.h and
# d3d11.h; f4check and the site's verifier have the same headers, so a source that includes them builds on both
SDK_MSIS = ['Windows Software Development Kit-x86_en-us.msi', 'Windows Software Development Kit for Metro style Apps-x86_en-us.msi']


def unpack_msi(msi, cabdir, out, t):
    streams = os.path.join(t, os.path.basename(msi) + '.d')
    run7('x', '-y', '-o' + streams, msi)
    paths = msi_paths(streams)
    cabs = [os.path.join(cabdir, c) for c in os.listdir(cabdir) if c.lower().endswith('.cab')]
    cabs += [os.path.join(streams, s) for s in os.listdir(streams)
             if os.path.isfile(os.path.join(streams, s)) and open(os.path.join(streams, s), 'rb').read(4) == b'MSCF']
    n = 0
    for cab in cabs:
        cd = os.path.join(t, os.path.basename(cab) + '.x')
        run7('x', '-y', '-o' + cd, cab)
        for key in os.listdir(cd):
            rel = paths.get(key)
            if not rel:
                continue
            d = os.path.join(out, *[p for p in rel.split('/') if p])
            os.makedirs(os.path.dirname(d), exist_ok=True)
            shutil.copyfile(os.path.join(cd, key), d); n += 1
        shutil.rmtree(cd, ignore_errors=True)
    shutil.rmtree(streams, ignore_errors=True)
    return n


def main(u5, wdx, out):
    out = os.path.abspath(out); os.makedirs(out, exist_ok=True)
    images = [u5, wdx]
    total = 0
    with tempfile.TemporaryDirectory() as t:
        for img, folder in PACKAGES:
            dst = os.path.join(t, 'img%d' % img)
            run7('x', '-y', '-o' + dst, images[img], folder)
            pd = os.path.join(dst, *folder.split('/'))
            msis = [m for m in os.listdir(pd) if m.lower().endswith('.msi')]
            if folder.endswith('Windows_SDK'):
                msis = [m for m in msis if m in SDK_MSIS]
            for m in msis:
                n = unpack_msi(os.path.join(pd, m), pd, out, t)
                print('%-60s %6d files' % (m, n)); total += n
            shutil.rmtree(dst, ignore_errors=True)
    vs = os.path.join(out, 'Program Files', 'Microsoft Visual Studio 11.0')
    for b in ('VC/bin', 'VC/bin/x86_amd64'):
        d = os.path.join(vs, *b.split('/'))
        for src in ('VC/redist/x86/Microsoft.VC110.CRT/msvcr110.dll', 'VC/redist/x86/Microsoft.VC110.CRT/msvcp110.dll',
                    'Common7/IDE/mspdb110.dll', 'Common7/IDE/mspdbcore.dll', 'Common7/IDE/mspdbsrv.exe'):
            shutil.copyfile(os.path.join(vs, *src.split('/')), os.path.join(d, os.path.basename(src)))
        if b == 'VC/bin/x86_amd64':   # the cross compiler loads its language resource from its own folder or 1033/
            for f in ('clui.dll',):
                if os.path.exists(os.path.join(d, '1033', f)):   # the resource package already put it there
                    continue
                for root, _, files in os.walk(os.path.join(vs, 'VC', 'bin')):
                    if f in files and os.path.normpath(root) != os.path.normpath(d):
                        os.makedirs(os.path.join(d, '1033'), exist_ok=True)
                        shutil.copyfile(os.path.join(root, f), os.path.join(d, '1033', f)); break
    print('unpacked %d files into %s' % (total, out))


if __name__ == '__main__':
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
