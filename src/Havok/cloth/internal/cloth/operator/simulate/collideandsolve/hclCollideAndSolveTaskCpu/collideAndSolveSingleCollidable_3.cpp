#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#define HKMASKALIGN_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x142029fc0 (_collideAndSolveSingleCollidable<hclPlaneShape,hclPinchedContactHandlerCPU>)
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

// src: PC_PDB_2019 layout (hclPlaneShape, size 0x30)
class hclPlaneShape : public hclShape
{
public:
    hkVector4f m_planeEquation; // 0x20

    hclPlaneShape(const hkVector4f& planeEquation);
    static inline void* operator new(size_t, void* p) { return p; }
    static inline void operator delete(void*, void*) {}

    inline hclPlaneShape* createTransformedShape(
        const hkTransformf& transform,
        hclShape::hclShapeBufferStorage& buffer) const;

    inline void getClosestPoint4(
        const hkVector4f* const positions,
        const hkVector4f&,
        const unsigned short* const,
        hkVector4f* const contactPoints,
        hkVector4f* const contactNormals,
        hkVector4f& signedDistances) const;

    inline void getClosestPoint(
        const hkVector4f& position,
        const hkSimdFloat32&,
        unsigned short,
        hkVector4f& contactPoint,
        hkVector4f& contactNormal,
        hkSimdFloat32& signedDistance) const;
};

// src: PC_PDB_2019 0x141dffa30
// @f4-second-body 0x141dffa30
inline void hclPlaneShape::getClosestPoint(
        const hkVector4f& position,
        const hkSimdFloat32&,
        unsigned short,
        hkVector4f& contactPoint,
        hkVector4f& contactNormal,
        hkSimdFloat32& signedDistance) const
{
        const hkVector4f p = m_planeEquation;
        signedDistance = p.dot4xyz1(position);
        contactNormal = m_planeEquation;
        contactPoint.setAddMul(position, contactNormal, -signedDistance);
    }

// src: PC_PDB_2019 0x141dff570 (hclPlaneShape::createTransformedShape)
// @f4-second-body 0x141dff570
inline hclPlaneShape* hclPlaneShape::createTransformedShape(
    const hkTransformf& transform,
    hclShape::hclShapeBufferStorage& buffer) const
{
    hkVector4f transformedPlane;
    transformedPlane._setRotatedDir(transform.getRotation(), m_planeEquation);
    hkSimdFloat32 d;
    d.setSub(m_planeEquation.getComponent(3), transformedPlane.dot<3>(transform.getTranslation()));
    transformedPlane(3) = d.getReal();
    return new (&buffer) hclPlaneShape(transformedPlane);
}

// src: PC_PDB_2019 0x141dff6b0 (hclPlaneShape::getClosestPoint4)
// @f4-second-body 0x141dff6b0
inline void hclPlaneShape::getClosestPoint4(
    const hkVector4f* const positions,
    const hkVector4f&,
    const unsigned short* const,
    hkVector4f* const contactPoints,
    hkVector4f* const contactNormals,
    hkVector4f& signedDistances) const
{
    const hkVector4f plane = m_planeEquation;
    hkVector4f w;
    w.setAll(plane.getComponent(3));
    hkVector4f dist;
    hkVector4fUtil::dot3_1vs4(plane, positions[0], positions[1], positions[2], positions[3], dist);
    dist.add(w);
    const hkSimdFloat32 d0 = dist.getComponent(0);
    const hkSimdFloat32 d1 = dist.getComponent(1);
    const hkSimdFloat32 d2 = dist.getComponent(2);
    const hkSimdFloat32 d3 = dist.getComponent(3);
    hkVector4f p0, p1, p2, p3;
    p0.setSubMul(positions[0], plane, d0);
    p1.setSubMul(positions[1], plane, d1);
    p2.setSubMul(positions[2], plane, d2);
    p3.setSubMul(positions[3], plane, d3);
    contactPoints[0] = p0;
    contactPoints[1] = p1;
    contactPoints[2] = p2;
    contactPoints[3] = p3;
    contactNormals[0] = plane;
    contactNormals[1] = plane;
    contactNormals[2] = plane;
    contactNormals[3] = plane;
    signedDistances = dist;
}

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

    inline void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const;
};

// src: PC_PDB_2019 0x142034a40
// @f4-second-body 0x142034a40
inline void hclCollidable::getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
{
        hkVector4f r;
        r.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, r);
        velocityOut.add(m_linearVelocity);
    }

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

    inline void pinchedContactLogic(
        unsigned short particleIndex,
        hkSimdFloat32 signedDistance,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkVector4f& contactVelocity,
        hkSimdFloat32 pinchDetectionRadius,
        signed char currentCollidablePriority);

    inline void handle1Contact(
        unsigned short particleIndex,
        float signedDistance,
        const hclCollidable* pCollidable,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        float particleRadius,
        float particleFriction,
        hkVector4f* currentPositionPtr,
        hkVector4f* previousPositionPtr,
        const hkSimdFloat32& timestep);
};

// src: PC_PDB_2019 0x142034c90 (hclPinchedContactHandlerCPU::pinchedContactLogic)
// @f4-second-body 0x142034c90
inline void hclPinchedContactHandlerCPU::pinchedContactLogic(
    unsigned short particleIndex,
    hkSimdFloat32 signedDistance,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    const hkVector4f& contactVelocity,
    hkSimdFloat32 pinchDetectionRadius,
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
inline void hclPinchedContactHandlerCPU::handle1Contact(
    unsigned short particleIndex,
    float signedDistance,
    const hclCollidable* pCollidable,
    const hkVector4f& contactPoint,
    const hkVector4f& contactNormal,
    float /*particleRadius*/,
    float /*particleFriction*/,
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

// src: PC_PDB_2019 0x142029fc0
void collideAndSolveSingleCollidable_hclPlaneShape(
    const hclCollidable* pCollidable,
    const hkArrayBase<unsigned short>& particles,
    const hkArrayBase<float>& radii,
    const hkArrayBase<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    const hkSimdFloat32 timestep(timestepf);
    const hkTransformf& collidableTransform = pCollidable->m_transform;
    hclShape::hclShapeBufferStorage buffer;
    const hclPlaneShape* shape =
        static_cast<const hclPlaneShape*>(pCollidable->m_shape)->createTransformedShape(collidableTransform, buffer);

    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    const unsigned short* particlePtr = particles.begin();

    hkVector4f pinchDetectionRadius;
    pinchDetectionRadius.setAll(hkSimdFloat32::fromFloat(pCollidable->m_pinchDetectionRadius));
    hkVector4f contactNormals[4];
    const unsigned short numQuads = static_cast<unsigned short>(particles.getSize() / 4);
    for (unsigned short i = 0; i < numQuads; ++i)
    {
        const float* __restrict rptr = &radii[i * 4];
        hkVector4f particleRadii;
        particleRadii.load<4, HK_IO_SIMD_ALIGNED>(rptr);

        const unsigned short particleIndices[4] = { particlePtr[0], particlePtr[1], particlePtr[2], particlePtr[3] };
        const unsigned short index0 = particleIndices[0];
        const unsigned short index1 = particleIndices[1];
        const unsigned short index2 = particleIndices[2];
        const unsigned short index3 = particleIndices[3];
        particlePtr += 4;

        hkVector4f particleFrictions;
        hkVector4f particlePositions[4];
        hkVector4f* posPtrs[4];
        posPtrs[0] = positions + index0;
        posPtrs[1] = positions + index1;
        posPtrs[2] = positions + index2;
        posPtrs[3] = positions + index3;
        particlePositions[0].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[0])(0));
        particlePositions[1].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[1])(0));
        particlePositions[2].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[2])(0));
        particlePositions[3].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[3])(0));

        hkVector4f contactPoints[4];
        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals, signedDistances);

        signedDistances.sub(particleRadii);
        signedDistances.sub(pinchDetectionRadius);
        particleFrictions.load<4, HK_IO_SIMD_ALIGNED>(&frictions[i * 4]);

        const hkVector4fComparison cmp = signedDistances.lessZero();
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_X>())
        {
            contactHandler.handle1Contact(
                index0, signedDistances(0), pCollidable,
                contactPoints[0], contactNormals[0],
                particleRadii(0),
                particleFrictions(0),
                posPtrs[0], &simClothInstance->m_particlePositionsPrevious[index0], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Y>())
        {
            contactHandler.handle1Contact(
                index1, signedDistances(1), pCollidable,
                contactPoints[1], contactNormals[1],
                particleRadii(1),
                particleFrictions(1),
                posPtrs[1], &simClothInstance->m_particlePositionsPrevious[index1], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_Z>())
        {
            contactHandler.handle1Contact(
                index2, signedDistances(2), pCollidable,
                contactPoints[2], contactNormals[2],
                particleRadii(2),
                particleFrictions(2),
                posPtrs[2], &simClothInstance->m_particlePositionsPrevious[index2], timestep);
        }
        if (cmp.anyIsSet<hkVector4ComparisonMask::MASK_W>())
        {
            contactHandler.handle1Contact(
                index3, signedDistances(3), pCollidable,
                contactPoints[3], contactNormals[3],
                particleRadii(3),
                particleFrictions(3),
                posPtrs[3], &simClothInstance->m_particlePositionsPrevious[index3], timestep);
        }
    }

    const unsigned short numRemaining = static_cast<unsigned short>(particles.getSize() & 3);
    for (unsigned short i = 0; i < numRemaining; ++i)
    {
        const unsigned short particleIndex = *particlePtr++;
        hkVector4f contactNormal;
        hkVector4f contactPoint;
        const hkSimdFloat32 particleRadius(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);

        signedDistance.sub(particleRadius);
        signedDistance.sub(pinchDetectionRadius.getComponent<0>());
        if (signedDistance.getReal() < 0.0f)
        {
            hkVector4f& prevPosition = simClothInstance->m_particlePositionsPrevious[particleIndex];
            contactHandler.handle1Contact(
                particleIndex, signedDistance.getReal(), pCollidable,
                contactPoint, contactNormal,
                particleRadius.getReal(),
                simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction,
                &particlePosition, &prevPosition, timestep);
        }
    }
}
