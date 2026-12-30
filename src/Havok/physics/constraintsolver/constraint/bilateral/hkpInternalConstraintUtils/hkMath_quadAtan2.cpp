#include "f4_common.h"

#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define quadAtan2 quadAtan2Inline
#include "hkPlanarPrelude.h"
#undef quadAtan2

namespace hkMath
{
// src: PC_PDB_2019 polynomial coefficient names
extern const __m128 a1_hkpInternalConstraintUtils; // a1
extern const __m128 a0_hkpInternalConstraintUtils; // a0
extern const __m128 b1_hkpInternalConstraintUtils; // b1
extern const __m128 b0_hkpInternalConstraintUtils; // b0
extern const __m128 d1_hkpInternalConstraintUtils; // d1
extern const __m128 d0_hkpInternalConstraintUtils; // d0
extern const __m128 e1_hkpInternalConstraintUtils; // e1
extern const __m128 e0_hkpInternalConstraintUtils; // e0

// src: PC_PDB_2019 0x141931d10
__m128 quadAtan2(const __m128& y, const __m128& x)
{
    const __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    const __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    const __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    const __m128 ySign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkSse_signMask), y);

    const __m128 ratio = _mm_div_ps(y, x);
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkSse_signMask);
    const __m128 halfPi = *reinterpret_cast<const __m128*>(hkSse_piOver2);
    __m128 reducedRatio = ratio;
    __m128 sign = _mm_and_ps(signMask, reducedRatio);
    const __m128 magnitude = _mm_andnot_ps(signMask, reducedRatio);

    __m128 inverseRatio = quadReciprocal(reducedRatio);
    inverseRatio = _mm_xor_ps(inverseRatio, signMask);

    // Reduce the ratio to the interval [-1, 1] before evaluating the polynomial.
    const __m128 useReciprocal =
        _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128*>(hkSse_floatOne));
    sign = _mm_or_ps(sign, halfPi);
    __m128 bias = _mm_and_ps(sign, useReciprocal);
    reducedRatio = _mm_or_ps(_mm_andnot_ps(useReciprocal, reducedRatio),
                             _mm_and_ps(useReciprocal, inverseRatio));

    const __m128 squared = _mm_mul_ps(reducedRatio, reducedRatio);
    const __m128 cubed = _mm_mul_ps(squared, reducedRatio);
    bias = _mm_add_ps(bias, reducedRatio);

    __m128 a = _mm_add_ps(_mm_mul_ps(squared, a1_hkpInternalConstraintUtils), a0_hkpInternalConstraintUtils);
    const __m128 b = _mm_add_ps(squared, b1_hkpInternalConstraintUtils);
    const __m128 d = _mm_add_ps(squared, d1_hkpInternalConstraintUtils);
    const __m128 e = _mm_add_ps(squared, e1_hkpInternalConstraintUtils);
    __m128 bFactor = _mm_add_ps(_mm_mul_ps(b, squared), b0_hkpInternalConstraintUtils);
    const __m128 dFactor = _mm_add_ps(_mm_mul_ps(d, squared), d0_hkpInternalConstraintUtils);
    __m128 eFactor = _mm_add_ps(_mm_mul_ps(e, squared), e0_hkpInternalConstraintUtils);
    a = _mm_mul_ps(cubed, a);
    bFactor = _mm_mul_ps(dFactor, bFactor);
    eFactor = _mm_mul_ps(a, eFactor);
    __m128 z = _mm_add_ps(_mm_mul_ps(bFactor, eFactor), bias);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);

    __m128 wx = _mm_and_ps(xIsNeg, *reinterpret_cast<const __m128*>(hkSse_pi));
    wx = _mm_xor_ps(wx, ySign);

    __m128 wy = _mm_xor_ps(*reinterpret_cast<const __m128*>(hkSse_piOver2), ySign);
    wy = _mm_andnot_ps(yIsZero, wy);

    const __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}
}
