#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// src: PC_PDB_2019 0x141f1fa40
template<int N> class hkSimdInt;

template<> class hkSimdInt<256>
{
public:
    __m128i m_hi;
    __m128i m_lo;

    void setFromInt32(int i);
};

// Widens the signed 32-bit value to eight 32-bit lanes: the value in lane 0, its
// sign in the other seven.
void hkSimdInt<256>::setFromInt32(int i)
{
    __m128i value = _mm_castps_si128(_mm_load_ss((const float *)&i));
    __m128i sign = _mm_srai_epi32(_mm_shuffle_epi32(value, 0), 31);
    __m128i low = _mm_or_si128(_mm_slli_si128(sign, 4), value);

    m_lo = low;
    m_hi = _mm_shuffle_epi32(low, 0xff);
}
