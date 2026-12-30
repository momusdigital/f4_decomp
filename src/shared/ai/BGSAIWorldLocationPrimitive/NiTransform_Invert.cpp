#include "f4_common.h"
#include "NiTransform.h"
#include <DirectXMath.h>

// src: PC_PDB_2019 0x14000ae10
void NiTransform::Invert(NiTransform& arDest) const
{
    using namespace DirectX;

    XMMATRIX mRotation(
        _mm_load_ps(m_Rotate.m_pEntry[0].m_pt),
        _mm_load_ps(m_Rotate.m_pEntry[1].m_pt),
        _mm_load_ps(m_Rotate.m_pEntry[2].m_pt),
        g_XMIdentityR3.v);
    XMMATRIX mInverseRotation;

    // Q14: DirectX::XMMatrixTranspose expanded so the translation/scale load sits before the last
    // row-pair shuffle and the 4th transposed row is written, matching register coloring (xmm1-xmm3).
    XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTranslateScale = _mm_load_ps(&m_Translate.x);
    XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

    mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

    XMVECTOR vRotatedTranslate =
        XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
        XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
        XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}
