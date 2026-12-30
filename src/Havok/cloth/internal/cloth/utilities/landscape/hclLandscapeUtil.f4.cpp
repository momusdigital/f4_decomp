// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fbbce0  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#define g_vectorfConstants g_vectorfConstants_2

class hclShape : public hkReferencedObject {
public:
    int m_type;
    struct hclShapeBufferStorage { hkVector4f m_storage[32]; };
};

class hclPlaneShape : public hclShape {
public:
    hkVector4f m_planeEquation;
    explicit hclPlaneShape(const hkVector4f &planeEquation);

    __forceinline hclPlaneShape *createTransformedShape(const hkTransformf &transform, hclShapeBufferStorage &buffer) const {
        hkVector4f planeEquation;
        planeEquation._setRotatedDir(transform.getRotation(), m_planeEquation);
        planeEquation(3) = (m_planeEquation.getComponent(3) - planeEquation.dot<3>(transform.getTranslation())).getReal();
        return new (&buffer) hclPlaneShape(planeEquation);
    }

    __forceinline void getClosestPoint4(const hkVector4f *localPos, const hkVector4f &particleRadii,
        const unsigned short *particleIndices, hkVector4f *pointOnSurface, hkVector4f *normal,
        hkVector4f &signedDistance) const {
        const hkVector4f plane = m_planeEquation;
        const hkSimdFloat32 planeOffset = m_planeEquation.getComponent(3);
        hkVector4Util::dot3_1vs4(plane, localPos[0], localPos[1], localPos[2], localPos[3], signedDistance);
        signedDistance.setAdd(signedDistance, planeOffset);
        normal[0] = plane;
        normal[1] = plane;
        normal[2] = plane;
        normal[3] = plane;
        const hkSimdFloat32 dist0 = signedDistance.getComponent(0);
        const hkSimdFloat32 dist1 = signedDistance.getComponent(1);
        const hkSimdFloat32 dist2 = signedDistance.getComponent(2);
        const hkSimdFloat32 dist3 = signedDistance.getComponent(3);
        pointOnSurface[0].setSubMul(localPos[0], plane, dist0);
        pointOnSurface[1].setSubMul(localPos[1], plane, dist1);
        pointOnSurface[2].setSubMul(localPos[2], plane, dist2);
        pointOnSurface[3].setSubMul(localPos[3], plane, dist3);
    }

    __forceinline void getClosestPoint(const hkVector4f &localPos, const hkSimdFloat32 &particleRadius,
        unsigned short particleIndex, hkVector4f &pointOnSurface, hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
        hkVector4f plane;
        plane.load<4>(&m_planeEquation(0));
        signedDistance = plane.dot4xyz1(localPos);
        normal = m_planeEquation;
        pointOnSurface.setAddMul(localPos, normal, -signedDistance);
    }
};

class hclCollisionConvexes {
  public:
    struct Convex {
        const hclShape *m_convex;
        hkTransformf m_transform;
    };
};

extern const hkSimdFloat32 xmm_38d1b71738d1b71738d1b71738d1b717;
extern const float real_4b38aa3b, real_4e7ddeae;

static __forceinline float contactWeight(float exponent) {
    union {
        int bits;
        float weight;
    } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * real_4b38aa3b + real_4e7ddeae);
    return result.weight;
}

// src: PC_PDB_2019 0x141fbbce0
template <class Shape>
void collideParticlesAndConvex(const hkVector4f *__restrict particlePositions,
                               const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
                               hkAabb16 *__restrict particleAabbs, const hclCollisionConvexes::Convex *convex,
                               const hkSimdFloat32 &radius, const hkSimdFloat32 &collisionTolerance,
                               hkVector4f *__restrict contactPlanes) {
    hclShape::hclShapeBufferStorage buffer;
    const hkSimdFloat32 scale =
        -hkSimdFloat32::getConstant<HK_QUADREAL_2>() / (radius * radius + xmm_38d1b71738d1b71738d1b71738d1b717);
    const Shape *shape =
        static_cast<const Shape *>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);
    const int groupEnd = numActiveParticles - numActiveParticles % 4;
    int i = 0;
    for (; i < groupEnd; i += 4) {
        unsigned short particleIndex[4];
        hkVector4f dists, tolerance;
        hkMxVectorf<4> currentPositions;
        hkMxVectorf<4> surfacePoints;
        hkMxVectorf<4> normals;
        particleIndex[0] = particleAabbs[i + 0].m_key;
        particleIndex[1] = particleAabbs[i + 1].m_key;
        particleIndex[2] = particleAabbs[i + 2].m_key;
        particleIndex[3] = particleAabbs[i + 3].m_key;
        currentPositions.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
        hkMxSinglef<4> zero;
        zero.setZero();
        currentPositions.setW(zero);
        tolerance.setAll(collisionTolerance);
        shape->getClosestPoint4(currentPositions.m_vec.v, tolerance, particleIndex,
                                surfacePoints.m_vec.v, normals.m_vec.v, dists);
        dists.mul(dists);
        dists.mul(scale);

        hkMxRealf<4> weights;
        weights.setReal<0>(hkSimdFloat32::fromFloat(contactWeight(dists.getComponent<0>().getReal())));
        weights.setReal<1>(hkSimdFloat32::fromFloat(contactWeight(dists.getComponent<1>().getReal())));
        weights.setReal<2>(hkSimdFloat32::fromFloat(contactWeight(dists.getComponent<2>().getReal())));
        weights.setReal<3>(hkSimdFloat32::fromFloat(contactWeight(dists.getComponent<3>().getReal())));

        hkMxVectorf<4> offsets;
        hkVector4f depths;
        offsets.setSub(surfacePoints, currentPositions);
        hkVector4Util::dot3_4vs4(offsets.getVector<0>(), normals.getVector<0>(), offsets.getVector<1>(),
                                 normals.getVector<1>(), offsets.getVector<2>(), normals.getVector<2>(),
                                 offsets.getVector<3>(), normals.getVector<3>(), depths);
        hkMxRealf<4> planeDists;
        planeDists.setBroadcast(depths);
        normals.setW(planeDists);

        normals.mul(weights);
        hkVector4f plane0;
        plane0.load<4>(&contactPlanes[particleIndex[0]](0));
        plane0.add(normals.getVector<0>());
        plane0.store<4>(&contactPlanes[particleIndex[0]](0));
        hkVector4f plane1;
        plane1.load<4>(&contactPlanes[particleIndex[1]](0));
        plane1.add(normals.getVector<1>());
        plane1.store<4>(&contactPlanes[particleIndex[1]](0));
        hkVector4f plane2;
        plane2.load<4>(&contactPlanes[particleIndex[2]](0));
        plane2.add(normals.getVector<2>());
        plane2.store<4>(&contactPlanes[particleIndex[2]](0));
        hkVector4f plane3;
        plane3.load<4>(&contactPlanes[particleIndex[3]](0));
        plane3.add(normals.getVector<3>());
        plane3.store<4>(&contactPlanes[particleIndex[3]](0));
    }
    for (i = groupEnd; i < numActiveParticles; ++i) {
        unsigned short particleIndex = particleAabbs[i].m_key;
        hkSimdFloat32 dist;
        hkVector4f cur;
        const hkVector4f &position = particlePositions[particleIndex];
        cur.setXYZ_0(position);
        hkVector4f pos;
        hkVector4f normal;
        shape->getClosestPoint(cur, collisionTolerance, particleIndex, pos, normal, dist);
        dist = dist * dist * scale;
        hkVector4f weight;
        weight.setAll(contactWeight(dist.getReal()));
        hkVector4f offset;
        offset.setSub(pos, cur);
        hkVector4f plane = normal;
        plane.setW(offset.dot<3>(normal));
        plane.mul(weight);
        contactPlanes[particleIndex].add(plane);
    }
}

template void collideParticlesAndConvex<hclPlaneShape>(const hkVector4f *__restrict,
                                                        const hkVector4f *__restrict, int,
                                                        hkAabb16 *__restrict,
                                                        const hclCollisionConvexes::Convex *,
                                                        const hkSimdFloat32 &, const hkSimdFloat32 &,
                                                        hkVector4f *__restrict);
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
