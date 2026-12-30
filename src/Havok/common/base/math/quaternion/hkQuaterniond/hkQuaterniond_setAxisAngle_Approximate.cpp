#include "f4_common.h"

// src: Shared double-vector constant table and sine approximation constants.
#define g_vectordConstants g_vectordConstants_2
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#include "hkPlanarPrelude.h"
#undef hkSse_D_fourOverPi
#undef hkSse_D_twoPi
#undef hkSse_D_pi
#undef g_vectordConstants

// src: PC_PDB_2019 0x141aad250
void hkQuaterniond::setAxisAngle_Approximate(const hkVector4d& axis, const hkSimdDouble64& angle)
{
    const hkSimdDouble64 halfAngle = angle * hkSimdDouble64::getConstant<HK_QUADREAL_INV_2>();
    hkSimdDouble64 sine;
    hkSimdDouble64 cosine;
    hkVector4UtilImpl<hkDouble64>::sinCosApproximation(halfAngle, sine, cosine);

    hkVector4d imaginary;
    imaginary.setMul(axis, sine);
    m_vec.setXYZ_W(imaginary, cosine);
}
