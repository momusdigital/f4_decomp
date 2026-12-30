// Functions of Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaSignedQuaternion.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkaSignedQuaternion[16 * 4]; }

// @f4 0x141fbf210  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:327
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
// this unit's copies of the comparison tables (hkaSignedQuaternion.obj)
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2


// src: PC_PDB_2019 0x141fbf210
void hkaSignedQuaternion::packSignedQuaternion40(const hkQuaternionf* in, hkUint8* out)
{
    const int largest = in->m_vec.getIndexOfMaxAbsComponent<4>();

    hkVector4f scaled;
    scaled.setMul(in->m_vec, hkSimdFloat32::fromFloat(hkFloat32(2047.0 * 1.4142135623730950488)));

    hkIntVector intQuat;
    intQuat.setConvertF32toS32(scaled);
    hkIntVector offset;
    offset.setAll(2047);
    intQuat.setAddS32(intQuat, offset);
    intQuat.setConvertSaturateS32ToS16(intQuat, intQuat);

    hkInt16 quantized[3];
    int j = 0;
    for (int i = 0; i < 3; i++, j++)
    {
        j += (j == largest);
        quantized[i] = intQuat.m_quad.m128i_i16[j];
    }

    const int negative = in->m_vec.getComponent(largest).isLessZero() ? 1 : 0;

    out[0] = hkUint8(quantized[0]);
    out[1] = hkUint8((quantized[0] >> 8) | (quantized[1] << 4));
    out[2] = hkUint8(quantized[1] >> 4);
    out[3] = hkUint8(quantized[2]);
    out[4] = hkUint8((((negative << 2) | largest) << 4) | (quantized[2] >> 8));
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")

// @f4 0x141fbf380  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:397
#pragma push_macro("HK_MASKTOCMP_F")
// this unit's copies of the comparison tables (hkaSignedQuaternion.obj)
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion


// src: PC_PDB_2019 0x141fbf380
void hkaSignedQuaternion::packSignedQuaternion48(const hkQuaternionf* in, hkUint8* out8)
{
    hkInt16* out = reinterpret_cast<hkInt16*>(out8);

    const int largest = in->m_vec.getIndexOfMaxAbsComponent<4>();

    hkVector4f scaled;
    scaled.setMul(in->m_vec, hkSimdFloat32::fromFloat(hkFloat32(16383.0 * 1.4142135623730950488)));

    hkIntVector intQuat;
    intQuat.setConvertF32toS32(scaled);
    hkIntVector offset;
    offset.setAll(16383);
    intQuat.setAddS32(intQuat, offset);
    intQuat.setConvertSaturateS32ToS16(intQuat, intQuat);

    hkUint16 quantized[3];
    int j = 0;
    for (int i = 0; i < 3; i++, j++)
    {
        j += (j == largest);
        quantized[i] = intQuat.m_quad.m128i_u16[j];
    }

    const int negative = in->m_vec.getComponent(largest).isLessZero() ? 1 : 0;

    out[0] = hkInt16(((largest & 1) << 15) | quantized[0]);
    out[1] = hkInt16(((largest >> 1) << 15) | quantized[1]);
    out[2] = hkInt16((negative << 15) | quantized[2]);
}
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141fbf6d0  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:606
#pragma push_macro("HK_MASKTOCMP_F")
// The float comparison mask table (hkVector4fComparison_maskToComparison) is 16-byte aligned.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion



// src: PC_PDB_2019 0x141fbf6d0
// Layout of the 32 bits: bits 0-17 pack the two angles, bits 18-27 the real part, bits 28-31 the component signs.
void hkaSignedQuaternion::unpackSignedQuaternion32(const hkUint8* in8, hkQuaternionf* out)
{
    const hkSimdReal wScale = hkSimdReal::fromFloat(1.0f / 1023.0f);
    const hkUint32 packed = *reinterpret_cast<const hkUint32*>(in8);
    const hkInt32 wBits = (packed >> 18) & 0x3ff;
    const hkInt32 angleBits = packed & 0x3ffff;

    hkSimdReal wIn; wIn.setFromInt32(wBits);
    const hkSimdReal w = hkSimdReal::getConstant<HK_QUADREAL_1>() - (wIn * wScale) * (wIn * wScale);

    hkSimdReal root; root.setFromInt32(angleBits);
    root = root.sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkInt32 thetaBits; root.storeSaturateInt32(&thetaBits);
    const hkInt32 phiBits = angleBits - thetaBits * thetaBits;

    hkSimdReal thetaIn; thetaIn.setFromInt32(thetaBits);
    const hkSimdReal theta = hkSimdReal::fromFloat(1.0f / 511.0f) * thetaIn * hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>();
    hkSimdReal invTwoTheta; invTwoTheta.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_MAX>(thetaIn + thetaIn);
    hkSimdReal phiIn; phiIn.setFromInt32(phiBits);
    hkSimdReal phi = phiIn * invTwoTheta * hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>();
    phi.zeroIfTrue(invTwoTheta.equalZero());

    hkVector4f angles; angles.set(theta, theta, phi, phi);
    hkVector4f sinCos; hkVector4UtilImpl<hkFloat32>::sinCos(angles, sinCos);

    hkVector4f q;
    q.set(sinCos.getComponent<3>() * sinCos.getComponent<0>(), sinCos.getComponent<2>() * sinCos.getComponent<0>(),
          sinCos.getComponent<1>(), hkSimdReal::getConstant<HK_QUADREAL_1>());
    const hkSimdReal axisLength = (hkSimdReal::getConstant<HK_QUADREAL_1>() - w * w).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    q.mul(axisLength);
    q.setComponent<3>(w);

    const hkInt32 signBits = packed >> 28;
    hkVector4fComparison signs; signs.set(static_cast<hkVector4ComparisonMask::Mask>(signBits));
    out->m_vec.setFlipSign(q, signs);
}
#pragma pop_macro("HK_MASKTOCMP_F")
