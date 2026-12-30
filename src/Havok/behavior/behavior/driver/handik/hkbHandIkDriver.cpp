// Functions of Havok/behavior/behavior/driver/handik/hkbHandIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkbHandIkDriverInfo.h"
#include "types/hkLocalFrame.h"
#include "types/hkbPhysicsInterface.h"
#include "hkbContext.h"

// @f4 0x14187a090  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkbHandIkDriver {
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

// src: PC_PDB_2019 0x14187a090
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
}   // namespace ns_hkMath_quadCos_hkbHandIkDriver

// @f4 0x14187a1c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
// src: hkMath_quadAsin_hkbHandIkDriver (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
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

    extern const __m128 linearLimit_hkbHandIkDriver;   // c0, the first threshold
    extern const __m128 coeff4_hkbHandIkDriver;   // c1
    extern const __m128 coeff3_hkbHandIkDriver;   // c2
    extern const __m128 coeff2_hkbHandIkDriver;   // c3
    extern const __m128 coeff1_hkbHandIkDriver;   // c4
    extern const __m128 coeff0_hkbHandIkDriver;   // c5
}

extern "C" __m128 hkMath_quadAsin_hkbHandIkDriver(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_hkbHandIkDriver);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_hkbHandIkDriver, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_hkbHandIkDriver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_hkbHandIkDriver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_hkbHandIkDriver);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_hkbHandIkDriver);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}

// @f4 0x14187a2c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkbHandIkDriver {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkbHandIkDriver;
extern "C" const __m128 coeff4_hkbHandIkDriver;
extern "C" const __m128 coeff3_hkbHandIkDriver;
extern "C" const __m128 coeff2_hkbHandIkDriver;
extern "C" const __m128 coeff1_hkbHandIkDriver;
extern "C" const __m128 coeff0_hkbHandIkDriver;

namespace hkMath {

// src: PC_PDB_2019 0x14187a2c0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkbHandIkDriver);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkbHandIkDriver);
    p = _mm_add_ps(p, coeff3_hkbHandIkDriver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkbHandIkDriver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkbHandIkDriver);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkbHandIkDriver);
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
}   // namespace ns_hkMath_quadAcos_hkbHandIkDriver

// @f4 0x14187a3e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkbHandIkDriver {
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

// src: PC_PDB_2019 0x14187a3e0
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbHandIkDriver

// @f4 0x14187a520  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_hkbHandIkDriver {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_hkbHandIkDriver;   // linearLimit: below it acos(x) == pi/2 - x
extern const __m128 coeff4_hkbHandIkDriver;   // coeff4
extern const __m128 coeff3_hkbHandIkDriver;   // coeff3
extern const __m128 coeff2_hkbHandIkDriver;   // coeff2
extern const __m128 coeff1_hkbHandIkDriver;   // coeff1
extern const __m128 coeff0_hkbHandIkDriver;   // coeff0
}

namespace hkMath {
__m128 acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_hkbHandIkDriver);            // x inside the linear region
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
    __m128 p = poly5(red, &coeff4_hkbHandIkDriver);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace ns_hkMath_acos_hkbHandIkDriver

// @f4 0x14187a640  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:64
// src: PC_PDB_2019 0x14187a640
struct Rec {
    void* volatile vptr;
    volatile uint32_t capacityAndFlags;
    volatile uint32_t unk0c;
    volatile uint64_t data;
    volatile uint32_t size;
    volatile uint32_t flags1c;
    volatile unsigned char isSetUp;
};

extern unsigned char hkbHandIkDriver_vftable[];

Rec* hkbHandIkDriver_ctor(Rec* self)
{
    self->capacityAndFlags = 0xffff0001;
    self->vptr = hkbHandIkDriver_vftable;
    self->flags1c = 0x80000000;
    self->data = 0;
    self->size = 0;
    self->isSetUp = 0;
    return self;
}

// @f4 0x14187b600  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:365
namespace ns_hkbHandIkDriver_reset {
// src: PC_PDB_2019 0x14187b600
class hkbHandIkDriver {
public:
    void reset();
};

void hkbHandIkDriver::reset()
{
    *(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20) = 0;
}
}   // namespace ns_hkbHandIkDriver_reset

// @f4 0x14187b610  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:370
#pragma push_macro("s_alloc")
namespace ns_hkbHandIkDriver_resetInternal {
#define s_alloc hkContainerHeapAllocator_s_alloc

class hkLocalFrame;
class hkbCharacter;
class hkbContext;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() {
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
  }
};

extern bool hkbHandleUtils_getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut);

struct HandInfo {
  char m_pad[0x58];
  hkStringPtr m_localFrameName;
};
class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  hkArray<HandInfo> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;
  void resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info);
};

// src: PC_PDB_2019 0x14187b610
void hkbHandIkDriver::resetInternal(const hkbContext &context, const hkbHandIkDriverInfo &info) {
  const int numHands = info.m_hands.getSize();
  m_internalHandData.setSize(numHands);
  hkString::memSet4(m_internalHandData.begin(), 0, (int)(((unsigned long long)(long long)numHands * sizeof(InternalHandData)) >> 2));
  for (int i = 0; i < numHands; i++) {
    InternalHandData &handData = m_internalHandData[i];
    handData.m_localFrameHandle.clear();
    hkbHandleUtils_getHandleOnSkeleton(context, info.m_hands[i].m_localFrameName.cString(), m_internalHandData[i].m_localFrameHandle);
  }
  m_isSetUp = true;
}
}   // namespace ns_hkbHandIkDriver_resetInternal
#pragma pop_macro("s_alloc")

// @f4 0x14187b800  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:400
namespace ns_hkbHandIkDriver_doArmIKModelSpace {

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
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
    hkReal m_cosineMaxHingeAngle;
    hkReal m_cosineMinHingeAngle;
    hkReal m_twistGain;
    hkReal m_firstJointIkGain;
    hkReal m_secondJointIkGain;
    hkReal m_endJointIkGain;
    hkVector4f m_endTargetMS;
    hkQuaternionf m_endTargetRotationMS;
    hkVector4f m_endBoneOffsetLS;
    hkQuaternionf m_endBoneRotationOffsetLS;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    __forceinline Setup()
        : m_firstJointIdx(-1), m_secondJointIdx(-1), m_endBoneIdx(-1), m_firstJointTwistIdx(-1),
          m_secondJointTwistIdx(-1), m_cosineMaxHingeAngle(-1.0f), m_cosineMinHingeAngle(1.0f), m_twistGain(0.0f),
          m_firstJointIkGain(1.0f), m_secondJointIkGain(1.0f), m_endJointIkGain(1.0f), m_enforceEndPosition(true),
          m_enforceEndRotation(false) {
      m_hingeAxisLS = hkVector4f::getZero();
      m_endTargetMS = hkVector4f::getZero();
      m_endTargetRotationMS.setIdentity();
      m_endBoneOffsetLS = hkVector4f::getZero();
      m_endBoneRotationOffsetLS.setIdentity();
    }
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
  __forceinline bool isValid() const { return m_rigidBody != 0 || m_character != 0; }
};

class hkbHandIkDriverInfo : public hkReferencedObject {
public:
  struct Hand {
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    hkVector4f m_handOffsetLS;
    hkQuaternionf m_handOrienationOffsetLS;
    hkReal m_maxElbowAngleDegrees;
    hkReal m_minElbowAngleDegrees;
    hkInt16 m_shoulderIndex;
    hkInt16 m_shoulderSiblingIndex;
    hkInt16 m_elbowIndex;
    hkInt16 m_elbowSiblingIndex;
    hkInt16 m_wristIndex;
    hkBool m_enforceEndPosition;
    hkBool m_enforceEndRotation;
    hkStringPtr m_localFrameName;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkDriver : public hkReferencedObject {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    unsigned char m_transformAndBlendState[0x90];
  };
  hkArray<InternalHandData> m_internalHandData;
  hkBool m_isSetUp;

private:
  void doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain, hkReal endJointGain,
                         const hkVector4f &targetInModelSpace, const hkQuaternionf &targetRotationInModelSpace,
                         const hkbHandIkDriverInfo &info, hkaPose &poseInOut);
};

// src: PC_PDB_2019 0x14187b800
void hkbHandIkDriver::doArmIKModelSpace(int handIndex, hkReal firstJointGain, hkReal secondJointGain,
                                        hkReal endJointGain, const hkVector4f &targetInModelSpace,
                                        const hkQuaternionf &targetRotationInModelSpace,
                                        const hkbHandIkDriverInfo &info, hkaPose &poseInOut) {
  const hkbHandIkDriverInfo::Hand &hand = info.m_hands[handIndex];

  hkaTwoJointsIkSolver::Setup setup;
  setup.m_firstJointIdx = hand.m_shoulderIndex;
  setup.m_secondJointIdx = hand.m_elbowIndex;
  setup.m_endBoneIdx = hand.m_wristIndex;
  setup.m_hingeAxisLS = hand.m_elbowAxisLS;
  setup.m_firstJointIkGain = firstJointGain;
  setup.m_secondJointIkGain = secondJointGain;
  setup.m_endJointIkGain = endJointGain;
  setup.m_endTargetMS = targetInModelSpace;
  setup.m_endTargetRotationMS = targetRotationInModelSpace;
  setup.m_cosineMaxHingeAngle = hkMath::cos(hand.m_maxElbowAngleDegrees * 0.017453292f);
  setup.m_cosineMinHingeAngle = hkMath::cos(hand.m_minElbowAngleDegrees * 0.017453292f);
  setup.m_endBoneOffsetLS = hand.m_handOffsetLS;
  setup.m_endBoneRotationOffsetLS = hand.m_handOrienationOffsetLS;
  setup.m_enforceEndPosition = hand.m_enforceEndPosition;
  setup.m_enforceEndRotation = hand.m_enforceEndRotation;
  setup.m_endBoneRotationOffsetLS.normalize();
  setup.m_endTargetRotationMS.normalize();

  const hkbHandle &localFrameHandle = m_internalHandData[handIndex].m_localFrameHandle;
  if (localFrameHandle.isValid() && localFrameHandle.m_character != 0 && localFrameHandle.m_animationBoneIndex >= 0) {
    const hkQsTransformf modelFromEndBone = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
    hkTransformf parentBoneFromLocalFrameT;
    localFrameHandle.m_frame->getTransformToRoot(parentBoneFromLocalFrameT);
    hkQsTransformf parentBoneFromLocalFrame;
    parentBoneFromLocalFrame.setFromTransformNoScale(parentBoneFromLocalFrameT);
    const hkQsTransformf boneMS = poseInOut.getBoneModelSpace(localFrameHandle.m_animationBoneIndex);
    hkQsTransformf modelFromFrame;
    modelFromFrame.setMul(boneMS, parentBoneFromLocalFrame);
    hkQsTransformf wristFromFrame;
    wristFromFrame.setMulInverseMul(modelFromEndBone, modelFromFrame);
    const hkQuaternionf &rotation = setup.m_endBoneRotationOffsetLS;
    const hkVector4f &translation = setup.m_endBoneOffsetLS;
    const hkQsTransformf offset(translation, rotation);
    hkQsTransformf result;
    result.setMul(wristFromFrame, offset);
    setup.m_endBoneOffsetLS = result.getTranslation();
    setup.m_endBoneRotationOffsetLS = result.getRotation();
  }
  hkaTwoJointsIkSolver::solve(setup, poseInOut);
}
}   // namespace ns_hkbHandIkDriver_doArmIKModelSpace

// @f4 0x14187bfd0  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:476
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkaPose;
class hkbHandIkDriver {
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkbHandIkDriverInfo &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &,
                           const hkQsTransformf &, const hkbHandIkDriverInfo &, hkaPose &);
};

// src: PC_PDB_2019 0x14187bfd0
void hkbHandIkDriver::doArmIKWorldSpace(int handIndex, float firstJointGain, float secondJointGain,
                                        float endJointGain, const hkVector4f &targetInWorldSpace,
                                        const hkQuaternionf &targetRotationInWorldSpace,
                                        const hkQsTransformf &worldFromModel, const hkbHandIkDriverInfo &info,
                                        hkaPose &poseInOut) {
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
    doArmIKModelSpace(handIndex, firstJointGain, secondJointGain, endJointGain, modelFromTarget.m_translation,
                      modelFromTarget.m_rotation, info, poseInOut);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14187c630  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.cpp:550
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbHandIkDriver_computeTargetFromHandle {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

class hkbCharacter;

extern const hkReal real_3a83126f;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, hkReal timeStep) const throw();
  void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *characterOutputs) const throw();
  static bool areHandlesSame(const hkbHandle &a, const hkbHandle &b) throw();
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

struct hkbHandIkControlData {
  hkVector4f m_targetPosition;
  hkQuaternionf m_targetRotation;
  hkVector4f m_targetNormal;
  hkbHandle *m_targetHandle;
  hkReal m_transformOnFraction;
  hkReal m_normalOnFraction;
  hkReal m_fadeInDuration;
  hkReal m_fadeOutDuration;
  hkReal m_extrapolationTimeStep;
  hkReal m_handleChangeSpeed;
  signed char m_handleChangeMode;
  hkBool m_fixUp;
};


class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    hkTransformf m_handleTransformWS;
    hkVector4f m_targetPositionMS;
    hkQuaternionf m_targetRotationMS;
    hkVector4f m_targetHandNormalMS;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_previousTrackOnFraction;
    hkBool m_smoothlyChangingHandles;
  };

private:
  void computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                               const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                               const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                               InternalHandData &handData, hkReal timestep);
};

// src: PC_PDB_2019 0x14187c630
void hkbHandIkDriver::computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                                              const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                                              const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                                              InternalHandData &handData, hkReal timestep) {
  const hkbHandle &handle = *controlData.m_targetHandle;
  hkTransformf worldFromFrame;
  if (handle.m_rigidBody && controlData.m_extrapolationTimeStep > 0.0f) {
    handle.getExtrapolatedWorldFromHandle(context.getPhysicsInterface(), worldFromFrame, controlData.m_extrapolationTimeStep);
  } else {
    handle.getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromFrame, &characterOutputs);
  }

  hkQuaternionf handleRotation;
  handleRotation.setIdentity();
  hkVector4f position;
  if (controlData.m_handleChangeMode == 0) {
    handData.m_smoothlyChangingHandles = false;
    handData.m_targetHandle = *controlData.m_targetHandle;
    position = worldFromFrame.getTranslation();
    handleRotation.set(worldFromFrame.getRotation());
  } else {
    if (!handData.m_targetHandle.isValid())
      handData.m_targetHandle = *controlData.m_targetHandle;
    if (hkbHandle::areHandlesSame(handData.m_targetHandle, *controlData.m_targetHandle) && !handData.m_smoothlyChangingHandles) {
      position = worldFromFrame.getTranslation();
      handleRotation.set(worldFromFrame.getRotation());
    } else {
      hkVector4f delta;
      position = worldFromFrame.getTranslation();
      delta.setSub(position, handData.m_handleTransformWS.getTranslation());
      const hkReal distance = delta.length<3>().getReal();
      const hkReal step = hkMath::min2(timestep * controlData.m_handleChangeSpeed, distance);
      if (hkMath::equal(distance, step, real_3a83126f)) {
        handleRotation.set(worldFromFrame.getRotation());
        handData.m_smoothlyChangingHandles = false;
      } else {
        hkVector4f direction = delta;
        direction.normalize<3>();
        direction.mul(hkSimdFloat32(step));
        position.setAdd(handData.m_handleTransformWS.getTranslation(), direction);
        hkQuaternionf newHandleRotation;
        newHandleRotation.set(worldFromFrame.getRotation());
        hkQuaternionf oldHandleRotation;
        oldHandleRotation.set(handData.m_handleTransformWS.getRotation());
        handleRotation.setSlerp(oldHandleRotation, newHandleRotation, hkSimdFloat32(step / distance));
        handData.m_smoothlyChangingHandles = true;
      }
      handData.m_targetHandle = *controlData.m_targetHandle;
    }
  }
  handData.m_handleTransformWS.getTranslation() = position;
  handData.m_handleTransformWS.getRotation().set(handleRotation);
}
}   // namespace ns_hkbHandIkDriver_computeTargetFromHandle
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187cb40  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbHandIkDriver_InternalHandData {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}
namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[0xf0];
	};
}

struct Elem
{
	hkbHandIkDriver::InternalHandData m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbHandIkDriver_InternalHandData

// @f4 0x14187cc30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbHandIkDriver_InternalHandData_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray();
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbHandIkDriver {
public:
    struct InternalHandData {
        ~InternalHandData();
        uint64_t m_data[30];
    };
};

// src: PC_PDB_2019 0x14187cc30
template <>
hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkbHandIkDriver_InternalHandData_hkContainerHeapAllocator_dtor

// @f4 0x14187ccd0
namespace ns_hkbHandIkDriver_InternalHandData_dtor {
struct InternalHandData
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0x10];
    void* m30;
    uint8_t pad38[0x10];
    void* m48;
};

extern unsigned char hkBaseObject_vftable[];

static inline void HkReleaseSlot(void** slot)
{
    void* p = *slot;
    if (p != 0)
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
    *slot = 0;
}

void hkbHandIkDriver_InternalHandData_dtor(InternalHandData* apArg1)
{
    HkReleaseSlot(&apArg1->m48);
    ((void**)apArg1)[6] = hkBaseObject_vftable;
    HkReleaseSlot(&apArg1->m18);
    ((void**)apArg1)[0] = hkBaseObject_vftable;
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_dtor

// @f4 0x14187ce20
namespace ns_hkbHandle_dtor {
struct hkbHandle;

struct hkbHandle
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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

void* hkbHandle_dtor(hkbHandle* apArg1)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbHandle_dtor

// @f4 0x14187ce80  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.h:53
namespace ns_hkbHandIkDriver_InternalHandData_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* context;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void dispatch(void* object, uint32_t size);
};

void hkbHandIkDriver_InternalHandData_operator_delete(void* p)
{
    if (p != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* threadContext = (ThreadContext*)tls;
        hkMemoryAllocator* dispatcher = (hkMemoryAllocator*)threadContext->context;
        dispatcher->dispatch(p, 0xf0);
    }
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_operator_delete

// @f4 0x14187cec0  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.h:32
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandIkDriver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14187cf10  Havok/behavior/behavior/utils/hkbHandle.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHandle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14187cf60  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver {
// src: PC_PDB_2019 0x14165cd30 (twin 0x14187cf60)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver(b);
}
}   // namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver

// @f4 0x14187d000  Havok/behavior/behavior/utils/hkbHandle.inl:26
namespace ns_hkbHandle_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void operator=(const hkbHandle& handle);

    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

// src: PC_PDB_2019 0x14187d000
void hkbHandle::operator=(const hkbHandle& handle)
{
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
}
}   // namespace ns_hkbHandle_operator_assign

// @f4 0x14187d0e0
namespace ns_hkbHandIkDriver_InternalHandData_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkbHandIkDriver_InternalHandData_dtor(void* object, uint32_t flags);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* hkbHandIkDriver_InternalHandData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkbHandIkDriver_InternalHandData_dtor(object, flags);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls->unk58)->blockFree(object, 0xf0);
    }

    return object;
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_scalar_deleting_dtor

// @f4 0x14187d130
namespace ns_hkbHandIkDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkDriver_dtor(void* self);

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
    hkbHandIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkDriver_scalar_deleting_dtor

// @f4 0x14187d190
namespace ns_hkbHandle_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x14187d190)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    hkMemoryAllocator* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    const hkRefObj* m_nameReg;

    void* hkbHandle_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkbHandle_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkbHandle_scalar_deleting_dtor

// @f4 0x14187d240  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[240];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x0x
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
template class hkArrayBase<hkbHandIkDriver::InternalHandData>;
}   // namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clearAndDeallocate

// @f4 0x14187d2d0  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbHandIkDriver_InternalHandData_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x14187d430  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x14187d430
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbHandIkDriver { struct InternalHandData
{
    ~InternalHandData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};
}

template void hkArrayBase<hkbHandIkDriver::InternalHandData>::clear();
}   // namespace ns_hkArrayBase_hkbHandIkDriver_InternalHandData_clear

// @f4 0x14187d490  Havok/behavior/behavior/utils/hkbHandle.inl:10
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void clear();

    const hkLocalFrame*           m_frame;
    hkRefPtr<hkReferencedObject>  m_rigidBody;
    hkbCharacter*                 m_character;
    short                         m_animationBoneIndex;
};

// Resets the handle so it refers to nothing.
// src: PC_PDB_2019 0x14187d490
void hkbHandle::clear()
{
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
}

// @f4 0x14187d500  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriver {
// src: PC_PDB_2019 0x14187d500

class hkbHandIkDriver
{
public:
    struct InternalHandData
    {
        char bytes[0xf0];
        ~InternalHandData();
    };
};

class hkMemoryAllocator
{
public:
    virtual void* bufAllocate();
    virtual void bufRelease();
    virtual void* bufResize();
    virtual void* blockAllocate();
    virtual void blockFree(void* block, int numBytes);
};

struct hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    T* data = this->m_data;
    int i = this->m_size - 1;
    for (; i >= 0; i--)
    {
        data[i].~T();
    }
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriver

// @f4 0x14187d5d0  Havok/common/base/math/vector/hkVector4f.inl:902
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x14187d5d0

hkResult& normalize3IfNotZeroResult(hkVector4f& vector, hkResult& result)
{
    result = vector.normalize3IfNotZero();
    return result;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187d660  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkbHandIkDriver {
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
};

// src: PC_PDB_2019 0x14187d660
void hkArray_setSize_hkbHandIkDriver(hkArray<hkbHandIkDriver::InternalHandData> *self, int size) {
  self->setSize(size);
}
}   // namespace ns_hkArray_setSize_hkbHandIkDriver
