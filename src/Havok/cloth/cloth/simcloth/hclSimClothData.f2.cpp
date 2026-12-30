// Functions of Havok/cloth/cloth/simcloth/hclSimClothData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclShape.h"

// @f4 0x141ec2230  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:154
class hclCollidable : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkBool m_pinchDetectionEnabled;
    char m_pinchDetectionPriority;
    float m_pinchDetectionRadius;
    const hclShape* m_shape;
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        float radius;
        uint8_t unk04[12];
    };
    struct CollidablePinchingData
    {
        hkBool m_pinchDetectionEnabled;
        signed char m_pinchDetectionPriority;
        uint8_t pad02[2];
        float m_pinchDetectionRadius;
    };
    uint8_t m_simulationInfo[0x20];
    hkStringPtr m_name;
    hkArray<ParticleData> m_particleDatas;
    hkArray<unsigned short> m_fixedParticles;
    hkArray<unsigned short> m_triangleIndices;
    hkArray<unsigned char> m_triangleFlips;
    float m_totalMass;
    uint8_t m_collidableTransformMap[0x28];
    hkArray<const hclCollidable*> m_perInstanceCollidables;
    hkArray<const void*> m_staticConstraintSets;
    hkArray<const void*> m_antiPinchConstraintSets;
    hkArray<const void*> m_simClothPoses;
    hkArray<const void*> m_actions;
    hkArray<unsigned int> m_staticCollisionMasks;
    hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
    hkArray<CollidablePinchingData> m_collidablePinchingDatas;
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned int m_maxCollisionPairs;
    uint8_t unk130[0x50];

    void addPerInstanceCollidable(hclCollidable const* templateCollidable, hkBool pinchDetectionEnabled, signed char pinchDetectionPriority, float pinchDetectionRadius);
};

// src: PC_PDB_2019 0x141ec2230
void hclSimClothData::addPerInstanceCollidable(hclCollidable const* templateCollidable, hkBool pinchDetectionEnabled, signed char pinchDetectionPriority, float pinchDetectionRadius)
{
    int collidableIndex = m_perInstanceCollidables.getSize();
    m_perInstanceCollidables.pushBack(templateCollidable);
    templateCollidable->addReference();

    CollidablePinchingData pinchingData;
    pinchingData.m_pinchDetectionEnabled = pinchDetectionEnabled;
    pinchingData.m_pinchDetectionPriority = pinchDetectionPriority;
    pinchingData.m_pinchDetectionRadius = pinchDetectionRadius;
    m_collidablePinchingDatas.pushBack(pinchingData);

    hkUint16 numParticles = static_cast<hkUint16>(m_particleDatas.getSize());
    m_staticCollisionMasks.setSize(numParticles, 0);

    int shift = 30;
    if (collidableIndex < shift)
        shift = collidableIndex;
    unsigned int bit = 1U << shift;

    for (unsigned short i = 0; i < numParticles; ++i)
    {
        if (m_particleDatas[i].radius != 0.0f)
        {
            m_staticCollisionMasks[i] |= bit;
            ++m_maxCollisionPairs;
        }
    }
}

// @f4 0x141ec2700  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:241
namespace ns_hclSimClothData_enableLandscapeCollision {
// src: PC_PDB_2019 0x141ec2700
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        float m_mass;
        char m_pad[12];
    };

    struct LandscapeCollisionData
    {
        float m_landscapeRadius;
        hkBool m_enableStuckParticleDetection;
        char m_pad0[3];
        float m_stuckParticlesStretchFactorSq;
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        char m_pad1[2];
        float m_pinchDetectionRadius;
    };

    char m_pad0[0x1d];
    hkBool m_landscapeCollisionEnabled;
    char m_pad1[0xa];
    hkArray<ParticleData> m_particleDatas;
    char m_pad2[0xb0];
    hkArray<unsigned int> m_staticCollisionMasks;
    char m_pad3[0x2c];
    LandscapeCollisionData m_landscapeCollisionData;
    unsigned int m_numLandscapeCollidableParticles;

    void enableLandscapeCollision(LandscapeCollisionData& collisionData);
};

void hclSimClothData::enableLandscapeCollision(LandscapeCollisionData& collisionData)
{
    m_landscapeCollisionEnabled = 1;
    m_landscapeCollisionData.m_landscapeRadius = collisionData.m_landscapeRadius;
    m_landscapeCollisionData.m_enableStuckParticleDetection = collisionData.m_enableStuckParticleDetection;
    m_landscapeCollisionData.m_stuckParticlesStretchFactorSq = collisionData.m_stuckParticlesStretchFactorSq;
    m_landscapeCollisionData.m_pinchDetectionEnabled = collisionData.m_pinchDetectionEnabled;
    m_landscapeCollisionData.m_pinchDetectionPriority = collisionData.m_pinchDetectionPriority;
    m_landscapeCollisionData.m_pinchDetectionRadius = collisionData.m_pinchDetectionRadius;

    unsigned short numParticles = (unsigned short)m_particleDatas.getSize();
    m_staticCollisionMasks.setSize((int)numParticles, 0);
    m_numLandscapeCollidableParticles = 0;

    for (unsigned short i = 0; i < numParticles; ++i)
    {
        if (m_particleDatas[i].m_mass != 0.0f)
        {
            m_staticCollisionMasks[i] |= 0x80000000u;
            ++m_numLandscapeCollidableParticles;
        }
    }
}
}   // namespace ns_hclSimClothData_enableLandscapeCollision

// @f4 0x141ec2820  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:270
namespace ns_hclSimClothData_enableLandscapeCollision_hkArray {
// src: PC_PDB_2019 0x141ec2820

typedef struct : public hkReferencedObject
{
    typedef struct
    {
        float m_landscapeRadius;
        hkBool m_enableStuckParticleDetection;
        float m_stuckParticlesStretchFactorSq;
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        char pad[2];
        float m_pinchDetectionRadius;
    } LandscapeCollisionData;

    typedef struct
    {
        float m_radius;
        char pad[12];
    } ParticleData;

    char pad10[0x1d];
    hkBool m_landscapeCollisionEnabled;
    char pad2e[0xa];
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;
    char pad48[0xb0];
    hkArray<unsigned int, hkContainerHeapAllocator> m_staticCollisionMasks;
    char pad108[0x2c];
    LandscapeCollisionData m_landscapeCollisionData;
    unsigned int m_numLandscapeCollidableParticles;

    void enableLandscapeCollision(LandscapeCollisionData& collisionData,
        hkArray<unsigned short, hkContainerHeapAllocator> const& collidingParticles);
} hclSimClothData;

void hclSimClothData::enableLandscapeCollision(
    LandscapeCollisionData& collisionData,
    hkArray<unsigned short, hkContainerHeapAllocator> const& collidingParticles)
{
    m_landscapeCollisionEnabled = 1;
    m_landscapeCollisionData.m_landscapeRadius = collisionData.m_landscapeRadius;
    m_landscapeCollisionData.m_enableStuckParticleDetection = collisionData.m_enableStuckParticleDetection;
    m_landscapeCollisionData.m_stuckParticlesStretchFactorSq = collisionData.m_stuckParticlesStretchFactorSq;
    m_landscapeCollisionData.m_pinchDetectionEnabled = collisionData.m_pinchDetectionEnabled;
    m_landscapeCollisionData.m_pinchDetectionPriority = collisionData.m_pinchDetectionPriority;
    m_landscapeCollisionData.m_pinchDetectionRadius = collisionData.m_pinchDetectionRadius;

    unsigned short numParticles = (unsigned short)m_particleDatas.getSize();
    m_staticCollisionMasks.setSize((int)numParticles, 0);

    m_numLandscapeCollidableParticles = 0;
    for (int i = 0; i < collidingParticles.getSize(); ++i)
    {
        unsigned short particle = collidingParticles[i];
        if (m_particleDatas[particle].m_radius == 0.0f)
            continue;
        m_staticCollisionMasks[particle] |= 0x80000000;
        ++m_numLandscapeCollidableParticles;
    }
}
}   // namespace ns_hclSimClothData_enableLandscapeCollision_hkArray

// @f4 0x141ec2b70  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:48
extern const float real_3f800000;  // 1

// Stores the value and its reciprocal (0 for a value of 0) into the pair.
void hclSimClothData_ParticleData_setMass(float* pair, float value)
{
    pair[0] = value;
    pair[1] = value == 0.0f ? 0.0f : real_3f800000 / value;
}
