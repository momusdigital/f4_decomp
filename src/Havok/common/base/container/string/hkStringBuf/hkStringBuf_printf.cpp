// hkStringBuf::printf
// src: PC_PDB_2019 0x14175c1a0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdarg.h>

void hkStringBuf::printf(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    while (1) {
        int size = m_string.getCapacity();
        int nchars = hkString::vsnprintf(m_string.begin(), size, fmt, args);
        if (nchars >= 0 && nchars < size) {
            setLength(nchars);
            break;
        } else if (nchars >= 0) {
            setLength(nchars);
        } else {
            setLength(size * 2 > 255 ? size * 2 : 255);
        }
    }
    va_end(args);
}
