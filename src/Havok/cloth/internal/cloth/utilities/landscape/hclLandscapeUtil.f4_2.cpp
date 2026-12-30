// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fbc3e0  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject {
  public:
    int m_type;
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};

class hkSphere {
  public:
    hkVector4f m_pos;
};

extern const hkVector4f hclShape_s_kEpsilon;

class hclSphereShape : public hclShape {
    hkSphere m_sphere;

  public:
    explicit hclSphereShape(const hkSphere &sphere);

    __forceinline hclSphereShape *createTransformedShape(const hkTransformf &transform,
                                                         hclShapeBufferStorage &buffer) const {
        hkSphere sphere;
        sphere.m_pos._setTransformedPos(transform, m_sphere.m_pos);
        sphere.m_pos(3) = m_sphere.m_pos(3);
        return new (&buffer) hclSphereShape(sphere);
    }

    __forceinline void getClosestPoint(const hkVector4f &localPos, const hkSimdFloat32 &particleRadius,
                                       unsigned short particleIndex, hkVector4f &pointOnSurface,
                                       hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
        const hkVector4f center = m_sphere.m_pos;
        const hkSimdFloat32 sphereRadius = hkSimdFloat32::fromFloat(m_sphere.m_pos(3));
        normal.setSub(localPos, center);
        const hkSimdFloat32 lengthSquared = normal.lengthSquared<3>();
        signedDistance = lengthSquared.sqrtInverse();
        normal.mul(signedDistance);
        signedDistance = lengthSquared * signedDistance;
        signedDistance.sub(sphereRadius);
        pointOnSurface.setAddMul(center, normal, sphereRadius);
    }

    __forceinline void getClosestPoint4(const hkVector4f localPos[4], const hkVector4f &particleRadii,
                                        const hkUint16 particleIndices[4], hkVector4f pointOnSurface[4],
                                        hkVector4f normal[4], hkVector4f &signedDistance) const {
        const hkVector4f &c = m_sphere.m_pos;
        hkVector4f radius;
        radius.setAll(hkSimdFloat32::fromFloat(c(3)));

        hkMxVectorf<4> directions;
        hkMxVectorf<4> positions;
        positions.moveLoad(localPos);
        directions.setSub(positions, hkMxSinglef<4>(c));
        hkVector4f lengthSquared, inverseLength;
        hkVector4fUtil::dot3_4vs4(directions.getVector<0>(), directions.getVector<0>(),
                                  directions.getVector<1>(), directions.getVector<1>(),
                                  directions.getVector<2>(), directions.getVector<2>(),
                                  directions.getVector<3>(), directions.getVector<3>(), lengthSquared);
        lengthSquared.add(hclShape_s_kEpsilon);
        inverseLength.setSqrtInverse(lengthSquared);
        hkVector4f length;
        length.setMul(inverseLength, lengthSquared);
        directions.m_vec.v[0].mul(inverseLength.getComponent<0>());
        directions.m_vec.v[1].mul(inverseLength.getComponent<1>());
        directions.m_vec.v[2].mul(inverseLength.getComponent<2>());
        directions.m_vec.v[3].mul(inverseLength.getComponent<3>());
        directions.moveStore(normal);
        pointOnSurface[0].setAddMul(c, normal[0], radius);
        pointOnSurface[1].setAddMul(c, normal[1], radius);
        pointOnSurface[2].setAddMul(c, normal[2], radius);
        pointOnSurface[3].setAddMul(c, normal[3], radius);
        signedDistance.setSub(length, radius);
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

// src: PC_PDB_2019 0x141fbc3e0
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

        normals.m_vec.v[0].mul(weights.getReal<0>());
        normals.m_vec.v[1].mul(weights.getReal<1>());
        normals.m_vec.v[2].mul(weights.getReal<2>());
        normals.m_vec.v[3].mul(weights.getReal<3>());
        hkVector4f &plane0 = contactPlanes[particleIndex[0]];
        plane0.add(normals.getVector<0>());
        contactPlanes[particleIndex[1]].add(normals.getVector<1>());
        hkVector4f &plane2 = contactPlanes[particleIndex[2]];
        plane2.add(normals.getVector<2>());
        hkVector4f &plane3 = contactPlanes[particleIndex[3]];
        plane3.add(normals.getVector<3>());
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

template void collideParticlesAndConvex<hclSphereShape>(const hkVector4f *__restrict,
                                                        const hkVector4f *__restrict, int,
                                                        hkAabb16 *__restrict,
                                                        const hclCollisionConvexes::Convex *,
                                                        const hkSimdFloat32 &, const hkSimdFloat32 &,
                                                        hkVector4f *__restrict);
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
