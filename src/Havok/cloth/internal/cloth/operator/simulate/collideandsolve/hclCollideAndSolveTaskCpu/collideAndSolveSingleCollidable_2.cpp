// src: PC_PDB_2019 0x1420282f0 (_collideAndSolveSingleCollidable<hclConvexHeightFieldShape,hclPinchedContactHandlerCPU>)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 layout (hclShape, size 0x18)
class hclShape : public hkReferencedObject
{
public:
    struct hclShapeBufferStorage
    {
        __declspec(align(16)) char m_storage[512];
    };

    int m_type;
};

// src: PC_PDB_2019 layout (hclConvexHeightFieldShape)
class hclConvexHeightFieldShape : public hclShape
{
public:
    hclConvexHeightFieldShape* createTransformedShape(
        const hkTransformf& transform,
        hclShape::hclShapeBufferStorage& buffer) const;

    void getClosestPoint4(
        const hkVector4f* const positions,
        const hkVector4f& radii,
        const unsigned short* const particleIndices,
        hkVector4f* const contactPoints,
        hkVector4f* const contactNormals,
        hkVector4f& signedDistances) const;

    void getClosestPoint(
        const hkVector4f& position,
        const hkSimdFloat32& radius,
        unsigned short particleIndex,
        hkVector4f& contactPoint,
        hkVector4f& contactNormal,
        hkSimdFloat32& signedDistance) const;
};

// src: PC_PDB_2019 layout (hclCollidable, size 0x90)
class hclCollidable : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    hkInt8 m_pinchDetectionPriority;
    hkReal m_pinchDetectionRadius;
    const hclShape* m_shape;

    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
    {
        hkVector4f r;
        r.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, r);
        velocityOut.add(m_linearVelocity);
    }
};

// src: PC_PDB_2019 layout (hclSimClothData)
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
};

// src: PC_PDB_2019 layout (hclSimClothInstance)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

// src: PC_PDB_2019 layout (hclContactPointSet::ContactPoint, size 0x30)
class hclContactPointSet
{
public:
    struct ContactPoint
    {
        hkVector4f m_contactPoint;
        hkVector4f m_contactNormal;
        hkVector4f m_contactVelocity;
    };
};

// src: PC_PDB_2019 layout (hclPinchedContactHandlerCPU, size 0x28)
class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    signed char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    inline void modifySignedDistanceForPinchDetection(hkVector4f& sd, const hkVector4f& r) { sd.sub(r); }
    inline void modifySignedDistanceForPinchDetection(hkSimdFloat32& sd, const hkSimdFloat32& r) { sd.sub(r); }
    void pinchedContactLogic(
        unsigned short particleIndex,
        const hkSimdFloat32& signedDistance,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkVector4f& contactVelocity,
        const hkSimdFloat32& pinchDetectionRadius,
        signed char currentCollidablePriority);

    void handle1Contact(
        unsigned short particleIndex,
        float signedDistance,
        const hclCollidable* pCollidable,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkSimdFloat32& particleRadius,
        const hkSimdFloat32& particleFriction,
        hkVector4f* currentPositionPtr,
        hkVector4f* previousPositionPtr,
        const hkSimdFloat32& timestep);
};

// src: PC_PDB_2019 0x142034c90 (hclPinchedContactHandlerCPU::pinchedContactLogic)
// @f4-second-body 0x142034c90
void hclPinchedContactHandlerCPU::pinchedContactLogic(
    unsigned short particleIndex,
    const hkSimdFloat32& signedDistance,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    const hkVector4f& contactVelocity,
    const hkSimdFloat32& pinchDetectionRadius,
    signed char currentCollidablePriority)
{
    const unsigned short localIndex = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool& contactEnabled = m_contactEnabledInOut[localIndex];
    signed char& pinchPriority = m_contactPinchPriorityInOut[localIndex];
    m_particlePinchedInOut[localIndex] = (pinchPriority >= 0);

    if (currentCollidablePriority > pinchPriority)
    {
        pinchPriority = currentCollidablePriority;
        const hkVector4fComparison mask = (signedDistance + pinchDetectionRadius).signBitSet();
        hclContactPointSet::ContactPoint& contact = m_contactPointsOut[localIndex];
        contact.m_contactPoint.setSelect(mask, contactPoint, contact.m_contactPoint);
        contact.m_contactNormal.setSelect(mask, contactNormal, contact.m_contactNormal);
        contact.m_contactVelocity.setSelect(mask, contactVelocity, contact.m_contactVelocity);
        contactEnabled = (mask.anyIsSet() != 0);
    }
    else if (currentCollidablePriority == pinchPriority)
    {
        contactEnabled = false;
    }
}

// src: PC_PDB_2019 0x142034a80 (hclPinchedContactHandlerCPU::handle1Contact)
// @f4-second-body 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(
    unsigned short particleIndex,
    float signedDistance,
    const hclCollidable* pCollidable,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    const hkSimdFloat32& /*particleRadius*/,
    const hkSimdFloat32& /*particleFriction*/,
    hkVector4f* /*currentPositionPtr*/,
    hkVector4f* /*previousPositionPtr*/,
    const hkSimdFloat32& /*timestep*/)
{
    hkVector4f contactVelocity;
    pCollidable->getPointVelocity(contactPoint, contactVelocity);
    pinchedContactLogic(
        particleIndex,
        hkSimdFloat32(signedDistance),
        contactPoint,
        contactNormal,
        contactVelocity,
        hkSimdFloat32(pCollidable->m_pinchDetectionRadius),
        pCollidable->m_pinchDetectionPriority);
}

// src: PC_PDB_2019 0x1420282f0
void collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU(
    const hclCollidable* pCollidable,
    const hkArrayBase<unsigned short>& particles,
    const hkArrayBase<float>& radii,
    const hkArrayBase<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    const hkTransformf& collidableTransform = pCollidable->m_transform;
    hclShape::hclShapeBufferStorage buffer;
    const hclConvexHeightFieldShape* shape =
        static_cast<const hclConvexHeightFieldShape*>(pCollidable->m_shape)->createTransformedShape(collidableTransform, buffer);

    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    hkVector4f* previousPositions = simClothInstance->m_particlePositionsPrevious.begin();
    const unsigned short* particlePtr = particles.begin();

    hkVector4f pinchDetectionRadius;
    pinchDetectionRadius.setAll(hkSimdFloat32(pCollidable->m_pinchDetectionRadius));
    hkVector4f contactNormals[4];
    const unsigned short numQuads = static_cast<unsigned short>(particles.getSize() / 4);
    for (unsigned short i = 0; i < numQuads; ++i)
    {
        const float* __restrict rptr = &radii[i * 4];
        hkVector4f particleRadii;
        particleRadii.load<4, HK_IO_SIMD_ALIGNED>(rptr);

        unsigned short particleIndices[4];
        const unsigned short index0 = particleIndices[0] = particlePtr[0];
        const unsigned short index1 = particleIndices[1] = particlePtr[1];
        const unsigned short index2 = particleIndices[2] = particlePtr[2];
        const unsigned short index3 = particleIndices[3] = particlePtr[3];
        particlePtr += 4;

        hkVector4f particleFrictions;
        hkVector4f particlePositions[4];
        hkVector4f* posPtrs[4];
        posPtrs[0] = positions + index0;
        posPtrs[1] = positions + index1;
        posPtrs[2] = positions + index2;
        posPtrs[3] = positions + index3;
        particlePositions[0] = *posPtrs[0];
        particlePositions[1] = *posPtrs[1];
        particlePositions[2] = *posPtrs[2];
        particlePositions[3] = *posPtrs[3];

        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals, signedDistances);

        signedDistances.sub(particleRadii);
        contactHandler.modifySignedDistanceForPinchDetection(signedDistances, pinchDetectionRadius);
        particleFrictions.load<4, HK_IO_SIMD_ALIGNED>(&frictions[i * 4]);

        const hkVector4fComparison cmp = signedDistances.lessZero();
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index0];
            contactHandler.handle1Contact(
                index0, signedDistances(0), pCollidable,
                contactPoints[0], contactNormals[0],
                hkSimdFloat32(particleRadii(0)),
                hkSimdFloat32(particleFrictions(0)),
                posPtrs[0], prevPos, hkSimdFloat32::fromFloat(timestepf));
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index1];
            contactHandler.handle1Contact(
                index1, signedDistances(1), pCollidable,
                contactPoints[1], contactNormals[1],
                hkSimdFloat32(particleRadii(1)),
                hkSimdFloat32(particleFrictions(1)),
                posPtrs[1], prevPos, hkSimdFloat32::fromFloat(timestepf));
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index2];
            contactHandler.handle1Contact(
                index2, signedDistances(2), pCollidable,
                contactPoints[2], contactNormals[2],
                hkSimdFloat32(particleRadii(2)),
                hkSimdFloat32(particleFrictions(2)),
                posPtrs[2], prevPos, hkSimdFloat32::fromFloat(timestepf));
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            hkVector4f* __restrict prevPos = &previousPositions[index3];
            contactHandler.handle1Contact(
                index3, signedDistances(3), pCollidable,
                contactPoints[3], contactNormals[3],
                hkSimdFloat32(particleRadii(3)),
                hkSimdFloat32(particleFrictions(3)),
                posPtrs[3], prevPos, hkSimdFloat32::fromFloat(timestepf));
        }
    }

    const unsigned short numRemaining = static_cast<unsigned short>(particles.getSize() & 3);
    for (unsigned short i = 0; i < numRemaining; ++i)
    {
        const int particleIndex = *particlePtr++;
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const hkSimdFloat32 particleRadius(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(particlePosition, particleRadius, static_cast<unsigned short>(particleIndex), contactPoint, contactNormal, signedDistance);

        signedDistance.sub(particleRadius);
        contactHandler.modifySignedDistanceForPinchDetection(signedDistance, pinchDetectionRadius.getComponent<0>());
        if (signedDistance.getReal() < 0.0f)
        {
            hkVector4f& prevPosition = simClothInstance->m_particlePositionsPrevious[particleIndex];
            contactHandler.handle1Contact(
                static_cast<unsigned short>(particleIndex), signedDistance.getReal(), pCollidable,
                contactPoint, contactNormal,
                particleRadius,
                hkSimdFloat32(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction),
                &particlePosition, &prevPosition, hkSimdFloat32::fromFloat(timestepf));
        }
    }
}
