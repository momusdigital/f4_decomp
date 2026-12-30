// Functions of Havok/cloth/cloth/collide/shape/sphere/hclSphereShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89dd0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern "C" {
    extern __m128 hkMath_hkSse_floatThree;
    extern __m128 hkMath_hkSse_floatHalf;
}

__m128 hkMath_quadReciprocalSquareRoot_hclSphereShape(__m128 r)
{
    __m128 three = hkMath_hkSse_floatThree;
    __m128 half = hkMath_hkSse_floatHalf;

    __m128 rsqrt_val = _mm_rsqrt_ps(r);


    __m128 inv_input = _mm_mul_ps(r, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);


    __m128 diff = _mm_sub_ps(three, inv_input);


    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}

// @f4 0x141f89e00  Havok/cloth/cloth/collide/shape/sphere/hclSphereShape.cpp:18
extern unsigned char hclSphereShape_vftable[];

uint64_t hclSphereShape_ctor_hkSphere(uint64_t self, uint64_t sp)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hclSphereShape_vftable);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(sp));
    _mm_storeu_ps(reinterpret_cast<float*>(self + 0x20), value4);
    return self;
}
