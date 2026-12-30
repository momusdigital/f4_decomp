#include "f4_common.h"

#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#undef hkSse_floatTwo
#undef g_vectordConstants

// src: PC_PDB_2019 0x141ab1330
void hkMatrix3d::invertSymmetric()
{
    hkVector4d cofactor0;
    cofactor0.setCross(m_col1, m_col2);
    hkVector4d cofactor1;
    cofactor1.setCross(m_col2, m_col0);
    hkVector4d cofactor2;
    cofactor2.setCross(m_col0, m_col1);

    const hkSimdDouble64 epsilon = hkSimdDouble64::getConstant<HK_QUADREAL_EPS>();
    const hkSimdDouble64 tolerance = epsilon * epsilon * epsilon;
    const hkSimdDouble64 determinant = m_col0.dot<3>(cofactor0);
    const hkVector4dComparison invertible = determinant.greater(tolerance);

    hkSimdDouble64 denominator;
    denominator.setSelect(invertible, determinant, hkSimdDouble64::getConstant<HK_QUADREAL_1>());
    hkSimdDouble64 inverseDeterminant;
    inverseDeterminant.setReciprocal(denominator);
    inverseDeterminant.zeroIfFalse(invertible);

    m_col0.setMul(cofactor0, inverseDeterminant);
    m_col1.setMul(cofactor1, inverseDeterminant);
    m_col2.setMul(cofactor2, inverseDeterminant);
}