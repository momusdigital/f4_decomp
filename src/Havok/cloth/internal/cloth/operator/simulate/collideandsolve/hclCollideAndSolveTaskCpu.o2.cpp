// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142026100  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject {
  public:
    int m_type;
    struct hclShapeBufferStorage {
        __declspec(align(16)) char m_storage[512];
    };
};

extern const hkVector4f hclShape_s_kEpsilon;

class hclCapsuleShape : public hclShape {
    hkVector4f m_start, m_end, m_dir;
    float m_radius, m_capLenSqrdInv;

  public:
    hclCapsuleShape(const hkVector4f &start, const hkVector4f &end,
                    float radius) throw(); // Q14: The placement constructor has no exception cleanup.

    __forceinline hclCapsuleShape *createTransformedShape(hkTransformf transform,
                                                          hclShapeBufferStorage &buffer) const {
        hkVector4f start, end;
        const hkRotationf rotation = transform.getRotation();
        const hkVector4f &translation = transform.getTranslation();
        start._setRotatedDir(rotation, m_start);
        start.add(translation);
        end._setRotatedDir(rotation, m_end);
        end.add(translation);
        return new (&buffer) hclCapsuleShape(start, end, m_radius);
    }

    __forceinline void getClosestPoint(const hkVector4f &localPos, hkVector4f &pointOnSurface,
                                       hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
        hkSimdFloat32 capsuleRadius;
        capsuleRadius.setFromFloat(m_radius);
        hkVector4f axis, delta, center;
        axis.setSub(m_end, m_start);
        delta.setSub(localPos, m_start);
        float t = delta.dot<3>(axis).getReal() * m_capLenSqrdInv;
        t = hkMath::clamp(t, 0.0f, 1.0f);
        center.setAddMul(m_start, axis, hkSimdFloat32(t));
        normal.setSub(localPos, center);
        signedDistance = normal.normalizeWithLength<3>();
        signedDistance.sub(capsuleRadius);
        pointOnSurface.setAddMul(center, normal, capsuleRadius);
    }

    __forceinline void getClosestPoint4(const hkVector4f localPos[4], hkVector4f pointOnSurface[4],
                                        hkVector4f outNormals[4], hkVector4f &signedDistance) const {
        hkVector4f normal[4];
        hkVector4f axis, delta[4], centers[4], t;
        hkVector4f dimensions;
        dimensions.load<4>(&m_radius);
        const hkSimdFloat32 capsuleRadius = dimensions.getComponent<0>();
        const hkSimdFloat32 inverseLengthSquared = dimensions.getComponent<1>();
        axis.setSub(m_end, m_start);
        delta[1].setSub(localPos[1], m_start);
        delta[0].setSub(localPos[0], m_start);
        delta[2].setSub(localPos[2], m_start);
        delta[3].setSub(localPos[3], m_start);
        hkVector4fUtil::dot3_1vs4(axis, delta[0], delta[1], delta[2], delta[3], t);
        t.mul(inverseLengthSquared);
        t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
        t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());
        centers[0].setAddMul(m_start, axis, t.getComponent(0));
        centers[1].setAddMul(m_start, axis, t.getComponent(1));
        centers[2].setAddMul(m_start, axis, t.getComponent(2));
        centers[3].setAddMul(m_start, axis, t.getComponent(3));
        normal[0].setSub(localPos[0], centers[0]);
        normal[1].setSub(localPos[1], centers[1]);
        normal[2].setSub(localPos[2], centers[2]);
        normal[3].setSub(localPos[3], centers[3]);
        hkVector4f lengthSquared, inverseLength;
        hkVector4fUtil::dot3_4vs4(normal[0], normal[0], normal[1], normal[1], normal[2], normal[2],
                                  normal[3], normal[3], lengthSquared);
        lengthSquared.add(hclShape_s_kEpsilon);
        inverseLength.setSqrtInverse(lengthSquared);
        normal[0].mul(inverseLength.getComponent<0>());
        normal[1].mul(inverseLength.getComponent<1>());
        normal[2].mul(inverseLength.getComponent<2>());
        normal[3].mul(inverseLength.getComponent<3>());
        hkVector4f length;
        length.setMul(lengthSquared, inverseLength);
        for (int i = 0; i < 4; ++i)
            outNormals[i] = normal[i];
        pointOnSurface[0].setAddMul(centers[0], normal[0], capsuleRadius);
        pointOnSurface[1].setAddMul(centers[1], normal[1], capsuleRadius);
        pointOnSurface[2].setAddMul(centers[2], normal[2], capsuleRadius);
        pointOnSurface[3].setAddMul(centers[3], normal[3], capsuleRadius);
        hkVector4f radius;
        radius.setBroadcast<0>(dimensions);
        signedDistance.setSub(length, radius);
    }
};

class hclCollidable : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape *m_shape;
    __forceinline hkVector4f getPointVelocity(const hkVector4f &contactPoint) const {
        hkVector4f arm, velocity;
        arm.setSub(contactPoint, m_transform.getTranslation());
        velocity.setCross(m_angularVelocity, arm);
        velocity.add(m_linearVelocity);
        return velocity;
    }
};
struct hclSimClothData : public hkReferencedObject {
    struct ParticleData {
        float m_mass, m_invMass, m_radius, m_friction;
    };
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond, m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled, m_landscapeCollisionEnabled, m_transferMotionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
struct hclSimClothInstance : public hkReferencedObject {
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
};
template <class T> struct hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
};

struct hclContactPointSet {
    struct ContactPoint {
        hkVector4f m_contactPoint, m_contactNormal, m_contactVelocity;
    };
};
class hclPinchedContactHandlerCPU {
  public:
    hkBool *m_contactEnabledInOut;
    hkBool *m_particlePinchedInOut;
    char *m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint *m_contactPointsOut;
    hkUint16 m_minPinchedParticleIndex;

    __forceinline void handleContact(const hclCollidable &collidable, hkUint16 particleIndex,
                                     hkVector4f contactPoint, hkVector4f contactNormal,
                                     const float &signedDistance) {
        hkVector4f velocity = collidable.getPointVelocity(contactPoint);
        particleIndex -= m_minPinchedParticleIndex;
        hkBool &enabled = m_contactEnabledInOut[particleIndex];
        hkBool &pinched = m_particlePinchedInOut[particleIndex];
        char &currentPriority = m_contactPinchPriorityInOut[particleIndex];
        char priority = collidable.m_pinchDetectionPriority;
        hkSimdFloat32 radius = hkSimdFloat32::convert(_mm_set1_ps(collidable.m_pinchDetectionRadius));
        hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_set1_ps(signedDistance));
        pinched = currentPriority >= 0;
        if (priority > currentPriority) {
            currentPriority = priority;
            const hkVector4fComparison mask = (distance + radius).signBitSet();
            hclContactPointSet::ContactPoint &contact = m_contactPointsOut[particleIndex];
            hkVector4f selectedPoint;
            selectedPoint.setSelect(mask, contactPoint, contact.m_contactPoint);
            contact.m_contactPoint = selectedPoint;
            contactNormal.setSelect(mask, contactNormal, contact.m_contactNormal);
            contact.m_contactNormal = contactNormal;
            velocity.setSelect(mask, velocity, contact.m_contactVelocity);
            contact.m_contactVelocity = velocity;
            enabled = mask.anyIsSet() != 0;
        } else if (priority == currentPriority) {
            enabled = false;
        }
    }
};

template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *, const hkLocalArray<hkUint16> &,
                                      const hkLocalArray<float> &, const hkLocalArray<float> &,
                                      hclSimClothInstance *, float, Handler &);

// The separate entry point needs external linkage because the calling unit is absent.
// src: PC_PDB_2019 0x142026100
template <>
void _collideAndSolveSingleCollidable<hclCapsuleShape, hclPinchedContactHandlerCPU>(
    const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles,
    const hkLocalArray<float> &radii, const hkLocalArray<float> &frictions,
    hclSimClothInstance *simClothInstance, float timestepf,
    hclPinchedContactHandlerCPU &contactHandler) {
    hclShape::hclShapeBufferStorage buffer;
    const hclCapsuleShape *shape = static_cast<const hclCapsuleShape *>(pCollidable->m_shape)
                                       ->createTransformedShape(pCollidable->m_transform, buffer);
    hkVector4f *const &positions = simClothInstance->m_particlePositions.begin();
    hkSimdFloat32 pinchRadius = hkSimdFloat32::fromFloat(pCollidable->m_pinchDetectionRadius);
    const hkUint16 *indices = particles.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 i = 0; i < numBatches; ++i) {
        hkVector4f radius;
        radius.load<4, HK_IO_SIMD_ALIGNED>(&radii[4 * i]);
        const hkUint16 ids[4] = {indices[0], indices[1], indices[2], indices[3]};
        indices += 4;
        const hkVector4f *sources[4];
        for (int lane = 0; lane < 4; ++lane)
            sources[lane] = &positions[ids[lane]];
        hkVector4f localPos[4];
        for (int lane = 0; lane < 4; ++lane)
            localPos[lane] = *sources[lane];
        hkVector4f normals[4], contacts[4], signedDistances;
        shape->getClosestPoint4(localPos, contacts, normals, signedDistances);
        signedDistances.sub(radius);
        hkVector4f pinchRadii;
        pinchRadii.setAll(pinchRadius);
        signedDistances.sub(pinchRadii);
        const int mask = signedDistances.lessZero().getMask();
        if (mask & 1)
            contactHandler.handleContact(*pCollidable, ids[0], contacts[0], normals[0],
                                         signedDistances(0));
        if (mask & 2)
            contactHandler.handleContact(*pCollidable, ids[1], contacts[1], normals[1],
                                         signedDistances(1));
        if (mask & 4)
            contactHandler.handleContact(*pCollidable, ids[2], contacts[2], normals[2],
                                         signedDistances(2));
        if (mask & 8)
            contactHandler.handleContact(*pCollidable, ids[3], contacts[3], normals[3],
                                         signedDistances(3));
    }
    const hkUint16 &remainder = static_cast<hkUint16>(particles.getSize() & 3);
    for (hkUint16 i = 0; i < int(remainder); ++i) {
        const hkUint16 index = *indices++;
        const hclSimClothData::ParticleData &data =
            simClothInstance->m_simClothData->m_particleDatas[index];
        const hkVector4f &position = simClothInstance->m_particlePositions[index];
        const hkSimdFloat32 &particleRadius = hkSimdFloat32::fromFloat(data.m_radius);
        hkVector4f normal, contact;
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(position, contact, normal, signedDistance);
        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchRadius);
        const float separation = signedDistance.getReal();
        if (!(separation >= 0.0f))
            contactHandler.handleContact(*pCollidable, index, contact, normal, separation);
    }
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
