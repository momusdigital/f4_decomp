#define NDEBUG
#define NIPOINT4_SPECIAL_MEMBERS
// SDK rotation rows become matrix columns after negating the input angle.
#include "NiMatrix3.h"
#include <DirectXMath.h>

// src: PC_PDB_2019 0x1403db720
inline void NiMatrix3::MakeXRotation(float fAngle)
{
    const DirectX::XMMATRIX m = DirectX::XMMatrixRotationX(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, m.r[2]);
}

// src: PC_PDB_2019 0x140187f70
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    const DirectX::XMMATRIX m = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, m.r[2]);
}

// Q14: Retain the SDK XMVector3TransformNormal accumulation order.
static inline __m128 TransformColumn(__m128 xAxis, __m128 yAxis, __m128 zAxis, __m128 column)
{
    // Q14: Bind each broadcast by reference until its component is multiplied.
    const __m128& x = DirectX::XMVectorSplatX(column);
    const __m128& y = DirectX::XMVectorSplatY(column);
    const __m128& z = DirectX::XMVectorSplatZ(column);
    const __m128 xy = DirectX::XMVectorMultiplyAdd(y, yAxis, DirectX::XMVectorMultiply(x, xAxis));
    return DirectX::XMVectorMultiplyAdd(z, zAxis, xy);
}

// Compose the Z and X rotations by applying the left basis to each right column.
static inline NiMatrix3 ComposeRotations(const NiMatrix3& left, const NiMatrix3& right)
{
    const __m128 axis0 = _mm_load_ps(left.m_pEntry[0].m_pt);
    const __m128 axis1 = _mm_load_ps(left.m_pEntry[1].m_pt);
    const __m128 axis2 = _mm_load_ps(left.m_pEntry[2].m_pt);
    const __m128 right0 = _mm_load_ps(right.m_pEntry[0].m_pt);
    const __m128 right1 = _mm_load_ps(right.m_pEntry[1].m_pt);
    const __m128 right2 = _mm_load_ps(right.m_pEntry[2].m_pt);
    // Q14: Keep all three transformed columns alive until the result is assembled.
    const __m128& c0 = TransformColumn(axis0, axis1, axis2, right0);
    const __m128& c1 = TransformColumn(axis0, axis1, axis2, right1);
    const __m128& c2 = TransformColumn(axis0, axis1, axis2, right2);
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[0].m_pt, c0);
    _mm_store_ps(result.m_pEntry[1].m_pt, c1);
    _mm_store_ps(result.m_pEntry[2].m_pt, c2);
    return result;
}

namespace MovementUtils
{
// src: PC_PDB_2019 0x1424e9d80
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation)
{
    if (afYAngle == 0.0f)
    {
        if (afXAngle == 0.0f)
        {
            arOutRotation.MakeZRotation(afZAngle);
            return;
        }

        NiMatrix3 kZRotation;
        kZRotation.MakeZRotation(afZAngle);
        NiMatrix3 kXRotation;
        kXRotation.MakeXRotation(afXAngle);
        arOutRotation = ComposeRotations(kZRotation, kXRotation);
    }
    else
    {
        arOutRotation.FromEulerAnglesZXY(afZAngle, afXAngle, afYAngle);
    }
}
}
