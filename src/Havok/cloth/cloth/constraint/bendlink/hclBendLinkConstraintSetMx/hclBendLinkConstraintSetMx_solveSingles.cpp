#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclConstraintSet.h"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

extern unsigned hkMonitorStream_m_instance;        // TLS slot of this thread's hkMonitorStream
extern const char str_TtSingle_Bend_Links[];    // "TtSingle Bend Links"
extern const char str_Et[];    // "Et"

// A timer command in the monitor stream: the command name and its start time.
struct hkMonitorStreamEntry
{
    const char* m_commandAndMonitor;    // 0x00
    unsigned int m_time;                // 0x08
};

// This thread's monitor stream buffer: the write pointer and the safe write limit.
struct hkMonitorStream
{
    char* m_start;                      // 0x00
    char* m_end;                        // 0x08
    char* m_capacity;                   // 0x10
    char* m_capacityMinus16;            // 0x18
};


// src: PDB 1.10.155
class hclBendLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        float m_bendMinLengths[16];
        float m_stretchMaxLengths[16];
        float m_stretchStiffnesses[16];
        float m_bendStiffnesses[16];
        float m_invMassesA[16];
        float m_invMassesB[16];
        unsigned __int16 m_particlesA[16];
        unsigned __int16 m_particlesB[16];
    };

    struct Single
    {
        float m_bendMinLength;              // 0x00
        float m_stretchMaxLength;           // 0x04
        float m_stretchStiffness;           // 0x08
        float m_bendStiffness;              // 0x0C
        float m_invMassA;                   // 0x10
        float m_invMassB;                   // 0x14
        unsigned __int16 m_particleA;       // 0x18
        unsigned __int16 m_particleB;       // 0x1A
    };

    hkArray<Batch, hkContainerHeapAllocator> m_batches;     // 0x20
    hkArray<Single, hkContainerHeapAllocator> m_singles;    // 0x30

private:
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// The SDK's specialised max for a broadcast scalar, by value as the SDK declares it.
template <>
__forceinline hkSimdFloat32 hkMath::max2<hkSimdFloat32, hkSimdFloat32>(hkSimdFloat32 x, hkSimdFloat32 y)
{
    hkSimdFloat32 result;
    result.setMax(x, y);
    return result;
}

// src: PC_PDB_2019 0x14200f920
void hclBendLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    unsigned int numSingles = (unsigned int)m_singles.getSize();

    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
        entry->m_commandAndMonitor = str_TtSingle_Bend_Links;
        entry->m_time = (unsigned int)__rdtsc();
        stream->m_end = (char*)(entry + 1);
    }

    hkSimdFloat32 zero;
    zero.setZero();
    for (unsigned int i = 0; i < numSingles; ++i)
    {
        hkVector4f& positionA = positions[m_singles[i].m_particleA];
        hkVector4f& positionB = positions[m_singles[i].m_particleB];

        hkVector4f delta;
        delta.setSub(positionB, positionA);

        const hkSimdFloat32 distanceSquared = delta.dot<3>(delta);
        hkSimdFloat32 distance = distanceSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        hkVector4f direction;
        direction.setMul(delta, distance);
        distance.mul(distanceSquared);

        hkSimdFloat32 stretch = hkMath::max2(zero, distance - hkSimdFloat32(m_singles[i].m_stretchMaxLength));
        stretch.setMul(stretch, hkSimdFloat32(m_singles[i].m_stretchStiffness));

        hkSimdFloat32 bend = zero;
        bend.setMax(bend, hkSimdFloat32(m_singles[i].m_bendMinLength) - distance);
        bend.setMul(bend, hkSimdFloat32(m_singles[i].m_bendStiffness));

        hkSimdFloat32 impulseScale;
        impulseScale.setMul(stretch - bend, constraintStiffness);

        hkVector4f impulse;
        impulse.setMul(direction, impulseScale);

        hkVector4f displacementA;
        hkVector4f displacementB;
        displacementB.setMul(impulse, hkSimdFloat32(m_singles[i].m_invMassB));
        displacementA.setMul(impulse, hkSimdFloat32(m_singles[i].m_invMassA));
        positionA.add(displacementA);
        positionB.sub(displacementB);
    }

    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
        entry->m_commandAndMonitor = str_Et;
        entry->m_time = (unsigned int)__rdtsc();
        stream->m_end = (char*)(entry + 1);
    }
}
