// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkModifier in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141edbe40  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.cpp:843
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NDEBUG")
#define NDEBUG
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019 0x141edbe40. Mathisto, edec9b8.
// Fit heights in a local frame with a three-parameter least-squares plane.
class hkbFootIkModifier
{
    bool computePlaneNormal(const hkVector4f points[], int numPoints,
                            const hkVector4f& up, hkVector4f& normal);
};

bool hkbFootIkModifier::computePlaneNormal(const hkVector4f points[], int numPoints,
                                          const hkVector4f& up, hkVector4f& normal)
{
    hkVector4f forward;
    forward.m_quad = hkVector4f::getZero().m_quad;
    int axis = 0;
    if (up(0) > up(1)) axis = 1;
    if (up(0) > up(2)) axis = 2;
    forward(axis) = 1.0f;

    hkVector4f right;
    right.setCross(forward, up);
    right.normalizeWithLength<3>();
    forward.setCross(up, right);
    forward.normalize<3>();

    float a, b, c;
    {
        float rx = 0.0f, ry = 0.0f, rz = 0.0f;
        hkMatrixfNm m(3, 3);
        m(2, 2) = float(numPoints);
        hkVector4f centroid = points[0];
        for (int i = 1; i < numPoints; ++i)
            centroid.add(points[i]);
        hkSimdFloat32 invCount;
        invCount.m_real = _mm_set1_ps(1.0f / float(numPoints));
        centroid.mul(invCount);

        for (int i = 0; i < numPoints; ++i)
        {
            hkVector4f d;
            d.setSub(points[i], centroid);
            const float x = d.dot<3>(forward).getReal();
            const float z = d.dot<3>(up).getReal();
            const float y = d.dot<3>(right).getReal();
            rx += z * x;
            ry += z * y;
            rz += z;
            m(0, 0) += x * x;
            m(0, 1) += y * x;
            m(0, 2) += x;
            m(1, 0) += y * x;
            m(1, 1) += y * y;
            m(1, 2) += y;
            m(2, 0) += x;
            m(2, 1) += y;
        }
        const hkResult r = m.invert();
        if (r == HK_FAILURE)
            return false;

        a = rx * m.getRealElements()[0] + ry * m.getRealElements()[4 * ptrdiff_t(m.getVectorStride()) + 0] + rz * m.getRealElements()[8 * ptrdiff_t(m.getVectorStride()) + 0];
        b = rx * m.getRealElements()[1] + ry * m.getRealElements()[4 * ptrdiff_t(m.getVectorStride()) + 1] + rz * m.getRealElements()[8 * ptrdiff_t(m.getVectorStride()) + 1];
        c = rx * m.getRealElements()[2] + ry * m.getRealElements()[4 * ptrdiff_t(m.getVectorStride()) + 2] + rz * m.getRealElements()[8 * ptrdiff_t(m.getVectorStride()) + 2];
    }

    const hkVector4f basisUp = up;
    hkSimdFloat32 h, hx, hy;
    h.m_real = _mm_set1_ps(c);
    hx.m_real = _mm_set1_ps(a + c);
    hkVector4f base;
    base.setMul(h, basisUp);
    forward.addMul(hx, basisUp);
    forward.sub(base);
    forward.normalize<3>();
    hy.m_real = _mm_set1_ps(b + c);
    hkVector4f second = right;
    second.addMul(hy, basisUp);
    second.sub(base);
    right = second;
    right.normalize<3>();
    normal.setCross(right, forward);
    normal.normalize<3>();
    if (up.dot<3>(normal).getReal() < 0.0f)
        normal.m_quad = _mm_mul_ps(_mm_set1_ps(-1.0f), normal.m_quad);
    return true;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NDEBUG")
