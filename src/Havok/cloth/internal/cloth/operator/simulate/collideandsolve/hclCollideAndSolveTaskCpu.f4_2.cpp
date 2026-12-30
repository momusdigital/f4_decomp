// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14202b030  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f hclShape_s_kEpsilon;

class hkSphere
{
  public:
    inline hkSphere() {}
    inline hkSphere(const hkVector4f& position, hkReal radius)
    {
        m_pos = position;
        m_pos(3) = radius;
    }

    inline const hkVector4f& getPosition() const { return m_pos; }
    inline hkReal getRadius() const { return m_pos(3); }

    hkVector4f m_pos;
};

class hclShape : public hkReferencedObject
{
  public:
    struct hclShapeBufferStorage
    {
        int8_t m_storage[512];
    };

    uint32_t m_type;
};

class hclSphereShape : public hclShape
{
  public:
    hclSphereShape(const hkSphere& sphere);
    inline hclSphereShape* createTransformedShape(const hkTransformf& transform,
                                                  hclShape::hclShapeBufferStorage& buffer) const
    {
        hkVector4f center;
        center._setTransformedPos(transform, m_sphere.getPosition());
        const hkSphere sphere(center, m_sphere.getRadius());
        return new (&buffer) hclSphereShape(sphere);
    }
    inline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii,
                                 const unsigned short* const indices, hkVector4f* const contactPoints,
                                 hkVector4f* const contactNormals, hkVector4f& signedDistances) const
    {
        // Q14: Load active positions before the center. Compute the third offset before broadcasting the radius.
        hkVector4f pos2;
        pos2.load<4, HK_IO_SIMD_ALIGNED>(positions[2].m_quad.m128_f32);
        hkVector4f pos0;
        pos0.load<4, HK_IO_SIMD_ALIGNED>(positions[0].m_quad.m128_f32);
        hkVector4f pos1;
        pos1.load<4, HK_IO_SIMD_ALIGNED>(positions[1].m_quad.m128_f32);
        hkVector4f pos3;
        pos3.load<4, HK_IO_SIMD_ALIGNED>(positions[3].m_quad.m128_f32);
        hkVector4f center;
        center.m_quad = _mm_load_ps(&m_sphere.getPosition()(0));
        hkVector4f delta2;
        delta2.setSub(pos2, center);
        hkSimdFloat32 radius;
        radius.load<1>(&m_sphere.getPosition()(3));
        hkVector4f delta0;
        delta0.setSub(pos0, center);
        hkVector4f delta1;
        delta1.setSub(pos1, center);
        hkVector4f delta3;
        delta3.setSub(pos3, center);
        hkVector4f lengthsSquared;
        hkVector4fUtil::dot3_4vs4(delta0, delta0, delta1, delta1, delta2, delta2, delta3, delta3, lengthsSquared);
        lengthsSquared.add(hclShape_s_kEpsilon);
        hkVector4f invLengths;
        invLengths.setSqrtInverse(lengthsSquared);
        delta0.mul(invLengths.getComponent<0>());
        delta1.mul(invLengths.getComponent<1>());
        delta2.mul(invLengths.getComponent<2>());
        delta3.mul(invLengths.getComponent<3>());
        contactNormals[0] = delta0;
        contactNormals[1] = delta1;
        contactNormals[2] = delta2;
        contactNormals[3] = delta3;
        contactPoints[0].setAddMul(center, delta0, radius);
        contactPoints[1].setAddMul(center, delta1, radius);
        contactPoints[2].setAddMul(center, delta2, radius);
        contactPoints[3].setAddMul(center, delta3, radius);
        hkVector4f radiusVector;
        radiusVector.setAll(radius);
        signedDistances.setMul(invLengths, lengthsSquared);
        signedDistances.sub(radiusVector);
    }
    inline void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& particleRadius, unsigned short index,
                                hkVector4f& contactPoint, hkVector4f& contactNormal,
                                hkSimdFloat32& signedDistance) const
    {
        const hkVector4f center = m_sphere.getPosition();
        hkSimdFloat32 radius;
        radius.load<1>(&m_sphere.getPosition()(3));
        hkVector4f delta;
        delta.setSub(position, center);
        const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
        const hkSimdFloat32 invLength = lengthSquared.sqrtInverse();
        contactNormal.setMul(delta, invLength);
        signedDistance = invLength * lengthSquared - radius;
        contactPoint.setAddMul(center, contactNormal, radius);
    }

    hkSphere m_sphere;
};

class hclCollidable : public hkReferencedObject
{
  public:
    const char* m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;
    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
    {
        // Q14: Keep the relative position separate from the rotational velocity.
        const hkVector4f& angVel = m_angularVelocity;
        hkVector4f relativePosition;
        hkVector4f angularPart;
        relativePosition.setSub(point, m_transform.getTranslation());
        angularPart.setCross(angVel, relativePosition);
        velocityOut.setAdd(m_linearVelocity, angularPart);
    }
};

struct ContactPoint
{
    hkVector4f m_contactPoint;
    hkVector4f m_contactNormal;
    hkVector4f m_contactVelocity;
};

class hclPinchedContactHandlerCPU
{
  public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    hkInt8* m_contactPinchPriorityInOut;
    ContactPoint* m_contactPointsOut;
    hkUint16 m_minPinchedParticleIndex;
    inline void pinchedContactLogic(hkUint16 particleIndex, const hkSimdFloat32& signedDistance,
                                    const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                                    const hkVector4f& contactVelocity, const hkSimdFloat32& pinchRadius,
                                    hkInt8 priority)
    {
        const hkUint16 localIndex = (hkUint16)(particleIndex - m_minPinchedParticleIndex);
        hkInt8& contactPriority = m_contactPinchPriorityInOut[localIndex];
        hkBool& wasContacted = m_particlePinchedInOut[localIndex];
        hkBool& isPinched = m_contactEnabledInOut[localIndex];
        wasContacted = contactPriority >= 0;
        if (priority > contactPriority)
        {
            contactPriority = priority;
            hkSimdFloat32 distance;
            distance.setAdd(signedDistance, pinchRadius);
            const hkVector4fComparison inContact = distance.signBitSet();
            ContactPoint& data = m_contactPointsOut[localIndex];
            data.m_contactPoint.setSelect(inContact, contactPoint, data.m_contactPoint);
            data.m_contactNormal.setSelect(inContact, contactNormal, data.m_contactNormal);
            data.m_contactVelocity.setSelect(inContact, contactVelocity, data.m_contactVelocity);
            isPinched = inContact.anyIsSet() != 0;
        }
        else if (priority == contactPriority)
        {
            isPinched = false;
        }
    }
    inline void handle1Contact(hkUint16 particleIndex, hkReal signedDistance, const hclCollidable* collidable,
                               const hkVector4f& contactPoint, const hkVector4f& contactNormal,
                               const hkSimdFloat32& particleRadius, const hkSimdFloat32& friction,
                               hkVector4f* __restrict position, hkVector4f* __restrict velocity,
                               const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        collidable->getPointVelocity(contactPoint, contactVelocity);
        // Q14: Broadcast the detection radius and signed gap separately for the contact test.
        hkSimdFloat32 pinchRadius;
        pinchRadius.load<1>(&collidable->m_pinchDetectionRadius);
        hkSimdFloat32 distance;
        distance.load<1>(&signedDistance);
        pinchedContactLogic(particleIndex, distance, contactPoint, contactNormal, contactVelocity, pinchRadius,
                            collidable->m_pinchDetectionPriority);
    }
};

struct hclSimClothDataParticleData
{
    float m_mass;
    float m_invMass;
    float m_radius;
    float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
  public:
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
    };
    OverridableSimulationInfo m_simulationInfo;
    const char* m_name;
    hkArray<hclSimClothDataParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
  public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

template <typename TShape, typename TContactHandlerType>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkArray<unsigned short>& particles,
                                             const hkArray<float>& radii, const hkArray<float>& frictions,
                                             hclSimClothInstance* simClothInstance, float timestepf,
                                             TContactHandlerType& contactHandler);

// src: PC_PDB_2019 0x14202b030
template <>
void _collideAndSolveSingleCollidable<hclSphereShape, hclPinchedContactHandlerCPU>(
    const hclCollidable* pCollidable, const hkArray<unsigned short>& particles, const hkArray<float>& radii,
    const hkArray<float>& frictions, hclSimClothInstance* simClothInstance, float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    hkSimdFloat32 timestep;
    timestep.setFromFloat(timestepf);
    hclShape::hclShapeBufferStorage buffer;
    const hclSphereShape* shape = static_cast<const hclSphereShape*>(pCollidable->m_shape);
    shape = shape->createTransformedShape(pCollidable->m_transform, buffer);
    const unsigned short* particleIndexPtr = particles.begin();
    hkSimdFloat32 pinchRadius;
    pinchRadius.setFromFloat(pCollidable->m_pinchDetectionRadius);
    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();
    const int numGroups = (uint16_t)(particles.getSize() / 4);
    hkVector4f contactNormals[4];
    unsigned short i;
    for (i = 0; i < numGroups; i += 1)
    {
        hkVector4f particleRadii;
        particleRadii.load<4>(&radii[i * 4]);
        unsigned short particleIndices[4];
        // Q14: Keep a scalar index for each lane while gathering the shape inputs.
        const unsigned short index0 = particleIndices[0] = particleIndexPtr[0];
        const unsigned short index1 = particleIndices[1] = particleIndexPtr[1];
        const unsigned short index2 = particleIndices[2] = particleIndexPtr[2];
        const unsigned short index3 = particleIndices[3] = particleIndexPtr[3];
        particleIndexPtr += 4;
        const hkVector4f& position0 = positions[index0];
        const hkVector4f& position1 = positions[index1];
        const hkVector4f& position2 = positions[index2];
        const hkVector4f& position3 = positions[index3];
        hkVector4f particlePositions[4];
        particlePositions[0].m_quad = _mm_load_ps(position0.m_quad.m128_f32);
        particlePositions[1].m_quad = _mm_load_ps(position1.m_quad.m128_f32);
        particlePositions[2].m_quad = _mm_load_ps(position2.m_quad.m128_f32);
        particlePositions[3].m_quad = _mm_load_ps(position3.m_quad.m128_f32);
        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals,
                                signedDistances);
        signedDistances.sub(particleRadii);
        hkVector4f pinchRadii;
        pinchRadii.setAll(pinchRadius);
        signedDistances.sub(pinchRadii);
        hkVector4f particleFrictions;
        particleFrictions.load<4>(&frictions[i * 4]);
        const hkVector4fComparison inPinchRange = signedDistances.lessZero();
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            const hkSimdFloat32 particleRadius = particleRadii.getComponent<0>();
            const hkSimdFloat32 particleFriction = particleFrictions.getComponent<0>();
            contactHandler.handle1Contact(index0, signedDistances(0), pCollidable, contactPoints[0], contactNormals[0],
                                          particleRadius, particleFriction, positions + index0,
                                          previousPositions + index0, timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            const hkSimdFloat32 particleRadius = particleRadii.getComponent<1>();
            const hkSimdFloat32 particleFriction = particleFrictions.getComponent<1>();
            contactHandler.handle1Contact(index1, signedDistances(1), pCollidable, contactPoints[1], contactNormals[1],
                                          particleRadius, particleFriction, positions + index1,
                                          previousPositions + index1, timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            const hkSimdFloat32 particleRadius = particleRadii.getComponent<2>();
            const hkSimdFloat32 particleFriction = particleFrictions.getComponent<2>();
            contactHandler.handle1Contact(index2, signedDistances(2), pCollidable, contactPoints[2], contactNormals[2],
                                          particleRadius, particleFriction, positions + index2,
                                          previousPositions + index2, timestep);
        }
        if (inPinchRange.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            const hkSimdFloat32 particleRadius = particleRadii.getComponent<3>();
            const hkSimdFloat32 particleFriction = particleFrictions.getComponent<3>();
            contactHandler.handle1Contact(index3, signedDistances(3), pCollidable, contactPoints[3], contactNormals[3],
                                          particleRadius, particleFriction, positions + index3,
                                          previousPositions + index3, timestep);
        }
    }

    // Q14: Keep the truncated remainder separate from the group counter.
    const unsigned short& numRemaining = (unsigned short)(particles.getSize() & 3);
    for (i = 0; i < numRemaining; i++)
    {
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const unsigned short particleIndex = *particleIndexPtr++;
        hkSimdFloat32 particleRadius;
        particleRadius.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(simClothInstance->m_particlePositions[particleIndex], particleRadius, particleIndex,
                               contactPoint, contactNormal, signedDistance);
        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchRadius);
        if (signedDistance.getReal() >= 0.0f)
        {
            continue;
        }
        hkSimdFloat32 particleFriction;
        particleFriction.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction);
        contactHandler.handle1Contact(particleIndex, signedDistance.getReal(), pCollidable, contactPoint, contactNormal,
                                      particleRadius, particleFriction,
                                      &simClothInstance->m_particlePositions[particleIndex],
                                      &simClothInstance->m_particlePositionsPrevious[particleIndex], timestep);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
