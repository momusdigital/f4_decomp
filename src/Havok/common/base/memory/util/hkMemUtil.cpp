// Functions of Havok/common/base/memory/util/hkMemUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c6070  Havok/common/base/memory/util/hkMemUtil.cpp:64
namespace ns_hkMemUtil_memCpy {
namespace hkMemUtil
{
    // Copies nbytes bytes from src to dst.
    // src: PC_PDB_2019 0x1417c6070
    void memCpy(void* dst, void const* src, int nbytes)
    {
        memcpy(dst, src, nbytes);
    }
}
}   // namespace ns_hkMemUtil_memCpy

// @f4 0x1417c6080  Havok/common/base/memory/util/hkMemUtil.cpp:74
namespace ns_hkMemUtil_memCpyBackwards {
namespace hkMemUtil { void memCpyBackwards(void* dst, const void* src, int nbytes); }

// src: PC_PDB_2019 0x1417c6080
void hkMemUtil::memCpyBackwards(void* dst, const void* src, int nbytes)
{
    char* dp = (char*)dst;
    const char* sp = (const char*)src;
    if ((nbytes & ~7) && !(nbytes & 7) && !((unsigned long long)dp & 7) && !((unsigned long long)sp & 7)) {
        unsigned long long* d = (unsigned long long*)dp;
        const unsigned long long* s = (const unsigned long long*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 3) - 1;
        if ((unsigned)nbytes >= 8u) {
            unsigned long long c = (unsigned)nbytes >> 3;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~7LL);
        sp += (n & ~7LL);
        nbytes = 0;
    }
    if ((nbytes & ~3) && !(nbytes & 3) && !((unsigned long long)dp & 3) && !((unsigned long long)sp & 3)) {
        unsigned int* d = (unsigned int*)dp;
        const unsigned int* s = (const unsigned int*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 2) - 1;
        if ((unsigned)nbytes >= 4u) {
            unsigned long long c = (unsigned)nbytes >> 2;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~3LL);
        sp += (n & ~3LL);
        nbytes = 0;
    }
    if ((nbytes & ~1) && !(nbytes & 1) && !((unsigned long long)dp & 1) && !((unsigned long long)sp & 1)) {
        unsigned short* d = (unsigned short*)dp;
        const unsigned short* s = (const unsigned short*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 1) - 1;
        if ((unsigned)nbytes >= 2u) {
            unsigned long long c = (unsigned)nbytes >> 1;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~1LL);
        sp += (n & ~1LL);
        nbytes = 0;
    }
    char* d = dp;
    const char* s = sp;
    int idx = nbytes - 1;
    if ((unsigned)nbytes >= 1u) {
        unsigned long long c = (unsigned)nbytes;
        do {
            d[(unsigned)idx] = s[(unsigned)idx];
            --idx;
        } while (--c);
    }
}
}   // namespace ns_hkMemUtil_memCpyBackwards

// @f4 0x1417c61e0  Havok/common/base/memory/util/hkMemUtil.cpp:107
void hkMemUtil_memCpyBackwards(void* dest, void* src, int size);

void hkMemUtil_memMove(void* dest, void* src, int size)
{
    if (dest > src)
        return hkMemUtil_memCpyBackwards(dest, src, size);
    if (dest < src)
        memmove(dest, src, size);
}

// @f4 0x1417c6200  Havok/common/base/memory/util/hkMemUtil.cpp:69
void memset_2(void*, void*, uint64_t) throw();
void hkMemUtil_memSet(void* apArg1, void* apArg2, uint32_t apArg3)
{
    memset_2(apArg1, apArg2, apArg3);
}

// @f4 0x1417c6210  Havok/common/base/memory/util/hkMemUtil.cpp:49
void memCopyBackwards_8(uint64_t* dest, const uint64_t* src, int32_t byteCount)
{
    size_t n = byteCount;
    uint32_t index = (uint32_t)(n >> 3) - 1;

    if ((uint32_t)byteCount < 8u)
        return;

    size_t count = (uint32_t)byteCount >> 3;

    do
    {
        dest[index] = src[index];
        --index;
    } while (--count != 0);
}

// @f4 0x1417c6250  Havok/common/base/memory/util/hkMemUtil.cpp:49
void memCopyBackwards_4(uint32_t* dest, const uint32_t* src, int count)
{
    uint32_t index = (uint32_t)(((uint64_t)count >> 2) - 1);
    if ((uint32_t)count < 4)
        return;
    uint64_t remaining = (uint64_t)(uint32_t)count >> 2;
    do {
        dest[index] = src[index];
        --index;
    } while (--remaining != 0);
}

// @f4 0x1417c6290  Havok/common/base/memory/util/hkMemUtil.cpp:49
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void memCopyBackwards_2(void* dst, const void* src, int nbytes)
{
    uint32_t index = (uint32_t)((uint64_t)nbytes >> 1) - 1;
    if ((uint32_t)nbytes < 2)
        return;
    uint64_t count = (uint64_t)(uint32_t)nbytes >> 1;
    const uint16_t* source = (const uint16_t*)src;
    uint16_t* words = (uint16_t*)dst;
    do
    {
        words[index] = source[index];
        --index;
    } while (--count != 0);
}

// @f4 0x1417c62d0  Havok/common/base/memory/util/hkMemUtil.cpp:49
// src: PC_PDB_2019 0x1417c62d0
template <int N>
void memCopyBackwards(unsigned char* dst, unsigned char* src, unsigned int nbytes)
{
    unsigned int last = nbytes - 1;
    if (nbytes >= 1)
    {
        unsigned __int64 count = nbytes;
        do
        {
            dst[last] = src[last];
            last = last - 1;
            --count;
        } while (count != 0);
    }
}

template void memCopyBackwards<1>(unsigned char*, unsigned char*, unsigned int);
