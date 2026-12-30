#include "f4_common.h"
#include <emmintrin.h>

class hkIntVector
{
public:
	template <int P> void setPermutation(const hkIntVector& v);
	__m128i m_quad;
};

// src: PC_PDB_2019 0x141f28210
template <>
void hkIntVector::setPermutation<17>(const hkIntVector& v)
{
	m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(1, 1, 0, 0));
}
