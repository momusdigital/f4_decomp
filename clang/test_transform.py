"""Link and run the NiPoint3 object emitted by build.py --out DIR."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
UNIT = 'src/gamebryo/corelibs/nimain/NiPoint3.cpp'

TEST = r'''
// Storage for unrelated degree initializers in the same object (COFF).
float DEG_TO_RAD_NiPoint3, DEG_1_NiPoint3, DEG_90_NiPoint3, DEG_360_NiPoint3;
int main() {
    using namespace ns_NiPoint3_TransformPoint;
    static_assert(sizeof(NiTransform) == 64, "transform layout");
    static_assert(sizeof(NiPoint3) == 12, "point layout");
    NiTransform t;
    // Quarter turn around Z. Poison the padding lanes.
    t.m_Rotate = {{{{0,1,0,77}}, {{-1,0,0,88}}, {{0,0,1,99}}}};
    t.m_Translate = NiPoint3(7, -11, 3);
    for (int i = 0; i < 4096; ++i) {
        float x = i % 31 - 15, y = i % 37 - 18, z = i % 41 - 20;
        float s = t.m_fScale = (i % 9 - 4) * 0.5f;
        NiPoint3 p(x, y, z), out(0, 0, 0);
        NiPoint3& result = i % 2 ? p : out;
        p.TransformPoint(t, result);
        if (result.x != 7-y*s || result.y != -11+x*s || result.z != 3+z*s)
            return 1;
    }
    return 0;
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('objects', type=Path)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    obj = args.objects / (UNIT.replace('/', '__') + '.obj')
    # Take the type declarations from the same source, leaving the method
    # definition in the compiled object as the only implementation. NiPoint4
    # is the one type among them that comes from include/.
    src = (ROOT / UNIT).read_text(encoding='latin-1')
    start = src.index('namespace ns_NiPoint3_TransformPoint {')
    end = src.index('void NiPoint3::TransformPoint(', start)
    with tempfile.TemporaryDirectory() as folder:
        driver = Path(folder) / 'test.cpp'
        driver.write_text('#include <xmmintrin.h>\n#include "NiPoint4.h"\n' + src[start:end] + '}\n' + TEST)
        exe = Path(folder) / 'test.exe'
        flags = ['-fdeclspec', '-O2', f'-I{ROOT / "include"}']
        if sys.platform == 'win32':
            flags += ['-fuse-ld=lld', '-Wl,/opt:ref']
        else:
            flags += ['-Wl,--gc-sections', '-no-pie']
        subprocess.run([args.clang, *flags, driver, obj, '-o', exe], check=True)
        subprocess.run([exe], check=True)
    print('NiPoint3::TransformPoint passed 4096 cases')


if __name__ == '__main__':
    main()
