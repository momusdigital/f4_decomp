// Functions of Havok/behavior/behavior/utils/hkbCompiledExpressionSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"

// @f4 0x141a62470  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1199
namespace ns_hkMath_quadSin_hkbCompiledExpressionSet {
// src: PC_PDB_2019 0x14192d7a0
// Source: the shared hkPlanarPrelude.h in the f4check kit defines hkMath::quadSin; this is
// that body with its hkSse_* tables replaced by the game's own data symbols.

extern "C" {
extern const __m128 hkMath_hkSse_sinCoeff0;   // hkSse_sinCoeff0
extern const __m128 hkMath_hkSse_sinCoeff1;   // hkSse_sinCoeff1
extern const __m128 hkMath_hkSse_sinCoeff2;   // hkSse_sinCoeff2
extern const __m128 hkMath_hkSse_cosCoeff0;   // hkSse_cosCoeff0
extern const __m128 hkMath_hkSse_cosCoeff1;   // hkSse_cosCoeff1
extern const __m128 hkMath_hkSse_cosCoeff2;   // hkSse_cosCoeff2
extern const __m128 hkMath_hkSse_signMask;   // hkSse_signMask
extern const __m128 hkMath_hkSse_fourOverPi;   // hkSse_fourOverPi
extern const __m128 hkMath_hkSse_DP1;   // hkSse_DP1
extern const __m128 hkMath_hkSse_DP2;   // hkSse_DP2
extern const __m128 hkMath_hkSse_DP3;   // hkSse_DP3
extern const __m128 hkMath_hkSse_floatOne;   // hkSse_floatOne
extern const __m128 hkMath_hkSse_floatHalf;   // hkSse_floatHalf
extern const __m128i hkMath_hkSse_intOne;  // hkSse_intOne
}

namespace hkMath {

__m128 quadSin(const __m128& inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);

    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);

    __m128 xmm1 = hkMath_hkSse_DP1;
    __m128 xmm2 = hkMath_hkSse_DP2;
    __m128 xmm3 = hkMath_hkSse_DP3;
    xmm1 = _mm_mul_ps(y, xmm1);
    xmm2 = _mm_mul_ps(y, xmm2);
    xmm3 = _mm_mul_ps(y, xmm3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);

    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, tmp);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    y2 = _mm_and_ps(poly_mask, y2);
    y = _mm_andnot_ps(poly_mask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);

    y = _mm_xor_ps(y, sign_bit);

    return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_quadSin_hkbCompiledExpressionSet

// @f4 0x141a625c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkbCompiledExpressionSet {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a625c0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hkbCompiledExpressionSet

// @f4 0x141a626f0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
// src: hkMath_quadAsin_hkbCompiledExpressionSet (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_hkbCompiledExpressionSet;   // c0, the first threshold
    extern const __m128 coeff4_hkbCompiledExpressionSet;   // c1
    extern const __m128 coeff3_hkbCompiledExpressionSet;   // c2
    extern const __m128 coeff2_hkbCompiledExpressionSet;   // c3
    extern const __m128 coeff1_hkbCompiledExpressionSet;   // c4
    extern const __m128 coeff0_hkbCompiledExpressionSet;   // c5
}

extern "C" __m128 hkMath_quadAsin_hkbCompiledExpressionSet(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_hkbCompiledExpressionSet);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_hkbCompiledExpressionSet, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_hkbCompiledExpressionSet);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}

// @f4 0x141a627f0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkbCompiledExpressionSet {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkbCompiledExpressionSet;
extern "C" const __m128 coeff4_hkbCompiledExpressionSet;
extern "C" const __m128 coeff3_hkbCompiledExpressionSet;
extern "C" const __m128 coeff2_hkbCompiledExpressionSet;
extern "C" const __m128 coeff1_hkbCompiledExpressionSet;
extern "C" const __m128 coeff0_hkbCompiledExpressionSet;

namespace hkMath {

// src: PC_PDB_2019 0x141a627f0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkbCompiledExpressionSet);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkbCompiledExpressionSet);
    p = _mm_add_ps(p, coeff3_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkbCompiledExpressionSet);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkbCompiledExpressionSet

// @f4 0x141a62910  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2110
namespace ns_hkMath_sin_hkbCompiledExpressionSet {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141a62910
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_hkbCompiledExpressionSet

// @f4 0x141a62a60  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkbCompiledExpressionSet {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141a62a60
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbCompiledExpressionSet

// @f4 0x141a62ba0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2138
namespace ns_hkMath_asin_hkbCompiledExpressionSet {
// Reasoned: Havok's hkMath::asin(hkReal), the SSE quadAsin polynomial on lane 0 (the expression set's asin
// operator): |x| clamped to 1; near 0 it returns x itself, above 0.5 it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)),
// otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hkbCompiledExpressionSet;   // linearLimit
extern const __m128 coeff4_hkbCompiledExpressionSet;   // coeff4
extern const __m128 coeff3_hkbCompiledExpressionSet;   // coeff3
extern const __m128 coeff2_hkbCompiledExpressionSet;   // coeff2
extern const __m128 coeff1_hkbCompiledExpressionSet;   // coeff1
extern const __m128 coeff0_hkbCompiledExpressionSet;   // coeff0

namespace hkMath
{
    float asin(float r);
}

float hkMath::asin(float r)
{
    const __m128 xx = _mm_load_ss(&r);
    const __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hkbCompiledExpressionSet);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hkbCompiledExpressionSet, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbCompiledExpressionSet), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbCompiledExpressionSet), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_cvtss_f32(_mm_xor_ps(result, sign));
}
}   // namespace ns_hkMath_asin_hkbCompiledExpressionSet

// @f4 0x141a62cb0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkbCompiledExpressionSet {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbCompiledExpressionSet;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbCompiledExpressionSet;   // coeff4
extern const __m128 coeff3_hkbCompiledExpressionSet;   // coeff3
extern const __m128 coeff2_hkbCompiledExpressionSet;   // coeff2
extern const __m128 coeff1_hkbCompiledExpressionSet;   // coeff1
extern const __m128 coeff0_hkbCompiledExpressionSet;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbCompiledExpressionSet);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_hkbCompiledExpressionSet);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbCompiledExpressionSet

// @f4 0x141a62df0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:117
namespace ns_hkbCompiledExpressionSet_ctor {
// Stand-in layouts for the Havok classes this constructor initialises.
// hkbCompiledExpressionSet is 56 bytes with hkReferencedObject as its base at 0;
// m_rpn and m_expressionToRpnIndex are the two 24-byte array fields at 0x10 and
// 0x20, and m_numExpressions is the byte at 0x30.
typedef unsigned int hkUint32;


struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;

    void init()
    {
        m_capacity = 0x80000000;
        m_data = 0;
    }
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    hkArray m_rpn;
    hkArray m_expressionToRpnIndex;
    char m_numExpressions;

    hkbCompiledExpressionSet();

    virtual ~hkbCompiledExpressionSet();
};

// src: PC_PDB_2019 0x141a62df0
hkbCompiledExpressionSet::hkbCompiledExpressionSet()
{
    m_rpn.init();
    m_expressionToRpnIndex.init();
    m_numExpressions = 0;
    m_rpn.m_size = 0;
    m_expressionToRpnIndex.m_size = 0;
}
}   // namespace ns_hkbCompiledExpressionSet_ctor

// @f4 0x141a64ea0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1348
namespace ns_hkbCompiledExpressionSet_getVariables {
// src: PC_PDB_2019 0x141a64ea0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc






class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        float m_data;
        signed char m_type;
    };
    void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const;
    char pad[0x10];
    Token* m_rpn;    // 0x10
    int m_rpnSize;   // 0x18
};

void hkbCompiledExpressionSet::getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const
{
    const int numTokens = m_rpnSize;
    for (int i = 0; i < numTokens; i++)
    {
        if (m_rpn[i].m_type == 3)
            variables.insert((int)m_rpn[i].m_data, true);
    }
}
}   // namespace ns_hkbCompiledExpressionSet_getVariables

// @f4 0x141a65260  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:966
namespace ns_hkbCompiledExpressionSet_getNextOperatorToken {


class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0,
            TOKEN_TYPE_OPERATOR = 1,
            TOKEN_TYPE_NUMBER = 2,
            TOKEN_TYPE_VARIABLE_INDEX = 3,
            TOKEN_TYPE_OPENING_PAREN = 4,
            TOKEN_TYPE_CLOSING_PAREN = 5,
            TOKEN_TYPE_COMMA = 6,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX = 7
        };

        enum Operator
        {
            OP_NOP = 0,
            OP_RAND01 = 1,
            OP_LOGICAL_NOT = 2,
            OP_UNARY_MINUS = 3,
            OP_UNARY_PLUS = 4,
            OP_SIN = 5,
            OP_COS = 6,
            OP_ASIN = 7,
            OP_ACOS = 8,
            OP_SQRT = 9,
            OP_FABS = 10,
            OP_CEIL = 11,
            OP_FLOOR = 12,
            OP_SQRTINV = 13,
            OP_MUL = 14,
            OP_DIV = 15,
            OP_ADD = 16,
            OP_SUB = 17,
            OP_LOGICAL_OR = 18,
            OP_LOGICAL_AND = 19,
            OP_EQ = 20,
            OP_NEQ = 21,
            OP_LT = 22,
            OP_GT = 23,
            OP_LEQ = 24,
            OP_GEQ = 25,
            OP_POW = 26,
            OP_MAX2 = 27,
            OP_MIN2 = 28,
            OP_RANDRANGE = 29,
            OP_ATAN2_APPROX = 30,
            OP_CLAMP = 31,
            OP_MOD = 32
        };

        float m_data;
        hkEnum<TokenType, signed char> m_type;
        hkEnum<Operator, signed char> m_operator;
    };

private:
    bool isTokenFunction(Token::Operator op);
    int getFunctionArgumentCount(Token::Operator op);
    bool getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken);
};

// src: PC_PDB_2019 0x141a65260
bool hkbCompiledExpressionSet::getNextOperatorToken(const hkStringBuf& expression, Token& token, int& currIndex, const Token& previousToken)
{
    const char* s = expression.cString() + currIndex;
    switch (*s)
    {
    case '!':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_NEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LOGICAL_NOT;
        }
        break;

    case '*':
        token.m_operator = Token::OP_MUL;
        break;

    case '/':
        token.m_operator = Token::OP_DIV;
        break;

    case '%':
        token.m_operator = Token::OP_MOD;
        break;

    case '+':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_ADD;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_PLUS;
            }
        }
        break;

    case '-':
        {
            const Token* __restrict prev = &previousToken;
            if (prev->m_type != Token::TOKEN_TYPE_NONE &&
                (prev->m_type != Token::TOKEN_TYPE_OPERATOR ||
                 (isTokenFunction(prev->m_operator) && getFunctionArgumentCount(prev->m_operator) == 0)) &&
                prev->m_type != Token::TOKEN_TYPE_OPENING_PAREN &&
                prev->m_type != Token::TOKEN_TYPE_COMMA)
            {
                token.m_operator = Token::OP_SUB;
            }
            else
            {
                token.m_operator = Token::OP_UNARY_MINUS;
            }
        }
        break;

    case '|':
        if (s[1] == '|')
        {
            token.m_operator = Token::OP_LOGICAL_OR;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '&':
        if (s[1] == '&')
        {
            token.m_operator = Token::OP_LOGICAL_AND;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '=':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_EQ;
            ++currIndex;
        }
        else
        {
            return false;
        }
        break;

    case '<':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_LEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_LT;
        }
        break;

    case '>':
        if (s[1] == '=')
        {
            token.m_operator = Token::OP_GEQ;
            ++currIndex;
        }
        else
        {
            token.m_operator = Token::OP_GT;
        }
        break;
    }

    token.m_type = Token::TOKEN_TYPE_OPERATOR;
    ++currIndex;
    return true;
}
}   // namespace ns_hkbCompiledExpressionSet_getNextOperatorToken

// @f4 0x141a654b0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1111
namespace ns_hkbCompiledExpressionSet_getNextFunctionOperatorToken {
class hkStringBuf;
struct StrBufView {
  const char *m_data;
  int m_size;
};
extern const char *hkString_strStr(const char *haystack, const char *needle);
extern int hkString_strLen(const char *src);

struct FunctionOpStruct {
  const char *functionName;
  signed char m_operator;
};
extern FunctionOpStruct hkbCompiledExpressionSet_m_functionOps[27];

struct Token {
  float m_data;
  signed char m_type;
  signed char m_operator;
};

class hkbCompiledExpressionSet {
public:
  bool getNextFunctionOperatorToken(const hkStringBuf &exprBuf, Token &token, int &currIndex);
private:
  bool isNextCharacterOperand(const hkStringBuf &expression, int currIndex);
};

// src: PC_PDB_2019 0x141a654b0
bool hkbCompiledExpressionSet::getNextFunctionOperatorToken(const hkStringBuf &exprBuf, Token &token, int &currIndex)
{
  const StrBufView &expression = *reinterpret_cast<const StrBufView *>(&exprBuf);
  token.m_type = 1;
  for (int i = 0; i < 27; i++) {
    const char *p = hkString_strStr(expression.m_data + currIndex, hkbCompiledExpressionSet_m_functionOps[i].functionName);
    if (p && p == expression.m_data + currIndex) {
      int idx = currIndex + hkString_strLen(hkbCompiledExpressionSet_m_functionOps[i].functionName);
      while (idx < (expression.m_size - 1) && expression.m_data[idx] == 32) idx++;
      if (!isNextCharacterOperand(exprBuf, idx)) {
        token.m_operator = hkbCompiledExpressionSet_m_functionOps[i].m_operator;
        currIndex = idx;
        return true;
      }
    }
  }
  return false;
}
}   // namespace ns_hkbCompiledExpressionSet_getNextFunctionOperatorToken

// @f4 0x141a656f0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1278
namespace ns_hkbCompiledExpressionSet_isNextCharacterOperand {
class hkbCompiledExpressionSet;
extern void* OPERATORS_2;
extern "C" void* hkString_strStr(void* context, uint8_t* bytes);

struct hkStringBuf
{
    uint8_t* m_string_m_data;
    uint32_t m_string_m_size;
};

bool hkbCompiledExpressionSet_isNextCharacterOperand(hkbCompiledExpressionSet* self, const hkStringBuf& expression, int32_t index)
{
    int32_t limit = (int32_t)expression.m_string_m_size - 2;
    if (index > limit)
        return false;

    uint8_t ch = expression.m_string_m_data[index];
    uint8_t bytes[2];
    bytes[1] = 0;
    bytes[0] = ch;

    uint8_t temp = (uint8_t)(ch - 0x28);
    if ((temp & 0xfa) != 0 || ch == 0x2d)
    {
        void* context = OPERATORS_2;
        if (hkString_strStr(context, bytes) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_hkbCompiledExpressionSet_isNextCharacterOperand

// @f4 0x141a65750  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1227
namespace ns_hkbCompiledExpressionSet_isOperatorLeftAssociative {
// src: PC_PDB_2019 0x141a65750
class hkbCompiledExpressionSet
{
private:
    class Token
    {
    public:
        enum Operator
        {
            OP_NONE,          // 0
            OP_1,             // 1
            OP_NOT,           // 2
            OP_MINUS,         // 3
            OP_PLUS,          // 4
            OP_5,             // 5
            OP_6,             // 6
            OP_7,             // 7
            OP_8,             // 8
            OP_9,             // 9
            OP_10,            // 10
            OP_11,            // 11
            OP_12,            // 12
            OP_13,            // 13
            OP_MULTIPLY,      // 14
            OP_DIVIDE,        // 15
            OP_POSITIVE,      // 16
            OP_NEGATIVE,      // 17
            OP_OR,            // 18
            OP_AND,           // 19
            OP_EQUAL,         // 20
            OP_NOT_EQUAL,     // 21
            OP_LESS,          // 22
            OP_GREATER,       // 23
            OP_LESS_EQUAL,    // 24
            OP_GREATER_EQUAL, // 25
            OP_26,            // 26
            OP_27,            // 27
            OP_28,            // 28
            OP_29,            // 29
            OP_30,            // 30
            OP_31,            // 31
            OP_MODULO,        // 32
            OP_33,            // 33
            OP_34,            // 34
            OP_35,            // 35
            OP_36,            // 36
            OP_37,            // 37
            OP_38,            // 38
            OP_39,            // 39
            OP_40,            // 40
            OP_41,            // 41
            OP_42,            // 42
            OP_43             // 43
        };
    };

    bool isOperatorLeftAssociative(Token::Operator op);
};

bool hkbCompiledExpressionSet::isOperatorLeftAssociative(Token::Operator op)
{
    switch (op)
    {
    case Token::OP_1:
    case Token::OP_NOT:
    case Token::OP_MINUS:
    case Token::OP_PLUS:
    case Token::OP_5:
    case Token::OP_6:
    case Token::OP_7:
    case Token::OP_8:
    case Token::OP_9:
    case Token::OP_10:
    case Token::OP_11:
    case Token::OP_12:
    case Token::OP_13:
    case Token::OP_26:
    case Token::OP_27:
    case Token::OP_28:
    case Token::OP_29:
    case Token::OP_30:
    case Token::OP_31:
    case Token::OP_33:
    case Token::OP_34:
    case Token::OP_35:
    case Token::OP_36:
    case Token::OP_37:
    case Token::OP_38:
    case Token::OP_39:
    case Token::OP_40:
    case Token::OP_41:
    case Token::OP_42:
    case Token::OP_43:
        return false;

    case Token::OP_MULTIPLY:
    case Token::OP_DIVIDE:
    case Token::OP_POSITIVE:
    case Token::OP_NEGATIVE:
    case Token::OP_OR:
    case Token::OP_AND:
    case Token::OP_EQUAL:
    case Token::OP_NOT_EQUAL:
    case Token::OP_LESS:
    case Token::OP_GREATER:
    case Token::OP_LESS_EQUAL:
    case Token::OP_GREATER_EQUAL:
    case Token::OP_MODULO:
        return true;

    }
    return false;
}
}   // namespace ns_hkbCompiledExpressionSet_isOperatorLeftAssociative

// @f4 0x141a657c0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1298
bool hkbCompiledExpressionSet_isTokenFunction(unsigned int, int formType)
{
    if ((unsigned int)formType > 0x2b)
        return false;
    if (formType == 1 || (formType >= 5 && formType <= 13) ||
        (formType >= 26 && formType <= 31) || (formType >= 33 && formType <= 43))
        return true;
    return false;
}

// @f4 0x141a657f0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1175
class hkbCompiledExpressionSet {
public:
  struct Token {
    enum Operator {
      OP_NOP,
      OP_RAND01,
      OP_LOGICAL_NOT,
      OP_UNARY_MINUS,
      OP_UNARY_PLUS,
      OP_SIN,
      OP_COS,
      OP_ASIN,
      OP_ACOS,
      OP_SQRT,
      OP_FABS,
      OP_CEIL,
      OP_FLOOR,
      OP_SQRTINV,
      OP_MUL,
      OP_DIV,
      OP_ADD,
      OP_SUB,
      OP_LOGICAL_OR,
      OP_LOGICAL_AND,
      OP_EQ,
      OP_NEQ,
      OP_LT,
      OP_GT,
      OP_LEQ,
      OP_GEQ,
      OP_POW,
      OP_MAX2,
      OP_MIN2,
      OP_RANDRANGE,
      OP_ATAN2APPROX,
      OP_CLAMP,
      OP_MOD,
      OP_DEG2RAD,
      OP_RAD2DEG,
      OP_COSD,
      OP_SIND,
      OP_ACOSD,
      OP_ASIND,
      OP_ATAN2APPROXD,
      OP_SIGN,
      OP_LERP,
      OP_CLERP,
      OP_COND
    };
  };

  int getPrecedence(Token::Operator op);
};

// src: PC_PDB_2019 0x141a657f0
int hkbCompiledExpressionSet::getPrecedence(Token::Operator op) {
  switch (op) {
  case Token::OP_RAND01:
  case Token::OP_SIN:
  case Token::OP_COS:
  case Token::OP_ASIN:
  case Token::OP_ACOS:
  case Token::OP_SQRT:
  case Token::OP_FABS:
  case Token::OP_CEIL:
  case Token::OP_FLOOR:
  case Token::OP_SQRTINV:
  case Token::OP_POW:
  case Token::OP_MAX2:
  case Token::OP_MIN2:
  case Token::OP_RANDRANGE:
  case Token::OP_ATAN2APPROX:
  case Token::OP_CLAMP:
  case Token::OP_DEG2RAD:
  case Token::OP_RAD2DEG:
  case Token::OP_COSD:
  case Token::OP_SIND:
  case Token::OP_ACOSD:
  case Token::OP_ASIND:
  case Token::OP_ATAN2APPROXD:
  case Token::OP_SIGN:
  case Token::OP_LERP:
  case Token::OP_CLERP:
  case Token::OP_COND:
    return 6;
  case Token::OP_LOGICAL_NOT:
  case Token::OP_UNARY_MINUS:
  case Token::OP_UNARY_PLUS:
    return 5;
  case Token::OP_MUL:
  case Token::OP_DIV:
  case Token::OP_MOD:
    return 4;
  case Token::OP_ADD:
  case Token::OP_SUB:
    return 3;
  case Token::OP_LOGICAL_OR:
  case Token::OP_LOGICAL_AND:
    return 2;
  case Token::OP_EQ:
  case Token::OP_NEQ:
  case Token::OP_LT:
  case Token::OP_GT:
  case Token::OP_LEQ:
  case Token::OP_GEQ:
    return 1;
  default:
    return -1;
  }
}

// @f4 0x141a65890  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:1306
int hkbCompiledExpressionSet_getFunctionArgumentCount(uint8_t *self,int op)
{
    switch(op) {
    case 1:
        return 0;
    default:
        return -1;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x28:
        return 1;
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x27:
        return 2;
    case 0x1f:
    case 0x29:
    case 0x2b:
        return 3;
    case 0x2a:
        return 5;
    }
}

// @f4 0x141a65920  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.cpp:550
namespace ns_getVariableValue {
// getVariableValue // src: reasoned -- hkbCompiledExpressionSet expression token evaluator
typedef struct {
    char pad[4];
    signed char m_type; // +4
    char pad2[1];       // stride 6
} Tok;

typedef struct {
    void* pad[2];
    int* m_intData;     // +0x10
    char pad2[0x18];    // +0x18..+0x2f
    void** m_ptrData;   // +0x30
} Holder;
float getVariableValue(Tok** variableInfos, Holder const* variableValues, int const* idMap, int variableIndex)
{
    Holder const* h = variableValues;
    long long idx = variableIndex;
    int n = idMap[idx];
    signed char type = (*variableInfos)[idx].m_type;

    switch (type) {
    case 0: { bool b = h->m_intData[n] != 0; return (float)b; }
    case 1: return (float)*(signed char const*)&h->m_intData[n];
    case 2: return (float)*(short const*)&h->m_intData[n];
    case 3: return (float)h->m_intData[n];
    case 4: { float f; memcpy(&f, &h->m_intData[n], 4); return f; }
    case 5: {
        long long vi = h->m_intData[n];
        if (h->m_ptrData[vi] == 0) return 0.0f;
        return 1.0f;
    }
    default: return 0.0f;
    }
}
}   // namespace ns_getVariableValue

// @f4 0x141a659f0  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_hkbCompiledExpressionSet_Token(uint32_t *t,int n)
{
  int64_t value1;

  value1 = (int64_t)n;
  if (0 < n) {
    do {
      if (t != (uint32_t *)0x0) {
        *t = 0;
        *(uint16_t *)(t + 1) = 0;
      }
      t = t + 2;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x141a65a20  Havok/common/base/container/array/hkArrayUtil.inl:33
void hkArrayUtil_constructWithCopy_hkbCompiledExpressionSet_Token(uint64_t *t,int n,uint64_t *tcopy)
{
  int64_t value1;

  value1 = (int64_t)n;
  if (0 < n) {
    do {
      if (t != (uint64_t *)0x0) {
        *t = *tcopy;
      }
      t = t + 1;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x141a65a40  Havok/common/base/container/array/hkArrayUtil.inl:66
void hkArrayUtil_destruct_hkbCompiledExpressionSet_Token()
{
}

// @f4 0x141a65a50  Havok/common/base/types/hkBaseTypes.h:57
// hkAddByteOffsetConst_hkbCompiledExpressionSet_Token: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkbCompiledExpressionSet_Token(char* a, size_t b) {
    return a + b;
}

// @f4 0x141a65a60  Havok/common/base/algorithm/sort/hkSort.h:20
void hkAlgorithm_swap_float(float* a, float* b)
{
    float temp = *a;
    *a = *b;
    *b = temp;
}

// @f4 0x141a65a70  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor

// @f4 0x141a65a90  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkbCompiledExpressionSet_Token_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_ctor

// @f4 0x141a65ab0  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor {
// src: PC_PDB_2019 0x141a65ab0
// hkEnum<enum hkbCompiledExpressionSet::Token::TokenType, signed char>::hkEnum(e)
// stores the enum value into the one-byte m_storage field and returns this.

namespace hkbCompiledExpressionSet {
struct Token {
    enum TokenType {
        TOKEN_TYPE_INVALID = 0
    };
};
}


template struct hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>;
}   // namespace ns_hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor

// @f4 0x141a65ac0  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor {
// The original is the constructor of hkEnum<TokenType, signed char>: it stores the
// enum value in its one-byte field and returns the object.
namespace hkbCompiledExpressionSet {
struct Token {
    enum TokenType {
        TOKEN_INVALID = 0,
        TOKEN_VALID = 1
    };
};
}

struct hkEnumStorage {
    signed char m_storage;
};

// src: PC_PDB_2019 0x141a65ac0
hkEnumStorage* hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor(hkEnumStorage* p, hkbCompiledExpressionSet::Token::TokenType e)
{
    p->m_storage = static_cast<signed char>(e);
    return p;
}
}   // namespace ns_hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor

// @f4 0x141a65ad0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:65
namespace ns_hkbCompiledExpressionSet_Token_ctor {
// src: PC_PDB_2019 0x141a65ad0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57
{
    hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a
{
    hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

namespace hkbCompiledExpressionSet {
class Token
{
public:
    Token();

    float m_data;   // 00
    hkEnum_enum_hkbCompiledExpressionSet_Token_Token_db57 m_type;   // 04 hkEnum<enum hkbCompiledExpressionSet::Token::TokenType,signed char>
    hkEnum_enum_hkbCompiledExpressionSet_Token_Opera_654a m_operator;   // 05 hkEnum<enum hkbCompiledExpressionSet::Token::Operator,signed char>
};
}


hkbCompiledExpressionSet::Token::Token()
    : m_data(0.0f), m_type(), m_operator()
{
}
}   // namespace ns_hkbCompiledExpressionSet_Token_ctor

// @f4 0x141a65ae0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a65ae0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_dtor

// @f4 0x141a65b50
namespace ns_hkbCompiledExpressionSet_dtor {
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbCompiledExpressionSet {
    void* vt; int ref; int pad;
    hkArrayRaw m_rpn;
    hkArrayRaw m_expressionToRpnIndex;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hkbCompiledExpressionSet_dtor(hkbCompiledExpressionSet* self)
{
    hkArrayClear(self->m_expressionToRpnIndex, 4);
    hkArrayClear(self->m_rpn, 8);
    new (self) hkBaseObject();
}
}   // namespace ns_hkbCompiledExpressionSet_dtor

// @f4 0x141a65bf0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:32
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCompiledExpressionSet_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a65cf0
namespace ns_hkbCompiledExpressionSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCompiledExpressionSet_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCompiledExpressionSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCompiledExpressionSet_scalar_deleting_dtor

// @f4 0x141a65d50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbCompiledExpressionSet_Token_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_clearAndDeallocate

// @f4 0x141a65db0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_pushBack {
struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, PtrArray* array, int32_t itemSize);

void hkArrayBase_hkbCompiledExpressionSet_Token_pushBack(PtrArray* array, void* alloc, void** t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *t;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_pushBack

// @f4 0x141a65e10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_bool_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

// src: PC_PDB_2019 0x141a65e10
template <>
void hkArrayBase<bool>::_pushBack(hkMemoryAllocator& alloc, bool const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(bool)));
    hkArrayUtil::constructWithCopy<bool>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_bool_pushBack

// @f4 0x141a65e60  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbCompiledExpressionSet_Token_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141a65eb0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a65eb0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}



class hkbCompiledExpressionSet
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0
        };

        enum Operator
        {
            OP_NOP = 0
        };

        Token() : m_data(0.0f), m_type(TOKEN_TYPE_NONE), m_operator(OP_NOP) {}

        float                           m_data;
        hkEnum<TokenType, signed char>  m_type;
        hkEnum<Operator, signed char>   m_operator;
    };
};

template void hkArrayBase<hkbCompiledExpressionSet::Token>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkbCompiledExpressionSet_Token_setSize

// @f4 0x141a65f80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbCompiledExpressionSet {
// src: PC_PDB_2019 0x140060630 (twin 0x141a65f80)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbCompiledExpressionSet

// @f4 0x141a66030  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_pushBack {
// src: RTTI
class Allocator;
struct PtrArray;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,int32_t);

void hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_pushBack(EntryArray* array, const uint64_t* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *e;
    ++array->size;
}
}   // namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_pushBack

// @f4 0x141a66090  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_bool_hkContainerHeapAllocator_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141a66090
template <>
void hkArray<bool, hkContainerHeapAllocator>::pushBack(bool const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_pushBack

// @f4 0x141a660e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkbCompiledExpressionSet
{
struct Token
{
    float m_data;
    signed char m_type;
    signed char m_operator;

    Token() : m_data(0.0f), m_type(0), m_operator(0) {}
};
}


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141a660e0
template <>
void hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbCompiledExpressionSet::Token));
    }
    int count = size - m_size;
    hkbCompiledExpressionSet::Token* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbCompiledExpressionSet::Token();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_setSize
