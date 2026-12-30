// Functions of Havok/animation/animation/ik/lookat/hkaLookAtIkSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkaLookAtIkSolver.h"

// @f4 0x1420355a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:490
namespace ns_hkMath_quadAtan_hkaLookAtIkSolver {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int hkMath_hkSse_signMask[4];  // hkSse_signMask
extern __declspec(align(16)) const int hkMath_hkSse_piOver2[4];  // hkSse_piOver2
extern __declspec(align(16)) const int hkMath_hkSse_floatOne[4];  // hkSse_floatOne
extern __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int a1_hkaLookAtIkSolver[4];  // a1
extern __declspec(align(16)) const int a0_hkaLookAtIkSolver[4];  // a0
extern __declspec(align(16)) const int b1_hkaLookAtIkSolver[4];  // b1
extern __declspec(align(16)) const int b0_hkaLookAtIkSolver[4];  // b0
extern __declspec(align(16)) const int d1_hkaLookAtIkSolver[4];  // d1
extern __declspec(align(16)) const int d0_hkaLookAtIkSolver[4];  // d0
extern __declspec(align(16)) const int e1_hkaLookAtIkSolver[4];  // e1
extern __declspec(align(16)) const int e0_hkaLookAtIkSolver[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl LocalQuadAtan(const __m128& inX);
}

// src: PC_PDB_2019 0x1420355a0
__m128 __cdecl hkMath::LocalQuadAtan(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)hkMath_hkSse_signMask, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)hkMath_hkSse_signMask, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)hkMath_hkSse_signMask);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)hkMath_hkSse_floatOne);

    sign = _mm_or_ps(sign, *(__m128*)hkMath_hkSse_piOver2);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_hkaLookAtIkSolver), *(__m128*)a0_hkaLookAtIkSolver);
    __m128 z0 = _mm_add_ps(z, *(__m128*)b1_hkaLookAtIkSolver);
    __m128 z1 = _mm_add_ps(z, *(__m128*)d1_hkaLookAtIkSolver);
    __m128 z2 = _mm_add_ps(z, *(__m128*)e1_hkaLookAtIkSolver);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)b0_hkaLookAtIkSolver);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)d0_hkaLookAtIkSolver);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)e0_hkaLookAtIkSolver);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace ns_hkMath_quadAtan_hkaLookAtIkSolver

// @f4 0x142035810  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkaLookAtIkSolver {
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

// src: PC_PDB_2019 0x142035810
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
}   // namespace ns_hkMath_quadCos_hkaLookAtIkSolver

// @f4 0x142035940  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1721
namespace ns_hkMath_quadSinCos_hkaLookAtIkSolver {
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

// src: PC_PDB_2019 0x142035940
void quadSinCos(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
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
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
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

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadSinCos_hkaLookAtIkSolver

// @f4 0x142035ac0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
// src: hkMath_quadAsin_hkaLookAtIkSolver (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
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

    extern const __m128 linearLimit_hkaLookAtIkSolver;   // c0, the first threshold
    extern const __m128 coeff4_hkaLookAtIkSolver;   // c1
    extern const __m128 coeff3_hkaLookAtIkSolver;   // c2
    extern const __m128 coeff2_hkaLookAtIkSolver;   // c3
    extern const __m128 coeff1_hkaLookAtIkSolver;   // c4
    extern const __m128 coeff0_hkaLookAtIkSolver;   // c5
}

extern "C" __m128 hkMath_quadAsin_hkaLookAtIkSolver(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_hkaLookAtIkSolver);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_hkaLookAtIkSolver, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_hkaLookAtIkSolver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_hkaLookAtIkSolver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_hkaLookAtIkSolver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_hkaLookAtIkSolver);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}

// @f4 0x142035bc0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkaLookAtIkSolver {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkaLookAtIkSolver;
extern "C" const __m128 coeff4_hkaLookAtIkSolver;
extern "C" const __m128 coeff3_hkaLookAtIkSolver;
extern "C" const __m128 coeff2_hkaLookAtIkSolver;
extern "C" const __m128 coeff1_hkaLookAtIkSolver;
extern "C" const __m128 coeff0_hkaLookAtIkSolver;

namespace hkMath {

// src: PC_PDB_2019 0x142035bc0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkaLookAtIkSolver);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkaLookAtIkSolver);
    p = _mm_add_ps(p, coeff3_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkaLookAtIkSolver);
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
}   // namespace ns_hkMath_quadAcos_hkaLookAtIkSolver

// @f4 0x142035ce0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkaLookAtIkSolver {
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

// src: PC_PDB_2019 0x142035ce0
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkaLookAtIkSolver

// @f4 0x142035e20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2138
namespace ns_hkMath_asin_hkaLookAtIkSolver {
extern "C" {
extern const __m128 hkMath_hkSse_floatOne;   // one
extern const __m128 hkMath_hkSse_floatHalf;   // half
extern const __m128 hkMath_hkSse_signMask;   // sign bits
extern const __m128 hkMath_hkSse_piOver2;   // halfPi
extern const __m128 linearLimit_hkaLookAtIkSolver;   // linearLimit
extern const __m128 coeff4_hkaLookAtIkSolver;   // coeff4
extern const __m128 coeff3_hkaLookAtIkSolver;   // coeff3
extern const __m128 coeff2_hkaLookAtIkSolver;   // coeff2
extern const __m128 coeff1_hkaLookAtIkSolver;   // coeff1
extern const __m128 coeff0_hkaLookAtIkSolver;   // coeff0
}

// src: PC_PDB_2019 0x142035e20
namespace hkMath {

float asin(float r)
{
    __m128 const rv = _mm_load_ss(&r);
    __m128 const neg = _mm_and_ps(hkMath_hkSse_signMask, rv);
    __m128 const absr = _mm_andnot_ps(hkMath_hkSse_signMask, rv);

    __m128 const t = _mm_min_ps(hkMath_hkSse_floatOne, absr);
    __m128 const lin = _mm_cmplt_ps(t, linearLimit_hkaLookAtIkSolver);
    __m128 const v = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, t), hkMath_hkSse_floatHalf);
    __m128 const root = _mm_sqrt_ps(v);
    __m128 const branch = _mm_cmplt_ps(hkMath_hkSse_floatHalf, t);

    __m128 const u = _mm_or_ps(_mm_and_ps(root, branch), _mm_andnot_ps(branch, t));
    __m128 const w = _mm_or_ps(_mm_andnot_ps(branch, _mm_mul_ps(t, t)), _mm_and_ps(branch, v));

    __m128 p = _mm_mul_ps(coeff4_hkaLookAtIkSolver, w);
    p = _mm_add_ps(p, coeff3_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff2_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff1_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, coeff0_hkaLookAtIkSolver);
    p = _mm_mul_ps(p, w);
    p = _mm_mul_ps(p, u);
    p = _mm_add_ps(p, u);

    __m128 const other = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(other, branch), _mm_andnot_ps(branch, p));
    res = _mm_or_ps(_mm_andnot_ps(lin, res), _mm_and_ps(lin, t));
    return _mm_cvtss_f32(_mm_xor_ps(res, neg));
}

} // namespace hkMath
}   // namespace ns_hkMath_asin_hkaLookAtIkSolver

// @f4 0x142035f30  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkaLookAtIkSolver {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkaLookAtIkSolver;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkaLookAtIkSolver;   // coeff4
extern const __m128 coeff3_hkaLookAtIkSolver;   // coeff3
extern const __m128 coeff2_hkaLookAtIkSolver;   // coeff2
extern const __m128 coeff1_hkaLookAtIkSolver;   // coeff1
extern const __m128 coeff0_hkaLookAtIkSolver;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkaLookAtIkSolver);            // x inside the linear region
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
    __m128 p = poly5(red, &coeff4_hkaLookAtIkSolver);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkaLookAtIkSolver

// @f4 0x142036ed0  Havok/animation/animation/ik/lookat/hkaLookAtIkSolver.cpp:251
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2


// src: PC_PDB_2019 0x142036ed0
void hkaLookAtIkSolver::sphericalFromCartesian(
    hkVector4f &cartesianInSphericalOut) {
  const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(0.0001f);
  hkSimdFloat32 radius = cartesianInSphericalOut.length<3>();
  if (radius < epsilon) {
    cartesianInSphericalOut.setZero();
    return;
  }
  hkSimdFloat32 x = cartesianInSphericalOut.getComponent<0>();
  hkSimdFloat32 y = cartesianInSphericalOut.getComponent<1>();
  hkSimdFloat32 elevation = hkSimdFloat32::fromFloat(hkMath::asin(
      (cartesianInSphericalOut.getComponent<2>() / radius).getReal()));
  hkSimdFloat32 azimuth = hkVector4UtilImpl<hkFloat32>::atan2(y, x);
  cartesianInSphericalOut.set(radius, azimuth, elevation,
                              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
