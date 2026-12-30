// Functions of Umbra/TagManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142902bb0
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword4To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[1];
    dest[1] = src[1];
    return dest;
}

// @f4 0x142902bc0
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair* Umbra_TagManager_ctor(int a_value);
};

// Sets both values to a_value and returns the pair.
IntPair* IntPair::Umbra_TagManager_ctor(int a_value)
{
	m_first = a_value;
	m_second = a_value;
	return this;
}

// @f4 0x142902d90
// Does nothing (an empty override or callback).
void Umbra_TagManager_dtor()
{
}
