// Functions of Havok/cloth/cloth/classes/reflections/hclCapsuleShapeReflection in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];

// @f4 0x141df8610  Havok/cloth/cloth/collide/shape/capsule/hclCapsuleShape.inl:58
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclCapsuleShape_getClosestPoint4 {

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const hkVector4f hclShape_s_kEpsilon;

struct hclCapsuleShape : public hkReferencedObject
{
    hkInt32 m_type;
    hkVector4f m_start;
    hkVector4f m_end;
    hkVector4f m_dir;
    hkFloat32 m_radius;
    hkFloat32 m_capLenSqrdInv;

    // src: RTTI .?AVhclCapsuleShape@@
    void getClosestPoint4(
        const hkVector4f* const vIn,
        const hkVector4f& vInRadius,
        const hkUint16* const indices,
        hkVector4f* const closestPointsOut,
        hkVector4f* const normalsOut,
        hkVector4f& distancesOut) const;
};

void hclCapsuleShape::getClosestPoint4(
    const hkVector4f* const P,
    const hkVector4f& radii,
    const hkUint16* const particleIndices,
    hkVector4f* const pointOnSurface,
    hkVector4f* const normal,
    hkVector4f& signedDistance) const
{
    (void)radii;
    (void)particleIndices;

    hkVector4f params;
    params.load<4>(&m_radius);
    const hkSimdFloat32 radius = params.getComponent<0>();
    const hkSimdFloat32 capLenSqrdInv = params.getComponent<1>();

    const hkVector4f start = m_start;
    hkVector4f ab;
    ab.setSub(m_end, start);

    hkVector4f d0, d1, d2, d3;
    d0.setSub(P[0], start);
    d1.setSub(P[1], start);
    d2.setSub(P[2], start);
    d3.setSub(P[3], start);

    hkVector4f t;
    hkVector4fUtil::dot3_1vs4(ab, d0, d1, d2, d3, t);
    t.mul(capLenSqrdInv);
    t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
    t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f c0, c1, c2, c3;
    c0.setAddMul(start, ab, t.getComponent(0));
    c1.setAddMul(start, ab, t.getComponent(1));
    c2.setAddMul(start, ab, t.getComponent(2));
    c3.setAddMul(start, ab, t.getComponent(3));

    hkVector4f n0, n1, n2, n3;
    n0.setSub(P[0], c0);
    n1.setSub(P[1], c1);
    n2.setSub(P[2], c2);
    n3.setSub(P[3], c3);

    hkVector4f lenSq;
    hkVector4fUtil::dot3_4vs4(n0, n0, n1, n1, n2, n2, n3, n3, lenSq);
    lenSq.add(hclShape_s_kEpsilon);

    hkVector4f invLen;
    invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
    n0.mul(invLen.getComponent<0>());
    n1.mul(invLen.getComponent<1>());
    n2.mul(invLen.getComponent<2>());
    n3.mul(invLen.getComponent<3>());

    hkVector4f dist;
    dist.setMul(invLen, lenSq);
    hkVector4f radVec;
    radVec.setAll(radius);
    dist.sub(radVec);
    signedDistance = dist;

    pointOnSurface[0].setAddMul(c0, n0, radius);
    pointOnSurface[1].setAddMul(c1, n1, radius);
    pointOnSurface[2].setAddMul(c2, n2, radius);
    pointOnSurface[3].setAddMul(c3, n3, radius);

    normal[0] = n0;
    normal[1] = n1;
    normal[2] = n2;
    normal[3] = n3;
}
}   // namespace ns_hclCapsuleShape_getClosestPoint4
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141df8900  Havok/cloth/cloth/collide/shape/capsule/hclCapsuleShape.h:52
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const hkVector4f hclShape_s_kEpsilon;

struct hclCapsuleShape : public hkReferencedObject
{
    hkInt32 m_type;
    hkVector4f m_start;
    hkVector4f m_end;
    hkVector4f m_dir;
    hkFloat32 m_radius;
    hkFloat32 m_capLenSqrdInv;

    // src: RTTI .?AVhclCapsuleShape@@
    virtual void getClosestPoint4Virtual(
        const hkVector4f* const vIn,
        const hkVector4f& vInRadius,
        const hkUint16* const indices,
        hkVector4f* const closestPointsOut,
        hkVector4f* const normalsOut,
        hkVector4f& distancesOut) const;
};

void hclCapsuleShape::getClosestPoint4Virtual(
    const hkVector4f* const vIn,
    const hkVector4f& vInRadius,
    const hkUint16* const indices,
    hkVector4f* const closestPointsOut,
    hkVector4f* const normalsOut,
    hkVector4f& distancesOut) const
{
    (void)vInRadius;
    (void)indices;

    hkVector4f params;
    params.load<4>(&m_radius);
    const hkSimdFloat32 radius = params.getComponent<0>();
    const hkSimdFloat32 capLenSqrdInv = params.getComponent<1>();

    const hkVector4f start = m_start;
    hkVector4f ab;
    ab.setSub(m_end, start);

    hkVector4f d0, d1, d2, d3;
    d0.setSub(vIn[0], start);
    d1.setSub(vIn[1], start);
    d2.setSub(vIn[2], start);
    d3.setSub(vIn[3], start);

    hkVector4f t;
    hkVector4fUtil::dot3_1vs4(ab, d0, d1, d2, d3, t);
    t.mul(capLenSqrdInv);
    t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
    t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f c0, c1, c2, c3;
    c0.setAddMul(start, ab, t.getComponent(0));
    c1.setAddMul(start, ab, t.getComponent(1));
    c2.setAddMul(start, ab, t.getComponent(2));
    c3.setAddMul(start, ab, t.getComponent(3));

    hkVector4f n0, n1, n2, n3;
    n0.setSub(vIn[0], c0);
    n1.setSub(vIn[1], c1);
    n2.setSub(vIn[2], c2);
    n3.setSub(vIn[3], c3);

    hkVector4f lenSq;
    hkVector4fUtil::dot3_4vs4(n0, n0, n1, n1, n2, n2, n3, n3, lenSq);
    lenSq.add(hclShape_s_kEpsilon);

    hkVector4f invLen;
    invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
    n0.mul(invLen.getComponent<0>());
    n1.mul(invLen.getComponent<1>());
    n2.mul(invLen.getComponent<2>());
    n3.mul(invLen.getComponent<3>());

    hkVector4f dist;
    dist.setMul(invLen, lenSq);
    hkVector4f radVec;
    radVec.setAll(radius);
    dist.sub(radVec);
    distancesOut = dist;

    closestPointsOut[0].setAddMul(c0, n0, radius);
    closestPointsOut[1].setAddMul(c1, n1, radius);
    closestPointsOut[2].setAddMul(c2, n2, radius);
    closestPointsOut[3].setAddMul(c3, n3, radius);

    normalsOut[0] = n0;
    normalsOut[1] = n1;
    normalsOut[2] = n2;
    normalsOut[3] = n3;
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
