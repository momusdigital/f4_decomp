#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169afc0
void hkQuaternionf::decomposeRestAxis(hkVector4fParameter axis,
    hkQuaternionf& restOut, hkSimdFloat32& angleOut) const
{
    restOut = *this;
    restOut.removeAxisComponent(axis);
    hkQuaternionf axisRot;
    axisRot.setInverseMul(restOut, *this);
    axisRot.normalize();
    const hkVector4f components = axisRot.m_vec;
    const hkSimdFloat32 a = axisRot.getAngleSr();
    const hkSimdFloat32 direction = axis.dot<3>(components) * components.getComponent<3>();
    angleOut.setFlipSign(a, direction);
}

