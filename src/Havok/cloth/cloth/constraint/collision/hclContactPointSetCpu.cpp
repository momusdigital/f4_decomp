// Functions of Havok/cloth/cloth/constraint/collision/hclContactPointSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec30e0  Havok/cloth/cloth/constraint/collision/hclContactPointSetCpu.cpp:24
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And28(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    return fields;
}

// @f4 0x141ec3100  Havok/cloth/cloth/constraint/collision/hclContactPointSetCpu.cpp:29
// src: PC_PDB_2019 0x141ec3100
// void hclContactPointSet::apply(hclSimClothInstance*, float) const (Havok/Cloth/.../hclContactPointSetCpu.cpp):
// pushes every particle with a contact point back out of the contact plane and applies friction to its motion.

class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerBegin(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: Havok (hclSimClothData)
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        hkReal m_mass;          // 00
        hkReal m_invMass;       // 04
        hkReal m_radius;        // 08
        hkReal m_friction;      // 0C
    };

    hkStringPtr m_name;                                     // 10
    hkVector4f m_gravity;                                   // 20
    hkReal m_globalDampingPerSecond;                        // 30
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;  // 38
};

// src: PC_PDB_2019 (hclSimClothInstance)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;                                  // 10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;      // 18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;  // 28
};

// src: PC_PDB_2019 (hclContactPointSet)
class hclContactPointSet
{
public:
    struct ContactPoint
    {
        hkVector4f m_position;  // 00
        hkVector4f m_normal;    // 10
        hkVector4f m_velocity;  // 20
    };

    void apply(hclSimClothInstance* simClothInstance, float timeStep) const;

    ContactPoint* m_contactPoints;          // 00
    unsigned short* m_particleIndices;      // 08
    hkBool* m_contactEnabled;               // 10
    hkBool* m_particlePinched;              // 18
    char* m_contactPinchPriority;           // 20
    int m_numContactPoints;                 // 28
};

void hclContactPointSet::apply(hclSimClothInstance* simClothInstance, float timeStep) const
{
    hkMonitorStream::getInstance().timerBegin("TtSolve Contacts");

    const ContactPoint* contactPoint = m_contactPoints;
    const unsigned short* particleIndex = m_particleIndices;
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;

    for (int i = 0; i < m_numContactPoints; ++i, ++contactPoint, ++particleIndex)
    {
        hkMath::prefetch128(contactPoint + 4);

        const int particle = *particleIndex;

        hkVector4f contactPosition;
        contactPosition.setAddMul(contactPoint->m_position, contactPoint->m_velocity, hkSimdFloat32(0.0f));

        hkVector4f diff;
        diff.setSub(simClothInstance->m_particlePositions[particle], contactPosition);
        const hkSimdFloat32 distance = diff.dot<3>(contactPoint->m_normal) - hkSimdFloat32(simClothData->m_particleDatas[particle].m_radius);

        if (distance.isSignBitSet())
        {
            simClothInstance->m_particlePositions[particle].addMul(contactPoint->m_normal, -distance);

            const hkSimdFloat32 dt(timeStep);
            hkVector4f velocity;
            velocity.setSub(simClothInstance->m_particlePositions[particle], simClothInstance->m_particlePositionsPrevious[particle]);
            velocity.subMul(contactPoint->m_velocity, dt);

            const hkSimdFloat32 normalVelocity = contactPoint->m_normal.dot<3>(velocity);
            hkVector4f tangentVelocity;
            tangentVelocity.setAddMul(velocity, contactPoint->m_normal, -normalVelocity);
            tangentVelocity.mul(hkSimdFloat32(simClothInstance->m_simClothData->m_particleDatas[particle].m_friction));
            simClothInstance->m_particlePositionsPrevious[particle].add(tangentVelocity);
        }
    }

    hkMonitorStream::getInstance().timerBegin("Et");
}
