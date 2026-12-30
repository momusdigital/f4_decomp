#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169a360
void hkQuaternionf::setFromEulerAngles(hkSimdFloat32Parameter roll, hkSimdFloat32Parameter pitch, hkSimdFloat32Parameter yaw)
{
    const hkFloat32 halfRoll = roll.getReal() * 0.5f;
    const hkFloat32 halfPitch = pitch.getReal() * 0.5f;
    const hkFloat32 halfYaw = yaw.getReal() * 0.5f;

    const hkFloat32 cr = hkMath::cos(halfRoll);
    const hkFloat32 sr = hkMath::sin(halfRoll);
    const hkFloat32 cp = hkMath::cos(halfPitch);
    const hkFloat32 sp = hkMath::sin(halfPitch);
    const hkFloat32 cy = hkMath::cos(halfYaw);
    const hkFloat32 sy = hkMath::sin(halfYaw);

    const hkFloat32 cc = cp * cr;
    const hkFloat32 sc = sp * cr;
    const hkFloat32 ss = sp * sr;
    const hkFloat32 cs = cp * sr;

    m_vec(0) = cc * sy + ss * cy;
    m_vec(1) = cs * cy + sc * sy;
    m_vec(2) = sc * cy - cs * sy;
    m_vec(3) = cc * cy - ss * sy;
}
