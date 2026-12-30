// Functions of Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <utility>
#include <stdint.h>
#include "types/hkaSignedQuaternion.h"

// @f4 0x141fbe430  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:490
namespace ns_hkMath_quadAtan_hkaSignedQuaternion {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int hkMath_hkSse_signMask[4];  // hkSse_signMask
extern __declspec(align(16)) const int hkMath_hkSse_piOver2[4];  // hkSse_piOver2
extern __declspec(align(16)) const int hkMath_hkSse_floatOne[4];  // hkSse_floatOne
extern __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int a1_hkaSignedQuaternion[4];  // a1
extern __declspec(align(16)) const int a0_hkaSignedQuaternion[4];  // a0
extern __declspec(align(16)) const int b1_hkaSignedQuaternion[4];  // b1
extern __declspec(align(16)) const int b0_hkaSignedQuaternion[4];  // b0
extern __declspec(align(16)) const int d1_hkaSignedQuaternion[4];  // d1
extern __declspec(align(16)) const int d0_hkaSignedQuaternion[4];  // d0
extern __declspec(align(16)) const int e1_hkaSignedQuaternion[4];  // e1
extern __declspec(align(16)) const int e0_hkaSignedQuaternion[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl quadAtan(const __m128& inX);
}

// src: PC_PDB_2019 0x141fbe430
__m128 __cdecl hkMath::quadAtan(const __m128& inX)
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

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)a1_hkaSignedQuaternion), *(__m128*)a0_hkaSignedQuaternion);
    __m128 z0 = _mm_add_ps(z, *(__m128*)b1_hkaSignedQuaternion);
    __m128 z1 = _mm_add_ps(z, *(__m128*)d1_hkaSignedQuaternion);
    __m128 z2 = _mm_add_ps(z, *(__m128*)e1_hkaSignedQuaternion);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)b0_hkaSignedQuaternion);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)d0_hkaSignedQuaternion);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)e0_hkaSignedQuaternion);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace ns_hkMath_quadAtan_hkaSignedQuaternion

// @f4 0x141fbe6a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1721
namespace ns_hkMath_quadSinCos_hkaSignedQuaternion {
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

// src: PC_PDB_2019 0x141fbe6a0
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
}   // namespace ns_hkMath_quadSinCos_hkaSignedQuaternion

// @f4 0x141fbe820  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkaSignedQuaternion {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_hkaSignedQuaternion;
extern __m128 coeff4_hkaSignedQuaternion;
extern __m128 coeff3_hkaSignedQuaternion;
extern __m128 coeff2_hkaSignedQuaternion;
extern __m128 coeff1_hkaSignedQuaternion;
extern __m128 coeff0_hkaSignedQuaternion;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin_hkaSignedQuaternion(const __m128* xx) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *xx);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *xx);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_hkaSignedQuaternion);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_hkaSignedQuaternion, z);
    zz = _mm_add_ps(coeff3_hkaSignedQuaternion, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_hkaSignedQuaternion, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_hkaSignedQuaternion, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_hkaSignedQuaternion, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace ns_hkMath_quadAsin_hkaSignedQuaternion

// @f4 0x141fbe920  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_hkaSignedQuaternion;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hkaSignedQuaternion;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_hkaSignedQuaternion;
extern const __m128 coeff2_hkaSignedQuaternion;
extern const __m128 coeff1_hkaSignedQuaternion;
extern const __m128 coeff0_hkaSignedQuaternion;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos_hkaSignedQuaternion(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_hkaSignedQuaternion);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_hkaSignedQuaternion, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkaSignedQuaternion), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkaSignedQuaternion), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkaSignedQuaternion), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkaSignedQuaternion), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}

// @f4 0x141fbea40  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkaSignedQuaternion {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkaSignedQuaternion;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkaSignedQuaternion;   // coeff4
extern const __m128 coeff3_hkaSignedQuaternion;   // coeff3
extern const __m128 coeff2_hkaSignedQuaternion;   // coeff2
extern const __m128 coeff1_hkaSignedQuaternion;   // coeff1
extern const __m128 coeff0_hkaSignedQuaternion;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkaSignedQuaternion);            // x inside the linear region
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
    __m128 p = poly5(red, &coeff4_hkaSignedQuaternion);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkaSignedQuaternion

// @f4 0x141fbeb60  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1363
extern "C" void hkaCheckKeycode_hkaProcessFlyingColors();
extern "C" void hkaProcessFlyingColors_2(void* self);
extern "C" char HK_flyingcolors_animation_hkaSignedQuaternion;

extern "C" void* hkaCompression_computePackedNurbsOffsets(void* base, uint32_t* offsets, uint32_t index, uint32_t extra)
{
    if (HK_flyingcolors_animation_hkaSignedQuaternion == 0) {
        hkaCheckKeycode_hkaProcessFlyingColors();
        hkaProcessFlyingColors_2(&HK_flyingcolors_animation_hkaSignedQuaternion);
        if (HK_flyingcolors_animation_hkaSignedQuaternion == 0) {
            return nullptr;
        }
    }
    uint64_t off = offsets[index];
    uint64_t e = extra;
    e &= 0x7FFFFFFFULL;
    return reinterpret_cast<void*>(off + reinterpret_cast<uint64_t>(base) + e);
}

// @f4 0x141fbebe0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:88
namespace ns_hkaSignedQuaternion_packSignedQuaternion16 {
extern "C" {
extern const __m128 hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion;
extern const __m128i xmm_00000007000000070000000700000007;
}

class hkaSignedQuaternion
{
public:
    static void packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out);
};

// src: PC_PDB_2019 0x141fbebe0
void hkaSignedQuaternion::packSignedQuaternion16(const hkQuaternionf* in, unsigned char* out)
{
    static __declspec(align(16)) const hkUint32 two31[4] = { 0x4F000000, 0x4F000000, 0x4F000000, 0x4F000000 };
    const __m128 scaled = _mm_mul_ps(in->m_vec.getQuad(), g_vectorfConstants[HK_QUADREAL_7]);
    const __m128i overflow = _mm_castps_si128(_mm_cmple_ps(*reinterpret_cast<const __m128*>(&two31), scaled));
    const __m128i truncated = _mm_cvttps_epi32(scaled);
    const __m128i biased = _mm_add_epi32(_mm_xor_si128(overflow, truncated), xmm_00000007000000070000000700000007);

    const __m128i low = _mm_and_si128(_mm_castps_si128(hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion), biased);
    const __m128i high = _mm_andnot_si128(_mm_castps_si128(hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion), _mm_slli_epi32(biased, 4));
    const __m128i nibbles = _mm_or_si128(high, low);
    const __m128i words = _mm_packs_epi32(nibbles, nibbles);
    const __m128i bytes = _mm_packus_epi16(words, words);

    unsigned char quantized[4];
    _mm_store_ss(reinterpret_cast<float*>(quantized), _mm_castsi128_ps(bytes));
    for (int i = 0; i < 2; ++i)
    {
        out[i] = quantized[i << 1] | quantized[i * 2 + 1];
    }
}
}   // namespace ns_hkaSignedQuaternion_packSignedQuaternion16

// @f4 0x141fbeda0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:214
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


// src: PC_PDB_2019 0x141fbeda0
void hkaSignedQuaternion::packSignedQuaternion32(const hkQuaternionf* in, unsigned char* out8)
{
    hkUint32* output = reinterpret_cast<hkUint32*>(out8);
    if (in->m_vec.allExactlyEqualZero<3>()) {
        *output = 0;
        return;
    }
    *output = static_cast<hkUint32>(in->m_vec.lessZero().getMask()) << 28;

    hkVector4f axis;
    axis.setAbs(in->m_vec);
    hkSimdFloat32 w = axis.getComponent<3>();
    axis.normalize<3>();
    hkSimdFloat32 scale = hkSimdFloat32::getConstant<HK_QUADREAL_2>() / hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
    hkSimdFloat32 theta;
    theta.setFromFloat(hkMath::acos(axis.getComponent<2>().getReal()));
    hkSimdFloat32 rings;
    rings.setFromFloat(511.0f);
    int ring;
    (theta * scale * rings + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&ring);
    hkSimdFloat32 azimuth = hkVector4fUtil::atan2(axis);
    if (axis.allExactlyEqualZero<2>()) {
        azimuth.setZero();
    }
    hkSimdFloat32 radius;
    radius.setFromInt32(ring);
    int longitude;
    ((radius + radius) * (scale * azimuth) + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&longitude);
    *output |= longitude + ring * ring;
    hkSimdFloat32 magnitude = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - w;
    hkSimdFloat32 root = magnitude.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 steps;
    steps.setFromFloat(1023.0f);
    int quantizedW;
    (steps * root + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).storeSaturateInt32(&quantizedW);
    *output |= static_cast<hkUint32>(quantizedW) << 18;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x141fbf4d0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:464
// Copies a 16-byte value from an aligned source to a possibly unaligned destination.
void hkaSignedQuaternion_packSignedQuaternion128(const float* src, float* dst)
{
    _mm_storeu_ps(dst, _mm_load_ps(src));
}

// @f4 0x141fbf4e0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:480
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkVector4f g_vectorfConstants_9_m128_f32_0;
extern const hkVector4f g_vectorfConstants_23_m128_f32_0;


void hkaSignedQuaternion::unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out)
{
    hkIntVector iv;
    iv.set(in[0] & 0x0f, in[0] >> 4, in[1] & 0x0f, in[1] >> 4);
    hkVector4f v;
    iv.convertS32ToF32(v);
    v.sub(g_vectorfConstants_9_m128_f32_0);
    v.mul(g_vectorfConstants_23_m128_f32_0);
    out->m_vec = v;
    out->normalize();
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fbfda0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1252
// Four packed floats with no alignment guarantee.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

// Loads the unaligned values into an aligned vector.
void hkaSignedQuaternion_unpackSignedQuaternion128(const Float4* source, __m128* destination)
{
    *destination = _mm_loadu_ps(&source->x);
}

// @f4 0x141fbfdb0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1264
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion24()
{
}

// @f4 0x141fbfdc0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1273
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion16()
{
}

// @f4 0x141fbfdd0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1281
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void hkaSignedQuaternion_handleEndianSignedQuaternion32(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}

// @f4 0x141fbfe00  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1290
// Does nothing (an empty override or callback).
void hkaSignedQuaternion_handleEndianSignedQuaternion40()
{
}

// @f4 0x141fbfe10  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1298
// src: PC_PDB_2019 0x141fbfe10

struct Data { uint8_t bytes[6]; };

void hkaSignedQuaternion_handleEndianSignedQuaternion48(Data* p) {
    uint8_t* q = (uint8_t*)p;
    std::swap(q[0], q[1]);
    std::swap(q[2], q[3]);
    std::swap(q[4], q[5]);
}

// @f4 0x141fbfe50  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1308
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}

// @f4 0x141fbfee0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1325
extern float real_3e800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16()
{
    return real_3e800000;
}

// @f4 0x141fbfef0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1331
extern float real_3d000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion24()
{
    return real_3d000000;
}

// @f4 0x141fbff00  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1337
extern float real_3c000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32()
{
    return real_3c000000;
}

// @f4 0x141fbff10  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1343
extern float real_3a800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion40()
{
    return real_3a800000;
}

// @f4 0x141fbff20  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1349
extern float real_39000000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48()
{
    return real_39000000;
}

// @f4 0x141fbff30  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:1355
extern float real_34800000;

float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128()
{
    return real_34800000;
}

// @f4 0x141fbff40  Havok/common/base/math/vector/sse/hkssevector4comparison.inl:162
// Answers whether the sign bits of both the first and the second lane of the vector are set.
int hkVector4fComparison_allAreSet_3(const __m128* value)
{
    return (_mm_movemask_ps(*value) & 3) == 3;
}

// @f4 0x141fbff60  Havok/common/base/math/vector/sse/hkssesimdreal.inl:20
namespace ns_hkSimdFloat32_getConstant_9 {
extern const __m128 g_vectorfConstants_9_m128_f32_0;  // a constant vector

// Stores the constant vector g_vectorfConstants_9_m128_f32_0 into the output and returns it.
__m128* hkSimdFloat32_getConstant_9(__m128* out)
{
    *out = g_vectorfConstants_9_m128_f32_0;
    return out;
}
}   // namespace ns_hkSimdFloat32_getConstant_9

// @f4 0x141fbff70  Havok/common/base/math/vector/hkVector4f.inl:528
namespace ns_hkVector4f_getConstant_9 {
extern char g_vectorfConstants_9_m128_f32_0;

class BGSProcedureRangeExecState
{
public:
    const void* hkVector4f_getConstant_9() const;
};

const void* BGSProcedureRangeExecState::hkVector4f_getConstant_9() const
{
    return &g_vectorfConstants_9_m128_f32_0;
}
}   // namespace ns_hkVector4f_getConstant_9

// @f4 0x141fbff80  Havok/common/base/math/vector/hkVector4f.inl:339
extern "C" uint8_t hkVector4Comparison_maskToLastIndex_2[];

extern "C" uint32_t hkVector4f_getIndexOfMaxAbsComponent_4(const float* values)
{
    __m128i iv = _mm_load_si128(reinterpret_cast<const __m128i*>(values));
    __m128 v = _mm_castsi128_ps(iv);
    __m128 masked = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    __m128 a = _mm_shuffle_ps(masked, masked, 0x4E);
    __m128 m1 = _mm_max_ps(a, masked);
    __m128 b = _mm_shuffle_ps(m1, m1, 0xB1);
    __m128 m2 = _mm_max_ps(m1, b);
    __m128 splat = _mm_shuffle_ps(m2, m2, 0);
    __m128 cmp = _mm_cmple_ps(splat, masked);
    int32_t mask = _mm_movemask_ps(cmp);
    return hkVector4Comparison_maskToLastIndex_2[static_cast<int64_t>(mask)];
}

// @f4 0x141fbffc0  Havok/common/base/math/vector/sse/hkssevector4.inl:931
// Stores the vector with its components permuted (shuffle 0xB4: x, y, w, z) into the output.
void hkVector4f_setPermutation_306(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0xB4);
}

// @f4 0x141fbffd0  Havok/common/base/math/vector/sse/hkssevector4.inl:931
// Stores the vector with its components permuted (shuffle 0x9C: x, w, y, z) into the output.
void hkVector4f_setPermutation_786(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0x9C);
}

// @f4 0x141fc0010  Havok/common/base/math/vector/sse/hksseintvector.inl:1633
extern __m128i hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion;

void hkIntVector_setSelect_2(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, hkVector4fComparison_maskToComparison_8_hkaSignedQuaternion));
    _mm_store_si128(result, selected);
}

// @f4 0x141fc0040  Havok/common/base/math/vector/sse/hksseintvector.inl:1633
extern __m128i hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion;

void hkIntVector_setSelect_5(__m128i* result, const __m128i* source1, const __m128i* source2)
{
    __m128i mask = hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion;
    __m128i first = _mm_load_si128(source1);
    __m128i selected = _mm_or_si128(_mm_andnot_si128(mask, _mm_load_si128(source2)), _mm_and_si128(first, hkVector4fComparison_maskToComparison_20_hkaSignedQuaternion));
    _mm_store_si128(result, selected);
}

// @f4 0x141fc0070  Havok/common/base/math/vector/sse/hksseintvector.inl:818
// Stores the integer vector shifted left by 4 bits in each 32-bit lane into the output.
void hkIntVector_setShiftLeft32_4(__m128i* out, const __m128i* value)
{
    *out = _mm_slli_epi32(*value, 4);
}

// @f4 0x141fc0080  Havok/common/base/math/vector/sse/hksseintvector.inl:1078
extern const __m128i xmm_00000007000000070000000700000007;  // a constant integer vector

// Stores the constant integer vector xmm_00000007000000070000000700000007 into the output.
void hkIntVector_splatImmediate32_7(__m128i* out)
{
    *out = xmm_00000007000000070000000700000007;
}

// @f4 0x141fc00c0  Havok/common/base/math/vector/sse/hksseintvector.inl:1009
void hkIntVector_setPermuteU8(__m128i* out, const uint8_t* table, const uint8_t* in)
{
    union { uint8_t b[16]; __m128i v; } tmp;
    for (int i = 0; i < 16; ++i)
        tmp.b[i] = table[in[i]];
    *out = tmp.v;
}
