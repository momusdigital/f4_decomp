// hkStringBuf::appendPrintf
// src: PC_PDB_2019 0x14175c2d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdarg.h>

void hkStringBuf::appendPrintf(const char* fmt, ...)
{
    hkStringBuf s;
    va_list args;
    va_start(args, fmt);
    while (1) {
        int size = s.m_string.getCapacity();
        int nchars = hkString::vsnprintf(s.m_string.begin(), size, fmt, args);
        if (nchars >= 0 && nchars < size) {
            s.setLength(nchars);
            break;
        } else if (nchars >= 0) {
            s.setLength(nchars);
        } else {
            s.setLength(size * 2 > 255 ? size * 2 : 255);
        }
    }
    va_end(args);
    append(s.cString());
}
