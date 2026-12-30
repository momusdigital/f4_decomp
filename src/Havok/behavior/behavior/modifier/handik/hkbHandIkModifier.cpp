// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbVariableBindingSet.h"

// @f4 0x141ee16b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkbHandIkModifier {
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

// src: PC_PDB_2019 0x141ee16b0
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
}   // namespace ns_hkMath_quadCos_hkbHandIkModifier

// @f4 0x141ee17e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
extern const __m128 hkMath_hkSse_floatOne;  // 1.0 splat
extern const __m128 hkMath_hkSse_floatHalf;  // 0.5 splat
extern const __m128 hkMath_hkSse_signMask;  // sign mask
extern const __m128 hkMath_hkSse_piOver2;  // pi / 2 splat
extern const __m128 linearLimit_hkbHandIkModifier;  // linear limit
extern const __m128 coeff4_hkbHandIkModifier;  // polynomial coefficients, highest first
extern const __m128 coeff3_hkbHandIkModifier;
extern const __m128 coeff2_hkbHandIkModifier;
extern const __m128 coeff1_hkbHandIkModifier;
extern const __m128 coeff0_hkbHandIkModifier;

static inline __m128 Select(__m128 aMask, __m128 aTrue, __m128 aFalse)
{
	return _mm_or_ps(_mm_and_ps(aMask, aTrue), _mm_andnot_ps(aMask, aFalse));
}

// Four-wide arcsine: polynomial on [0, 0.5], half-angle identity above, identity near zero.
__m128 hkMath_quadAsin_hkbHandIkModifier(const __m128& xx)
{
	const __m128 one = hkMath_hkSse_floatOne;
	const __m128 x = _mm_min_ps(one, _mm_andnot_ps(hkMath_hkSse_signMask, xx));
	const __m128 half = hkMath_hkSse_floatHalf;
	const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
	const __m128 isLinear = _mm_cmplt_ps(x, linearLimit_hkbHandIkModifier);
	const __m128 z = _mm_mul_ps(_mm_sub_ps(one, x), half);
	const __m128 isLarge = _mm_cmplt_ps(half, x);
	const __m128 s = Select(isLarge, _mm_sqrt_ps(z), x);
	const __m128 z2 = Select(isLarge, z, _mm_mul_ps(x, x));
	__m128 poly = _mm_mul_ps(coeff4_hkbHandIkModifier, z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkbHandIkModifier), z2);
	poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkbHandIkModifier), z2);
	const __m128 r = _mm_add_ps(_mm_mul_ps(poly, s), s);
	const __m128 result = Select(isLarge, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(r, r)), r);
	return _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(isLinear, result), _mm_and_ps(isLinear, x)), sign);
}

// @f4 0x141ee18e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkbHandIkModifier {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkbHandIkModifier;
extern "C" const __m128 coeff4_hkbHandIkModifier;
extern "C" const __m128 coeff3_hkbHandIkModifier;
extern "C" const __m128 coeff2_hkbHandIkModifier;
extern "C" const __m128 coeff1_hkbHandIkModifier;
extern "C" const __m128 coeff0_hkbHandIkModifier;

namespace hkMath {

// src: PC_PDB_2019 0x141ee18e0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkbHandIkModifier);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkbHandIkModifier);
    p = _mm_add_ps(p, coeff3_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkbHandIkModifier);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkbHandIkModifier);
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
}   // namespace ns_hkMath_quadAcos_hkbHandIkModifier

// @f4 0x141ee1a00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkbHandIkModifier {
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

// src: PC_PDB_2019 0x141ee1a00
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbHandIkModifier

// @f4 0x141ee1b40  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkbHandIkModifier {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbHandIkModifier;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbHandIkModifier;   // coeff4
extern const __m128 coeff3_hkbHandIkModifier;   // coeff3
extern const __m128 coeff2_hkbHandIkModifier;   // coeff2
extern const __m128 coeff1_hkbHandIkModifier;   // coeff1
extern const __m128 coeff0_hkbHandIkModifier;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbHandIkModifier);            // x inside the linear region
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
    __m128 p = poly5(red, &coeff4_hkbHandIkModifier);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbHandIkModifier

// @f4 0x141ee1c60  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:25
namespace ns_hkbHandIkModifier_ctor {
// src: PC_PDB_2019 0x141ee1c60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), m_enable_m_bool((uint8_t)0x1) {}

    uint8_t m_enable_m_bool;   // 50
    uint8_t pad51[0x7];
};

struct hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8
{
    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21
{
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72
{
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbHandIkModifier : public hkbModifier
{
public:
    hkbHandIkModifier();

    hkArray_hkbHandIkModifier_Hand_hkContainerHeapAl_9fe8 m_hands;   // 58 hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>
    hkEnum_enum_hkbBlendCurveUtils_BlendCurve_signed_8c21 m_fadeInOutCurve;   // 68 hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>
    hkArray_hkbHandIkModifier_InternalHandData_hkCon_de72 m_internalHandData;   // 70 hkArray<hkbHandIkModifier::InternalHandData,hkContainerHeapAllocator>
};

hkbHandIkModifier::hkbHandIkModifier()
    : hkbModifier((hkbNodeType)0x67), m_hands(), m_fadeInOutCurve(), m_internalHandData()
{
}
}   // namespace ns_hkbHandIkModifier_ctor

// @f4 0x141ee1f40  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:45
namespace ns_hkbHandIkModifier_activate {
class hkLocalFrame;
class hkbCharacter;
class hkbContext;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline ~hkbHandle() throw() {}
  __forceinline void clear() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool hkbHandleUtils_getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw();

class hkbHandIkModifier {
public:
  struct Hand {
    char m_pad[0x58];
    hkStringPtr m_localFrameName;
  };
  struct InternalHandData {
    char m_pad[0x30];
    hkbHandle m_localFrameHandle;
    char m_rest[0x20];
    __forceinline InternalHandData() {}
    __forceinline ~InternalHandData() throw() {
      if (m_localFrameHandle.m_rigidBody) m_localFrameHandle.m_rigidBody->removeReference();
      m_localFrameHandle.m_rigidBody = 0;
    }
  };
  char m_base[0x50];
  hkArray<Hand> m_hands;
  char m_pad2[0x70 - 0x68];
  hkArray<InternalHandData> m_internalHandData;

  virtual void activate(const hkbContext &context);
};

// src: PC_PDB_2019 0x141ee1f40
void hkbHandIkModifier::activate(const hkbContext &context) {
  m_internalHandData.setSize(m_hands.getSize());
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(sizeof(InternalHandData) * m_hands.getSize() / 4));
  const int n = m_hands.getSize();
  for (int i = 0; i < n; i++) {
    m_internalHandData[i].m_localFrameHandle.clear();
    hkbHandleUtils_getHandleOnSkeleton(context, m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
}
}   // namespace ns_hkbHandIkModifier_activate

// @f4 0x141ee22a0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:332
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbHandIkModifier_isValid {
// Bind Havok's SIMD constants to the table used by this unit.
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

class hkbCharacter;


class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

protected:
    const hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    unsigned char m_bindableState[0x18];
};

class hkbNode : public hkbBindable
{
public:
    virtual ~hkbNode();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    unsigned char m_nodeState[0x20];
};

class hkbModifier : public hkbNode
{
public:
    virtual ~hkbModifier();

private:
    bool m_enable;
};

class hkbHandIkModifier : public hkbModifier
{
public:
    virtual ~hkbHandIkModifier();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    struct Hand
    {
        hkVector4 m_elbowAxisLS;
        hkVector4 m_backHandNormalLS;
        hkVector4 m_handOffsetLS;
        hkQuaternion m_handOrientationOffsetLS;
        hkReal m_maxElbowAngleDegrees;
        hkReal m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        bool m_enforceEndPosition;
        bool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };

private:
    enum { MAX_HANDS = 4 };
    hkArray<Hand> m_hands;
    unsigned char m_internalState[0x18];
};

// src: PC_PDB_2019 0x141ee22a0
bool hkbHandIkModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_hands.getSize() > MAX_HANDS) {
        errorString = "You have exceeded the maximum number of hands.";
        return false;
    }

    const hkbVariableBindingSet* bindingSet = getVariableBindingSet();
    for (int handIndex = 0; handIndex < m_hands.getSize(); ++handIndex) {
        char shoulderMemberPath[32];
        char elbowMemberPath[32];
        char wristMemberPath[32];
        hkString::sprintf(shoulderMemberPath, "hands:%d/shoulderIndex", handIndex);
        hkString::sprintf(elbowMemberPath, "hands:%d/elbowIndex", handIndex);
        hkString::sprintf(wristMemberPath, "hands:%d/wristIndex", handIndex);

        const bool hasShoulder = m_hands[handIndex].m_shoulderIndex >= 0 ||
                                 (bindingSet && bindingSet->findBindingByMemberPath(shoulderMemberPath));
        const bool hasElbow = m_hands[handIndex].m_elbowIndex >= 0 ||
                              (bindingSet && bindingSet->findBindingByMemberPath(elbowMemberPath));
        const bool hasWrist = m_hands[handIndex].m_wristIndex >= 0 ||
                              (bindingSet && bindingSet->findBindingByMemberPath(wristMemberPath));
        if (!hasShoulder || !hasElbow || !hasWrist) {
            errorString = "You must specify all three bone indices.";
            return false;
        }

        const Hand& hand = m_hands[handIndex];
        if (hand.m_shoulderIndex >= 0 && hand.m_elbowIndex >= 0 && hand.m_wristIndex >= 0) {
            if (hand.m_shoulderIndex == hand.m_elbowIndex || hand.m_shoulderIndex == hand.m_wristIndex ||
                hand.m_elbowIndex == hand.m_wristIndex) {
                errorString = "You must specify unique bone indices for the three bones.";
                return false;
            }
        }
        if (!hand.m_elbowAxisLS.isNormalized<3>()) {
            errorString = "Elbow axis must be normalized.";
            return false;
        }
        if (!hand.m_backHandNormalLS.isNormalized<3>()) {
            errorString = "Back hand normal must be normalized.";
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkbHandIkModifier_isValid
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee2590  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:400
namespace ns_hkbHandIkModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHandIkModifier_ctor(uint64_t, uint64_t);

void hkbHandIkModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  hkbHandIkModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbHandIkModifier_cloneNode

// @f4 0x141ee31d0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:412
namespace ns_hkbHandIkModifier_doArmIKModelSpace {
class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf &transform) const;
};

class hkaSkeleton;
class hkaPose {
public:
    const hkQsTransformf &getBoneModelSpace(int boneIdx) const {
        if ((m_boneFlags[boneIdx] & 2) == 0) {
            return m_modelPose[boneIdx];
        }
        return calculateBoneModelSpace(boneIdx);
    }

private:
    const hkQsTransformf &calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton *m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<hkUint32> m_boneFlags;
};

class hkaTwoJointsIkSolver {
public:
    struct Setup {
        hkInt16 m_firstJointIdx;
        hkInt16 m_secondJointIdx;
        hkInt16 m_endBoneIdx;
        hkInt16 m_firstJointTwistIdx;
        hkInt16 m_secondJointTwistIdx;
        hkVector4f m_hingeAxisLS;
        float m_cosineMaxHingeAngle;
        float m_cosineMinHingeAngle;
        float m_maxHingeAngleDifference;
        float m_firstJointIkGain;
        float m_secondJointIkGain;
        float m_endJointIkGain;
        hkVector4f m_endTargetMS;
        hkQuaternionf m_endTargetRotationMS;
        hkVector4f m_endBoneOffsetLS;
        hkQuaternionf m_endBoneRotationOffsetLS;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;

        Setup()
            : m_firstJointIdx(-1), m_secondJointIdx(-1), m_endBoneIdx(-1), m_firstJointTwistIdx(-1),
              m_secondJointTwistIdx(-1), m_hingeAxisLS(hkVector4f::getZero()), m_cosineMaxHingeAngle(-1.0f),
              m_cosineMinHingeAngle(1.0f), m_maxHingeAngleDifference(0.0f), m_firstJointIkGain(1.0f), m_secondJointIkGain(1.0f),
              m_endJointIkGain(1.0f), m_endTargetMS(hkVector4f::getZero()),
              m_endTargetRotationMS(hkQuaternionf::getIdentity()), m_endBoneOffsetLS(hkVector4f::getZero()),
              m_endBoneRotationOffsetLS(hkQuaternionf::getIdentity()), m_enforceEndPosition(true),
              m_enforceEndRotation(false) {}
    };

    static hkBool solve(const Setup &setup, hkaPose &poseInOut);
};

class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame *m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter *m_character;
    hkInt16 m_animationBoneIndex;

    bool isValid() const { return (m_rigidBody.val() != 0) || (m_character != 0); }
};

class hkbHandIkModifier {
public:
    struct Hand {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        const char *m_localFrameName;
    };

    struct InternalHandData {
        hkVector4f m_currentTargetMS;
        hkQuaternionf m_currentTargetRotationMS;
        hkVector4f m_currentTargetHandNormalMS;
        hkbHandle m_localFrameHandle;
        float m_currentPositionOnFraction;
        float m_targetPositionOnFraction;
        float m_currentNormalOnFraction;
        float m_targetNormalOnFraction;
        float m_fadeInDuration;
        float m_fadeOutDuration;
        float m_previousTrackOnFraction;
    };

private:
    void doArmIKModelSpace(int hand, float firstJointGain, float secondJointGain, float endJointGain,
                           const hkVector4f &targetInModelSpace, const hkQuaternionf &targetRotationInModelSpace,
                           hkaPose &poseInOut);

    char m_modifier[0x58];
    hkArray<Hand> m_hands;
    hkInt8 m_fadeInOutCurve;
    hkArray<InternalHandData> m_internalHandData;
};

// src: PC_PDB_2019 0x141ee31d0
void hkbHandIkModifier::doArmIKModelSpace(int hand, float firstJointGain, float secondJointGain,
                                          float endJointGain, const hkVector4f &targetInModelSpace,
                                          const hkQuaternionf &targetRotationInModelSpace, hkaPose &poseInOut) {
    InternalHandData *handData = m_internalHandData.begin();
    hkaTwoJointsIkSolver::Setup setup;
    setup.m_firstJointIdx = m_hands[hand].m_shoulderIndex;
    setup.m_secondJointIdx = m_hands[hand].m_elbowIndex;
    setup.m_endBoneIdx = m_hands[hand].m_wristIndex;
    setup.m_hingeAxisLS = m_hands[hand].m_elbowAxisLS;
    setup.m_firstJointIkGain = firstJointGain;
    setup.m_secondJointIkGain = secondJointGain;
    setup.m_endJointIkGain = endJointGain;
    setup.m_endTargetMS = targetInModelSpace;
    setup.m_endTargetRotationMS = targetRotationInModelSpace;
    setup.m_cosineMaxHingeAngle = hkMath::cos(m_hands[hand].m_maxElbowAngleDegrees * 0.017453292f);
    setup.m_cosineMinHingeAngle = hkMath::cos(m_hands[hand].m_minElbowAngleDegrees * 0.017453292f);
    setup.m_endBoneOffsetLS = m_hands[hand].m_handOffsetLS;
    setup.m_endBoneRotationOffsetLS = m_hands[hand].m_handOrientationOffsetLS;
    setup.m_enforceEndPosition = m_hands[hand].m_enforceEndPosition;
    setup.m_enforceEndRotation = m_hands[hand].m_enforceEndRotation;

    const hkbHandle &localFrame = handData[hand].m_localFrameHandle;
    setup.m_endBoneRotationOffsetLS.normalize();
    setup.m_endTargetRotationMS.normalize();

    if (localFrame.isValid() && localFrame.m_character &&
        localFrame.m_animationBoneIndex >= 0) {
        hkQsTransformf modelFromEndBone = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
        hkTransformf parentBoneFromLocalFrameT;
        localFrame.m_frame->getTransformToRoot(parentBoneFromLocalFrameT);
        hkQsTransformf parentBoneFromLocalFrame;
        parentBoneFromLocalFrame.setFromTransformNoScale(parentBoneFromLocalFrameT);

        const hkQsTransformf bone = poseInOut.getBoneModelSpace(localFrame.m_animationBoneIndex);
        hkQsTransformf frameMS;
        frameMS.setMul(bone, parentBoneFromLocalFrame);
        hkQsTransformf wristFromFrame;
        wristFromFrame.setMulInverseMul(modelFromEndBone, frameMS);

        hkQsTransformf offset;
        offset.m_translation = setup.m_endBoneOffsetLS;
        offset.m_rotation = setup.m_endBoneRotationOffsetLS;
        offset.m_scale.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        offset.setMul(wristFromFrame, offset);
        setup.m_endBoneOffsetLS = offset.m_translation;
        setup.m_endBoneRotationOffsetLS = offset.m_rotation;
    }

    hkaTwoJointsIkSolver::solve(setup, poseInOut);
}
}   // namespace ns_hkbHandIkModifier_doArmIKModelSpace

// @f4 0x141ee39b0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:485
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkaPose;
class hkbHandIkModifier {
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkQsTransformf &, hkaPose &);
};

// src: PC_PDB_2019 0x141ee39b0
void hkbHandIkModifier::doArmIKWorldSpace(int hand, float firstJointGain, float secondJointGain,
                                          float endJointGain, const hkVector4f &targetInWorldSpace,
                                          const hkQuaternionf &targetRotationInWorldSpace,
                                          const hkQsTransformf &worldFromModel, hkaPose &poseInOut) {
    hkQsTransformf modelFromTarget;
    hkQsTransformf inverse;
    hkQsTransformf worldFromTarget;
    worldFromTarget.m_translation = targetInWorldSpace;
    worldFromTarget.m_rotation.m_vec = targetRotationInWorldSpace.m_vec;
    worldFromTarget.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
    modelFromTarget.m_translation.setRotatedInverseDir(worldFromModel.m_rotation, worldFromModel.m_translation);
    inverse.m_translation.setNeg<4>(modelFromTarget.m_translation);
    inverse.m_rotation.setInverse(worldFromModel.m_rotation);
    inverse.m_scale.setReciprocal(worldFromModel.m_scale);
    inverse.m_scale.zeroComponent<3>();
    modelFromTarget.setMul(inverse, worldFromTarget);
    doArmIKModelSpace(hand, firstJointGain, secondJointGain, endJointGain, modelFromTarget.m_translation,
                      modelFromTarget.m_rotation, poseInOut);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ee4010  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:37
namespace ns_hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag {
typedef int8_t hkInt8;
typedef int16_t hkInt16;



template<typename T, typename Allocator>
class hkArray
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    hkArray(hkFinishLoadedObjectFlag) {}

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbBindable;

class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet*                     m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    bool                                       m_areBindablesCached;
    bool                                       m_hasEnableChanged;
};

enum hkbNodeType
{
    HKB_NODE_TYPE_HAND_IK_MODIFIER = 0x67
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    uint64_t    m_userData;
    const char* m_name;
    hkInt16     m_id;
    hkInt8      m_cloneState;
    hkInt8      m_type;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool     m_enable;
    uint8_t  unk49;
    uint64_t unk50;
};

namespace hkbBlendCurveUtils
{
    enum BlendCurve
    {
        BLEND_CURVE_SMOOTH = 0
    };
}

class hkbHandIkModifier : public hkbModifier
{
public:
    struct Hand;
    struct InternalHandData;

    hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

    hkArray<Hand, hkContainerHeapAllocator>                 m_hands;
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>     m_fadeInOutCurve;
    hkArray<InternalHandData, hkContainerHeapAllocator>     m_internalHandData;
};

// src: PC_PDB_2019 0x141ee4010
hkbHandIkModifier::hkbHandIkModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_hands(flag)
    , m_internalHandData()
{
    if (flag.m_finishing)
    {
        m_type = HKB_NODE_TYPE_HAND_IK_MODIFIER;
    }
}
}   // namespace ns_hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee4160  Havok/common/base/container/array/hkArrayUtil.inl:66
void hkStringPtr_dtor(void* entry);

struct Entry {
    char unk00[0x60];
};

struct Table {
    char unk00[0x58];
    Entry entries[1];
};

void hkArrayUtil_destruct_hkbHandIkModifier_Hand(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}

// @f4 0x141ee42f0
// src: PC_PDB_2019 0x141ee42f0 (declaration types; members are read and written at byte offsets)

void hkStringPtr_ctor_2(uint8_t*, uint8_t*);

uint64_t hkbHandIkModifier_Hand_ctor(uint8_t* self, uint8_t* a1)
{
    *(__m128*)(self) = *(__m128*)(a1);
    *(__m128*)((self + 0x58) - 0x48) = *(__m128*)((a1 + 0x58) - 0x48);
    *(__m128*)((self + 0x58) - 0x38) = *(__m128*)((a1 + 0x58) - 0x38);
    *(__m128*)((self + 0x58) - 0x28) = *(__m128*)((a1 + 0x58) - 0x28);
    *(uint32_t*)((self + 0x58) - 0x18) = *(uint32_t*)((a1 + 0x58) - 0x18);
    *(uint32_t*)((self + 0x58) - 0x14) = *(uint32_t*)((a1 + 0x58) - 0x14);
    *(uint16_t*)((self + 0x58) - 0x10) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0x10);
    *(uint16_t*)((self + 0x58) - 0xe) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xe);
    *(uint16_t*)((self + 0x58) - 0xc) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xc);
    *(uint16_t*)((self + 0x58) - 0xa) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0xa);
    *(uint16_t*)((self + 0x58) - 0x8) = (uint16_t)*(uint16_t*)((a1 + 0x58) - 0x8);
    *(uint8_t*)((self + 0x58) - 0x6) = (uint8_t)*(uint8_t*)((a1 + 0x58) - 0x6);
    *(uint8_t*)((self + 0x58) - 0x5) = (uint8_t)*(uint8_t*)((a1 + 0x58) - 0x5);
    hkStringPtr_ctor_2((self + 0x58), (a1 + 0x58));
    return (uint64_t)self;
}

// @f4 0x141ee4390  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbHandIkModifier_Hand_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141ee4390
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkbHandIkModifier
{
	struct Hand
	{
	public:
		char m_head[88];
		hkStringPtr m_member;

		~Hand() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ee4390
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbHandIkModifier_Hand_hkContainerHeapAllocator_dtor

// @f4 0x141ee4530
namespace ns_hkbHandIkModifier_InternalHandData_dtor {
struct InternalHandData;

struct InternalHandData
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m_localFrameHandle_m_rigidBody; // +0x48
};

extern unsigned char hkBaseObject_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbHandIkModifier_InternalHandData_dtor(InternalHandData* apArg1)
{
    if (apArg1->m_localFrameHandle_m_rigidBody != 0)
    {
        HkRemoveReference(apArg1->m_localFrameHandle_m_rigidBody);
    }
    apArg1->m_localFrameHandle_m_rigidBody = 0;
    apArg1->m30 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_dtor

// @f4 0x141ee46f0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.h:35
namespace ns_hkbHandIkModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbHandIkModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHandIkModifier_operator_new

// @f4 0x141ee4720  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.h:172
namespace ns_hkbHandIkModifier_InternalHandData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkModifier_InternalHandData_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x80));
  }
  return;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_operator_delete

// @f4 0x141ee4760  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.h:35
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandIkModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ee49e0
// src: PC_PDB_2019 0x141ee49e0 (declaration types; members are read and written at byte offsets)

uint8_t* hkStringPtr_operator_assign(uint8_t*, uint8_t*);

uint8_t* hkbHandIkModifier_Hand_operator_assign(uint8_t* self, uint8_t* a1)
{
    *(__m128*)(self) = *(__m128*)(a1);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x48) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x48);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x38) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x38);
    *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x28) = *(__m128*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x28);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x18) = *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x18);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x14) = *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x14);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x10) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x10);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xe) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xe);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xc) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xc);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0xa) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0xa);
    *(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x8);
    *(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x6) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x6);
    *(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x58) - 0x5) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)((uint64_t)a1 + (uint64_t)0x58) - 0x5);
    hkStringPtr_operator_assign((uint8_t*)((uint64_t)self + (uint64_t)0x58), (uint8_t*)((uint64_t)a1 + (uint64_t)0x58));
    return self;
}

// @f4 0x141ee4a90
namespace ns_hkbHandIkModifier_InternalHandData_scalar_deleting_dtor {
struct InternalHandData;
struct Object2;
struct hkMemoryAllocator;

struct InternalHandData
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m_localFrameHandle_m_rigidBody; // +0x48
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(InternalHandData*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

InternalHandData* hkbHandIkModifier_InternalHandData_scalar_deleting_dtor(InternalHandData* apArg1, int apArg2)
{
    if (apArg1->m_localFrameHandle_m_rigidBody != 0)
    {
        HkRemoveReference(apArg1->m_localFrameHandle_m_rigidBody);
    }
    apArg1->m_localFrameHandle_m_rigidBody = 0;
    apArg1->m30 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m58->blockFree(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace ns_hkbHandIkModifier_InternalHandData_scalar_deleting_dtor

// @f4 0x141ee4b30
namespace ns_hkbHandIkModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkModifier_dtor(void* self);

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
    hkbHandIkModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkModifier_scalar_deleting_dtor

// @f4 0x141ee4b90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clearAndDeallocate {
// src: PC_PDB_2019 0x141ee4b90
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


struct Hand
{
	char m_pad[0x58];
	hkStringPtr m_str;

	~Hand() {}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ee4b90
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Hand>;
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clearAndDeallocate

// @f4 0x141ee4d00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_reserve {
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
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_hkbHandIkModifier_Hand_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), alloc, reinterpret_cast<HashTable*>(table), n, 0x60);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_reserve

// @f4 0x141ee4d50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_reserve {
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

LocalHashSlot* hkArrayBase_hkbHandIkModifier_InternalHandData_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_InternalHandData_reserve

// @f4 0x141ee4ef0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clear {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        uint8_t unknown000[0x58];
        hkStringPtr unknown058;
    };
}

template <class T>
class hkArrayBase
{
public:
    T* data;
    int count;
};

void hkArrayBase_hkbHandIkModifier_Hand_clear(hkArrayBase<hkbHandIkDriverInfo::Hand>* object)
{
    hkbHandIkDriverInfo::Hand* items = object->data;
    for (int index = object->count - 1; index >= 0; --index)
        items[index].unknown058.~hkStringPtr();
    object->count = 0;
}
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_clear

// @f4 0x141ee5020  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier_Hand {
// src: PC_PDB_2019 0x141ee5020
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_head[88];
	hkStringPtr m_member;

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ee5020
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkModifier_Hand

// @f4 0x141ee51a0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copy {
// src: PC_PDB_2019 0x141ee51a0
// hkArrayBase<hkbHandIkModifier::Hand>::copy




typedef unsigned char hkBool;

namespace hkbHandIkModifier
{
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        short m_shoulderIndex;
        short m_shoulderSiblingIndex;
        short m_elbowIndex;
        short m_elbowSiblingIndex;
        short m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };
}

template <typename T>
class hkArrayBase
{
public:
    static void copy(T* dst, const T* src, int numElems);
};

template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbHandIkModifier::Hand>;
}   // namespace ns_hkArrayBase_hkbHandIkModifier_Hand_copy
