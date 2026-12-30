// Functions of Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMx in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclStandardLinkConstraintSetMx
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclConstraintSet.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[16 * 4];

// @f4 0x142010c40  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMx.cpp:21
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclStandardLinkConstraintSetMx


extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand {
        const char* label;
        hkUint32 ticks;
    };
    // Buffer field names inferred from allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* label)
    {
        if (current < limit) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(current);
            command->label = label;
            command->ticks = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(command + 1);
        }
    }
};

enum hclConstraintSetType;

class hclStandardLinkConstraintSetMx : public hclConstraintSet
{
    struct Batch;
    // One packed vector stores the rest length, signed weights and two indices.
    struct Single {
        union {
            hkQuadReal packed;
            struct {
                float restLength;
                float weightA;
                float weightB;
                hkUint16 particleA;
                hkUint16 particleB;
            };
        };
    };
    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x142010c40
void hclStandardLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    const unsigned count = m_singles.getSize();
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    stream->recordTimer("TtSingle Standard Links");
    for (unsigned i = 0; i < count; ++i) {
        const Single& link = m_singles[i];
        const unsigned particleA = link.particleA;
        hkVector4f& a = positions[particleA];
        hkVector4f& b = positions[link.particleB];
        hkVector4f data;
        data.m_quad = link.packed;
        const hkSimdFloat32 weightA = data.getComponent(1);
        const hkSimdFloat32 weightB = data.getComponent(2);
        const hkSimdFloat32 restLength = data.getComponent(0);
        hkVector4f direction;
        direction.setSub(b, a);
        const hkSimdFloat32 distance = direction.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        const hkSimdFloat32 error = (distance - restLength) * constraintStiffness;
        positions[particleA].addMul(error * weightA, direction);
        b.addMul(error * weightB, direction);
    }
    stream->recordTimer("Et");
}
#pragma pop_macro("HK_MASKTOCMP_F")
