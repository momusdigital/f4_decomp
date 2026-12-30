// src: PC_PDB_2019 0x141908560 (hknpCollision2DFastProcessUtil::collide, type layouts and inlined functions)
// src: Havok 2014.1.0 SDK (hkcdGskData.h, hkMonitorStream.h and hkMonitorStream.inl)

#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS   // src: Havok 2014.1.0 SDK (no hkQuaternionf/hkMatrix3f/hkTransformf constructors under HK_DISABLE_MATH_CONSTRUCTORS)
#endif
// src: PC_PDB_2019 (unit defines of hknpCollision2DFastProcessUtil.obj; float mask table of this unit as in the verified 0x141910ba0)
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCollision2DFastProcessUtil   // hkVector4fComparison_maskToComparison
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

#include "hknpCollisionTypes.h"

// src: PC_PDB_2019 (hknpcollision2dfastprocessutil.inl, hknpfullmanifoldutil.inl): inlined helper bodies
//   0x141910db0  setupManifoldAndCvxManifoldCache
//   0x141911190  hknpCollision2DFastProcessUtil_faceFaceIntersect
//   0x141913b40  hknpFullManifoldUtil::faceFaceIntersect_2D
//   0x141914210  hknpFullManifoldUtil::faceFaceIntersect_2D_4

// src: PC_PDB_2019 (hknpMotionUtil, hknpmotionutil.inl:30-53, 0x141912fa0, 0x1414b87f0)
struct hknpMotionUtil
{
    static __forceinline int calcAngleAndConvertToAngularTIM(const hkVector4f& a, const hkVector4f& b);
    static __forceinline void convertDistanceToLinearTIM(const hknpSolverInfo& solverInfo,
        const hkSimdFloat32& deltaDist, hkUint16& linearTimOut);
};

// src: PC_PDB_2019 (hknpCvxCollisionProcessHelper, hknpcvxcollisionprocesshelper.inl:23-35, 0x141912e90)
struct hknpCvxCollisionProcessHelper
{
    static __forceinline int calcAngTimPair(const int minAngleA, const hkVector4f& planeAinA,
        const hkVector4f& normalAinA, const int minAngleB, const hkVector4f& planeBinB, const hkVector4f& normalBinB);
};

// src: PC_PDB_2019 (hknpcollision2dfastprocessutil.inl:204, 0x141910b70)
static __forceinline int hknpCollision2DFastProcessUtil_calcAttachedPointIndex(int b, int numVerticesB4,
    int numVerticesB)
{
    if (b >= numVerticesB4)
    {
        b = b - numVerticesB4 + 1;
        return (b < numVerticesB) ? b : 0;
    }
    else
    {
        if (b > 0)
        {
            return (b - 1) + numVerticesB4;
        }
        else
        {
            return numVerticesB - 1 + numVerticesB4;
        }
    }
}

extern const hkVector4f hknpFullManifoldUtil_onePlusEpsilon;   // hknpFullManifoldUtil_onePlusEpsilon: upper clamp of the entry fractions
extern const hkVector4f hknpFullManifoldUtil_minusEpsilon;   // hknpFullManifoldUtil_minusEpsilon: lower clamp of the exit fractions
extern const hkVector4f hknpFullManifoldUtil_QuadRealEdgeDistance;   // hknpFullManifoldUtil::QuadRealEdgeDistance

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:183-197, computeMinMax, 0x1419134d0)
static __forceinline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB,
    const hk4xVector2f& edgeDirectionsA4,
    const hk4xVector2f& edgeDirectionsB4, const hk4xVector2f& edgeDirectionsB4normalized,
    hkVector4f& mins, hkVector4f& maxs, hkVector4f& distAToB)
{
    hk4xVector2f diff;
    diff.setSub(vertsB, vertsA);
    hkVector4f distBToA;
    hk4xVector2f::dotPerpendicular(diff, edgeDirectionsA4, distBToA);
    hk4xVector2f::dotPerpendicular(diff, edgeDirectionsB4normalized, distAToB);
    hkVector4f denom;
    hk4xVector2f::dotPerpendicular(edgeDirectionsA4, edgeDirectionsB4, denom);

    const hkVector4fComparison isZero = denom.equalZero();

    hkVector4f denomInv;
    denomInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(denom);
    denomInv.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), denomInv);
    hkVector4f fractions;
    fractions.setMul(denomInv, distBToA);
    const hkVector4fComparison less0 = denom.lessZero();
    mins = fractions;
    mins.zeroIfTrue(less0);
    maxs.setSelect(less0, fractions, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:205-288, computeMinMax4, 0x141913110)
static __forceinline void computeMinMax4(const hk4xVector2f& verticesA, const hk4xVector2f& vertsB,
    const hk4xVector2f& edgeDirectionsA4,
    const hk4xVector2f& edgeDirectionsB4, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hkVector4f edgeBLen2;
    hk4xVector2f::dot(edgeDirectionsB4, edgeDirectionsB4, edgeBLen2);
    hkVector4f invEdgeBLen;
    invEdgeBLen.setSqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgeBLen2);
    hk4xVector2f edgeDirectionsB4Normalized;
    edgeDirectionsB4Normalized.setMul(edgeDirectionsB4, invEdgeBLen);

    // src: PC_PDB_2019 S_LOCAL vertsAPerm and edgesAPerm: rotated copies, so each group of four B edges sees all four A vertices
    hk4xVector2f vertsAPerm = verticesA;
    hk4xVector2f edgesAPerm = edgeDirectionsA4;
    // src: PC_PDB_2019 inline record order: a new scope opens between L208 and L214
    {
        computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, minFractions,
            maxFractions, minDistA);
    }
    vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
    edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f mins;
        hkVector4f distA;
        hkVector4f maxs;
        computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
        minFractions.setMax(minFractions, mins);
        maxFractions.setMin(maxFractions, maxs);
        minDistA.setMax(minDistA, distA);
    }

    vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
    edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f mins;
        hkVector4f distA;
        hkVector4f maxs;
        computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
        minFractions.setMax(minFractions, mins);
        maxFractions.setMin(maxFractions, maxs);
        minDistA.setMax(minDistA, distA);
    }

    vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
    edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f mins;
        hkVector4f distA;
        hkVector4f maxs;
        computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
        minFractions.setMax(minFractions, mins);
        maxFractions.setMin(maxFractions, maxs);
        minDistA.setMax(minDistA, distA);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
}

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:650, hknpFullManifoldUtil::faceFaceIntersect_2D_4)
// src: PC_PDB_2019 S_LOCAL and S_REGREL32 verts, type 0xe59bb
__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D_4(hknpManifoldUtilVertices* __restrict const verts)
{
    hk4xVector2f vertsA;
    verts->get4VerticesAbb(0, vertsA);

    // edges of A (src: PC_PDB_2019 inline record order: new scopes open before L655 and before L661)
    hk4xVector2f edgesA;
    {
        edgesA.setPermutation<hkVectorPermutation::YZWX>(vertsA);
        edgesA.setSub(edgesA, vertsA);
    }

    // edges of B (separate edgeDirectionsB4 and maxCp, matching PC_PDB_2019 0x141911190)
    const hk4xVector2f& vertsB = verts->m_verticesB[0];
    hk4xVector2f edgeDirectionsB4;
    {
        edgeDirectionsB4.setPermutation<hkVectorPermutation::YZWX>(vertsB);
        edgeDirectionsB4.setSub(edgeDirectionsB4, vertsB);
    }

    hkVector4f minFractions;
    hkVector4f maxFractions;
    hkVector4f minDistA;
    computeMinMax4(vertsA, vertsB, edgesA, edgeDirectionsB4, minFractions, maxFractions, minDistA);

    const hkVector4f onePlusEps = hknpFullManifoldUtil_onePlusEpsilon;
    const hkVector4f minusEps = hknpFullManifoldUtil_minusEpsilon;
    minFractions.setMin(minFractions, onePlusEps);
    maxFractions.setMax(maxFractions, minusEps);

    hk4xVector2f minCp;
    minCp.setAddMul(vertsB, edgeDirectionsB4, minFractions);
    hk4xVector2f maxCp;
    maxCp.setAddMul(vertsB, edgeDirectionsB4, maxFractions);

    verts->set4VerticesAbb(4, minCp);
    verts->set4VerticesAbb(8, maxCp);

    const hkVector4f distB = verts->m_distancesB[0];
    hkVector4f distNextB;
    distNextB.setPermutation<hkVectorPermutation::YZWX>(distB);
    hkVector4f distDeltaB;
    distDeltaB.setSub(distNextB, distB);
    hkVector4f minDst;
    minDst.setAddMul(distB, distDeltaB, minFractions);
    hkVector4f maxDst;
    maxDst.setAddMul(distB, distDeltaB, maxFractions);

    // The first four distances belong to A. The next two groups hold the low and high endpoints on B.
    minDst.store<4>(verts->m_distancesABB + 4);
    maxDst.store<4>(verts->m_distancesABB + 8);

    const hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
    hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
    hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());

    validLoMask.setAnd(validLoMask, validSpan);
    validHiMask.setAnd(validHiMask, validSpan);

    const hkVector4fComparison minLiss = minDistA.less(hknpFullManifoldUtil_QuadRealEdgeDistance);

    verts->m_isValid[0] = minLiss;
    verts->m_isValid[1] = validLoMask;
    verts->m_isValid[2] = validHiMask;
}

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:850-885, hknpFullManifoldUtil::closestDistanceOfActivePoints, 0x141913060)
__forceinline void hknpFullManifoldUtil::closestDistanceOfActivePoints(const float* distances, int numVerts,
    const hkVector4fComparison* activePoints, hkSimdFloat32& distanceOut)
{
    hkVector4f minDist;
    hkVector4f rMax;
    rMax.setConstant<HK_QUADREAL_MAX>();
    {
        hkVector4f dist0;
        dist0.load<4>(distances);
        hkVector4fComparison comp0 = activePoints[0];
        minDist.setSelect(comp0, dist0, rMax);
    }
    {
        hkVector4f dist0;
        dist0.load<4>(distances + 4);
        hkVector4fComparison comp0 = activePoints[1];
        dist0.setSelect(comp0, dist0, rMax);
        minDist.setMin(dist0, minDist);
    }
    {
        hkVector4f dist0;
        dist0.load<4>(distances + 8);
        hkVector4fComparison comp0 = activePoints[2];
        dist0.setSelect(comp0, dist0, rMax);
        minDist.setMin(dist0, minDist);
    }
    for (int i = 12; i < numVerts; i += 4)
    {
        hkVector4f dist0;
        dist0.load<4>(distances + i);
        hkVector4fComparison comp0 = activePoints[i >> 2];
        dist0.setSelect(comp0, dist0, rMax);
        minDist.setMin(dist0, minDist);
    }
    distanceOut = minDist.horizontalMin<4>();
}

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:714-834, hknpFullManifoldUtil::faceFaceIntersect_2D, 0x141913b40)
// src: PC_PDB_2019 S_LOCAL verts and verticesB, types 0xe59bb and 0xe595c
// src: PC_PDB_2019 inline record order and S_LOCAL order (scopes of the loops, of the *_nextX groups and of distNextB)
__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict const verts,
    const int numVerticesA, const int numVerticesB)
{
    hk4xVector2f* __restrict const verticesB = verts->m_verticesB;

    const int numVerticesA_div4 = numVerticesA >> 2;
    const int numVerticesB_div4 = numVerticesB >> 2;

    // close both loops: the group after the last one is the first one
    {
        hk4xVector2f h;
        verts->get4VerticesAbb(0, h);
        verts->set4VerticesAbb(numVerticesA, h);
    }
    verticesB[numVerticesB_div4] = verticesB[0];
    verts->m_distancesB[numVerticesB_div4] = verts->m_distancesB[0];

    hkVector4f minDistsA_M[4];
    hkVector4f max;
    max.setConstant<HK_QUADREAL_MAX>();
    hkVector4f min;
    min.setNeg<4>(max);

    // smallest distance of every A vertex to the edges of B, four vertices per group
    {
        int i = 0;
        do
        {
            minDistsA_M[i] = min;
            i++;
        }
        while (i < 4);
    }

    int j_div4 = numVerticesB_div4 - 1;
    do
    {
        const hk4xVector2f vertsB = verticesB[j_div4];
        hk4xVector2f edgeDirectionsB4;
        {
            const hk4xVector2f vertsB_nextX = verticesB[j_div4 + 1];
            hk4xVector2f vertsB_next;
            vertsB_next.setSelect<hkVector4ComparisonMask::MASK_X>(vertsB_nextX, vertsB);
            vertsB_next.setPermutation<hkVectorPermutation::YZWX>(vertsB_next);
            edgeDirectionsB4.setSub(vertsB_next, vertsB);
        }

        hkVector4f maxFractions = max;
        hkVector4f minFractions = min;

        {
            int i_div4 = 0;
            do
            {
                hk4xVector2f vertsA;
                verts->get4VerticesAbb(i_div4 << 2, vertsA);
                hk4xVector2f edgesA;
                {
                    hk4xVector2f vertsA_nextX;
                    verts->get4VerticesAbb((i_div4 + 1) * 4, vertsA_nextX);
                    hk4xVector2f vertsA_next;
                    vertsA_next.setSelect<hkVector4ComparisonMask::MASK_X>(vertsA_nextX, vertsA);
                    vertsA_next.setPermutation<hkVectorPermutation::YZWX>(vertsA_next);
                    edgesA.setSub(vertsA_next, vertsA);
                }

                hkVector4f mins;
                hkVector4f maxs;
                hkVector4f distA;
                computeMinMax4(vertsA, verticesB[j_div4], edgesA, edgeDirectionsB4, mins, maxs, distA);

                hkVector4f minDistA = minDistsA_M[i_div4];
                minDistA.setMax(minDistA, distA);
                minFractions.setMax(minFractions, mins);
                maxFractions.setMin(maxFractions, maxs);

                minDistsA_M[i_div4] = minDistA;
                i_div4++;
            }
            while (i_div4 < numVerticesA_div4);
        }

        const hkVector4f onePlusEps = hknpFullManifoldUtil_onePlusEpsilon;
        const hkVector4f minusEps = hknpFullManifoldUtil_minusEpsilon;
        minFractions.setMin(minFractions, onePlusEps);
        maxFractions.setMax(maxFractions, minusEps);

        const hkVector4f distB = verts->m_distancesB[j_div4];
        hkVector4f distDeltaB;
        {
            const hkVector4f distNextB_1 = verts->m_distancesB[j_div4 + 1];
            hkVector4f distNextB;
            distNextB.setSelect<hkVector4ComparisonMask::MASK_X>(distNextB_1, distB);
            distNextB.setPermutation<hkVectorPermutation::YZWX>(distNextB);
            distDeltaB.setSub(distNextB, distB);
        }

        hkVector4f minDst;
        minDst.setAddMul(distB, distDeltaB, minFractions);
        hkVector4f maxDst;
        maxDst.setAddMul(distB, distDeltaB, maxFractions);

        minDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + j_div4) * 4]);
        maxDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + numVerticesB_div4 + j_div4) * 4]);

        const hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
        hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
        hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
        validLoMask.setAnd(validLoMask, validSpan);
        validHiMask.setAnd(validHiMask, validSpan);

        hk4xVector2f minCp;
        minCp.setAddMul(vertsB, edgeDirectionsB4, minFractions);
        hk4xVector2f maxCp;
        maxCp.setAddMul(vertsB, edgeDirectionsB4, maxFractions);

        verts->m_isValid[numVerticesA_div4 + j_div4] = validLoMask;
        verts->m_isValid[numVerticesA_div4 + numVerticesB_div4 + j_div4] = validHiMask;
        verts->set4VerticesAbb((numVerticesA_div4 + j_div4) * 4, minCp);
        verts->set4VerticesAbb((numVerticesA_div4 + numVerticesB_div4 + j_div4) * 4, maxCp);
        j_div4--;
    }
    while (j_div4 >= 0);

    // an A vertex is kept when it lies inside (or within the edge distance of) every edge of B
    {
        int i = 0;
        do
        {
            verts->m_isValid[i] = minDistsA_M[i].less(hknpFullManifoldUtil_QuadRealEdgeDistance);
            i++;
        }
        while (i < numVerticesA_div4);
    }
}

// src: PC_PDB_2019 0x141911190 (hknpcollision2dfastprocessutil.inl:539-552)
static __forceinline void hknpCollision2DFastProcessUtil_faceFaceIntersect(hknpManifoldUtilVertices* __restrict manifoldVerticesInMemory,
    int numVerticesA4, int numVerticesB4)
{
    if (numVerticesA4 + numVerticesB4 == 8)
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D_4(manifoldVerticesInMemory);
    }
    else
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D(manifoldVerticesInMemory, numVerticesA4, numVerticesB4);
    }
}


namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::_getCombinedBodyFlags<0>, hknpmodifiermanager.inl:22-39, 0x141911d30)
    template<int SAFE>
    __forceinline hknpCollisionFlags _getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
        const hknpCdBodyBase& cdBodyB)
    {
        return hknpCollisionFlags(
            cdBodyA.m_material->m_flags.get() |
            cdBodyA.m_body->m_flags.get() |
            cdBodyB.m_body->m_flags.get() |
            cdBodyB.m_material->m_flags.get());
    }
}
// src: PC_PDB_2019 (hknpModifierManager::getCombinedBodyFlags, hknpmodifiermanager.inl:45, 73-84, 0x141915230)
__forceinline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB) const
{
    return hknpCollisionFlags(_getCombinedBodyFlags<0>(cdBodyA, cdBodyB).get() | m_globalBodyFlags.get());
}
__forceinline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase& cdBodyA,
    const hknpCdBodyBase& cdBodyB, const hknpMotionProperties* motionProperties) const
{
    return hknpCollisionFlags(
        (motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()].m_flags.get() |
         motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()].m_flags.get()) |
        getCombinedBodyFlags(cdBodyA, cdBodyB).get());
}
// src: PC_PDB_2019 (hknpModifierManager::fireWeldingModifier, 0x141786580)
__forceinline void hknpModifierManager::fireWeldingModifier(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> flags,
    const hknpCdBody& cdBodyA, hknpCdBody* cdBodyB, hknpManifold* manifolds, int numManifolds)
{
    hknpModifierManager* modifierMgr = this;
    if (flags.anyIsSet(hknpBodyQuality::ANY_WELDING))
    {
        hknpWeldingModifier* weldingModifier = 0;
        if (flags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING))
        {
            weldingModifier = modifierMgr->m_neighborWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_MOTION_WELDING))
        {
            weldingModifier = modifierMgr->m_motionWeldingModifier;
        }
        else if (flags.anyIsSet(hknpBodyQuality::ENABLE_TRIANGLE_WELDING))
        {
            weldingModifier = modifierMgr->m_triangleWeldingModifier;
        }
        hknpWeldingModifier::WeldingInfo wInfo;
        wInfo.m_qualityFlags = flags;
        weldingModifier->postMeshCollideCallback(tl, sharedData, wInfo, cdBodyA, *cdBodyB, manifolds, numManifolds);
    }
}

// src: PC_PDB_2019 (hknpManifoldCollisionCache::_fireManifoldDestroyed, 0x141787380)
__forceinline void hknpManifoldCollisionCache::_fireManifoldDestroyed(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    const hknpCollisionFlags enabledModifiers = m_collisionFlags;
    if (tl.m_modifierManager->isFunctionRegistered(0, enabledModifiers))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do
        {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(enabledModifiers.get()))
            {
                hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                modifier->manifoldDestroyedCallback(tl, sharedData, cdBodyA, cdBodyB, this, reason);
            }
        }
        while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
    }
}

// src: PC_PDB_2019 (setupManifoldAndCvxManifoldCache, hknpcollision2dfastprocessutil.inl:320-440, 0x141910db0)
// Fills the manifold header, fires the modifier callbacks and demotes the cache when no manifold is left. Returns the
// number of manifolds generated so far.
static __forceinline int setupManifoldAndCvxManifoldCache(const hknpSimulationThreadContext& tl,
    const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
    unsigned int delayProcessCallback, int numContactPoints,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, hknpGskCollisionCache* cacheOnPpu,
    int cacheQualityFlags, hknpManifold* __restrict manifoldOut, int numManifoldsGenerated)
{
    if (numContactPoints)
    {
        manifoldOut->m_collisionCache = manifoldCache;
        manifoldOut->m_materialB = cdBodyB.m_material;
        manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
        manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
        manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
        manifoldOut->m_useIncreasedIterations =
            static_cast<hkUint8>((static_cast<hkUint32>(cacheQualityFlags) >> 6) & 1);
        manifoldOut->m_manifoldType = hknpManifoldBase::TYPE_NORMAL;
        manifoldOut->m_comAOffset.setZero();
        manifoldOut->m_comBOffset.setZero();
        manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
        manifoldOut->m_isNewManifold = 0;

        numManifoldsGenerated++;

        const hknpCollisionFlags combinedBodyAndMaterialFlags = tl.m_modifierManager->getCombinedBodyFlags(cdBodyA,
            cdBodyB, tl.m_motionProperties);

        if (manifoldCache->isNew())
        {
            // first manifold of this cache
            manifoldCache->m_propertyOffsets = 0;
            manifoldOut->m_isNewSurface = 1;
            manifoldOut->m_isNewManifold = 1;
            manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
            manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *cdBodyB.m_material);

            hknpModifier::ManifoldCreatedCallbackInput callbackInput;
            callbackInput.m_manifold = manifoldOut;
            callbackInput.m_collisionCache = manifoldCache;
            callbackInput.m_collisionCacheInMainMemory = manifoldCache;
            if (tl.m_modifierManager->isFunctionRegistered(0, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[0];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB, &callbackInput);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }

            if (manifoldCache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::DROP_MANIFOLD_CACHE))
            {
                // trigger volume: the manifold is not solved
                manifoldOut->m_collisionCache = 0;
                manifoldOut->m_collisionCacheInMainMemory = 0;
                manifoldCache->fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                    hknpCollisionCacheDestructReason::CACHE_DISABLED);
                manifoldCache->demoteToCvxCvxCache();
                return numManifoldsGenerated;
            }
        }

        if (!delayProcessCallback)
        {
            const hknpBodyQuality* qA = cdBodyA.m_quality;
            const hknpBodyQuality* qB = cdBodyB.m_quality;
            hkFlags<hknpBodyQuality::FlagsEnum, hkUint32> combinedBodyQuality;
            hknpBodyQuality::combineBodyQualities(qA, qB, &combinedBodyQuality);
            combinedBodyQuality.clear(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING |
                hknpBodyQuality::ENABLE_TRIANGLE_WELDING);
            // src: PC_PDB_2019 0x141786580 (fireWeldingModifier takes A by const reference and B by mutable pointer)
            // The welding callback reads B by const reference.
            tl.m_modifierManager->fireWeldingModifier(tl, sharedData, combinedBodyQuality, cdBodyA,
                const_cast<hknpCdBody*>(&cdBodyB), manifoldOut, 1);

            if (tl.m_modifierManager->isFunctionRegistered(1, combinedBodyAndMaterialFlags))
            {
                const hknpModifierManager::ModifierEntries& modifiersPerFunction =
                    tl.m_modifierManager->m_modifiersPerFunction[1];
                int uniqueIterator = 0;
                do
                {
                    if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.anyIsSet(combinedBodyAndMaterialFlags.get()))
                    {
                        hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                        modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldOut);
                    }
                }
                while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
            }
        }
    }
    else
    {
        if (!manifoldCache->isNew())
        {
            manifoldCache->_fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB,
                hknpCollisionCacheDestructReason::OBJECTS_TOO_FAR);
        }
        manifoldCache->demoteToCvxCvxCache();
    }
    return numManifoldsGenerated;
}

extern const hkQuadFloat32 xmm_477fff00477fff00477fff00477fff00;

// src: PC_PDB_2019 (hknpMotionUtil::calcAngleAndConvertToAngularTIM, hknpmotionutil.inl:30-38, 0x141912fa0)
__forceinline int hknpMotionUtil::calcAngleAndConvertToAngularTIM(const hkVector4f& a, const hkVector4f& b)
{
	hkVector4f cross;
	cross.setCross(a, b);
	hkSimdFloat32 len = cross.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 f = hkSimdFloat32::fromFloat(510.0f / 3.14159265358979f);
	// Q14: Scale len in place. PC_PDB_2019 0x141912fa0 lists a separate angTim local.
	len.mul(f);
	int result;
	len.storeSaturateInt32(&result);
	return result;
}

// src: PC_PDB_2019 (hknpMotionUtil::convertDistanceToLinearTIM, hknpmotionutil.inl:50-53, 0x1414b87f0)
__forceinline void hknpMotionUtil::convertDistanceToLinearTIM(const hknpSolverInfo& solverInfo,
	const hkSimdFloat32& deltaDist, hkUint16& linearTimOut)
{
	// Q14: Expand hkSimdFloat32::storeSaturateUint16 by hand. xmm_477fff00477fff00477fff00477fff00 is the pooled constant 65535.0f.
	hkSimdFloat32 linearTim = deltaDist * solverInfo.m_distanceToLinearTim;
	hkSimdFloat32 zero;
	zero.setZero();
	linearTim.setMax(linearTim, zero);
	linearTim.setMin(linearTim, hkSimdFloat32::convert(xmm_477fff00477fff00477fff00477fff00));
	int linearTimInt;
	linearTim.storeSaturateInt32(&linearTimInt);
	linearTimOut = static_cast<hkUint16>(linearTimInt);
}

// src: PC_PDB_2019 (hknpCvxCollisionProcessHelper::calcAngTimPair, hknpcvxcollisionprocesshelper.inl:23-35, 0x141912e90)
__forceinline int hknpCvxCollisionProcessHelper::calcAngTimPair(const int minAngleA, const hkVector4f& planeAinA,
	const hkVector4f& normalAinA, const int minAngleB, const hkVector4f& planeBinB, const hkVector4f& normalBinB)
{
	const int angTimA = hknpMotionUtil::calcAngleAndConvertToAngularTIM(planeAinA, normalAinA);
	const int angTimB = hknpMotionUtil::calcAngleAndConvertToAngularTIM(planeBinB, normalBinB);
	int allowedRotation = hkMath::min2(minAngleA - angTimA, minAngleB - angTimB);
	int minRotation = hkMath::min2(minAngleA, minAngleB);
	int finTIM4 = (minRotation + 3) + hkMath::max2(minRotation, allowedRotation << 2);
	int finTIM = finTIM4 >> 2;
	return finTIM;
}

// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:838, 0x141913010)
// Q14: Index the four distances by byte offset (hkLong stride).
__forceinline hkSimdFloat32 hknpFullManifoldUtil::closestDistanceOf4Points(const float* distances, int i0, int i1,
	int i2, int i3)
{
	hkSimdFloat32 d0;
	d0.load<1>(hkAddByteOffsetConst(distances, i0 * static_cast<hkLong>(sizeof(float))));
	hkSimdFloat32 d1;
	d1.load<1>(hkAddByteOffsetConst(distances, i1 * static_cast<hkLong>(sizeof(float))));
	hkSimdFloat32 d2;
	d2.load<1>(hkAddByteOffsetConst(distances, i2 * static_cast<hkLong>(sizeof(float))));
	hkSimdFloat32 d3;
	d3.load<1>(hkAddByteOffsetConst(distances, i3 * static_cast<hkLong>(sizeof(float))));
	d0.setMin(d0, d1);
	d2.setMin(d2, d3);
	d0.setMin(d0, d2);
	return d0;
}

// src: PC_PDB_2019 (hknpcollision2dfastprocessutil.inl:447, 0x1419154f0)
static __forceinline unsigned int hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(const hknpModifierSharedData& sharedData,
	hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache,
	const hknpManifoldUtilVertices& manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, int numVerticesB,
	const hkSimdFloat32& closestActiveDistance)
{
	const int cachedBestQuad0 = manifoldCache->m_bestQuad[0];
	const int cachedBestQuad1 = manifoldCache->m_bestQuad[1];
	const int cachedBestQuad2 = manifoldCache->m_bestQuad[2];
	const int cachedBestQuad3 = manifoldCache->m_bestQuad[3];

	unsigned int vI0 = manifoldVerticesInMemory.vertexIsValid(cachedBestQuad0);
	unsigned int vI1 = manifoldVerticesInMemory.vertexIsValid(cachedBestQuad1);
	unsigned int vI2 = manifoldVerticesInMemory.vertexIsValid(cachedBestQuad2);
	unsigned int vI3 = manifoldVerticesInMemory.vertexIsValid(cachedBestQuad3);

	unsigned int allValid = vI0 & vI1 & vI2 & vI3;
	if (!allValid)
	{
		if (!vI0)
		{
			if (cachedBestQuad0 < numVerticesA4)
			{
				return 0;
			}
			int b = cachedBestQuad0 - numVerticesA4;
			b = hknpCollision2DFastProcessUtil_calcAttachedPointIndex(b, numVerticesB4, numVerticesB);
			b += numVerticesA4;
			if (!manifoldVerticesInMemory.vertexIsValid(b))
			{
				return 0;
			}
			manifoldCache->m_bestQuad[0] = static_cast<hkUint8>(b);
		}
		if (!vI1)
		{
			if (cachedBestQuad1 < numVerticesA4)
			{
				return 0;
			}
			int b = cachedBestQuad1 - numVerticesA4;
			b = hknpCollision2DFastProcessUtil_calcAttachedPointIndex(b, numVerticesB4, numVerticesB);
			b += numVerticesA4;
			if (!manifoldVerticesInMemory.vertexIsValid(b))
			{
				return 0;
			}
			manifoldCache->m_bestQuad[1] = static_cast<hkUint8>(b);
		}
		if (!vI2)
		{
			if (cachedBestQuad2 < numVerticesA4)
			{
				return 0;
			}
			int b = cachedBestQuad2 - numVerticesA4;
			b = hknpCollision2DFastProcessUtil_calcAttachedPointIndex(b, numVerticesB4, numVerticesB);
			b += numVerticesA4;
			if (!manifoldVerticesInMemory.vertexIsValid(b))
			{
				return 0;
			}
			manifoldCache->m_bestQuad[2] = static_cast<hkUint8>(b);
		}
		if (!vI3)
		{
			if (cachedBestQuad3 < numVerticesA4)
			{
				return 0;
			}
			int b = cachedBestQuad3 - numVerticesA4;
			b = hknpCollision2DFastProcessUtil_calcAttachedPointIndex(b, numVerticesB4, numVerticesB);
			b += numVerticesA4;
			if (!manifoldVerticesInMemory.vertexIsValid(b))
			{
				return 0;
			}
			manifoldCache->m_bestQuad[3] = static_cast<hkUint8>(b);
		}
	}

	// Q14: Declare closestManifoldDistance separately before assigning the result of the call.
	hkSimdFloat32 closestManifoldDistance;
	closestManifoldDistance = hknpFullManifoldUtil::closestDistanceOf4Points(manifoldVerticesInMemory.m_distancesABB, cachedBestQuad0,
		cachedBestQuad1, cachedBestQuad2, cachedBestQuad3);
	hkSimdFloat32 collisionAccuracy = sharedData.m_solverInfo->m_collisionAccuracy;
	const unsigned int closestPointisStillClosest = closestManifoldDistance.isLess(closestActiveDistance +
		collisionAccuracy);
	return closestPointisStillClosest;
}

// src: PC_PDB_2019 0x141912080 hknpFullManifoldUtil::build2dVertices (hknpfullmanifoldutil.inl:348; signature, locals and inlined calls)
// Projects face A and face B (four vertices at a time) onto a 2D frame perpendicular to the GSK normal.
__forceinline void hknpFullManifoldUtil::build2dVertices(const hkTransformf& aTb, const hkTransformf& wTa,
	const hkVector4f& gskNormalInAIn,
	const hkVector4f* __restrict const vA, const hkSimdFloat32& radiusA, const int numVerticesA,
		const hkVector4f& planeA, const hkVector4f& normalA,
	const hkVector4f* __restrict const vB, const hkSimdFloat32& radiusB, const int numVerticesB,
		const hkVector4f& planeB, const hkVector4f& normalB,
	hknpManifoldUtilVertices* __restrict vOut)
{
	hkVector4f gskNormalInA = gskNormalInAIn;
	int numTries = 0;

	hkVector4f vAxis_A;
	hkVector4f uAxis_A;
	hkVector4f scaledPlaneA;
	hkVector4f scaledPlaneB;
	hkVector4f vA0_Bs;
	hkSimdFloat32 maxB0123;
	hkSimdFloat32 minA0123;
	hkVector4fComparison isZero;

BUILD_2D_VERTICES:
	hkVector4fUtil::calculatePerpendicularNormalizedVectors<true>(gskNormalInA, uAxis_A, vAxis_A);

	{
		hkSimdFloat32 dotA = planeA.dot<3>(gskNormalInA);
		hkSimdFloat32 dotB = planeB.dot<3>(gskNormalInA);

		hkSimdFloat32 invA;
		invA.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dotA);
		hkSimdFloat32 invB;
		invB.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dotB);

		hkSimdFloat32 dotASqrd = dotA * dotA;
		hkSimdFloat32 dotBSqrd = dotB * dotB;

		// src: hkPlanarPrelude.h:24525-24534 hkSimdFloat32::getConstant
		// Q14: Expand the EPS accessor for both plane tests using array indexing instead of pointer addition.
		const hkVector4fComparison isZeroA =
			dotASqrd.less(hkSimdFloat32::convert(g_vectorfConstants[HK_QUADREAL_EPS]));
		const hkVector4fComparison isZeroB =
			dotBSqrd.less(hkSimdFloat32::convert(g_vectorfConstants[HK_QUADREAL_EPS]));
		scaledPlaneA.setMul(-invA, planeA);
		scaledPlaneB.setMul(invB, planeB);
		isZero.setOr(isZeroB, isZeroA);
	}

	hkVector4f vA0 = vA[0];
	hkVector4f vA0_As = vA[0];
	hkVector4f vA1 = vA[1];
	hkVector4f vA2 = vA[2];
	hkVector4f vA3 = vA[3];
	vA0_Bs._setTransformedInversePos(aTb, vA0_As);
	hkVector4f vB0 = vB[0];
	hkVector4f vB1 = vB[1];
	hkVector4f vB2 = vB[2];
	hkVector4f vB3 = vB[3];

	if (isZero.anyIsSet())
	{
		gskNormalInA.addMul(planeA, hkSimdFloat32::fromFloat(0.001f));
		gskNormalInA.addMul(planeB, hkSimdFloat32::fromFloat(0.0015f));
		gskNormalInA.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
		if (++numTries < 10)
		{
			goto BUILD_2D_VERTICES;
		}

		gskNormalInA = gskNormalInAIn;
		scaledPlaneA.setZero();
		scaledPlaneB.setZero();
	}

	hkVector4f uAxis_B;
	hkVector4f scaledPlaneA_Bs;
	hkVector4f vAxis_B;

	// the first four vertices of each face
	{
		// src: hkPlanarPrelude.h:59999-60011,60166-60171 hkVector4UtilImpl::dot3_1vs4 and dot4xyz1_1vs4
		hkVector4f distA;
		hkVector4fUtil::dot4xyz1_1vs4(scaledPlaneB, vA0, vA1, vA2, vA3, distA);

		distA.store<4>(vOut->m_distancesABB);

		vA1.sub(vA0);
		vA2.sub(vA0);
		vA3.sub(vA0);
		vA0.setZero();
		vB0.sub(vA0_Bs);
		vB1.sub(vA0_Bs);
		vB2.sub(vA0_Bs);
		vB3.sub(vA0_Bs);

		scaledPlaneA_Bs._setRotatedInverseDir(aTb.getRotation(), scaledPlaneA);
		// src: hkPlanarPrelude.h:59705-59709,59999-60011 hkVector4UtilImpl::transpose and dot3_1vs4
		// Q14: Expand the first B distance products and call the SDK transpose.
		hkVector4f distB;
		{
			hkVector4f c0;
			c0.setMul(vB0, scaledPlaneA_Bs);
			hkVector4f c1;
			c1.setMul(vB1, scaledPlaneA_Bs);
			hkVector4f c2;
			c2.setMul(vB2, scaledPlaneA_Bs);
			hkVector4f c3;
			c3.setMul(vB3, scaledPlaneA_Bs);
			hkVector4fUtil::transpose(c0, c1, c2, c3);
			// Q14: Sum the three transposed vectors directly with two packed additions.
			distB.m_quad = _mm_add_ps(_mm_add_ps(c0.m_quad, c1.m_quad), c2.m_quad);
		}

		// extent of both faces along their own normals
		{
			// Q14: Initialize minA01 with the vA1 projection before comparing it to zero. Preserve the minimum operand order.
			// src: hkPlanarPrelude.h:22447-22460 hkVector4f::dot<3>
			// Q14: Expand the vA1 dot with setMul and the SDK y, x, z reduction, naming the final sum before conversion.
			hkVector4f product1;
			product1.setMul(normalA, vA1);
			const hkQuadFloat32 xySum1 = _mm_add_ps(
				_mm_shuffle_ps(product1.m_quad, product1.m_quad, _MM_SHUFFLE(1, 1, 1, 1)),
				_mm_shuffle_ps(product1.m_quad, product1.m_quad, _MM_SHUFFLE(0, 0, 0, 0)));
			const hkQuadFloat32 z1 = _mm_shuffle_ps(product1.m_quad, product1.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
			const hkQuadFloat32 result1 = _mm_add_ps(z1, xySum1);
			hkSimdFloat32 minA01 = hkSimdFloat32::convert(result1);
			minA01.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), minA01);
			// src: hkPlanarPrelude.h:32979 hkSimdFloat32::setDot
			// Q14: Start minA23 with the vA3 projection and compute the vA2 projection in its own scalar before setMin.
			hkSimdFloat32 minA23 = normalA.dot<3>(vA3);
			hkSimdFloat32 dotA2;
			dotA2.setDot<3>(normalA, vA2);
			minA23.setMin(dotA2, minA23);
			minA0123.setMin(minA01, minA23);

			hkSimdFloat32 maxB01;
			maxB01.setMax(normalB.dot<3>(vB0), normalB.dot<3>(vB1));
			// Q14: Unlike maxB01, start maxB23 with the vB3 projection before combining it with vB2.
			hkSimdFloat32 maxB23 = normalB.dot<3>(vB3);
			maxB23.setMax(normalB.dot<3>(vB2), maxB23);
			maxB0123.setMax(maxB01, maxB23);
		}
		distB.store<4>(&vOut->m_distancesB[0](0));

		uAxis_B._setRotatedInverseDir(aTb.getRotation(), uAxis_A);
		vAxis_B._setRotatedInverseDir(aTb.getRotation(), vAxis_A);

		hk4xVector2f h;
		h.set(uAxis_A, vAxis_A, vA0, vA1, vA2, vA3);
		vOut->set4VerticesAbb(0, h);
		vOut->m_verticesB[0].set(uAxis_B, vAxis_B, vB0, vB1, vB2, vB3);

		// the output frame in world space: the axes are projected along the GSK normal onto plane B
		hkVector4f uAxisProjected;
		uAxisProjected.setSubMul(uAxis_A, gskNormalInA, scaledPlaneB.dot<3>(uAxis_A));
		hkVector4f vAxisProjected;
		vAxisProjected.setSubMul(vAxis_A, gskNormalInA, scaledPlaneB.dot<3>(vAxis_A));
		uAxisProjected._setRotatedDir(wTa.getRotation(), uAxisProjected);
		vAxisProjected._setRotatedDir(wTa.getRotation(), vAxisProjected);

		hkVector4f normalWs;
		normalWs._setRotatedDir(wTa.getRotation(), gskNormalInA);
		hkVector4f vA0_Ws;
		vA0_Ws._setTransformedPos(wTa, vA0_As);
		// src: hkPlanarPrelude.h:24620-24623 hkSimdFloat32::operator-
		// Q14: Expand the SDK subtraction of radiusB and project the origin in place. PC_PDB_2019 lists separate distA0toPlaneB and vA0_projectedOnB_Ws locals (L481-L483).
		vA0_Ws.subMul(normalWs, hkSimdFloat32::convert(_mm_sub_ps(distA.getComponent<0>().m_real, radiusB.m_real)));
		normalWs.store<4>(&vOut->m_normalWs(0));
		// src: hkPlanarPrelude.h:30804-30810 hkVector4f::getComponentAddress
		// Q14: Use the template component-zero address for the three stores below.
		vA0_Ws.store<4>(vOut->m_pos0Ws.getComponentAddress<0>());
		uAxisProjected.store<4>(vOut->m_uAxisWs.getComponentAddress<0>());
		vAxisProjected.store<4>(vOut->m_vAxisWs.getComponentAddress<0>());
	}

	for (int i = 4; i < numVerticesA; i += 4)
	{
		hkVector4f vA0;
		vA0.load<4>(&vA[i](0));
		hkVector4f vA1;
		vA1.load<4>(&vA[i + 1](0));
		hkVector4f vA2;
		vA2.load<4>(&vA[i + 2](0));
		hkVector4f vA3;
		vA3.load<4>(&vA[i + 3](0));

		hkVector4f distA;
		hkVector4fUtil::dot4xyz1_1vs4(scaledPlaneB, vA0, vA1, vA2, vA3, distA);
		vA0.sub(vA0_As);
		vA1.sub(vA0_As);
		vA2.sub(vA0_As);
		vA3.sub(vA0_As);

		hkSimdFloat32 minA01;
		minA01.setMin(minA0123, normalA.dot<3>(vA1));
		hkSimdFloat32 minA23;
		minA23.setMin(normalA.dot<3>(vA2), normalA.dot<3>(vA3));
		minA0123.setMin(minA01, minA23);

		hk4xVector2f h;
		h.set(uAxis_A, vAxis_A, vA0, vA1, vA2, vA3);

		// The game stores u and v twice here (0x141908560 +0x191c..+0x1943). The out-of-line copy keeps one pair (PC_PDB_2019 0x141912080 L516-L517).
		vOut->set4VerticesAbb(i, h);
		h.m_x.store<4>(&vOut->m_verticesABB_u[i]);
		h.m_y.store<4>(&vOut->m_verticesABB_v[i]);
		distA.store<4>(&vOut->m_distancesABB[i]);
	}

	for (int i = 4; i < numVerticesB; i += 4)
	{
		hkVector4f vB0;
		vB0.load<4>(&vB[i](0));
		hkVector4f vB1;
		vB1.load<4>(&vB[i + 1](0));
		hkVector4f vB2;
		vB2.load<4>(&vB[i + 2](0));
		hkVector4f vB3;
		vB3.load<4>(&vB[i + 3](0));

		vB0.sub(vA0_Bs);
		vB1.sub(vA0_Bs);
		vB2.sub(vA0_Bs);
		vB3.sub(vA0_Bs);

		hkVector4f distB;
		hkVector4fUtil::dot3_1vs4(scaledPlaneA_Bs, vB0, vB1, vB2, vB3, distB);

		hkSimdFloat32 maxB01;
		maxB01.setMax(normalB.dot<3>(vB0), normalB.dot<3>(vB1));
		hkSimdFloat32 maxB23;
		maxB23.setMax(normalB.dot<3>(vB2), normalB.dot<3>(vB3));
		hkSimdFloat32 newMaxB;
		newMaxB.setMax(maxB01, maxB23);
		maxB0123.setMax(maxB0123, newMaxB);

		vOut->m_verticesB[i >> 2].set(uAxis_B, vAxis_B, vB0, vB1, vB2, vB3);
		distB.store<4>(&vOut->m_distancesB[0](i));
	}

	vOut->m_minDistance.setSub(minA0123, maxB0123);
}

// src: PC_PDB_2019 (hknpcollision2dfastprocessutil.inl:231, 0x141910ba0)
static __forceinline void hknpCollision2DFastProcessUtil_store4PointsAndDistances(const hknpManifoldUtilVertices& manifoldVerticesInMemory,
	const hknpShape& shapeA, const hknpShape& shapeB, const unsigned char* newBestQuad, const hkTransformf& transform,
	const hkVector4f& normalInA, const hkVector4f& normalInWs, bool gskProcessed, hknpManifold* __restrict manifoldOut)
{
	hkVector4f p0;
	manifoldVerticesInMemory.getVertexWs(newBestQuad[0], p0);
	hkVector4f p1;
	manifoldVerticesInMemory.getVertexWs(newBestQuad[1], p1);
	hkVector4f p2;
	manifoldVerticesInMemory.getVertexWs(newBestQuad[2], p2);
	hkVector4f p3;
	manifoldVerticesInMemory.getVertexWs(newBestQuad[3], p3);

	manifoldOut->m_positions[0] = p0;
	manifoldOut->m_positions[1] = p1;
	manifoldOut->m_positions[2] = p2;
	manifoldOut->m_positions[3] = p3;

	hkSimdFloat32 radiusA;
	radiusA.load<1>(&shapeA.m_convexRadius);
	hkSimdFloat32 radiusB;
	radiusB.load<1>(&shapeB.m_convexRadius);
	radiusB = radiusB + radiusA;

	hkVector4f rVec;
	rVec.setAll(radiusB);

	hkVector4f distances2;
	distances2.set(
		manifoldVerticesInMemory.getDistance(newBestQuad[0]),
		manifoldVerticesInMemory.getDistance(newBestQuad[1]),
		manifoldVerticesInMemory.getDistance(newBestQuad[2]),
		manifoldVerticesInMemory.getDistance(newBestQuad[3]));

	if (!gskProcessed)
	{
		int mdistance = distances2.getIndexOfMinComponent<4>();
		distances2.sub(rVec);
		hkSimdFloat32 minD = distances2.getComponent(mdistance);
		manifoldOut->m_gskPosition.setXYZ_W(manifoldOut->m_positions[mdistance], minD);
		minD.store<1>(&manifoldOut->m_minimumDistance);
	}
	else
	{
		distances2.sub(rVec);
		distances2.horizontalMin<4>().store<1>(&manifoldOut->m_minimumDistance);
	}

	manifoldOut->m_normal = normalInWs;
	distances2.store<4>(manifoldOut->m_distances);
}

// src: PC_PDB_2019 (hknpcollision2dfastprocessutil.inl:519, 0x141911160)
static __forceinline void hknpCollision2DFastProcessUtil_setFaceIndices(hknpGskCollisionCache* cache,
	unsigned int bothShapesUseSmallFaceIndices, unsigned int faceIdA, unsigned int faceIdB)
{
	if (bothShapesUseSmallFaceIndices)
	{
		hknpConvexConvexManifoldCollisionCache* cvxCache = static_cast<hknpConvexConvexManifoldCollisionCache*>(cache);
		cvxCache->setFaceIndices(faceIdA, faceIdB);
	}
	else
	{
		hknpConvexConvexManifoldCollisionCacheWithFaceIndex* faceCache =
			static_cast<hknpConvexConvexManifoldCollisionCacheWithFaceIndex*>(cache);
		faceCache->m_faceIdA = faceIdA;
		faceCache->m_faceIdB = faceIdB;
		faceCache->setFaceIndices(0xfe, 0xfe);
	}
}

extern const hkUint8 hkMath_g_popcount_table8[256];   // hkMath_g_popcount_table8 (hkmathfuncs.h:1086)

// src: PC_PDB_2019 (hkMath::countBitsSet8, hkmathfuncs.h:1086, sig int (int))
namespace hkMath
{
	__forceinline static int __cdecl countBitsSet8(int v)
	{
		return hkMath_g_popcount_table8[v];
	}
}

__forceinline int hknpGskUtil::findBestQuad2D_isNotFlat2(const float* __restrict contacts_u,
	const float* __restrict contacts_v, int numContacts,
	const hkVector4fComparison* activePoints, const float* distances, const hkSimdFloat32& collisionAccuracy,
	int* __restrict const quadOut, int* totalNumberOfValidPoints)
{
	hkIntVector zero;
	zero.setZero();
	hkIntVector one;
	one.splatImmediate32<1>();
	hkIntVector maxGradientDirIndices;
	maxGradientDirIndices.setSubU32(zero, one);

	hkVector4f maxGradient;
	maxGradient.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
	// Q14: Reuse p0MinusP1 for the earlier contact differences. The PDB lists diff separately.
	hk4xVector2f p0MinusP1;
	hk4xVector2f point0;
	point0.m_x.setZero();
	point0.m_y.setZero();
	{
		int i = 0;
		int pntCount = 0;
		do
		{
			hk4xVector2f contacts4;
			contacts4.m_x.load<4>(&contacts_u[i]);
			contacts4.m_y.load<4>(&contacts_v[i]);
			hkVector4f distance4;
			distance4.load<4>(&distances[i]);

			// src: PC_PDB_2019 (hknpgskutil.h, L264, L266-267, L269-271)
			// src: hkPlanarPrelude.h hkAddByteOffsetConst and hkVector4fComparison
			// Q14: Address the comparison group by its byte offset, with one 32-bit mask per contact.
			hkVector4fComparison activePoints4 = *hkAddByteOffsetConst(activePoints, i * sizeof(hkUint32));
			pntCount += hkMath::countBitsSet8(activePoints4.getMask());

			hkVector4f negDistance;
			negDistance.setNeg<4>(distance4);
			hkVector4fComparison currentPointBetter = negDistance.greater(maxGradient);
			currentPointBetter.setAnd(currentPointBetter, activePoints4);

			maxGradientDirIndices.setSelect(currentPointBetter, curIndices, maxGradientDirIndices);
			maxGradient.setSelect(currentPointBetter, negDistance, maxGradient);
			point0.setSelect(currentPointBetter, contacts4, point0);

			curIndices.setAddU32(hkIntVector::getConstant<HK_QUADINT_4>(), curIndices);
			i += 4;
		}
		while (i < numContacts);
		*totalNumberOfValidPoints = pntCount;
	}

	hkVector4fUtil::setXAtVectorMax(maxGradient, maxGradientDirIndices, point0.m_x, point0.m_y);
	point0.m_x.broadcast<0>();
	point0.m_y.broadcast<0>();
	maxGradientDirIndices.store<1>(&quadOut[0]);
	maxGradientDirIndices.setBroadcast<0>(maxGradientDirIndices);

	hkIntVector otherSideIndices;
	otherSideIndices.setZero();
	hkVector4f otherSideDots;
	otherSideDots.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
	curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
	hk4xVector2f point1;
	point1.m_x.setZero();
	point1.m_y.setZero();

	{
		int i = 0;
		do
		{
			hk4xVector2f contacts4;
			contacts4.m_x.load<4>(&contacts_u[i]);
			contacts4.m_y.load<4>(&contacts_v[i]);
			p0MinusP1.setSub(contacts4, point0);
			// src: PC_PDB_2019 (findBestQuad2D_isNotFlat2, currentPointBetter and setAnd)
			hkVector4fComparison currentPointBetter = activePoints[i >> 2];
			hkVector4f distance;
			hk4xVector2f::dot(p0MinusP1, p0MinusP1, distance);

			currentPointBetter.setAnd(distance.greater(otherSideDots), currentPointBetter);
			otherSideIndices.setSelect(currentPointBetter, curIndices, otherSideIndices);
			otherSideDots.setSelect(currentPointBetter, distance, otherSideDots);
			point1.setSelect(currentPointBetter, contacts4, point1);
			curIndices.setAddU32(hkIntVector::getConstant<HK_QUADINT_4>(), curIndices);
			i += 4;
		}
		while (i < numContacts);
	}

	if (quadOut[0] < 0)
	{
		return 0;
	}

	hkVector4fUtil::setXAtVectorMax(otherSideDots, otherSideIndices, point1.m_x, point1.m_y);

	point1.m_x.broadcast<0>();
	point1.m_y.broadcast<0>();
	otherSideIndices.store<1>(&quadOut[1]);

	p0MinusP1.setSub(point0, point1);

	// src: PC_PDB_2019 (hknpGskUtil::findBestQuad2D_isNotFlat2, hknpgskutil.h:246, 0x1419146d0)
	hkIntVector maxGradientDirIndices_neighbor1 = maxGradientDirIndices;
	hkIntVector maxGradientDirIndices_neighbor2 = maxGradientDirIndices;
	hkVector4f maxGradientDirDots_neighbor1;
	maxGradientDirDots_neighbor1.setZero();
	hkVector4f maxGradientDirDots_neighbor2;
	maxGradientDirDots_neighbor2.setZero();
	hkVector4f collisionAccuracy4;
	collisionAccuracy4.setAll(collisionAccuracy * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	hkSimdFloat32 closestDistance;
	closestDistance.load<1>(&distances[quadOut[0]]);
	hkVector4f closestDistance4;
	closestDistance4.setAll(closestDistance);

	curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
	{
		int i = 0;
		do
		{
			hk4xVector2f contacts4;
			contacts4.m_x.load<4>(&contacts_u[i]);
			contacts4.m_y.load<4>(&contacts_v[i]);
			contacts4.setSub(contacts4, point0);

			hkVector4f distance4;
			distance4.load<4>(&distances[i]);
			distance4.sub(closestDistance4);
			distance4.add(collisionAccuracy4);
			hkVector4f invDistance4;
			invDistance4.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance4);
			const hkVector4fComparison& activePoints4 = activePoints[i >> 2];

			hkVector4f dotsOrthoDir;
			hk4xVector2f::dotPerpendicular(p0MinusP1, contacts4, dotsOrthoDir);
			dotsOrthoDir.mul(invDistance4);

			// src: PC_PDB_2019 (0x1419146d0 inline records: each neighbour update is its own block)
			{
				// Q14: Assign cmpGradientDirMax_neighbor1 separately after declaration.
				hkVector4fComparison cmpGradientDirMax_neighbor1;
				cmpGradientDirMax_neighbor1 = dotsOrthoDir.greater(maxGradientDirDots_neighbor1);
				cmpGradientDirMax_neighbor1.setAnd(cmpGradientDirMax_neighbor1, activePoints4);

				maxGradientDirIndices_neighbor1.setSelect(cmpGradientDirMax_neighbor1, curIndices,
					maxGradientDirIndices_neighbor1);
				maxGradientDirDots_neighbor1.setSelect(cmpGradientDirMax_neighbor1, dotsOrthoDir,
					maxGradientDirDots_neighbor1);
			}

			{
				// Q14: Assign cmpGradientDirMax_neighbor2 separately after declaration.
				hkVector4fComparison cmpGradientDirMax_neighbor2;
				cmpGradientDirMax_neighbor2 = dotsOrthoDir.less(maxGradientDirDots_neighbor2);
				cmpGradientDirMax_neighbor2.setAnd(cmpGradientDirMax_neighbor2, activePoints4);

				maxGradientDirIndices_neighbor2.setSelect(cmpGradientDirMax_neighbor2, curIndices,
					maxGradientDirIndices_neighbor2);
				maxGradientDirDots_neighbor2.setSelect(cmpGradientDirMax_neighbor2, dotsOrthoDir,
					maxGradientDirDots_neighbor2);
			}
			curIndices.setAddU32(hkIntVector::getConstant<HK_QUADINT_4>(), curIndices);
			i += 4;
		}
		while (i < numContacts);
	}

	maxGradientDirIndices_neighbor1.broadcastComponentAtVectorMax(maxGradientDirDots_neighbor1);
	maxGradientDirDots_neighbor2.setNeg<4>(maxGradientDirDots_neighbor2);
	maxGradientDirIndices_neighbor2.broadcastComponentAtVectorMax(maxGradientDirDots_neighbor2);

	maxGradientDirIndices_neighbor1.store<1>(&quadOut[2]);
	maxGradientDirIndices_neighbor2.store<1>(&quadOut[3]);
	if (quadOut[1] == quadOut[0])
	{
		return 1;
	}

	int numHits = 4;
	if (quadOut[2] == quadOut[3] || quadOut[0] == quadOut[3] || quadOut[1] == quadOut[3])
	{
		numHits = 3;
	}
	if (quadOut[0] == quadOut[2] || quadOut[1] == quadOut[2])
	{
		quadOut[2] = quadOut[3];
		numHits--;
	}

	if (numHits < 4)
	{
		for (int i = 0; i < numContacts; i++)
		{
			if (vertexIsValid(activePoints, i) == 0)
			{
				continue;
			}
			if (i == quadOut[0] || i == quadOut[1] || i == quadOut[2])
			{
				continue;
			}

			float u = contacts_u[i];
			float v = contacts_v[i];

			if ((u == contacts_u[quadOut[0]] && v == contacts_v[quadOut[0]]) ||
				(u == contacts_u[quadOut[1]] && v == contacts_v[quadOut[1]]) ||
				(u == contacts_u[quadOut[2]] && v == contacts_v[quadOut[2]]))
			{
				continue;
			}
			quadOut[numHits++] = i;
			if (numHits == 4)
			{
				break;
			}
		}
	}
	return numHits;
}

// src: PC_PDB_2019 (mask -> order table read at hknpcollision2dfastprocessutil.inl:1021 and :1043; rows list the set components first)
extern hkUint8 hkVector4ComparisonMask_indexRemap_2[16][4];   // hkVector4ComparisonMask_indexRemap

// src: PC_PDB_2019 (hknpCollision2dUtil_matchContactPointSolverProperties, hknpcollision2dfastprocessutil.inl:78-196, 0x141915740; inlined at :1088)
// Carries the solver properties of the old contact points over to the points of the new quad: an old point keeps its
// properties when the same vertex is in the new quad, or else when a new vertex lies within a fifteenth of the smaller
// body radius of it. Returns the new number of contact points. Parameters, labels and most locals follow the PDB record
// of the out-of-line copy.
static __forceinline int hknpCollision2dUtil_matchContactPointSolverProperties(const hknpManifoldUtilVertices& manifoldVerticesInMemory,
	const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpConvexConvexManifoldCollisionCache* manifoldCache,
	int* newBestQuad, int numContactPoints)
{
	__declspec(align(16)) char propertyBuffer[192];
	manifoldCache->copySolverProperties(propertyBuffer);
	const int oldNumContactPoints = manifoldCache->getNumContactPoints();
	hknpContactPointSolverProperties* oldProperties =
		reinterpret_cast<hknpContactPointSolverProperties*>(propertyBuffer);
	const float* oldImpulses = oldProperties->getImpulsesApplied();
	const float* oldDistanceOffset = oldProperties->getDistanceOffsets(oldNumContactPoints);
	const float* oldPrevFrameRhs = oldProperties->getPrevFrameRhs(oldNumContactPoints);

	manifoldCache->setNumContactPoints(numContactPoints, false);

	float* __restrict newImpulses = manifoldCache->getImpulsesApplied();
	float* __restrict newDistanceOffset = manifoldCache->getDistanceOffsets();
	float* __restrict newPrevFrameRhs = manifoldCache->getPreviousFrameRhs();

	// old points with an impulse first
	hkVector4f impulses;
	impulses.load<4>(oldImpulses);
	hkVector4fComparison hasImpulse = impulses.greaterZero();
	int filter = 0xf >> (4 - oldNumContactPoints);
	const hkUint8* remap = hkVector4ComparisonMask_indexRemap_2[hasImpulse.getMask() & filter];

	int d = 0;
	for (int k = 0; k < oldNumContactPoints; k++)
	{
		int s = remap[k];
		int search = manifoldCache->m_bestQuad[s];
		{
			int i;
			for (i = 0; i < numContactPoints; i++)
			{
				if (search == newBestQuad[i])
				{
					goto MATCH_CONTACT_POINT;
				}
			}
			goto MATCH_DISTANCE_CALCULATIONS;

MATCH_CONTACT_POINT:
			// the same vertex is part of the new quad
			// Q14: Read the old properties and the last quad entry into locals before the stores.
			const float distOff = oldDistanceOffset[s];
			const float prevRhs = oldPrevFrameRhs[s];
			numContactPoints--;
			const int lastQuad = newBestQuad[numContactPoints];
			newImpulses[d] = oldImpulses[s];
			newDistanceOffset[d] = distOff;
			newPrevFrameRhs[d] = prevRhs;
			manifoldCache->m_bestQuad[d] = static_cast<hkUint8>(search);
			newBestQuad[i] = lastQuad;
			d++;
			// drop any further copies of the vertex
			for (; i < numContactPoints; i++)
			{
				if (search == newBestQuad[i])
				{
					newBestQuad[i--] = newBestQuad[--numContactPoints];
				}
			}
			goto NEXT_CONTACT;
		}

MATCH_DISTANCE_CALCULATIONS:
		for (int i = 0; i < numContactPoints; i++)
		{
			int newBest = newBestQuad[i];

			hkSimdFloat32 dist = manifoldVerticesInMemory.distanceBetweenSqrd(search, newBest);
			hkSimdFloat32 objRadiusA;
			objRadiusA.load<1>(&cdBodyA.m_body->m_radiusOfComCenteredBoundingSphere);
			hkSimdFloat32 objRadiusB;
			objRadiusB.load<1>(&cdBodyB.m_body->m_radiusOfComCenteredBoundingSphere);
			hkSimdFloat32 objRadius;
			objRadius.setMin(objRadiusA, objRadiusB);
			objRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			if (dist < objRadius * objRadius)
			{
				// a new vertex lies very close to the old one
				// Q14: Read the old properties into locals first, and advance d before the three stores (PC_PDB_2019 L175-L179 advances it last).
				const float imp = oldImpulses[s];
				const float distOff = oldDistanceOffset[s];
				const float prevRhs = oldPrevFrameRhs[s];
				numContactPoints--;
				const int lastQuad = newBestQuad[numContactPoints];
				manifoldCache->m_bestQuad[d] = static_cast<hkUint8>(newBest);
				d++;
				newImpulses[d - 1] = imp;
				newDistanceOffset[d - 1] = distOff;
				newPrevFrameRhs[d - 1] = prevRhs;
				newBestQuad[i] = lastQuad;
				break;
			}
		}

NEXT_CONTACT:;
	}

	// the remaining new points get fresh properties
	for (int i = 0; i < numContactPoints; i++)
	{
		manifoldCache->m_bestQuad[d] = static_cast<hkUint8>(newBestQuad[i]);
		++d;
	}
	return d;
}

// src: PC_PDB_2019 (hknpCollision2dUtil_computePlanesInA, hknpcollision2dfastprocessutil.inl:46-70, 0x141910a00)
static __forceinline void hknpCollision2dUtil_computePlanesInA(unsigned int bothShapesAreConvexPolytope,
	const hknpShape& shapeA, int faceA, const hknpShape& shapeB, int faceB, const hkTransformf& aTb,
	hkVector4f& planeAinAout, int& minAngleAOut, hkVector4f& planeBinAout, int& minAngleBOut)
{
	hkVector4f planeBinB;
	if (bothShapesAreConvexPolytope)
	{
		const hknpConvexPolytopeShape* polyA = static_cast<const hknpConvexPolytopeShape*>(&shapeA);
		const hknpConvexPolytopeShape* polyB = static_cast<const hknpConvexPolytopeShape*>(&shapeB);
		polyB->hknpConvexPolytopeShape::getFaceInfo(faceB, planeBinB, minAngleBOut);
		polyA->hknpConvexPolytopeShape::getFaceInfo(faceA, planeAinAout, minAngleAOut);
	}
	else
	{
		int minAngleBOutMem;
		hkVector4f planeBinBMem;
		shapeB.getFaceInfo(faceB, planeBinBMem, minAngleBOutMem);

		// src: PC_PDB_2019 (hknpCollision2dUtil_computePlanesInA, 0x141910a00, unrollf_load<4,2>)
		planeBinB.load<4>(&planeBinBMem(0));
		minAngleBOut = minAngleBOutMem;
		int minAngleAOutMem;
		hkVector4f planeAinAMem;
		shapeA.getFaceInfo(faceA, planeAinAMem, minAngleAOutMem);

		planeAinAout.load<4>(&planeAinAMem(0));
		minAngleAOut = minAngleAOutMem;
	}
	hkVector4fUtil::transformPlaneEquation(aTb, planeBinB, planeBinAout);
}

#pragma warning(push)
#pragma warning(disable: 4102)
// src: PC_PDB_2019 (hknpCollision2DFastProcessUtil::collide, hknpcollision2dfastprocessutil.inl:561-1356)
int hknpCollision2DFastProcessUtil::collide(hknpSimulationThreadContext const & tl,
	hknpCvxCvxCollideTimers * __restrict collideTimers, hknpModifierSharedData const & sharedData,
	hkTransformf const & aTb, unsigned int delayProcessCallback, hknpCdBody const & cdBodyA,
	hknpCdBody const & cdBodyB, hknpGskCollisionCache * __restrict cache,
	hknpGskCollisionCache * __restrict cacheOnPpu, hknpManifold * __restrict manifoldOut)
{
	const hknpConvexShape* shapeA = static_cast<const hknpConvexShape*>(cdBodyA.m_leafShape);
	const hknpConvexShape* shapeB = static_cast<const hknpConvexShape*>(cdBodyB.m_leafShape);

	hkcdGsk::GetClosestPointInput ninput;
	hkcdGsk::GetClosestPointOutput gskOutput;
	// src: PC_PDB_2019 (hknpCollision2DFastProcessUtil::collide; canonical hkTransformf assignment)
	ninput.m_aTb = aTb;

	manifoldOut->m_numPoints = 0;
	manifoldOut->m_isNewSurface = 0;
	manifoldOut->m_gskPosition.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
		-hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());

	int faceIdA = -1;
	int faceIdB = -1;
	int origFaceIdA = -1;
	int origFaceIdB = -1;
	int numContactPoints = 0;
	int result = 0;
	bool gskProcessed = false;

	const hknpBody* bodyA = cdBodyA.m_body;
	const hknpBody* bodyB = cdBodyB.m_body;
	// src: PC_PDB_2019 (collide L611: cvxCache after bodyA/bodyB)
	hknpConvexConvexManifoldCollisionCache* cvxCache = static_cast<hknpConvexConvexManifoldCollisionCache*>(cache);

	hkUint32 qualityFlags = cvxCache->m_qualityFlagsOrTriggerFlags.get();
	const int shapeFlags = shapeA->getFlags().get() & shapeB->getFlags().get();
	const int bothShapesAreConvexPolytope = shapeFlags & hknpShape::IS_CONVEX_POLYTOPE_SHAPE;
	const int useSmallFaceIndices = shapeFlags & hknpShape::USE_SMALL_FACE_INDICES;

	hkVector4f planeAinA;
	hkVector4f planeBinA;
	hkVector4f normalWs;
	hkVector4f gskNormalInA;
	hkVector4f normalAinB;

	if (cvxCache->hasManifoldData())
	{
		if (useSmallFaceIndices)
		{
			faceIdA = cvxCache->m_faceIndices >> 8;
			faceIdB = cvxCache->m_faceIndices & 0xff;
		}
		else
		{
			const hknpConvexConvexManifoldCollisionCacheWithFaceIndex* faceCache =
				static_cast<const hknpConvexConvexManifoldCollisionCacheWithFaceIndex*>(cvxCache);
			faceIdA = faceCache->m_faceIdA;
			faceIdB = faceCache->m_faceIdB;
		}
		origFaceIdA = faceIdA;
		origFaceIdB = faceIdB;

		if (!(qualityFlags & (hknpBodyQuality::ENABLE_MOTION_WELDING |
			hknpBodyQuality::FORCE_GSK_SINGLE_POINT_MANIFOLD | hknpBodyQuality::FORCE_GSK_EXECUTION)))
		{
			int angularTim = cvxCache->m_angularTim -
				bodyB->m_timAngle - bodyA->m_timAngle;
			hkVector4f cachedNormal;
			cvxCache->m_normal.unpack(&cachedNormal);
			if (angularTim > 0)
			{
				int minAngleA;
				int minAngleB;
				hknpCollision2dUtil_computePlanesInA(bothShapesAreConvexPolytope, *shapeA, faceIdA, *shapeB, faceIdB,
					ninput.m_aTb, planeAinA, minAngleA, planeBinA, minAngleB);

				// Q14: Declare invLength separately before assigning the result of the call.
				hkSimdFloat32 invLength;
				invLength = cachedNormal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
				gskNormalInA._setRotatedInverseDir(cdBodyA.m_transform->getRotation(), cachedNormal);
				cachedNormal.mul(invLength);
				normalWs = cachedNormal;
				gskNormalInA.mul(invLength);
				normalAinB._setRotatedInverseDir(cdBodyB.m_transform->getRotation(), cachedNormal);
				cvxCache->m_angularTim = static_cast<hkUint8>(angularTim);
				goto FACE_FACE_INTERSECT;
			}
		}
	}
	else
	{
		// The cache is promoted in place. cvxCache already points to that storage.
		cvxCache->promoteTo<hknpConvexConvexManifoldCollisionCache>(useSmallFaceIndices ?
			sizeof(hknpConvexConvexManifoldCollisionCache) : sizeof(hknpConvexConvexManifoldCollisionCacheWithFaceIndex));
	}

RECOMPUTE_DISTANCE_AND_SEPERATING_PLANE:
	{
		hkMultiTimerScopeHelper _multiTimerHelper708(&collideTimers->m_Gsk);

		// src: PC_PDB_2019 (collide L711-L718 declaration order)
		gskProcessed = true;
		hkSimdFloat32 radiusA;
		radiusA.load<1>(&shapeA->m_convexRadius);
		hkSimdFloat32 radiusB;
		radiusB.load<1>(&shapeB->m_convexRadius);
		const hkSimdFloat32 linearTimToDistance = sharedData.m_solverInfo->m_linearTimToDistance;
		hkSimdFloat32 maxContactDistA;
		maxContactDistA.setFromUint16(bodyA->m_maxContactDistance);
		hkSimdFloat32 maxContactDistB;
		maxContactDistB.setFromUint16(bodyB->m_maxContactDistance);
		hkSimdFloat32 maxD;
		maxD.setAdd(maxContactDistA, maxContactDistB);
		maxD.mul(linearTimToDistance);
		hkSimdFloat32 radSum;
		radSum.setAdd(radiusA, radiusB);
		ninput.m_coreCollisionTolerance.setAdd(maxD, radSum);

		const hkcdGsk::GetClosestPointStatus status = hknpConvexConvexShapeBaseInterfaceGetClosestPoint(shapeA, shapeB,
			ninput, &cvxCache->m_gskCache, gskOutput);
		if (status >= hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG)
		{
			const hkSimdFloat32 deltaDist = gskOutput.getDistance() - ninput.m_coreCollisionTolerance;
			hknpMotionUtil::convertDistanceToLinearTIM(*sharedData.m_solverInfo, deltaDist, cvxCache->m_linearTim);
			goto END_OF_FUNCTION_SETUP_MANIFOLD_AND_CVX_MANIFOLD_CACHE;
		}

		normalWs._setRotatedDir(cdBodyA.m_transform->getRotation(), gskOutput.m_normalInA);

		if (cvxCache->m_qualityFlagsOrTriggerFlags.anyIsSet(hknpBodyQuality::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD |
			hknpBodyQuality::FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD))
		{
			const hkSimdFloat32 distance = gskOutput.getDistance();
			hkSimdFloat32 tolerance;
			tolerance.setAdd(sharedData.m_collisionTolerance, radiusA);
			tolerance.add(radiusB);
			if (distance > tolerance)
			{
				const hkTransformf& wTa = *cdBodyA.m_transform;
				hkVector4f pointWs;
				pointWs._setTransformedPos(wTa, gskOutput.m_pointAinA);

				hkVector4f velA;
				cdBodyA.m_motion->_getPointVelocity(pointWs, velA);
				hkVector4f velB;
				cdBodyB.m_motion->_getPointVelocity(pointWs, velB);
				hkVector4f relVel;
				relVel.setSub(velB, velA);
				hkSimdFloat32 approach;
				approach.setDot<3>(relVel, normalWs);
				hkSimdFloat32 travel;
				travel.setMul(approach, sharedData.m_solverInfo->m_deltaTime);
				travel.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), travel);
				hkSimdFloat32 maxDist;
				maxDist.setAdd(travel, tolerance);
				if (gskOutput.m_distance > maxDist)
				{
					cvxCache->m_linearTim = 0;
					collideTimers->m_skippedSinceNoPredictedHit = collideTimers->m_skippedSinceNoPredictedHit + 1;
					goto END_OF_FUNCTION_SETUP_MANIFOLD_AND_CVX_MANIFOLD_CACHE;
				}
			}
		}
		cvxCache->m_linearTim = 0;
		if (qualityFlags & hknpBodyQuality::FORCE_GSK_SINGLE_POINT_MANIFOLD)
		{
			// one contact point at the closest points (lines 780-816)
			hkSimdFloat32 dSubB;
			dSubB.setSub(gskOutput.getDistance(), radiusB);
			hkVector4f nearestOnBinA;
			nearestOnBinA.setSubMul(gskOutput.m_pointAinA, gskOutput.m_normalInA, dSubB);
			hkVector4f positionWs;
			positionWs._setTransformedPos(*cdBodyA.m_transform, nearestOnBinA);
			hkSimdFloat32 sumR;
			sumR.setAdd(radiusA, radiusB);
			hkSimdFloat32 distance;
			distance.setSub(gskOutput.getDistance(), sumR);

			numContactPoints = 1;
			manifoldOut->m_numPoints = 1;
			hkVector4f gskDistance4;
			gskDistance4.setAll(distance);
			gskDistance4.store<4>(manifoldOut->m_distances);
			manifoldOut->m_normal = normalWs;
			manifoldOut->m_positions[0] = positionWs;
			manifoldOut->m_positions[1] = positionWs;
			manifoldOut->m_positions[2] = positionWs;
			manifoldOut->m_positions[3] = positionWs;
			manifoldOut->m_gskPosition.setXYZ_W(positionWs, gskOutput.getDistance());
			distance.store<1>(&manifoldOut->m_minimumDistance);

			if (cvxCache->getNumContactPoints() == 0)
			{
				cvxCache->setNumContactPoints(numContactPoints, false);
			}
			cvxCache->m_normal.pack(normalWs);

			manifoldOut->m_numVerticesOfQuad = 0;
			if (shapeB->getFlags().anyIsSet(hknpShape::IS_TRIANGLE_OR_QUAD_SHAPE))
			{
				const hknpTriangleShape* triangleB = static_cast<const hknpTriangleShape*>(shapeB);
				// src: PC_PDB_2019 hknpTriangleShape::m_planes
				manifoldOut->m_weldNormal._setRotatedDir(cdBodyB.m_transform->getRotation(),
					triangleB->getPlanes()[0]);
				manifoldOut->m_numVerticesOfQuad = triangleB->getNumVerticesOfQuad();
			}
			goto END_OF_FUNCTION_SETUP_MANIFOLD_AND_CVX_MANIFOLD_CACHE;
		}

		// src: PC_PDB_2019 (0x141908560 S_LABEL32 $HK_CONVEX_CONVEX_VIRTUAL_CASE at +0x7e9)
HK_CONVEX_CONVEX_VIRTUAL_CASE:
		gskNormalInA = gskOutput.m_normalInA;
		normalAinB._setRotatedInverseDir(ninput.m_aTb.getRotation(), gskOutput.m_normalInA);
		hkVector4f nearestOnAinA = gskOutput.m_pointAinA;
		// src: PC_PDB_2019 (collide L827: reuse named nearestOnAinA local)
		hkVector4f nearestOnBinA;
		nearestOnBinA.setSubMul(nearestOnAinA, gskNormalInA, gskOutput.getDistance());
		{
			hkVector4f gskPositionWs;
			gskPositionWs._setTransformedPos(*cdBodyA.m_transform, nearestOnBinA);
			manifoldOut->m_gskPosition.setXYZ_W(gskPositionWs, gskOutput.getDistance());
		}

		// src: PC_PDB_2019 (collide local records: normalAinA to planeBinBMem in one nested block, nearestOnBinB in a block inside it)
		{
			hkVector4f normalAinA = gskNormalInA;
			hkVector4f normalBinB;
			normalBinB.setNeg<4>(normalAinB);

			int minAngleAMem;
			// Q14: Store normalAinA into address-taken planeAinAMem via store<4> instead of assigning it (PC_PDB_2019 L853).
			hkVector4f planeAinAMem;
			normalAinA.store<4>(&planeAinAMem(0));
			faceIdA = shapeA->getSupportingFace(normalAinA, nearestOnAinA, &cvxCache->m_gskCache, false, origFaceIdA,
				planeAinAMem, minAngleAMem);

			int minAngleBMem;
			hkVector4f planeBinBMem;
			{
				hkVector4f nearestOnBinB;
				nearestOnBinB._setTransformedInversePos(ninput.m_aTb, nearestOnBinA);
				// Q14: Load normalBinB into address-taken planeBinBMem via load<4> instead of assigning it (PC_PDB_2019 L859).
				planeBinBMem.load<4>(&normalBinB(0));
				faceIdB = shapeB->getSupportingFace(normalBinB, nearestOnBinB, &cvxCache->m_gskCache, true, origFaceIdB,
					planeBinBMem, minAngleBMem);
			}

			// src: PC_PDB_2019 (collide L874-L875: copy minAngleA/minAngleB before planeAinA load and normal pack)
			// Q14: Declare minAngleA and minAngleB separately before assigning them.
			int minAngleA;
			int minAngleB;
			minAngleA = minAngleAMem;
			minAngleB = minAngleBMem;
			// Q14: Reload address-taken planeAinAMem via load<4> (matches hknp idiom in 0x141910a00).
			planeAinA.load<4>(&planeAinAMem(0));
			cvxCache->m_normal.pack(normalWs);

			// src: PC_PDB_2019 (0x141908560 S_LABEL32 $CALC_ANGULAR_TIM at +0x9e1)
CALC_ANGULAR_TIM:
			cvxCache->m_angularTim =
				static_cast<hkUint8>(hknpCvxCollisionProcessHelper::calcAngTimPair(minAngleA, planeAinA,
				normalAinA, minAngleB, planeBinBMem, normalBinB));
		}
	}

FACE_FACE_INTERSECT:
	{
		// src: PC_PDB_2019 (collide L895-L896: initialize distanceOffset before minPrevRhs)
		hkVector4f distanceOffset = hkVector4f::getZero();
		// Q14: Default-init then assign minPrevRhs (distanceOffsetV uses direct copy-init below).
		hkVector4f minPrevRhs;
		minPrevRhs = distanceOffset;

		hknpManifoldUtilVertices manifoldVerticesInMemory;
		int facesChanged = 0;

		hkVector4f planeAinAMem;
		hkcdVertex vAInMemory[16];
		const int numVerticesA = shapeA->getFaceVertices(faceIdA, planeAinAMem, vAInMemory);

		hkVector4f planeBinBMem;
		hkcdVertex vBInMemory[16];
		int numVerticesB;
		if (shapeB->getFlags().anyIsSet(hknpShape::IS_TRIANGLE_OR_QUAD_SHAPE))
		{
			const hknpTriangleShape* triangleB = static_cast<const hknpTriangleShape*>(shapeB);
			manifoldOut->m_weldNormal._setRotatedDir(cdBodyB.m_transform->getRotation(), triangleB->getPlanes()[0]);
			numVerticesB = triangleB->getFaceVertices(faceIdB, planeBinBMem, vBInMemory);
			manifoldOut->m_numVerticesOfQuad = triangleB->getNumVerticesOfQuad();
		}
		else
		{
			numVerticesB = shapeB->getFaceVertices(faceIdB, planeBinBMem, vBInMemory);
			manifoldOut->m_weldNormal.setConstant<HK_QUADREAL_0>();
			manifoldOut->m_numVerticesOfQuad = 0;
		}

		// Q14: Reload address-taken planeAinAMem via load<4> (matches hknp idiom in 0x141910a00).
		planeAinA.load<4>(&planeAinAMem(0));
		hkVector4fUtil::transformPlaneEquation(ninput.m_aTb, planeBinBMem, planeBinA);

		const int numVerticesA4 = (numVerticesA + 3) & ~3;
		const int numVerticesB4 = (numVerticesB + 3) & ~3;
		for (int a = numVerticesA; a < numVerticesA4; a++)
		{
			vAInMemory[a] = vAInMemory[numVerticesA - 1];
		}
		for (int b = numVerticesB; b < numVerticesB4; b++)
		{
			vBInMemory[b] = vBInMemory[numVerticesB - 1];
		}

		// Q14: Name the transform before the call, so it is read before the radius arguments.
		const hkTransformf& worldFromA = *cdBodyA.m_transform;
		// Q14: Declare radiusB and assign it separately before the first build2dVertices call.
		hkSimdFloat32 radiusB;
		radiusB = hkSimdFloat32::fromFloat(shapeB->m_convexRadius);
		hknpFullManifoldUtil::build2dVertices(ninput.m_aTb, worldFromA, gskNormalInA, vAInMemory,
			hkSimdFloat32::fromFloat(shapeA->m_convexRadius), numVerticesA, planeAinA, gskNormalInA, vBInMemory,
			radiusB, numVerticesB, planeBinA, normalAinB, &manifoldVerticesInMemory);

		// src: PC_PDB_2019 (0x141908560 S_LABEL32 $NP_FACE_FACE_INTERSECT at +0x1c70)
NP_FACE_FACE_INTERSECT:
		hknpCollision2DFastProcessUtil_faceFaceIntersect(&manifoldVerticesInMemory, numVerticesA4, numVerticesB4);

		if ((origFaceIdB ^ faceIdB) | (origFaceIdA ^ faceIdA))
		{
			facesChanged = 1;
			// src: PC_PDB_2019 (0x141911160: the first parameter is hknpGskCollisionCache*, the type of cache)
			hknpCollision2DFastProcessUtil_setFaceIndices(cache, useSmallFaceIndices, faceIdA, faceIdB);
		}
		else
		{
			hkSimdFloat32 closestActiveDistance;
			hknpFullManifoldUtil::closestDistanceOfActivePoints(manifoldVerticesInMemory.m_distancesABB,
				numVerticesA4 + numVerticesB4 * 2, manifoldVerticesInMemory.m_isValid, closestActiveDistance);
			if ((sharedData.m_solverInfo->m_collisionAccuracy +
				manifoldVerticesInMemory.m_minDistance) < closestActiveDistance)
			{
				if (!gskProcessed)
				{
					collideTimers->m_rerunGskBecauseOfNormal = collideTimers->m_rerunGskBecauseOfNormal + 1;
					goto RECOMPUTE_DISTANCE_AND_SEPERATING_PLANE;
				}
			}

			if (hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(sharedData, cvxCache,
				manifoldVerticesInMemory, numVerticesA4, numVerticesB4, numVerticesB, closestActiveDistance))
			{
				numContactPoints = cvxCache->getNumContactPoints();

				// put the points that carry an impulse first
				hkVector4f prevImpulses;
				prevImpulses.load<4>(cvxCache->getImpulsesApplied());
				// Q14: Widen the mask to 64 bits before it indexes the table.
				const hkUint64 mask = static_cast<hkUint64>(prevImpulses.greaterZero().getMask()) & (0xf >> (4 -
					numContactPoints));
				// Q14: Compare the four indices of a table row as one 32-bit value (PC_PDB_2019 L1021).
				if (*reinterpret_cast<const hkUint32*>(hkVector4ComparisonMask_indexRemap_2[mask]) != *reinterpret_cast<const hkUint32*>(hkVector4ComparisonMask_indexRemap_2[0]))
				{
					const hkUint8 oldBestQuad0 = cvxCache->m_bestQuad[0];
					const hkUint8 oldBestQuad1 = cvxCache->m_bestQuad[1];
					const hkUint8 oldBestQuad2 = cvxCache->m_bestQuad[2];
					const hkUint8 oldBestQuad3 = cvxCache->m_bestQuad[3];

					__declspec(align(16)) char propertyBuffer[192];
					cvxCache->copySolverProperties(propertyBuffer);
					hknpContactPointSolverProperties* oldProperties =
						reinterpret_cast<hknpContactPointSolverProperties*>(propertyBuffer);
					const float* oldImpulses = oldProperties->getImpulsesApplied();
					const float* oldDistanceOffsets = oldProperties->getDistanceOffsets(numContactPoints);
					const float* oldPrevRhs = oldProperties->getPrevFrameRhs(numContactPoints);

					float* impulses = cvxCache->getImpulsesApplied();
					float* distanceOffsets = cvxCache->getDistanceOffsets();
					float* prevRhs = cvxCache->getPreviousFrameRhs();

					// Q14: PC_PDB_2019 shows one loop over the four entries (L1043-L1049). It is written out here.
					{
						const int newIndex = hkVector4ComparisonMask_indexRemap_2[mask][0];
						if (newIndex != 0)
						{
							impulses[newIndex] = oldImpulses[0];
							distanceOffsets[newIndex] = oldDistanceOffsets[0];
							prevRhs[newIndex] = oldPrevRhs[0];
							cvxCache->m_bestQuad[newIndex] = oldBestQuad0;
						}
					}
					{
						const int newIndex = hkVector4ComparisonMask_indexRemap_2[mask][1];
						if (newIndex != 1)
						{
							impulses[newIndex] = oldImpulses[1];
							distanceOffsets[newIndex] = oldDistanceOffsets[1];
							prevRhs[newIndex] = oldPrevRhs[1];
							cvxCache->m_bestQuad[newIndex] = oldBestQuad1;
						}
					}
					{
						const int newIndex = hkVector4ComparisonMask_indexRemap_2[mask][2];
						if (newIndex != 2)
						{
							impulses[newIndex] = oldImpulses[2];
							distanceOffsets[newIndex] = oldDistanceOffsets[2];
							prevRhs[newIndex] = oldPrevRhs[2];
							cvxCache->m_bestQuad[newIndex] = oldBestQuad2;
						}
					}
					{
						const int newIndex = hkVector4ComparisonMask_indexRemap_2[mask][3];
						if (newIndex != 3)
						{
							impulses[newIndex] = oldImpulses[3];
							distanceOffsets[newIndex] = oldDistanceOffsets[3];
							prevRhs[newIndex] = oldPrevRhs[3];
							cvxCache->m_bestQuad[newIndex] = oldBestQuad3;
						}
					}
				}
				goto NP_EXPORT_BEST_QUAD_VERTICES;
			}
		}

		// src: PC_PDB_2019 (0x141908560 S_LABEL32 $FIND_BEST_QUAD at +0x2d73)
		{
			int newBestQuad[4];
			int totalNumberOfValidPoints = numVerticesA4 + numVerticesB4 * 2;
FIND_BEST_QUAD:
			numContactPoints = hknpGskUtil::findBestQuad2D_isNotFlat2(manifoldVerticesInMemory.m_verticesABB_u,
				manifoldVerticesInMemory.m_verticesABB_v, totalNumberOfValidPoints, manifoldVerticesInMemory.m_isValid,
				manifoldVerticesInMemory.m_distancesABB, sharedData.m_solverInfo->m_collisionAccuracy, newBestQuad,
				&totalNumberOfValidPoints);

			cvxCache->m_scratch2[2] = static_cast<hkUint8>((totalNumberOfValidPoints > 4) ? 5 : 0x33);

			if (!facesChanged)
			{
				numContactPoints = hknpCollision2dUtil_matchContactPointSolverProperties(manifoldVerticesInMemory,
					cdBodyA, cdBodyB, cvxCache, newBestQuad, numContactPoints);
				cvxCache->setNumContactPointsAssumingSameCacheSize(numContactPoints);
			}
			else
			{
				manifoldOut->m_isNewSurface = 1;
				for (int i = 0; i < numContactPoints; i++)
				{
					cvxCache->m_bestQuad[i] = static_cast<hkUint8>(newBestQuad[i]);
				}

				// spread the old impulses evenly over the new points
				const int oldNumContactPoints = cvxCache->getNumContactPoints();
				// src: Fallout4.exe 0x141908560 +0x3bd0 (HK_QUADREAL_0 constant load for impulseSum)
				hkSimdFloat32 impulseSum = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
				hkReal minRhs = 0.0f;
				const float* oldImpulses = cvxCache->getImpulsesApplied();
				const float* oldDistanceOffsets = cvxCache->getDistanceOffsets();
				const float* oldPrevRhs = cvxCache->getPreviousFrameRhs();
				int minIndex = 0;
				int i = 0;
				// Q14: The guard repeats the loop's own first test and does not change behaviour. The scan also steps a second pointer, pPrevRhs.
				if (i < oldNumContactPoints)
				{
					const float* pPrevRhs = oldPrevRhs;
					for (; i < oldNumContactPoints; ++i, ++pPrevRhs)
					{
						hkSimdFloat32 impulse;
						impulse.load<1>(&oldImpulses[i]);
						impulseSum.add(impulse);
						if (*pPrevRhs < minRhs)
						{
							minRhs = *pPrevRhs;
							minIndex = i;
						}
					}
				}
				{
					hkSimdFloat32 rhs;
					rhs.load<1>(&oldPrevRhs[minIndex]);
					minPrevRhs.setAll(rhs);
					hkSimdFloat32 offset;
					offset.load<1>(&oldDistanceOffsets[minIndex]);
					distanceOffset.setAll(offset);
				}

				cvxCache->setNumContactPoints(numContactPoints, false);

				impulseSum.mul(hkSimdFloat32::getConstant(static_cast<hkVectorConstant>(HK_QUADREAL_INV_0 +
					numContactPoints)));
				float* impulses = cvxCache->getImpulsesApplied();
				for (int i = 0; i < numContactPoints; i++)
				{
					impulseSum.store<1>(&impulses[i]);
				}
			}

			for (int i = numContactPoints; i < 4; i++)
			{
				cvxCache->m_bestQuad[i] = cvxCache->m_bestQuad[0];
			}

			if (numContactPoints == 0)
			{
				if (gskProcessed)
				{
					// nothing left of the faces: next time take the single point path
					qualityFlags |= hknpBodyQuality::FORCE_GSK_SINGLE_POINT_MANIFOLD;
					cvxCache->m_angularTim = 0;
					cvxCache->setFaceIndices(0, 0);
					*cvxCache->getVertexMask() = 0;
					if (!useSmallFaceIndices)
					{
						hknpConvexConvexManifoldCollisionCacheWithFaceIndex* faceCache =
							static_cast<hknpConvexConvexManifoldCollisionCacheWithFaceIndex*>(cvxCache);
						// Q14: Clear m_faceIdA and the adjacent m_faceIdB together through one 64-bit cast. Two named assignments compile to the same store here.
						*reinterpret_cast<hkUint64*>(&faceCache->m_faceIdA) = 0;
					}
				}
				goto RECOMPUTE_DISTANCE_AND_SEPERATING_PLANE;
			}
		}

NP_EXPORT_BEST_QUAD_VERTICES:
		manifoldOut->m_numPoints = numContactPoints;
		hknpCollision2DFastProcessUtil_store4PointsAndDistances(manifoldVerticesInMemory, *shapeA, *shapeB,
			cvxCache->m_bestQuad, *cdBodyA.m_transform, gskNormalInA, normalWs, gskProcessed, manifoldOut);

		if (facesChanged)
		{
			float* distanceOffsets = cvxCache->getDistanceOffsets();
			float* prevRhs = cvxCache->getPreviousFrameRhs();

			hkVector4f distanceOffsetV = distanceOffset;
			for (int i = 0; i < numContactPoints; i += 4)
			{
				hkVector4f distance;
				distance.load<4>(&manifoldOut->m_distances[i]);
				distance.sub(distanceOffsetV);
				distance.setMax(distance, minPrevRhs);
				distanceOffsetV.store<4>(&distanceOffsets[i]);
				distance.store<4>(&prevRhs[i]);
			}
		}

		// a second manifold from the silhouette of A around the first one
		// src: PC_PDB_2019 (0x141908560 S_LABEL32 $NP_EXPORT_SILHOUETTE at +0x4697)
NP_EXPORT_SILHOUETTE:
		if (cvxCache->m_qualityFlagsOrTriggerFlags.get(hknpBodyQuality::ENABLE_SILHOUETTE_MANIFOLDS))
		{
			hkcdVertex silhouetteFace[4];
			hkVector4f sum01;
			sum01.setAdd(manifoldOut->m_positions[1], manifoldOut->m_positions[0]);
			hkVector4f center;
			center.setAdd(manifoldOut->m_positions[3], manifoldOut->m_positions[2]);
			center.add(sum01);
			center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>());

			hkVector4f centerInA;
			centerInA._setTransformedInversePos(*cdBodyA.m_transform, center);

			hkVector4f zero;
			zero.setConstant<HK_QUADREAL_0>();
			hkVector4f toOrigin;
			toOrigin.setSub(zero, centerInA);
			// src: PC_PDB_2019 (collide L1253/L1258-L1261: update toOrigin in-place before directions[0..3])
			toOrigin.subMul(gskNormalInA.dot<3>(toOrigin), gskNormalInA);
			hkVector4f directions[4];
			directions[0] = toOrigin;
			directions[1].setCross(toOrigin, gskNormalInA);
			// src: PC_PDB_2019 (collide L1260-L1261: directions[2] before directions[3])
			directions[2].setNeg<4>(directions[0]);
			directions[3].setNeg<4>(directions[1]);

			// Q14: Share one unsigned index between the support search and the later contact conversion.
			hkUint32 silIdx;
			for (silIdx = 0; silIdx < 4; ++silIdx)
			{
				shapeA->getSupportingVertex(directions[silIdx], &silhouetteFace[silIdx]);
			}

			// Q14: Name the transform before the call, so it is read before the radius arguments.
			const hkTransformf& worldFromA = *cdBodyA.m_transform;
			hknpFullManifoldUtil::build2dVertices(ninput.m_aTb, worldFromA, gskNormalInA, silhouetteFace,
				hkSimdFloat32::fromFloat(shapeA->m_convexRadius), 4, planeAinA, gskNormalInA, vBInMemory,
				hkSimdFloat32::fromFloat(shapeB->m_convexRadius), numVerticesB, planeBinA, normalAinB,
				&manifoldVerticesInMemory);
			hknpFullManifoldUtil::faceFaceIntersect_2D(&manifoldVerticesInMemory, numVerticesA4, numVerticesB4);

			int newBestQuad[4];
			int totalNumberOfValidPoints;
			if (hknpGskUtil::findBestQuad2D_isNotFlat2(manifoldVerticesInMemory.m_verticesABB_u,
				manifoldVerticesInMemory.m_verticesABB_v, numVerticesA4 + numVerticesB4 * 2,
				manifoldVerticesInMemory.m_isValid, manifoldVerticesInMemory.m_distancesABB,
				sharedData.m_solverInfo->m_collisionAccuracy, newBestQuad, &totalNumberOfValidPoints))
			{
				hknpManifold* __restrict silhouetteManifold = manifoldOut + 1;
				result++;
				// Q14: Convert the first two silhouette contact indices explicitly and loop over the last two.
				hkUint8 silhouetteQuad[4];
				silhouetteQuad[0] = static_cast<hkUint8>(newBestQuad[0]);
				silhouetteQuad[1] = static_cast<hkUint8>(newBestQuad[1]);
				for (silIdx = 2; silIdx < 4; ++silIdx)
				{
					silhouetteQuad[silIdx] = static_cast<hkUint8>(newBestQuad[silIdx]);
				}
				hknpCollision2DFastProcessUtil_store4PointsAndDistances(manifoldVerticesInMemory, *shapeA, *shapeB,
					silhouetteQuad, *cdBodyA.m_transform, gskNormalInA, normalWs, gskProcessed, silhouetteManifold);
				silhouetteManifold->m_numPoints = 4;
				silhouetteManifold->m_isNewSurface = 0;
				silhouetteManifold->m_materialB = cdBodyB.m_material;
				silhouetteManifold->m_shapeKeyA = cdBodyA.m_shapeKey;
				silhouetteManifold->m_shapeKeyB = cdBodyB.m_shapeKey;
				silhouetteManifold->m_useIncreasedIterations = manifoldOut->m_useIncreasedIterations;
				silhouetteManifold->m_manifoldType = hknpManifoldBase::TYPE_NORMAL;
				manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
				manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
				silhouetteManifold->m_isNewManifold = 0;
				silhouetteManifold->m_collisionCache = cvxCache;

				// pull the silhouette half way towards the closest distance of the main manifold
				hkSimdFloat32 minimumDistance = hkSimdFloat32::fromFloat(manifoldOut->m_minimumDistance);
				hkVector4f minimumDistance4;
				minimumDistance4.setAll(minimumDistance);
				hkVector4f silhouetteDistances;
				silhouetteDistances.load<4>(silhouetteManifold->m_distances);
				const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
				silhouetteDistances.setInterpolate(silhouetteDistances, minimumDistance4, half);
				silhouetteDistances.store<4>(silhouetteManifold->m_distances);
				silhouetteManifold->m_collisionCacheInMainMemory = cvxCache;
			}
		}
	}

END_OF_FUNCTION_SETUP_MANIFOLD_AND_CVX_MANIFOLD_CACHE:
	result = setupManifoldAndCvxManifoldCache(tl, sharedData, cdBodyA, cdBodyB, delayProcessCallback, numContactPoints,
		cvxCache, cacheOnPpu, qualityFlags, manifoldOut, result);
	return result;
}
#pragma warning(pop)
