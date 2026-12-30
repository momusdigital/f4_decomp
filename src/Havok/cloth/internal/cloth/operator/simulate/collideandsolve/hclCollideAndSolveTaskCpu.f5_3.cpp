// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14202a860  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject {
  public:
    int m_type;
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};

class hclPlaneShape : public hclShape {
  public:
    hkVector4f m_planeEquation;
    explicit hclPlaneShape(const hkVector4f &plane);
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
};
struct hclSimClothData : public hkReferencedObject {
    struct ParticleData {
        float m_mass, m_invMass, m_radius, m_friction;
    };
    char m_simulationInfo[32];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};
struct hclSimClothInstance : public hkReferencedObject {
    const hclSimClothData *m_simClothData;
    hkArray<hkVector4f> m_particlePositions, m_particlePositionsPrevious;
};
template <class T> struct hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
};
class hclRegularContactHandler {
  public:
    static __forceinline void solve(const hclCollidable &pCollidable, hkVector4f &position,
                                    hkVector4f &previous, const hkVector4f &surface, const hkVector4f &normal,
                                    const hkSimdFloat32 &radius, const float &frictionValue,
                                    const hkSimdFloat32 &timestepf) {
        const hkSimdFloat32 friction = hkSimdFloat32::convert(_mm_load1_ps(&frictionValue));
        hkVector4f offset, arm, velocity, corrected, displacement;
        const hkVector4f history = previous;
        offset.setSub(position, surface);
        const hkSimdFloat32 projected = offset.dot<3>(normal);
        const hkSimdFloat32 depth = radius - projected;
        arm.setSub(surface, pCollidable.m_transform.getTranslation());
        corrected.setAddMul(position, normal, depth);
        velocity.setCross(pCollidable.m_angularVelocity, arm);
        velocity.add(pCollidable.m_linearVelocity);
        displacement.setSub(corrected, history);
        displacement.subMul(timestepf, velocity);
        displacement.subMul(displacement.dot<3>(normal), normal);
        position = corrected;
        previous.setAddMul(history, displacement, friction);
    }
};
template <class Shape, class Handler>
void _collideAndSolveSingleCollidable(const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles,
                                      const hkLocalArray<float> &radii, const hkLocalArray<float> &frictions,
                                      hclSimClothInstance *simClothInstance, float timestepf,
                                      Handler &contactHandler);

template <>
// src: PC_PDB_2019 0x14202a860
void _collideAndSolveSingleCollidable<hclPlaneShape, hclRegularContactHandler>(
    const hclCollidable *pCollidable, const hkLocalArray<hkUint16> &particles, const hkLocalArray<float> &radii,
    const hkLocalArray<float> &frictions, hclSimClothInstance *simClothInstance, float timestepf,
    hclRegularContactHandler &contactHandler) {
    const hkSimdFloat32 dt = hkSimdFloat32::convert(_mm_set1_ps(timestepf));
    hclShape::hclShapeBufferStorage buffer;
    const hkVector4f plane = static_cast<const hclPlaneShape *>(pCollidable->m_shape)->m_planeEquation;
    hkVector4f worldPlane = plane;
    worldPlane._setRotatedDir(pCollidable->m_transform.getRotation(), worldPlane);
    hkVector4f translation;
    translation.load<4>(&pCollidable->m_transform.getTranslation()(0));
    worldPlane(3) = (plane.getComponent(3) - translation.dot<3>(worldPlane)).getReal();
    const hclPlaneShape *shape = new (buffer.m_storage) hclPlaneShape(worldPlane);
    const hkUint16 *cursor = particles.begin();
    hkVector4f *positions = simClothInstance->m_particlePositions.begin();
    hkVector4f *previous = simClothInstance->m_particlePositionsPrevious.begin();
    const int numBatches = hkUint16(particles.getSize() / 4);
    for (hkUint16 batch = 0; batch < numBatches; ++batch) {
        hkVector4f particleRadii, particleFrictions, signedDistances;
        particleRadii.load<4>(&radii[batch * 4]);
        const hkUint16 indices[4] = {cursor[0], cursor[1], cursor[2], cursor[3]};
        cursor += 4;
        hkVector4f particlePositions[4], contactPoints[4];
        for (int lane = 0; lane < 4; ++lane)
            particlePositions[lane] = positions[indices[lane]];

        const hkVector4f normal = shape->m_planeEquation;
        const hkSimdFloat32 planeOffset = normal.getComponent(3);
        hkVector4fUtil::dot3_1vs4(normal, particlePositions[0], particlePositions[1], particlePositions[2],
                                  particlePositions[3], signedDistances);
        signedDistances.setAdd(signedDistances, planeOffset);
        const hkSimdFloat32 distance0 = signedDistances.getComponent(0);
        const hkSimdFloat32 distance1 = signedDistances.getComponent(1);
        const hkSimdFloat32 distance2 = signedDistances.getComponent(2);
        const hkSimdFloat32 distance3 = signedDistances.getComponent(3);
        contactPoints[0].setSubMul(particlePositions[0], normal, distance0);
        contactPoints[1].setSubMul(particlePositions[1], normal, distance1);
        contactPoints[2].setSubMul(particlePositions[2], normal, distance2);
        contactPoints[3].setSubMul(particlePositions[3], normal, distance3);
        signedDistances.sub(particleRadii);
        const hkVector4fComparison contacts = signedDistances.lessZero();
        particleFrictions.load<4>(&frictions[batch * 4]);

        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_X)) {
            hkVector4f *current = &positions[indices[0]];
            hkVector4f *__restrict last = &previous[indices[0]];
            contactHandler.solve(*pCollidable, *current, *last, contactPoints[0], normal,
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(0))), particleFrictions(0),
                                 dt);
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Y)) {
            hkVector4f *current = &positions[indices[1]];
            hkVector4f *__restrict last = &previous[indices[1]];
            contactHandler.solve(*pCollidable, *current, *last, contactPoints[1], normal,
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(1))), particleFrictions(1),
                                 dt);
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_Z)) {
            hkVector4f *current = &positions[indices[2]];
            hkVector4f *__restrict last = &previous[indices[2]];
            contactHandler.solve(*pCollidable, *current, *last, contactPoints[2], normal,
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(2))), particleFrictions(2),
                                 dt);
        }
        if (contacts.anyIsSet(hkVector4ComparisonMask::MASK_W)) {
            hkVector4f *current = &positions[indices[3]];
            hkVector4f *__restrict last = &previous[indices[3]];
            contactHandler.solve(*pCollidable, *current, *last, contactPoints[3], normal,
                                 hkSimdFloat32::convert(_mm_set1_ps(particleRadii(3))), particleFrictions(3),
                                 dt);
        }
    }
    const hkUint16 count = hkUint16(particles.getSize());
    const hkUint16 &remaining = count & 3;
    for (hkUint16 i = 0; i < remaining; ++i) {
        const hkUint16 index = *cursor++;
        hkVector4f &position = simClothInstance->m_particlePositions[index];
        const hkVector4f current = position;
        hkSimdFloat32 particleRadius = hkSimdFloat32::convert(
            _mm_load1_ps(&simClothInstance->m_simClothData->m_particleDatas[index].m_radius));
        hkSimdFloat32 signedDistance = shape->m_planeEquation.dot4xyz1(current);
        const hkVector4f contactNormal = shape->m_planeEquation;
        hkVector4f contactPoint;
        contactPoint.setAddMul(current, contactNormal, -signedDistance);
        signedDistance.sub(particleRadius);
        if (signedDistance.getReal() < 0.0f) {
            hkVector4f &last = simClothInstance->m_particlePositionsPrevious[index];
            hkVector4f corrected = position;
            hkVector4f old = last;
            contactHandler.solve(*pCollidable, corrected, old, contactPoint, contactNormal, particleRadius,
                                 simClothInstance->m_simClothData->m_particleDatas[index].m_friction, dt);
            position = corrected;
            last = old;
        }
    }
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
