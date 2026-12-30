// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriver in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141728380  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:1078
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

// src: PC_PDB_2019 0x141728380; adapted from the verified hkbFootIkModifier sibling by Mathisto.
// Fit heights in a local frame with a three-parameter least-squares plane.
class hkbFootIkDriver
{
    void calcCentroid(const hkVector4f points[], int numPoints, hkVector4f& centroid);
    bool computePlaneNormal(const hkVector4f points[], int numPoints,
                            const hkVector4f& up, hkVector4f& normal);
};

// @f4-second-body 0x141728c20
void hkbFootIkDriver::calcCentroid(const hkVector4f points[], int numPoints,
                                   hkVector4f& centroid)
{
    centroid = points[0];
    for (int i = 1; i < numPoints; ++i)
        centroid.setAdd(points[i], centroid);
    const float inverseCount = 1.0f / static_cast<float>(numPoints);
    hkSimdFloat32 factor;
    factor.m_real = _mm_set1_ps(inverseCount);
    centroid.mul(factor);
}

bool hkbFootIkDriver::computePlaneNormal(const hkVector4f points[], int numPoints,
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
        hkVector4f centroid;
        calcCentroid(points, numPoints, centroid);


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

        a = ry * m.getVectors()[m.getVectorStride()](0)
          + rx * m.getVectors()[0](0)
          + rz * m.getVectors()[2 * m.getVectorStride()](0);
        b = ry * m.getVectors()[m.getVectorStride()](1)
          + rx * m.getVectors()[0](1)
          + rz * m.getVectors()[2 * m.getVectorStride()](1);
        c = ry * m.getVectors()[m.getVectorStride()](2)
          + rx * m.getVectors()[0](2)
          + rz * m.getVectors()[2 * m.getVectorStride()](2);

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
