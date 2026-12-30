// src: PC_PDB_2019 0x141f13e00
#include "hkPlanarPrelude.h"

static __forceinline hkcdPlanarGeometryPredicates::Orientation orientation12_impl(
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneA,
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneB,
    hkcdPlanarGeometryPredicates::PlaneParam ptPlaneC,
    hkcdPlanarGeometryPredicates::PlaneParam planeD,
    hkIntVectorParameter planeIds,
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* orientationCache)
{
    typedef hkcdPlanarGeometryPredicates P;
    P::Orientation retVal;
    hkVector4dComparison det3LessZero, det3EqualZero;
    if (!P::computeApproxDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero))
    {
        P::computeExactDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero);
    }

    hkVector4dComparison det4LessZero, det4EqualZero;
    if (!P::computeApproxDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero))
    {
        if (orientationCache)
        {
            const int shift = 32 - hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT;
            hkIntVector v;
            {
                v.setShiftLeft32(planeIds, shift);
                v.setShiftRight32(v, shift);
                v.setSelect<hkVector4ComparisonMask::MASK_XYZ>(v, planeIds);
                v.setSortS32<3, HK_SORT_ASCENDING>(v);
            }

            hkIntVector vCache;
            vCache.setMul(v, orientationCache->m_mul);
            const hkUint32 idx = vCache.horizontalXorS32<4>() & ((1 << 12) - 1);
            vCache = orientationCache->m_data[idx];

            retVal = (P::Orientation)(vCache.getComponent<3>() & 0x7);
            vCache.setShiftRight32(vCache, shift - 1);
            if (vCache.compareEqualS32(v).allAreSet())
            {
                return retVal;
            }

            P::computeExactDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero);

            const int sign = P::mulSigns(det3LessZero, det3EqualZero, det4LessZero, det4EqualZero);
            retVal = (sign < 0) ? P::BEHIND : ((sign > 0) ? P::IN_FRONT_OF : P::ON_PLANE);

            vCache.setShiftLeft32(v, shift - 1);
            vCache.setComponent<3>(vCache.getComponent<3>() | retVal);
            orientationCache->m_data[idx] = vCache;

            return retVal;
        }
        else
        {
            P::computeExactDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero);
        }
    }

    const int sign = P::mulSigns(det3LessZero, det3EqualZero, det4LessZero, det4EqualZero);
    retVal = (sign < 0) ? P::BEHIND : ((sign > 0) ? P::IN_FRONT_OF : P::ON_PLANE);

    return retVal;
}

template <>
hkcdPlanarGeometryPredicates::Orientation __cdecl hkcdPlanarGeometryPredicates::orientation<12>(
    PlaneParam ptPlaneA,
    PlaneParam ptPlaneB,
    PlaneParam ptPlaneC,
    PlaneParam planeD,
    hkIntVectorParameter planeIds,
    OrientationCacheBase<12>* orientationCache)
{
    return orientation12_impl(ptPlaneA, ptPlaneB, ptPlaneC, planeD, planeIds, orientationCache);
}
