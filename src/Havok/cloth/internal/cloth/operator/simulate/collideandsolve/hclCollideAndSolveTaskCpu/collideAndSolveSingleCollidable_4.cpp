#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
// Havok Cloth: hclCollideAndSolveTaskCollect.cxx, _collideAndSolveSingleCollidable<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>
// src: PC_PDB_2019 0x14202c090 (name, parameters, locals; class layouts of hclShape, hclPointContactPlanesShape,
//      hclCollidable, hclSimClothData, hclSimClothInstance, hclContactPointSet::ContactPoint, hclPinchedContactHandlerCPU)
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

enum hclShapeType {};

// src: PC_PDB_2019 hclShape (size 0x18)
class hclShape : public hkReferencedObject
{
public:
    struct __declspec(align(16)) hclShapeBufferStorage
    {
        char m_storage[512];
    };

    hkEnum<hclShapeType, int> m_type;
};

// src: PC_PDB_2019 hclPointContactPlanesShape (size 0x20)
class hclPointContactPlanesShape : public hclShape
{
public:
    hclPointContactPlanesShape* createTransformedShape(const hkTransformf&, hclShape::hclShapeBufferStorage&) const;

    void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, unsigned short particleIndex,
                                       hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;

    void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii, const unsigned short* const particleIndices,
                                        hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const;

    hkVector4f* m_contactPlanes;
};

// src: PC_PDB_2019 0x141ec3960
// @f4-second-body 0x141ec3960
hclPointContactPlanesShape* hclPointContactPlanesShape::createTransformedShape(const hkTransformf&, hclShape::hclShapeBufferStorage&) const
    {
        return const_cast<hclPointContactPlanesShape*>(this);
    }

// src: PC_PDB_2019 0x141ec3980
// @f4-second-body 0x141ec3980
void hclPointContactPlanesShape::getClosestPoint4(const hkVector4f* const positions, const hkVector4f& radii, const unsigned short* const particleIndices,
                                        hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
    {
        normals[0] = m_contactPlanes[particleIndices[0]];
        normals[1] = m_contactPlanes[particleIndices[1]];
        normals[2] = m_contactPlanes[particleIndices[2]];
        normals[3] = m_contactPlanes[particleIndices[3]];

        hkVector4Util::dot3_4vs4(normals[0], positions[0], normals[1], positions[1], normals[2], positions[2], normals[3], positions[3], distances);
        hkVector4f offsets;
        offsets.set(normals[0].getComponent<3>(), normals[1].getComponent<3>(), normals[2].getComponent<3>(), normals[3].getComponent<3>());
        distances.add(offsets);
        distances.add(radii);

        closestPoints[0].setSubMul(positions[0], normals[0], distances.getComponent<0>());
        closestPoints[1].setSubMul(positions[1], normals[1], distances.getComponent<1>());
        closestPoints[2].setSubMul(positions[2], normals[2], distances.getComponent<2>());
        closestPoints[3].setSubMul(positions[3], normals[3], distances.getComponent<3>());
    }

// src: PC_PDB_2019 0x141ec3c20
// @f4-second-body 0x141ec3c20
void hclPointContactPlanesShape::getClosestPoint(const hkVector4f& position, const hkSimdFloat32& radius, unsigned short particleIndex,
                                       hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const
    {
        normal = m_contactPlanes[particleIndex];
        distance = normal.dot4xyz1(position) + radius;
        closestPoint.setSubMul(position, normal, distance);
    }

// src: PC_PDB_2019 hclCollidable (size 0x90)
class hclCollidable : public hkReferencedObject
{
public:
    void getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const;

    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    signed char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
};

// src: PC_PDB_2019 0x142034a40
// @f4-second-body 0x142034a40
void hclCollidable::getPointVelocity(const hkVector4f& point, hkVector4f& velocityOut) const
    {
        hkVector4f relPos;
        relPos.setSub(point, m_transform.getTranslation());
        velocityOut.setCross(m_angularVelocity, relPos);
        velocityOut.add(m_linearVelocity);
    }

// src: PC_PDB_2019 hclSimClothData (size 0x180), only members up to m_particleDatas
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
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
};

// src: PC_PDB_2019 hclSimClothInstance (size 0x1e0), only members up to m_particlePositionsPrevious
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
};

// src: PC_PDB_2019 hclContactPointSet::ContactPoint (size 0x30)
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

// src: PC_PDB_2019 hclPinchedContactHandlerCPU (size 0x28)
class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    signed char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    void modifySignedDistanceForPinchDetection(hkSimdFloat32& distance, const hkSimdFloat32& radius);
    void modifySignedDistanceForPinchDetection(hkVector4f& distance, const hkVector4f& radius);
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
        hkVector4f* __restrict currentPositionPtr,
        hkVector4f* __restrict previousPositionPtr,
        const hkSimdFloat32& timestep);
};

// src: PC_PDB_2019 0x142034c50
// @f4-second-body 0x142034c50
void hclPinchedContactHandlerCPU::modifySignedDistanceForPinchDetection(hkSimdFloat32& distance, const hkSimdFloat32& radius)
{
    distance.sub(radius);
}

// src: PC_PDB_2019 0x142034c60
// @f4-second-body 0x142034c60
void hclPinchedContactHandlerCPU::modifySignedDistanceForPinchDetection(hkVector4f& distance, const hkVector4f& radius)
{
    distance.sub(radius);
}

// src: PC_PDB_2019 0x142034c90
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

// src: PC_PDB_2019 0x142034a80
// @f4-second-body 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(
        unsigned short particleIndex,
        float signedDistance,
        const hclCollidable* pCollidable,
        const hkVector4f& contactPoint,
        const hkVector4f& contactNormal,
        const hkSimdFloat32& particleRadius,
        const hkSimdFloat32& particleFriction,
        hkVector4f* __restrict currentPositionPtr,
        hkVector4f* __restrict previousPositionPtr,
        const hkSimdFloat32& timestep)
    {
        hkVector4f contactVelocity;
        pCollidable->getPointVelocity(contactPoint, contactVelocity);
        const hkSimdFloat32 pinchRadius(pCollidable->m_pinchDetectionRadius);
        pinchedContactLogic(
            particleIndex,
            hkSimdFloat32(signedDistance),
            contactPoint,
            contactNormal,
            contactVelocity,
            pinchRadius,
            pCollidable->m_pinchDetectionPriority);
    }

// src: PC_PDB_2019 0x14202c090 _collideAndSolveSingleCollidable<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>
template <class Shape, class ContactHandler>
void _collideAndSolveSingleCollidable(
    const hclCollidable* pCollidable,
    const hkArrayBase<unsigned short>& particles,
    const hkArrayBase<float>& radii,
    const hkArrayBase<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    ContactHandler& contactHandler);

template <> void _collideAndSolveSingleCollidable<hclPointContactPlanesShape, hclPinchedContactHandlerCPU>(
    const hclCollidable* pCollidable,
    const hkArrayBase<unsigned short>& particles,
    const hkArrayBase<float>& radii,
    const hkArrayBase<float>& frictions,
    hclSimClothInstance* simClothInstance,
    float timestepf,
    hclPinchedContactHandlerCPU& contactHandler)
{
    hclShape::hclShapeBufferStorage buffer;
    const hclPointContactPlanesShape* shape = static_cast<const hclPointContactPlanesShape*>(pCollidable->m_shape)->createTransformedShape(pCollidable->m_transform, buffer);

    hkVector4f* positions = simClothInstance->m_particlePositions.begin();
    const unsigned short* particlePtr = particles.begin();

    const hkSimdFloat32 pinchRadius = hkSimdFloat32::fromFloat(pCollidable->m_pinchDetectionRadius);
    hkVector4f pinchDetectionRadius;
    pinchDetectionRadius.setAll(pinchRadius);

    hkVector4f contactNormals[4];
    const unsigned short numQuads = static_cast<unsigned short>(particles.getSize() / 4);
    for (unsigned short i = 0; i < numQuads; ++i)
    {
        hkVector4f particleRadii;
        particleRadii.load<4, HK_IO_SIMD_ALIGNED>(&radii[i * 4]);

        const unsigned short particleIndices[4] = { particlePtr[0], particlePtr[1], particlePtr[2], particlePtr[3] };
        const unsigned short index0 = particleIndices[0];
        const unsigned short index1 = particleIndices[1];
        const unsigned short index2 = particleIndices[2];
        const unsigned short index3 = particleIndices[3];
        particlePtr += 4;

        hkVector4f* posPtrs[4];
        posPtrs[0] = positions + index0;
        posPtrs[1] = positions + index1;
        posPtrs[2] = positions + index2;
        posPtrs[3] = positions + index3;
        hkVector4f particlePositions[4];
        hkVector4f contactPoints[4];
        particlePositions[0].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[0])(0));
        particlePositions[1].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[1])(0));
        particlePositions[2].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[2])(0));
        particlePositions[3].load<4, HK_IO_SIMD_ALIGNED>(&(*posPtrs[3])(0));

        hkVector4f signedDistances;
        shape->getClosestPoint4(particlePositions, particleRadii, particleIndices, contactPoints, contactNormals, signedDistances);

        signedDistances.sub(particleRadii);
        contactHandler.modifySignedDistanceForPinchDetection(signedDistances, pinchDetectionRadius);

        hkVector4f particleFrictions;
        particleFrictions.load<4, HK_IO_SIMD_ALIGNED>(&frictions[i * 4]);

        const hkVector4fComparison mask = signedDistances.lessZero();
        const int contactX = (mask.anyIsSet<hkVector4ComparisonMask::MASK_X>()) != 0;
        if (contactX)
        {
            contactHandler.handle1Contact(
                index0, signedDistances(0), pCollidable,
                contactPoints[0], contactNormals[0],
                particleRadii.getComponent<0>(),
                particleFrictions.getComponent<0>(),
                positions + index0, &simClothInstance->m_particlePositionsPrevious[index0], hkSimdFloat32::fromFloat(timestepf));
        }
        const int contactY = (mask.anyIsSet<hkVector4ComparisonMask::MASK_Y>()) != 0;
        if (contactY)
        {
            contactHandler.handle1Contact(
                index1, signedDistances(1), pCollidable,
                contactPoints[1], contactNormals[1],
                particleRadii.getComponent<1>(),
                particleFrictions.getComponent<1>(),
                positions + index1, &simClothInstance->m_particlePositionsPrevious[index1], hkSimdFloat32::fromFloat(timestepf));
        }
        const int contactZ = (mask.anyIsSet<hkVector4ComparisonMask::MASK_Z>()) != 0;
        if (contactZ)
        {
            contactHandler.handle1Contact(
                index2, signedDistances(2), pCollidable,
                contactPoints[2], contactNormals[2],
                particleRadii.getComponent<2>(),
                particleFrictions.getComponent<2>(),
                positions + index2, &simClothInstance->m_particlePositionsPrevious[index2], hkSimdFloat32::fromFloat(timestepf));
        }
        const int contactW = (mask.anyIsSet<hkVector4ComparisonMask::MASK_W>()) != 0;
        if (contactW)
        {
            contactHandler.handle1Contact(
                index3, signedDistances(3), pCollidable,
                contactPoints[3], contactNormals[3],
                particleRadii.getComponent<3>(),
                particleFrictions.getComponent<3>(),
                positions + index3, &simClothInstance->m_particlePositionsPrevious[index3], hkSimdFloat32::fromFloat(timestepf));
        }
    }

    const unsigned short numRemaining = static_cast<unsigned short>(particles.getSize() & 3);
    for (unsigned short i = 0; i < numRemaining; ++i)
    {
        const unsigned short particleIndex = *particlePtr++;
        hkVector4f& particlePosition = simClothInstance->m_particlePositions[particleIndex];
        const hkSimdFloat32 particleRadius(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_radius);

        hkVector4f contactNormal;
        hkVector4f contactPoint;
        hkSimdFloat32 signedDistance;
        shape->getClosestPoint(particlePosition, particleRadius, particleIndex, contactPoint, contactNormal, signedDistance);

        signedDistance.sub(particleRadius);
        contactHandler.modifySignedDistanceForPinchDetection(signedDistance, pinchRadius);

        const float sd = signedDistance.getReal();
        if (sd < 0.0f)
        {
            hkSimdFloat32 particleFriction;
            particleFriction.setFromFloat(simClothInstance->m_simClothData->m_particleDatas[particleIndex].m_friction);
            contactHandler.handle1Contact(
                particleIndex, sd, pCollidable,
                contactPoint, contactNormal,
                particleRadius,
                particleFriction,
                &particlePosition,
                &simClothInstance->m_particlePositionsPrevious[particleIndex],
                hkSimdFloat32::fromFloat(timestepf));
        }
    }
}
