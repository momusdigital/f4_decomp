#include "f4_common.h"
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"

__forceinline unsigned int hkcdIntersectPointTriangle(const hkVector4f& point, const hkVector4f& vertexA,
                                                      const hkVector4f& vertexB, const hkVector4f& vertexC,
                                                      const hkVector4f& normal, const hkSimdFloat32& tolerance,
                                                      hkVector4f* __restrict barycentric)
{
    hkVector4f c;
    c.setSub(vertexC, point);
    const hkVector4f planeNormal = normal;
    hkVector4f a, b;
    a.setSub(vertexA, point);
    b.setSub(vertexB, point);

    hkVector4f crossC, crossA, crossB;
    hkVector4f cYzx, cZxy, aYzx, aZxy, bYzx, bZxy, normalYzx, normalZxy;
    cZxy.setPermutation<hkVectorPermutation::ZXYW>(c);
    cYzx.setPermutation<hkVectorPermutation::YZXW>(c);
    aYzx.setPermutation<hkVectorPermutation::YZXW>(a);

    normalZxy.setPermutation<hkVectorPermutation::ZXYW>(planeNormal);
    normalYzx.setPermutation<hkVectorPermutation::YZXW>(planeNormal);
    crossC.setMul(cYzx, normalZxy);
    crossA.setMul(aYzx, normalZxy);
    crossC.subMul(cZxy, normalYzx);
    aZxy.setPermutation<hkVectorPermutation::ZXYW>(a);
    crossA.subMul(aZxy, normalYzx);
    bZxy.setPermutation<hkVectorPermutation::ZXYW>(b);
    bYzx.setPermutation<hkVectorPermutation::YZXW>(b);
    crossB.setMul(bYzx, normalZxy);
    crossB.subMul(bZxy, normalYzx);

    hkVector4f weights;
    hkVector4fUtil::dot3_3vs3(crossC, b, crossA, c, crossB, a, weights);
    if (barycentric) {
        hkSimdFloat32 inverseSum;
        inverseSum.setReciprocal<HK_ACC_MID, HK_DIV_IGNORE>(weights.horizontalAdd<3>());
        barycentric->setMul(inverseSum, weights);
    }

    hkVector4f threshold;
    threshold.setAll(tolerance);
    return threshold.less(weights).allAreSet(hkVector4ComparisonMask::MASK_XYZ);
}

// src: PC_PDB_2019 0x14151baf0
unsigned int hkcdIntersectPointTriangle(const hkVector4f& point, const hkVector4f& vertexA,
                                        const hkVector4f& vertexB, const hkVector4f& vertexC,
                                        const hkSimdFloat32& tolerance, hkVector4f* __restrict barycentric)
{
    hkVector4f ab, ac, normal;
    ab.setSub(vertexB, vertexA);
    ac.setSub(vertexC, vertexA);
    normal.setCross(ab, ac);
    return hkcdIntersectPointTriangle(point, vertexA, vertexB, vertexC, normal, tolerance, barycentric);
}
