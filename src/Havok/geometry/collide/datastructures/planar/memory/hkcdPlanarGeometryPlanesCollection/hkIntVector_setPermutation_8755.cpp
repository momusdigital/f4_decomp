#include "f4_common.h"
#include <emmintrin.h>

class hkIntVector
{
public:
	template <int P> void setPermutation(const hkIntVector& v);
	__m128i m_quad;
};

// src: PC_PDB_2019 0x141f28220
template <>
void hkIntVector::setPermutation<8755>(const hkIntVector& v)
{
	m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(3, 3, 2, 2));
}
