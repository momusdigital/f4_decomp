// hkStringBuf::pathAppend
// src: PC_PDB_2019 0x14175cd30
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// hkArrayBase<char> is instantiated in the Havok base library.
extern template void hkArrayBase<char>::_append(hkMemoryAllocator& alloc, const char* a, int numElems);

hkStringBuf& hkStringBuf::pathAppend(const char* p0, const char* p1, const char* p2)
{
    const char* parts[] = { p0, p1, p2, 0 };
    m_string.popBack();
    bool needSlash = m_string.getSize() && m_string.back() != '/';
    for (int i = 0; parts[i] != 0; ++i) {
        const char* p = parts[i];
        if (p[0]) {
            while (p[0] == '/') {
                ++p;
            }
            if (int len = hkString::strLen(p)) {
                while (len && p[len - 1] == '/') {
                    --len;
                }
                if (len && needSlash) {
                    m_string.pushBack('/');
                }
                m_string.append(p, len);
            }
            needSlash = true;
        }
    }
    m_string.pushBack(0);
    return *this;
}
