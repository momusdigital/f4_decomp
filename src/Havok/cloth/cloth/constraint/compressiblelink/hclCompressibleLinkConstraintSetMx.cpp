// Functions of Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMx in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclConstraintSet.h"

// @f4 0x142010590  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMx.cpp:21
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

enum hclConstraintSetType;


class hclCompressibleLinkConstraintSetMx : public hclConstraintSet
{
    struct Batch;
    struct Single
    {
        float maxDistance;
        float minDistance;
        float weightA;
        float weightB;
        hkUint16 indexA;
        hkUint16 indexB;
    };

    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x142010590
void hclCompressibleLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    const unsigned int count = m_singles.getSize();
    hkMonitorStream* timer = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    timer->recordTimer("TtSingle Compressible Links");
    for (unsigned int i = 0; i < count; ++i)
    {
        const Single& link = m_singles[i];
        const hkSimdFloat32 weightA(constraintStiffness.getReal() * link.weightA);
        const hkSimdFloat32 weightB(constraintStiffness.getReal() * link.weightB);
        hkVector4f& a = positions[link.indexA];
        hkVector4f& b = positions[link.indexB];
        const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(link.maxDistance);
        const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(link.minDistance);
        hkVector4f direction;
        direction.setSub(b, a);
        const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();
        hkSimdFloat32 correction;
        hkSimdFloat32 zero;
        zero.setZero();
        correction.setSelect(maxDistance.lessEqual(distance), distance - maxDistance, zero);
        correction.setSelect(distance.lessEqual(minDistance), distance - minDistance, correction);
        a.addMul(correction * weightA, direction);
        b.addMul(correction * weightB, direction);
    }
    timer->recordTimer(str_Et);
}
