// Functions of Havok/common/base/math/vector/hkPackedVector3 in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175ad50  Havok/common/base/math/vector/sse/hksseintvector.inl:183
namespace ns_hkIntVector_getU8_3 {
struct hkIntVector
{
    char pad[3];
    unsigned char f;
    unsigned char getU8();
};

unsigned char hkIntVector::getU8()
{
    return f;
}
}   // namespace ns_hkIntVector_getU8_3

// @f4 0x14175ad60  Havok/common/base/math/vector/sse/hksseintvector.inl:183
namespace ns_hkIntVector_getU8_7 {
struct hkIntVector
{
    char pad[7];
    unsigned char f;
    unsigned char hkIntVector_getU8_7();
};

unsigned char hkIntVector::hkIntVector_getU8_7()
{
    return f;
}
}   // namespace ns_hkIntVector_getU8_7

// @f4 0x14175ad70  Havok/common/base/math/vector/sse/hksseintvector.inl:183
namespace ns_hkIntVector_getU8_11 {
struct hkIntVector
{
    char pad[11];
    unsigned char f;
    unsigned char hkIntVector_getU8_11();
};

unsigned char hkIntVector::hkIntVector_getU8_11()
{
    return f;
}
}   // namespace ns_hkIntVector_getU8_11

// @f4 0x14175add0  Havok/common/base/math/vector/hkPackedVector3.inl:25
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:24-104 (hkPackedVector3::_pack, HK_FORCE_INLINE at hkPackedVector3.h:32; generic int-vector branch), ported by hand and written directly in pack; constants bound as DAT_<addr> externs; 2^31 compare of hkIntVector::setConvertF32toS32 inlined by hand ; the out-of-line copy of _pack is written as hkPackedVector3_pack(self, vIn) because the prelude declares _pack forceinline and the checker found no emitted body for the method
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const __m128i hkPackedVector3_exponentMask; // exponentMask
extern const __m128i hkPackedVector3_offsetCst; // offsetCst
extern const __m128 hkPackedVector3_rounding; // rounding
extern const hkQuadUint hkPackedVector3_roundingCorrectionCst_2;
static const hkUint32 hkPackedVector3_roundingCorrectionCst[4] = {0, 0, 0, 0x3f800000};
extern const __m128 hkIntVector_setConvertF32toS32_two31; // 2^31

void hkPackedVector3_pack(hkPackedVector3* self, hkVector4fParameter vIn)
{
    hkIntVector iMa;
    {
        hkVector4f v; v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f vRounded; vRounded.load<4>((const hkFloat32*)&hkPackedVector3_rounding); vRounded.mul(v);
        hkIntVector mask; mask.load<4>((const hkUint32*)&hkPackedVector3_exponentMask);
        iMa.loadAsFloat32BitRepresentation(vRounded);
        iMa.setAnd(iMa, mask);
        iMa.setHorizontalMaxS32<4>(iMa);
    }
    hkVector4f correctedV;
    {
        hkIntVector iv; iv.loadAsFloat32BitRepresentation(vIn);
        hkIntVector offset; offset.load<4>((const hkUint32*)&hkPackedVector3_offsetCst);
        iv.setAddU32(iv, offset);
        iv.setSubU32(iv, iMa);
        iMa.setSubU32(iMa, offset);
        iv.storeAsFloat32BitRepresentation(correctedV);
    }
    hkIntVector result;
    {
        __m128 overflow = _mm_cmpge_ps(correctedV.m_quad, hkIntVector_setConvertF32toS32_two31);
        result.m_quad = _mm_xor_si128(_mm_cvttps_epi32(correctedV.m_quad), _mm_castps_si128(overflow));
    }
    hkIntVector roundingCorrection; roundingCorrection.load<4>((const hkUint32*)&hkPackedVector3_roundingCorrectionCst_2);
    result.setAddU32(result, roundingCorrection);
    int maW = iMa.getU32<3>() + hkPackedVector3_roundingCorrectionCst[3];
    self->m_values[0] = result.getU16<1>();
    self->m_values[1] = result.getU16<3>();
    self->m_values[2] = result.getU16<5>();
    self->m_values[3] = (hkUint16)(maW >> 16);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175aeb0  Havok/common/base/math/vector/hkPackedVector3.inl:110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x14175aeb0 (hkPackedVector8_3::_pack); body from the twin 0x14175ab70: hkPackedVector8_3::_pack generic-int-vector branch, Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:109-166 (and :199-204 for the double overload), ported by hand; constants bound as DAT_<addr> externs

#ifndef HK_DISABLE_MATH_CONSTRUCTORS

#define HK_DISABLE_MATH_CONSTRUCTORS

#endif

extern const hkQuadUint hkPackedVector3_exponentMask;

extern const hkQuadUint hkPackedVector8_3_rounding;

extern const hkQuadUint hkPackedVector3_8_offsetCst;

extern const hkQuadUint hkPackedVector8_3_roundingCorrectionCst_2;

static const hkUint32 hkPackedVector8_3_roundingCorrectionCst[4] = {0, 0, 0, 0x7f000000};

// hkPackedVector8_3::_pack (PC_PDB_2019); the shared prelude declares it __forceinline, so the game's kept
// out-of-line copy is written as a free function on the packed vector
void hkPackedVector8_3_pack(hkPackedVector8_3* pThis, const hkVector4f& vIn)

{

    hkIntVector iMa;

    {

        hkVector4f v; v.setXYZ_W(vIn, hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());

        hkVector4f vRounded; vRounded.load<4>(reinterpret_cast<const hkFloat32*>(&hkPackedVector8_3_rounding)); vRounded.mul(v);

        hkIntVector mask; mask.load<4>((const hkUint32*)&hkPackedVector3_exponentMask);

        iMa.loadAsFloat32BitRepresentation(vRounded);

        iMa.setAnd(iMa, mask);

        iMa.setHorizontalMaxS32<4>(iMa);

    }

    hkVector4f correctedV;

    {

        hkIntVector iv; iv.loadAsFloat32BitRepresentation(vIn);

        hkIntVector offset; offset.load<4>((const hkUint32*)&hkPackedVector3_8_offsetCst);

        iv.setAddU32(iv, offset);

        iv.setSubU32(iv, iMa);

        iMa.setSubU32(iMa, offset);

        iv.storeAsFloat32BitRepresentation(correctedV);

    }

    hkIntVector result; result.setConvertF32toS32(correctedV);

    hkIntVector roundingCorrection; roundingCorrection.load<4>((const hkUint32*)&hkPackedVector8_3_roundingCorrectionCst_2);

    result.setAddU32(result, roundingCorrection);

    int maW = (iMa.getU32<3>() * 2) + hkPackedVector8_3_roundingCorrectionCst[3];

    pThis->m_values.m_u8[0] = result.getU8<3>();

    pThis->m_values.m_u8[1] = result.getU8<7>();

    pThis->m_values.m_u8[2] = result.getU8<11>();

    pThis->m_values.m_u8[3] = (hkUint8)(maW >> 24);

}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175afa0  Havok/common/base/math/vector/sse/hkssevector4util_d.inl:542
struct DoubleQuad
{
    double x;
    double y;
    double z;
    double w;
};

void hkVector4UtilImpl_double_convertVector(const DoubleQuad* src, __m128* dst)
{
    __m128 hi = _mm_cvtpd_ps(*(const __m128d*)&src->z);
    __m128 lo = _mm_cvtpd_ps(*(const __m128d*)&src->x);
    *dst = _mm_movelh_ps(lo, hi);
}

// @f4 0x14175afb0  Havok/common/base/math/vector/sse/hksseintvector.inl:49
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void hkIntVector_loadAsFloat32BitRepresentation(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}

// @f4 0x14175afc0  Havok/common/base/math/vector/sse/hksseintvector.inl:675
namespace ns_hkIntVector_setSubU32 {
// src: PC_PDB_2019 0x14175afc0

// The Havok packed integer vector is not part of the shared headers, so it is declared here:
// four 32-bit lanes held in one SSE register.
class hkIntVector
{
public:
    void setSubU32(const hkIntVector& a, const hkIntVector& b);

    __m128i m_quad;      // 0x00
};

// Sets this vector to the lane-wise difference of the two arguments, unsigned 32-bit lanes.
void hkIntVector::setSubU32(const hkIntVector& a, const hkIntVector& b)
{
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}
}   // namespace ns_hkIntVector_setSubU32
