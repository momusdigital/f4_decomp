#include "f4_common.h"
#include <emmintrin.h>

class hkIntVector
{
public:
    template<int I>
    void setComponent(int value);

    __m128i m_quad;
};

// The game's component-0 version writes the value to the low lane and clears the other three.
// src: PC_PDB_2019 0x141f281b0
template<>
void hkIntVector::setComponent<0>(int value)
{
    m_quad = _mm_cvtsi32_si128(value);
}
