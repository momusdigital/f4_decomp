#include "f4_common.h"
#include "NiTransform.h"
#include <DirectXMath.h>

using namespace DirectX;

// One row of a matrix product: axis.x * row0 + axis.y * row1 + axis.z * row2, added as (Y + X) + Z.
static inline XMVECTOR RotateAxis(const XMVECTOR& axis, const XMVECTOR& row0, const XMVECTOR& row1, const XMVECTOR& row2)
{
    const XMVECTOR xPart = XMVectorSplatX(axis);
    const XMVECTOR yPart = XMVectorSplatY(axis);
    const XMVECTOR zPart = XMVectorSplatZ(axis);
    return XMVectorAdd(XMVectorMultiply(zPart, row2), XMVectorAdd(XMVectorMultiply(yPart, row1), XMVectorMultiply(xPart, row0)));
}

// src: PC_PDB_2019 0x1401a0d00
NiTransform NiTransform::operator*(const NiTransform& arxform) const
{
    NiTransform result;
    NiMatrix3 rotation;

    const XMVECTOR lhs0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR lhs1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR lhs2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR rhs0 = _mm_load_ps(arxform.m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR rhs1 = _mm_load_ps(arxform.m_Rotate.m_pEntry[1].m_pt);
    // Q14: the translate+scale read (lane 3 holds m_fScale) is declared here, after the first two rows of arxform:
    // its place in the statement order decides the xmm3/xmm4/xmm5 assignment of the translate chain.
    const XMVECTOR lhs3 = _mm_load_ps(&m_Translate.x);

    _mm_store_ps(rotation.m_pEntry[0].m_pt, RotateAxis(rhs0, lhs0, lhs1, lhs2));
    // Q14: the third row of arxform is read between the first and the second product.
    const XMVECTOR rhs2 = _mm_load_ps(arxform.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(rotation.m_pEntry[1].m_pt, RotateAxis(rhs1, lhs0, lhs1, lhs2));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, RotateAxis(rhs2, lhs0, lhs1, lhs2));

    // Translation: rotate arxform's translate (its scale rides along in lane 3), scale by our scale, add our translate.
    const XMVECTOR rhs3 = _mm_load_ps(&arxform.m_Translate.x);
    const XMVECTOR xyz = RotateAxis(rhs3, lhs0, lhs1, lhs2);
    const XMVECTOR rotatedXYZ = _mm_and_ps(xyz, g_XMMask3.v);
    const XMVECTOR localScale = _mm_and_ps(rhs3, g_XMMaskW.v);
    const XMVECTOR translated = _mm_or_ps(rotatedXYZ, localScale);
    const XMVECTOR offset = _mm_and_ps(lhs3, g_XMMask3.v);
    const XMVECTOR scale = XMVectorSplatW(lhs3);
    const XMVECTOR combined = XMVectorMultiplyAdd(translated, scale, offset);

    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, *reinterpret_cast<const __m128*>(rotation.m_pEntry[0].m_pt));
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, *reinterpret_cast<const __m128*>(rotation.m_pEntry[1].m_pt));
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, *reinterpret_cast<const __m128*>(rotation.m_pEntry[2].m_pt));
    // Q14: the default scale of the new transform; the 16-byte store that follows writes translate and scale
    // (lane 3: our scale * arxform's scale) in one go, so this store is the same dead one the default constructor leaves.
    result.m_fScale = 1.0f;
    _mm_store_ps(&result.m_Translate.x, combined);
    return result;
}
