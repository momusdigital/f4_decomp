// Functions of bnet/StringUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string.h>
#include <memory>

// @f4 0x142609350
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142609350
struct LocalFixedString {
    char reserved[8];
    size_t length;
    char data[0x200];

    void append(const char* pSrc, size_t count)
    {
        size_t available = 0x1FF - length;
        const size_t n = std::min(available, count);
        memcpy(data + length, pSrc, n);
        length += n;
        data[length] = 0;
    }
};

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code
// src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);

// src: PDB 1.10.155 0x142609350
size_t bnet_impl_StringUtil_UTF16toUTF8_512(const char* const pSrc, size_t length, LocalFixedString* out)
{
    const char* const pEnd = pSrc + length;
    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);
            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                out->append(buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                out->append(buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                out->append(buffer, 3);
            }
            p = pHex + 3;
        } else {
            out->append(p, 1);
        }
    }
    return (size_t)(pEnd - pSrc);
}
