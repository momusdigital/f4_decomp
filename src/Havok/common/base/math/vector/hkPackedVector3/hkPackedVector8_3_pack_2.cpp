// src: hkPackedVector8_3::_pack generic-int-vector branch, Havok 2014.1 SDK Source/Common/Base/Math/Vector/hkPackedVector3.inl:109-166 (and :199-204 for the double overload), ported by hand; constants bound as DAT_<addr> externs
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

extern const hkQuadUint hkPackedVector3_exponentMask;
extern const hkQuadUint hkPackedVector8_3_rounding;
extern const hkQuadUint hkPackedVector3_8_offsetCst;
extern const hkQuadUint hkPackedVector8_3_roundingCorrectionCst_2;

static const hkUint32 hkPackedVector8_3_roundingCorrectionCst[4] = {0, 0, 0, 0x7f000000};

void hkPackedVector8_3::pack(const hkVector4d& vInD)
{
    hkVector4f vIn; hkVector4dUtil::convertVector(vInD, vIn);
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
    m_values.m_u8[0] = result.getU8<3>();
    m_values.m_u8[1] = result.getU8<7>();
    m_values.m_u8[2] = result.getU8<11>();
    m_values.m_u8[3] = (hkUint8)(maW >> 24);
}
