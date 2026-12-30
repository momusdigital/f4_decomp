#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aad360
void hkQuaterniond::setFromEulerAngles(hkSimdDouble64Parameter roll, hkSimdDouble64Parameter pitch, hkSimdDouble64Parameter yaw)
{
    const hkDouble64 halfRoll = roll.getReal() * 0.5;
    const hkDouble64 halfPitch = pitch.getReal() * 0.5;
    const hkDouble64 halfYaw = yaw.getReal() * 0.5;

    const hkDouble64 cr = hkMath::cos(halfRoll);
    const hkDouble64 sr = hkMath::sin(halfRoll);
    const hkDouble64 cp = hkMath::cos(halfPitch);
    const hkDouble64 sp = hkMath::sin(halfPitch);
    const hkDouble64 cy = hkMath::cos(halfYaw);
    const hkDouble64 sy = hkMath::sin(halfYaw);

    const hkDouble64 cc = cp * cr;
    const hkDouble64 sc = sp * cr;
    const hkDouble64 ss = sp * sr;
    const hkDouble64 cs = cp * sr;

    m_vec(0) = cc * sy + ss * cy;
    m_vec(1) = cs * cy + sc * sy;
    m_vec(2) = sc * cy - cs * sy;
    m_vec(3) = cc * cy - ss * sy;
}


