// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkcdRay.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpHeightFieldShape[16 * 4];

// @f4 0x1414f5d30  Havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.inl:230
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


namespace hkAabbUtil
{
    void calcAabb(const hkTransform& localToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* __restrict fractionInOut)
{
    hkVector4 dNearTemp;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;
    dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;
    dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;
    dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdReal::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);

    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;   // 0x0
        int m_level;     // 0x20
        int m_x;         // 0x24
        int m_z;         // 0x28
        float m_minSquaredDist; // 0x2c
    };

    static inline void sortByX(hkVector4* A, hkVector4* B)
    {
        hkVector4 oldA = *A;
        hkVector4 oldB = *B;
        hkVector4Comparison aLess = oldA.getComponent<0>().less(oldB.getComponent<0>());
        A->setSelect(aLess, oldB, oldA);
        B->setSelect(aLess, oldA, oldB);
    }

    template <int kNumLevels>
    void descendQuadTreeWithExtendedRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb,
                                        const hkVector4& minY, const hkVector4& maxY, int x, int z, int nextlevel,
                                        const hkcdRay& ray, const hkVector4& rayHalfExtent,
                                        hkSimdRealParameter earlyOutHitFraction, const hkVector4& intToFloatScale,
                                        const hkTransform& heightfieldToWorld);

    // src: PDB 1.10.155 0x1414f5d30
    template <>
    void descendQuadTreeWithExtendedRay<1>(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb,
                                           const hkVector4& minY, const hkVector4& maxY, int x, int z, int nextlevel,
                                           const hkcdRay& ray, const hkVector4& rayHalfExtent,
                                           hkSimdRealParameter earlyOutHitFraction, const hkVector4& intToFloatScale,
                                           const hkTransform& heightfieldToWorld)
    {
        (*stackSize)--;

        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 center;
        aabb.getCenter(center);

        hkAabb subAabb[4];
        hkVector4 fractions[4];
        for (int i = 0; i < 4; i++)
        {
            subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
            subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
            subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
            subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb expAabb;
            expAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
            expAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);

            hkAabb aabbWs;
            hkAabbUtil::calcAabb(heightfieldToWorld, expAabb, aabbWs);
            aabbWs.m_max.add(rayHalfExtent);
            aabbWs.m_min.sub(rayHalfExtent);

            hkSimdReal fraction = earlyOutHitFraction;
            hkBool32 hit = hkcdIntersectRayAabb(ray, aabbWs, &fraction);
            fractions[i].setAll(fraction);
            fractions[i].setInt24W(hit ? i : 8);
        }

        sortByX(&fractions[0], &fractions[2]);
        sortByX(&fractions[1], &fractions[3]);
        sortByX(&fractions[0], &fractions[1]);
        sortByX(&fractions[2], &fractions[3]);
        sortByX(&fractions[1], &fractions[2]);

        for (int i = 0; i < 4; i++)
        {
            int index = fractions[i].getInt16W();
            if (index < 4)
            {
                QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
                newElement.m_level = nextlevel;
                newElement.m_x = x * 2 + (((index + 1) >> 1) & 1);
                newElement.m_z = z * 2 + ((index >> 1) & 1);
                newElement.m_aabb = subAabb[index];
            }
        }
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
