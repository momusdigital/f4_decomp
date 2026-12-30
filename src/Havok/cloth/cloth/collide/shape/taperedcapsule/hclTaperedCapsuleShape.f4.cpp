// Functions of Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141f8ef90  Havok/cloth/cloth/collide/shape/taperedcapsule/hclTaperedCapsuleShape.cpp:75
namespace ns_hclTaperedCapsuleShape_createTransformedShape {
// src: PC_PDB_2019 0x141f8ef90
// hclTaperedCapsuleShape::createTransformedShape


class hkRotationf
{
public:
    hkVector4f m_col[3];
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

namespace hclShape { struct hclShapeBufferStorage { char m_storage[512]; }; };
typedef hclShape::hclShapeBufferStorage hclShapeBufferStorage;

class hclTaperedCapsuleShape
{
public:
    char m_base[32];
    hkVector4f m_small;
    hkVector4f m_big;
    hkVector4f m_coneApex;
    hkVector4f m_coneAxis;
    hkVector4f m_lVec;
    hkVector4f m_dVec;
    hkVector4f m_tanThetaVecNeg;
    float m_smallRadius;
    float m_bigRadius;
    float m_l;
    float m_d;
    float m_cosTheta;
    float m_sinTheta;
    float m_tanTheta;
    float m_tanThetaSqr;

    hclTaperedCapsuleShape(hkVector4f const&, hkVector4f const&, float, float);
    hclTaperedCapsuleShape* createTransformedShape(hkTransformf const&, hclShapeBufferStorage&) const;
};

static __forceinline hkVector4f transformVector(hkVector4f const& v, hkTransformf const& t)
{
    __m128 bx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 by = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 bz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    __m128 p0 = _mm_mul_ps(bx, t.m_rotation.m_col[0].m_quad);
    __m128 p1 = _mm_mul_ps(by, t.m_rotation.m_col[1].m_quad);
    __m128 p2 = _mm_mul_ps(bz, t.m_rotation.m_col[2].m_quad);
    hkVector4f out;
    out.m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(p0, p1), p2), t.m_translation.m_quad);
    return out;
}

hclTaperedCapsuleShape* hclTaperedCapsuleShape::createTransformedShape(
    hkTransformf const& transform, hclShapeBufferStorage& buffer) const
{
    hkVector4f smallCtr = transformVector(m_small, transform);
    hkVector4f bigCtr = transformVector(m_big, transform);
    hclTaperedCapsuleShape* result = 0;
    if (&buffer != 0)
        result = new (&buffer) hclTaperedCapsuleShape(smallCtr, bigCtr, m_smallRadius, m_bigRadius);
    return result;
}
}   // namespace ns_hclTaperedCapsuleShape_createTransformedShape
