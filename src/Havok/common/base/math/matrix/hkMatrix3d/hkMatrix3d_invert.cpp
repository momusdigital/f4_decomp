// Havok's shared SIMD constant containing four copies of 2.0f.
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#undef hkSse_floatTwo

// src: PC_PDB_2019 0x141ab0d60
hkResult hkMatrix3d::invert(hkDouble64 epsilon)
{
    hkVector4d cofactor0;
    hkVector4d cofactor1;
    hkVector4d cofactor2;
    cofactor0.setCross(m_col1, m_col2);
    cofactor1.setCross(m_col2, m_col0);
    cofactor2.setCross(m_col0, m_col1);

    const hkSimdDouble64 determinant = m_col0.dot<3>(cofactor0);
    const hkSimdDouble64 tolerance = hkSimdDouble64::fromFloat(epsilon);
    hkSimdDouble64 absoluteDeterminant;
    absoluteDeterminant.setAbs(determinant);
    if (absoluteDeterminant.isGreater(tolerance * tolerance * tolerance)) {
        hkSimdDouble64 inverseDeterminant;
        inverseDeterminant.setReciprocal(determinant);
        m_col0.setMul(cofactor0, inverseDeterminant);
        m_col1.setMul(cofactor1, inverseDeterminant);
        m_col2.setMul(cofactor2, inverseDeterminant);

        const hkSingleDouble64 zero = _mm_setzero_pd();
        const hkSingleDouble64 column1XY = m_col1.m_quad.xy;
        m_col1.m_quad.xy = _mm_unpackhi_pd(m_col0.m_quad.xy, m_col1.m_quad.xy);
        m_col0.m_quad.xy = _mm_unpacklo_pd(m_col0.m_quad.xy, column1XY);
        m_col2.m_quad.zw = _mm_unpacklo_pd(m_col2.m_quad.zw, zero);
        const hkSingleDouble64 column0ZW = m_col0.m_quad.zw;
        const hkSingleDouble64 column1ZW = m_col1.m_quad.zw;
        m_col0.m_quad.zw = _mm_unpacklo_pd(m_col2.m_quad.xy, zero);
        m_col1.m_quad.zw = _mm_unpackhi_pd(m_col2.m_quad.xy, zero);
        m_col2.m_quad.xy = _mm_unpacklo_pd(column0ZW, column1ZW);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
