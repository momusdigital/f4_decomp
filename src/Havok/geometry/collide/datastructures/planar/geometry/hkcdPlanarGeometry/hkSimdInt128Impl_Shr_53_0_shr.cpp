#include "f4_common.h"
#include <emmintrin.h>

template <int N>
class hkSimdInt
{
public:
    __m128i m_quad;
};

namespace hkSimdInt128Impl
{
    template <int N, int S>
    struct Shr
    {
        static void shr(const hkSimdInt<128>& iIn, hkSimdInt<128>& iOut);
    };
}

// src: PC_PDB_2019 0x141f21c60
template <>
void hkSimdInt128Impl::Shr<53, 0>::shr(const hkSimdInt<128>& iIn, hkSimdInt<128>& iOut)
{
    const __m128i in = iIn.m_quad;
    const __m128i sign = _mm_srai_epi32(_mm_shuffle_epi32(in, 0xff), 31);
    const __m128i lo = _mm_srli_si128(in, 6);
    const __m128i s9 = _mm_slli_si128(sign, 9);
    const __m128i sHi = _mm_castps_si128(_mm_shuffle_ps(_mm_setzero_ps(), _mm_castsi128_ps(_mm_srli_epi64(s9, 61)), 0x44));
    const __m128i sLo = _mm_slli_epi64(s9, 3);
    const __m128i signFill = _mm_or_si128(sHi, sLo);
    const __m128i loHi = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(_mm_slli_epi64(lo, 59)), _mm_setzero_ps(), 0x4e));
    const __m128i loShifted = _mm_or_si128(loHi, _mm_srli_epi64(lo, 5));
    iOut.m_quad = _mm_or_si128(signFill, loShifted);
}
