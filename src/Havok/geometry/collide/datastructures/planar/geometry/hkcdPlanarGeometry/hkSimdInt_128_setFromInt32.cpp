#include "f4_common.h"
#include <emmintrin.h>

// src: PC_PDB_2019 0x141f1fa70

template <int N> class hkSimdInt;

template <> class hkSimdInt<128>
{
public:
    __m128i m_quad;

    void setFromInt32(int i);
};

void hkSimdInt<128>::setFromInt32(int i)
{
    __m128i v = _mm_castps_si128(_mm_load_ss((const float *)&i));
    __m128i b = _mm_shuffle_epi32(v, 0);
    __m128i sign = _mm_srai_epi32(b, 31);
    m_quad = _mm_or_si128(_mm_slli_si128(sign, 4), v);
}
