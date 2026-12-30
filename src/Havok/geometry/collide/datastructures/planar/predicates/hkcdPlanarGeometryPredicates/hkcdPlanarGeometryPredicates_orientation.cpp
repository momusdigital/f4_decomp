#include "f4_common.h"

#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates
#include "hkPlanarPrelude.h"

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates::orientation(
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneA,
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneB,
    hkcdPlanarGeometryPrimitives::Plane const & ptPlaneC,
    hkcdPlanarGeometryPrimitives::Plane const & planeD)
{
    hkVector4dComparison det3LessZero, det3EqualZero;
    if (!hkcdPlanarGeometryPredicates::computeApproxDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero))
    {
        hkcdPlanarGeometryPredicates::computeExactDet3(ptPlaneA, ptPlaneB, ptPlaneC, det3LessZero, det3EqualZero);
    }

    hkVector4dComparison det4LessZero, det4EqualZero;
    if (!hkcdPlanarGeometryPredicates::computeApproxDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero))
    {
        hkcdPlanarGeometryPredicates::computeExactDet4(ptPlaneA, ptPlaneB, ptPlaneC, planeD, det4LessZero, det4EqualZero);
    }

    const int sign = hkcdPlanarGeometryPredicates::mulSigns(det3LessZero, det3EqualZero, det4LessZero, det4EqualZero);
    hkcdPlanarGeometryPredicates::Orientation retVal;
    if (sign < 0)
    {
        retVal = hkcdPlanarGeometryPredicates::BEHIND;
    }
    else if (sign > 0)
    {
        retVal = hkcdPlanarGeometryPredicates::IN_FRONT_OF;
    }
    else
    {
        retVal = hkcdPlanarGeometryPredicates::ON_PLANE;
    }
    return (hkcdPlanarGeometryPredicates::Orientation)(retVal | hkcdPlanarGeometryPredicates::CACHEABLE);
}
