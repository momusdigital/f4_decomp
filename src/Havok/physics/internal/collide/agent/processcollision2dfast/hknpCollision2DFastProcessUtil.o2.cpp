// Functions of Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCollision2DFastProcessUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141910ba0  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:231
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// src: PC_PDB_2019 0x141910ba0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCollision2DFastProcessUtil

class hkRefCountedProperties;








// src: PC_PDB_2019 0x141910ba0 (hknpcollision2dfastprocessutil.inl:231)
void hknpCollision2DFastProcessUtil_store4PointsAndDistances(
    const hknpManifoldUtilVertices& manifoldVerticesInMemory,
    const hknpShape& shapeA,
    const hknpShape& shapeB,
    const unsigned char* newBestQuad,
    const hkTransformf& transform,
    const hkVector4f& normalInA,
    const hkVector4f& normalInWs,
    bool gskProcessed,
    hknpManifold* __restrict manifoldOut)
{
    hkVector4f p0; manifoldVerticesInMemory.getVertexWs(newBestQuad[0], p0);
    hkVector4f p1; manifoldVerticesInMemory.getVertexWs(newBestQuad[1], p1);
    hkVector4f p2; manifoldVerticesInMemory.getVertexWs(newBestQuad[2], p2);
    hkVector4f p3; manifoldVerticesInMemory.getVertexWs(newBestQuad[3], p3);

    manifoldOut->m_positions[0] = p0;
    manifoldOut->m_positions[1] = p1;
    manifoldOut->m_positions[2] = p2;
    manifoldOut->m_positions[3] = p3;

    hkSimdFloat32 radiusA; radiusA.load<1>(&shapeA.m_convexRadius);
    hkSimdFloat32 radiusB; radiusB.load<1>(&shapeB.m_convexRadius);
    radiusB = radiusB + radiusA;

    hkSimdFloat32 d3; d3.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[3]]);
    hkSimdFloat32 d2; d2.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[2]]);
    hkSimdFloat32 d1; d1.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[1]]);
    hkSimdFloat32 d0; d0.setFromFloat(manifoldVerticesInMemory.m_distancesABB[newBestQuad[0]]);
    hkVector4f distances2; distances2.set(d0, d1, d2, d3);

    if (!gskProcessed)
    {
        int mdistance = distances2.getIndexOfMinComponent<4>();
        distances2.setSub(distances2, radiusB);
        hkSimdFloat32 minD = distances2.getComponent(mdistance);
        manifoldOut->m_gskPosition.setXYZ_W(manifoldOut->m_positions[mdistance], minD);
        minD.store<1>(&manifoldOut->m_minimumDistance);
    }
    else
    {
        distances2.setSub(distances2, radiusB);
        distances2.horizontalMin<4>().store<1>(&manifoldOut->m_minimumDistance);
    }

    manifoldOut->m_normal = normalInWs;
    distances2.store<4>(manifoldOut->m_distances);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141912080  Havok/physics/internal/collide/fullmanifoldutil/hknpFullManifoldUtil.inl:348
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpFullManifoldUtil_build2dVertices {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCollision2DFastProcessUtil
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
typedef char sz_mvVerts[sizeof(hknpManifoldUtilVertices) == 0x450 ? 1 : -1];
typedef char off_mvIsValid[offsetof(hknpManifoldUtilVertices, m_isValid) == 0xa0 ? 1 : -1];
typedef char off_mvDistAbb[offsetof(hknpManifoldUtilVertices, m_distancesABB) == 0x160 ? 1 : -1];
typedef char off_mvVertsB[offsetof(hknpManifoldUtilVertices, m_verticesB) == 0x220 ? 1 : -1];
typedef char off_mvU[offsetof(hknpManifoldUtilVertices, m_verticesABB_u) == 0x2c0 ? 1 : -1];
typedef char off_mvV[offsetof(hknpManifoldUtilVertices, m_verticesABB_v) == 0x380 ? 1 : -1];


// src: PC_PDB_2019 (hknpfullmanifoldutil.inl:348, 0x141912080)
struct hknpFullManifoldUtil
{
    static void build2dVertices(const hkTransformf& aTb, const hkTransformf& wTa, const hkVector4f& gskNormalInAIn,
        const hkVector4f* __restrict const vA, const hkSimdFloat32& radiusA, const int numVerticesA, const hkVector4f& planeA, const hkVector4f& normalA,
        const hkVector4f* __restrict const vB, const hkSimdFloat32& radiusB, const int numVerticesB, const hkVector4f& planeB, const hkVector4f& normalB,
        hknpManifoldUtilVertices* __restrict vOut);
};

// src: PC_PDB_2019 0x141912080 hknpFullManifoldUtil::build2dVertices (hknpfullmanifoldutil.inl:348; signature, locals and inlined calls)
// Projects face A and face B (four vertices at a time) onto a 2D frame perpendicular to the GSK normal.
void hknpFullManifoldUtil::build2dVertices(const hkTransformf& aTb, const hkTransformf& wTa, const hkVector4f& gskNormalInAIn,
    const hkVector4f* __restrict const vA, const hkSimdFloat32& radiusA, const int numVerticesA, const hkVector4f& planeA, const hkVector4f& normalA,
    const hkVector4f* __restrict const vB, const hkSimdFloat32& radiusB, const int numVerticesB, const hkVector4f& planeB, const hkVector4f& normalB,
    hknpManifoldUtilVertices* __restrict vOut)
{
    hkVector4f gskNormalInA = gskNormalInAIn;

    hkVector4f vAxis_A;
    hkVector4f uAxis_A;
    hkVector4f scaledPlaneA;
    hkVector4f scaledPlaneB;
    hkVector4f vA0_Bs;
    hkSimdFloat32 maxB0123;
    hkSimdFloat32 minA0123;
    hkVector4fComparison isZero;
    int numTries = 0;

BUILD_2D_VERTICES:
    hkVector4fUtil::calculatePerpendicularNormalizedVectors<true>(gskNormalInA, uAxis_A, vAxis_A);

    hkSimdFloat32 dotA = planeA.dot<3>(gskNormalInA);
    hkSimdFloat32 dotB = planeB.dot<3>(gskNormalInA);

    hkSimdFloat32 invA; invA.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dotA);
    hkSimdFloat32 invB; invB.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dotB);

    hkSimdFloat32 dotASqrd = dotA * dotA;
    hkSimdFloat32 dotBSqrd = dotB * dotB;

    {
        const hkVector4fComparison isZeroA = dotASqrd.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        const hkVector4fComparison isZeroB = dotBSqrd.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        scaledPlaneA.setMul(-invA, planeA);
        scaledPlaneB.setMul(invB, planeB);
        isZero.setOr(isZeroB, isZeroA);
    }

    hkVector4f vA0 = vA[0];
    hkVector4f vA0_As = vA0;
    hkVector4f vA1 = vA[1];
    // Q14: Load vA[3] before vA[2] to match the vertex-load evaluation order in the listing.
    hkVector4f vA3 = vA[3];
    hkVector4f vA2 = vA[2];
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
        numTries++;
        if (numTries < 10)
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
        hkVector4f distA; hkVector4fUtil::dot4xyz1_1vs4(scaledPlaneB, vA0, vA1, vA2, vA3, distA);
        distA.store<4>(&vOut->m_distancesABB[0]);

        vA1.sub(vA0); vA2.sub(vA0); vA3.sub(vA0); vA0.setZero();

        vB0.sub(vA0_Bs); vB1.sub(vA0_Bs); vB2.sub(vA0_Bs); vB3.sub(vA0_Bs);

        scaledPlaneA_Bs._setRotatedInverseDir(aTb.getRotation(), scaledPlaneA);
        hkVector4f distB; hkVector4fUtil::dot3_1vs4(scaledPlaneA_Bs, vB0, vB1, vB2, vB3, distB);

        // extent of both faces along their own normals
        {
            hkSimdFloat32 minA01; minA01.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), normalA.dot<3>(vA1));
            hkSimdFloat32 minA23; minA23.setMin(normalA.dot<3>(vA2), normalA.dot<3>(vA3));
            minA0123.setMin(minA01, minA23);

            // Q14: Split first-4 normalB dot products into locals (dB3 before dB2) matching the listing evaluation order.
            hkSimdFloat32 dB0 = normalB.dot<3>(vB0);
            hkSimdFloat32 dB1 = normalB.dot<3>(vB1);
            hkSimdFloat32 maxB01; maxB01.setMax(dB0, dB1);
            hkSimdFloat32 dB3 = normalB.dot<3>(vB3);
            hkSimdFloat32 dB2 = normalB.dot<3>(vB2);
            hkSimdFloat32 maxB23; maxB23.setMax(dB2, dB3);
            maxB0123.setMax(maxB01, maxB23);
        }

        distB.store<4>(&vOut->m_distancesB[0](0));

        uAxis_B._setRotatedInverseDir(aTb.getRotation(), uAxis_A);
        vAxis_B._setRotatedInverseDir(aTb.getRotation(), vAxis_A);

        hk4xVector2f h; h.set(uAxis_A, vAxis_A, vA0, vA1, vA2, vA3); vOut->set4VerticesAbb(0, h);
        vOut->m_verticesB[0].set(uAxis_B, vAxis_B, vB0, vB1, vB2, vB3);

        // the output frame in world space: the axes are projected along the GSK normal onto plane B
        hkVector4f uAxisProjected; uAxisProjected.setSubMul(uAxis_A, gskNormalInA, scaledPlaneB.dot<3>(uAxis_A));
        hkVector4f vAxisProjected; vAxisProjected.setSubMul(vAxis_A, gskNormalInA, scaledPlaneB.dot<3>(vAxis_A));
        hkVector4f uAxisWs; uAxisWs._setRotatedDir(wTa.getRotation(), uAxisProjected);
        hkVector4f vAxisWs; vAxisWs._setRotatedDir(wTa.getRotation(), vAxisProjected);

        hkVector4f normalWs; normalWs._setRotatedDir(wTa.getRotation(), gskNormalInA);

        hkSimdFloat32 distA0toPlaneB = distA.getComponent<0>();
        hkVector4f vA0_Ws; vA0_Ws._setTransformedPos(wTa, vA0_As);
        hkVector4f vA0_projectedOnB_Ws; vA0_projectedOnB_Ws.setSubMul(vA0_Ws, normalWs, distA0toPlaneB - radiusB);

        normalWs.store<4>(&vOut->m_normalWs(0));
        vA0_projectedOnB_Ws.store<4>(&vOut->m_pos0Ws(0));
        uAxisWs.store<4>(&vOut->m_uAxisWs(0));
        vAxisWs.store<4>(&vOut->m_vAxisWs(0));
    }

    for (int i = 4; i < numVerticesA; i += 4)
    {
        hkVector4f vA0; vA0.load<4>(&vA[i](0));
        hkVector4f vA1; vA1.load<4>(&vA[i + 1](0));
        hkVector4f vA2; vA2.load<4>(&vA[i + 2](0));
        hkVector4f vA3; vA3.load<4>(&vA[i + 3](0));

        hkVector4f distA; hkVector4fUtil::dot4xyz1_1vs4(scaledPlaneB, vA0, vA1, vA2, vA3, distA);
        vA0.sub(vA0_As); vA1.sub(vA0_As); vA2.sub(vA0_As); vA3.sub(vA0_As);

        hkSimdFloat32 minA01; minA01.setMin(minA0123, normalA.dot<3>(vA1));
        hkSimdFloat32 minA23; minA23.setMin(normalA.dot<3>(vA2), normalA.dot<3>(vA3));
        minA0123.setMin(minA01, minA23);

        hk4xVector2f h; h.set(uAxis_A, vAxis_A, vA0, vA1, vA2, vA3);

        // src: PC_PDB_2019 (hknpfullmanifoldutil.inl:515-517): the original calls set4VerticesAbb(i, h) before the two
        // direct stores; in this out-of-line copy the optimiser removes the call's stores as dead.
        vOut->set4VerticesAbb(i, h);
        h.m_x.store<4>(&vOut->m_verticesABB_u[i]);
        h.m_y.store<4>(&vOut->m_verticesABB_v[i]);
        distA.store<4>(&vOut->m_distancesABB[i]);
    }

    for (int i = 4; i < numVerticesB; i += 4)
    {
        hkVector4f vB0; vB0.load<4>(&vB[i](0));
        hkVector4f vB1; vB1.load<4>(&vB[i + 1](0));
        hkVector4f vB2; vB2.load<4>(&vB[i + 2](0));
        hkVector4f vB3; vB3.load<4>(&vB[i + 3](0));

        vB0.sub(vA0_Bs); vB1.sub(vA0_Bs); vB2.sub(vA0_Bs); vB3.sub(vA0_Bs);

        hkVector4f distB; hkVector4fUtil::dot3_1vs4(scaledPlaneA_Bs, vB0, vB1, vB2, vB3, distB);

        hkSimdFloat32 maxB01; maxB01.setMax(normalB.dot<3>(vB0), normalB.dot<3>(vB1));
        hkSimdFloat32 maxB23; maxB23.setMax(normalB.dot<3>(vB2), normalB.dot<3>(vB3));
        hkSimdFloat32 newMaxB; newMaxB.setMax(maxB01, maxB23);
        maxB0123.setMax(maxB0123, newMaxB);

        vOut->m_verticesB[i >> 2].set(uAxis_B, vAxis_B, vB0, vB1, vB2, vB3);
        distB.store<4>(&vOut->m_distancesB[0](i));
    }

    vOut->m_minDistance.setSub(minA0123, maxB0123);
}
}   // namespace ns_hknpFullManifoldUtil_build2dVertices
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
