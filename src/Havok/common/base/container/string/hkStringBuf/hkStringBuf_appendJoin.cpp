// hkStringBuf::appendJoin
// src: PC_PDB_2019 0x14175c4f0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Copies n bytes from src to dst.
void __cdecl hkString_memCpy(void* dst, const void* src, int n);

hkStringBuf& hkStringBuf::appendJoin(const char* s0, const char* s1, const char* s2, const char* s3, const char* s4, const char* s5)
{
    int origLen = getLength();
    int lens[6] = {};
    const char* ptr[] = { s0, s1, s2, s3, s4, s5, 0 };
    int len = origLen;
    for (int i = 0; ptr[i] != 0; ++i) {
        lens[i] = hkString::strLen(ptr[i]);
        len += lens[i];
    }
    setLength(len);
    int dst = origLen;
    for (int i = 0; ptr[i] != 0; ++i) {
        hkString_memCpy(m_string.begin() + dst, ptr[i], lens[i]);
        dst += lens[i];
    }
    return *this;
}
