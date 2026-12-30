#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169c720
void hkMatrix3f::setInverse(const hkMatrix3f& src)
{
    const hkVector4f c0 = src.getColumn<0>();
    const hkVector4f c1 = src.getColumn<1>();
    const hkVector4f c2 = src.getColumn<2>();

    hkVector4f r0, r1, r2;
    r0.setCross(c1, c2);
    r1.setCross(c2, c0);
    r2.setCross(c0, c1);

    const hkSimdFloat32 determinant = c0.dot<3>(r0);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(determinant);

    {
        // Transpose the cofactor rows before scaling the inverse columns.
        const hkQuadFloat32 lowPairs = _mm_unpacklo_ps(r0.m_quad, r1.m_quad);
        const hkQuadFloat32 thirdRow = _mm_shuffle_ps(_mm_unpackhi_ps(r0.m_quad, r1.m_quad), r2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        r0.m_quad = _mm_movelh_ps(lowPairs, r2.m_quad);
        r1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(r0.m_quad, lowPairs), r2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        r2.m_quad = thirdRow;
    }
    r0.mul(scale);
    r1.mul(scale);
    r2.mul(scale);
    setCols(r0, r1, r2);
}
