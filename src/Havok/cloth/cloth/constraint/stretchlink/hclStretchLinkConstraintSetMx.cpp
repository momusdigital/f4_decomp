// Functions of Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMx in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclConstraintSet.h"

// @f4 0x142010e50  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMx.cpp:19
// hkMonitorStream thread-local slot and the shared timer-end marker string.
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void timerCommand(const char* commandAndMonitor)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_commandAndMonitor = commandAndMonitor;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


class hclStretchLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_data[16];
    };

    struct Single
    {
        hkReal m_restLength;
        hkReal m_stiffness;
        hkUint32 m_particleA;
        hkUint32 m_particleB;
    };

    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;

    hkArray<Batch, hkContainerHeapAllocator> m_batches;    // 0x20
    hkArray<Single, hkContainerHeapAllocator> m_singles;   // 0x30
};

// src: PC_PDB_2019 0x142010e50
void hclStretchLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    const hkUint32 numSingles = m_singles.getSize();
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->timerCommand("TtSingle Stretch Links");

    const Single* single = m_singles.begin();
    for (hkUint32 i = 0; i < numSingles; ++i)
    {
        hkMath::prefetch128(single + 1);

        // Q14: the link's rest length and stiffness are read before the particle references (read after them, the
        // stiffness and the direction trade xmm registers)
        const hkSimdFloat32 restLength = hkSimdFloat32::fromFloat(single->m_restLength);
        const hkSimdFloat32 stiffness = hkSimdFloat32::fromFloat(single->m_stiffness);
        hkVector4f& particleB = positions[single->m_particleB];
        const hkVector4f& particleA = positions[single->m_particleA];

        hkVector4f direction; direction.setSub(particleB, particleA);
        const hkSimdFloat32 lengthSquared = direction.dot<3>(direction);
        const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        direction.mul(invLength);   // Q14: normalized before the length is formed (game order of the two multiplies)
        hkSimdFloat32 length; length.setMul(invLength, lengthSquared);
        hkSimdFloat32 correction; correction.setSub(restLength, length);
        correction.setMin(correction, hkSimdFloat32(0.0f));
        correction.mul(stiffness);
        correction.mul(constraintStiffness);

        particleB.addMul(correction, direction);
    }

    monitor->timerCommand(str_Et);
}
