// src: Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:24-104 (hkPackedVector3::_pack, HK_FORCE_INLINE at hkPackedVector3.h:32; generic int-vector branch), ported by hand and written directly in pack; constants bound as DAT_<addr> externs; 2^31 compare of hkIntVector::setConvertF32toS32 inlined by hand
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

extern const __m128i hkPackedVector3_exponentMask; // exponentMask
extern const __m128i hkPackedVector3_offsetCst; // offsetCst
extern const __m128 hkPackedVector3_rounding; // rounding
extern const hkQuadUint hkPackedVector3_roundingCorrectionCst_2;
static const hkUint32 hkPackedVector3_roundingCorrectionCst[4] = {0, 0, 0, 0x3f800000};
extern const __m128 hkIntVector_setConvertF32toS32_two31; // 2^31

void hkPackedVector3::pack(hkVector4fParameter vIn)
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
    m_values[0] = result.getU16<1>();
    m_values[1] = result.getU16<3>();
    m_values[2] = result.getU16<5>();
    m_values[3] = (hkUint16)(maW >> 16);
}
