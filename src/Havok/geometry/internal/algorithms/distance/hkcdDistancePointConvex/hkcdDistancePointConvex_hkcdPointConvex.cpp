// src: Havok 2013.2 source, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.cpp:172
// src: PC_PDB_2019 0x14188ed70
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdDistancePointConvex
#include "hkPlanarPrelude.h"

extern "C" const hkQuadFloat32 g_zeroMax;
extern "C" const hkSimdFloat32 g_eps_addPlane;

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.h
class hkcdDistancePointConvex
{
private:
    static bool __cdecl _hkcdPointConvex(
        const hkVector4f& point,
        const hkVector4f* __restrict planes,
        int numPlanes,
        const hkSimdFloat32& maxDistanceSquared,
        int maxNumIterations,
        hkVector4f& pointOnSurface,
        hkVector4f& surfaceNormalOut,
        hkSimdFloat32& signedDistanceOut,
        int& numIterationsOut);
};

// src: Havok 2014 prebuilt hkcdInternal (projectPointOntoThreePlanes signature and setInverse call)
__forceinline void projectPointOntoThreePlanes(
    const hkVector4f& x,
    const hkVector4f& plane1,
    const hkVector4f& plane2,
    const hkVector4f& plane3,
    hkVector4f& lambdas,
    hkVector4f* __restrict resultOut)
{
    hkMatrix3f m;
    m.setCols(plane1, plane2, plane3);
    hkMatrix3f mInv;
    mInv.setInverse(m);
    hkVector4f rhs;
    rhs.set(plane1.getW(), plane2.getW(), plane3.getW(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhs.setNeg<4>(rhs);
    hkVector4f result;
    mInv.multiplyVector(rhs, result);

    hkVector4f diff;
    diff.setSub(x, result);
    mInv.multiplyVector(diff, lambdas);
    *resultOut = result;
}

// src: Havok 2013.2 source, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.cpp:42 (HK_FORCE_INLINE)
__forceinline void projectPointOntoTwoPlanes(
    const hkVector4f& x,
    const hkVector4f& plane1,
    const hkVector4f& plane2,
    hkVector4f& lambdas,
    hkVector4f* __restrict resultOut)
{
    hkVector4f plane3;
    plane3.setCross(plane1, plane2);

    hkVector4f r0;
    r0.setCross(plane2, plane3);
    hkVector4f r1;
    r1.setCross(plane3, plane1);

    const hkSimdFloat32 determinant = plane3.lengthSquared<3>();
    hkSimdFloat32 dinv;
    dinv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(determinant);
    hkMatrix3f mInvT;
    mInvT.getColumn<0>().setMul(dinv, r0);
    mInvT.getColumn<1>().setMul(dinv, r1);
    mInvT.getColumn<2>().setMul(dinv, plane3);

    hkMatrix3f mInv;
    mInv._setTranspose(mInvT);
    hkVector4f rhs;
    rhs.set(-plane1.getW(), -plane2.getW(), plane3.dot<3>(x), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f result;
    mInvT.multiplyVector(rhs, result);

    hkVector4f diff;
    diff.setSub(x, result);
    mInv.multiplyVector(diff, lambdas);
    *resultOut = result;
}

// src: Havok 2013.2 source, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.cpp:70 (HK_FORCE_INLINE)
__forceinline void findFurthestPlaneAndDistance(
    const hkVector4f& x0,
    const hkVector4f* __restrict planes,
    int numPlanes,
    hkVector4f& maxPlane,
    hkSimdFloat32& maxDist)
{
    hkVector4f x;
    x.setXYZ_W(x0, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    maxPlane.setZero();
    maxPlane.setW(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());

    const hkVector4f* __restrict plane = planes;
    for (int i = (numPlanes >> 2) - 1; i >= 0; --i)
    {
        hkVector4f dots;
        hkVector4Util::dot4_1vs4(x, plane[0], plane[1], plane[2], plane[3], dots);
        int ixMax = dots.getIndexOfMaxComponent<4>();
        const hkSimdFloat32 maxSignDist = dots.getComponent(ixMax);
        const hkSimdFloat32 mpW = maxPlane.getW();
        const hkVector4fComparison cmp = maxSignDist.greater(mpW);
        hkVector4f normalDist;
        normalDist.setXYZ_W(plane[ixMax], maxSignDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane += 4;
    }

    for (int i = (numPlanes & 3) - 1; i >= 0; --i)
    {
        const hkSimdFloat32 signDist = plane->dot<4>(x);
        const hkSimdFloat32 mpW = maxPlane.getW();
        const hkVector4fComparison cmp = signDist.greater(mpW);
        hkVector4f normalDist;
        normalDist.setXYZ_W(*plane, signDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane++;
    }

    maxDist = maxPlane.getW();
    hkSimdFloat32 d = maxPlane.dot<3>(x);
    maxPlane.setW(maxDist - d);
}

// src: Havok 2013.2 source, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.cpp:108 (HK_FORCE_INLINE)
__forceinline bool __cdecl dualGJK_iteration(
    const hkVector4f& x0,
    const hkVector4f* __restrict planes,
    int numPlanes,
    hkVector4f* __restrict activePlanesInOut,
    int& numActiveInOut,
    hkVector4f& lambdasOut,
    hkVector4f& xpOut)
{
    hkVector4f dots;
    hkVector4Util::dot4_1vs4(x0, activePlanesInOut[0], activePlanesInOut[1], activePlanesInOut[2], (const hkVector4f&)g_zeroMax, dots);

    switch (numActiveInOut)
    {
    case 1:
        xpOut.setSubMul(x0, activePlanesInOut[0], dots.getComponent<0>());
        lambdasOut.setSelect<hkVector4ComparisonMask::MASK_YZ>(
            hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>(),
            hkVector4f::getConstant<HK_QUADREAL_0>());
        break;
    case 2:
        projectPointOntoTwoPlanes(x0, activePlanesInOut[0], activePlanesInOut[1], lambdasOut, &xpOut);
        lambdasOut.setComponent<2>(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
        break;
    case 3:
        projectPointOntoThreePlanes(x0, activePlanesInOut[0], activePlanesInOut[1], activePlanesInOut[2], lambdasOut, &xpOut);
        break;
    default:
        break;
    }

    hkVector4f dists;
    dists.setSelect(lambdasOut.lessZero(), dots, hkVector4f::getConstant<HK_QUADREAL_MAX>());
    hkVector4f negDists;
    negDists.setNeg<4>(dists);
    int ixMin = negDists.getIndexOfMaxComponent<3>();
    hkVector4fComparison removeOne = dists.getComponent(ixMin).less(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    hkVector4f lambdas = lambdasOut;
    activePlanesInOut[ixMin].setSelect(removeOne, activePlanesInOut[numActiveInOut - 1], activePlanesInOut[ixMin]);
    lambdas.setComponent(ixMin, lambdasOut.getComponent(numActiveInOut - 1));
    activePlanesInOut[numActiveInOut - 1].setSelect(removeOne, (const hkVector4f&)g_zeroMax, activePlanesInOut[numActiveInOut - 1]);
    lambdas.setComponent(numActiveInOut - 1, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    lambdasOut.setSelect(removeOne, lambdas, lambdasOut);
    numActiveInOut -= (removeOne.getMask() & 1);

    hkSimdFloat32 maxDist;
    hkVector4f maxPlane;
    findFurthestPlaneAndDistance(xpOut, planes, numPlanes, maxPlane, maxDist);
    hkVector4fComparison addOne = maxDist.greater(g_eps_addPlane);
    hkVector4f negLambdas;
    negLambdas.setNeg<4>(lambdasOut);
    hkVector4f negRevLambdas;
    negRevLambdas.setPermutation<hkVectorPermutation::ZYXW>(negLambdas);
    int ix = 2 - negRevLambdas.getIndexOfMaxComponent<3>();
    activePlanesInOut[ix].setSelect(addOne, maxPlane, activePlanesInOut[ix]);
    numActiveInOut = numActiveInOut + ((addOne.getMask() & 1) & (numActiveInOut < 3));

    return !addOne.anyIsSet() && !removeOne.anyIsSet();
}

// src: Havok 2013.2 source, Geometry/Internal/Algorithms/Distance/hkcdDistancePointConvex.cpp:160 (HK_FORCE_INLINE)
__forceinline void __cdecl dualGJK_init(
    const hkVector4f& x,
    const hkVector4f* __restrict planes,
    int numPlanes,
    hkVector4f* __restrict activePlanesOut,
    int& numActiveOut,
    hkVector4f& lambdasOut,
    hkVector4f& x1Out)
{
    numActiveOut = 1;
    hkSimdFloat32 maxDist;
    findFurthestPlaneAndDistance(x, planes, numPlanes, activePlanesOut[0], maxDist);
    activePlanesOut[1] = (const hkVector4f&)g_zeroMax;
    activePlanesOut[2] = (const hkVector4f&)g_zeroMax;
    x1Out.setXYZ_W(x, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 0x14188ed70
bool __cdecl hkcdDistancePointConvex::_hkcdPointConvex(
    const hkVector4f& point,
    const hkVector4f* __restrict planes,
    int numPlanes,
    const hkSimdFloat32& maxDistanceSquared,
    int maxNumIterations,
    hkVector4f& pointOnSurface,
    hkVector4f& surfaceNormalOut,
    hkSimdFloat32& signedDistanceOut,
    int& numIterationsOut)
{
    int numActive;
    hkVector4f point1;
    hkVector4f activePlanes[3];
    hkVector4f lambdas;
    lambdas.setZero();
    dualGJK_init(point, planes, numPlanes, activePlanes, numActive, lambdas, point1);

    hkSimdFloat32 distance = activePlanes[0].dot<4>(point1);
    bool distanceTooBig = distance * distance > maxDistanceSquared && distance.isGreaterZero();

    hkVector4f xp;
    xp.setZero();
    numIterationsOut = 1;
    if (maxNumIterations <= 1 || distanceTooBig)
    {
        xp.setSubMul(point, activePlanes[0], distance);
    }
    else
    {
        for (numIterationsOut = 1; numIterationsOut <= maxNumIterations; numIterationsOut++)
        {
            bool done = dualGJK_iteration(point1, planes, numPlanes, activePlanes, numActive, lambdas, xp);
            distanceTooBig = point.distanceToSquared(xp) > maxDistanceSquared;
            if (done || distanceTooBig)
            {
                break;
            }
        }
    }

    pointOnSurface = xp;
    hkVector4f surfaceNormal;
    surfaceNormal.setSub(point, pointOnSurface);
    signedDistanceOut = surfaceNormal.normalizeWithLength<3>();
    surfaceNormalOut = surfaceNormal;
    // src: Havok 2013.2 source, hkcdDistancePointConvex.cpp:209 (dead store in 2014 after surfaceNormalOut = surfaceNormal; optimized out by cl)
    if (numIterationsOut <= 1 && activePlanes[0].dot4xyz1(point).isLessZero())
    {
        signedDistanceOut = -signedDistanceOut;
        surfaceNormal.setNeg<3>(surfaceNormal);
    }
    return !distanceTooBig;
}
