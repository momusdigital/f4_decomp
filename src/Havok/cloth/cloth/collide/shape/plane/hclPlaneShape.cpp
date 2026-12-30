// Functions of Havok/cloth/cloth/collide/shape/plane/hclPlaneShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898b0  Havok/cloth/cloth/collide/shape/plane/hclPlaneShape.cpp:19
extern unsigned char hclPlaneShape_vftable[];

uint64_t hclPlaneShape_ctor_hkVector4f(uint64_t self, uint64_t planeeq)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 1;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hclPlaneShape_vftable);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(planeeq));
    _mm_storeu_ps(reinterpret_cast<float*>(self + 0x20), value4);
    return self;
}
