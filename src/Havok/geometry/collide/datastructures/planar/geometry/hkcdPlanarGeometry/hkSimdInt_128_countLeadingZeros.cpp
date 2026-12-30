#include "f4_common.h"
#include <emmintrin.h>

namespace hkMath
{
__forceinline int countBitsSet(uint32_t number)
{
    const __m128i mask1 = _mm_set1_epi8(0x55);
    const __m128i mask2 = _mm_set1_epi8(0x33);
    const __m128i mask4 = _mm_set1_epi8(0x0F);

    __m128i cnt = _mm_cvtsi32_si128((int)number);
    cnt = _mm_add_epi8(_mm_and_si128(cnt, mask1), _mm_and_si128(_mm_srli_epi16(cnt, 1), mask1));
    cnt = _mm_add_epi8(_mm_and_si128(cnt, mask2), _mm_and_si128(_mm_srli_epi16(cnt, 2), mask2));
    cnt = _mm_and_si128(_mm_add_epi8(cnt, _mm_srli_epi16(cnt, 4)), mask4);

    __m128i sum = _mm_sad_epu8(cnt, _mm_setzero_si128());
    sum = _mm_add_epi32(_mm_shuffle_epi32(sum, 0x4e), sum);
    return _mm_cvtsi128_si32(sum);
}

template <typename T> __forceinline int countLeadingZeros(T x);
template <> __forceinline int countLeadingZeros<uint32_t>(uint32_t x)
{
    x |= (x >> 1);
    x |= (x >> 2);
    x |= (x >> 4);
    x |= (x >> 8);
    x |= (x >> 16);
    return 32 - countBitsSet(x);
}
template <> __forceinline int countLeadingZeros<uint64_t>(uint64_t x)
{
    const int loBits = countLeadingZeros<uint32_t>((uint32_t)(x & 0xFFFFFFFF));
    const int hiBits = countLeadingZeros<uint32_t>((uint32_t)((x >> 32) & 0xFFFFFFFF));
    return (hiBits < 32) ? hiBits : (32 + loBits);
}
}

template <int N> class hkSimdInt;
template <> class hkSimdInt<128>
{
public:
    __m128i m_quad;
    template <int I> inline uint64_t getDoubleWord() const { return ((const uint64_t*)&m_quad)[I]; }
    int countLeadingZeros() const;
};

// src: hkPlanarPrelude.h
int hkSimdInt<128>::countLeadingZeros() const
{
    const int nz1 = (int)hkMath::countLeadingZeros<uint64_t>(getDoubleWord<1>());
    const int nz0 = (int)hkMath::countLeadingZeros<uint64_t>(getDoubleWord<0>());
    return nz1 + (nz1 >> 6) * nz0;
}
