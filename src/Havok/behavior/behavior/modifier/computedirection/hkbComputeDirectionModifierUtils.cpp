// Functions of Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca4a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkbComputeDirectionModifierUtils {
// src: PC_PDB_2019 0x141fca4a0 (hkMath::quadAsin, a copy inlined into hkbComputeDirectionModifierUtils.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hkbComputeDirectionModifierUtils;   // linearLimit
extern const __m128 coeff4_hkbComputeDirectionModifierUtils;   // coeff4
extern const __m128 coeff3_hkbComputeDirectionModifierUtils;   // coeff3
extern const __m128 coeff2_hkbComputeDirectionModifierUtils;   // coeff2
extern const __m128 coeff1_hkbComputeDirectionModifierUtils;   // coeff1
extern const __m128 coeff0_hkbComputeDirectionModifierUtils;   // coeff0

namespace hkMath
{
    __m128 LocalQuadAsin(__m128 xx);
}

__m128 hkMath::LocalQuadAsin(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hkbComputeDirectionModifierUtils);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hkbComputeDirectionModifierUtils, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbComputeDirectionModifierUtils), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbComputeDirectionModifierUtils), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbComputeDirectionModifierUtils), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbComputeDirectionModifierUtils), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hkbComputeDirectionModifierUtils

// @f4 0x141fca5a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2138
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 linearLimit_hkbComputeDirectionModifierUtils;
extern const __m128 coeff4_hkbComputeDirectionModifierUtils;
extern const __m128 coeff3_hkbComputeDirectionModifierUtils;
extern const __m128 coeff2_hkbComputeDirectionModifierUtils;
extern const __m128 coeff1_hkbComputeDirectionModifierUtils;
extern const __m128 coeff0_hkbComputeDirectionModifierUtils;

// src: PC_PDB_2019 0x141fca5a0
float hkMath_asin_hkbComputeDirectionModifierUtils(float r)
{
    __m128 x = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, x);
    __m128 a = _mm_min_ps(hkMath_hkSse_floatOne, absx);
    __m128 t = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, a), hkMath_hkSse_floatHalf);
    __m128 small = _mm_cmplt_ps(a, linearLimit_hkbComputeDirectionModifierUtils);
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, a);
    __m128 root = _mm_sqrt_ps(t);
    __m128 v = _mm_or_ps(_mm_and_ps(big, root), _mm_andnot_ps(big, a));
    __m128 aa = _mm_mul_ps(a, a);
    __m128 w = _mm_or_ps(_mm_and_ps(big, t), _mm_andnot_ps(big, aa));
    __m128 p = _mm_mul_ps(coeff4_hkbComputeDirectionModifierUtils, w);
    p = _mm_add_ps(p, coeff3_hkbComputeDirectionModifierUtils);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff2_hkbComputeDirectionModifierUtils);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff1_hkbComputeDirectionModifierUtils);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff0_hkbComputeDirectionModifierUtils);
    p = _mm_mul_ps(p, w);
    p = _mm_mul_ps(p, v);
    p = _mm_add_ps(p, v);
    __m128 q = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(big, q), _mm_andnot_ps(big, p));
    res = _mm_or_ps(_mm_and_ps(small, a), _mm_andnot_ps(small, res));
    return _mm_cvtss_f32(_mm_xor_ps(res, sign));
}
