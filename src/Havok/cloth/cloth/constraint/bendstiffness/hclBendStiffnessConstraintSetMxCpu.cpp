// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Batch.h"
#include "shared/hclConstraintSet.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f7b890  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu.cpp:30
namespace ns_hclBendStiffnessConstraintSetMx_ctor_hclBendStiffnessConstraintSetMxCpu {
// hclBendStiffnessConstraintSetMx::`vftable'  // src: PDB 1.10.155
extern const unsigned char hclBendStiffnessConstraintSetMx_vftable[];

// hclConstraintSet::hclConstraintSet  // src: PDB 1.10.155
void hclConstraintSet_ctor_hclConstraintSetType(void* apThis, unsigned int auiType);

struct Single;

// src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_capacityAndFlags = (int)0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};


// src: PDB 1.10.155
struct hclBendStiffnessConstraintSetMx
{
    const void* __vftable;                        // 0x00
    unsigned char _pad0[0x20 - 0x08];             // 0x08
    hkArray<Batch> m_batches;                     // 0x20
    hkArray<Single> m_singles;                    // 0x30
    hkBool m_useRestPoseConfig;                   // 0x40
};

// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx  // src: PDB 1.10.155
hclBendStiffnessConstraintSetMx* hclBendStiffnessConstraintSetMx_ctor(hclBendStiffnessConstraintSetMx* apThis)
{
    hclConstraintSet_ctor_hclConstraintSetType(apThis, HCL_CONSTRAINTSET_BEND_STIFFNESS_MX);
    apThis->__vftable = hclBendStiffnessConstraintSetMx_vftable;
    apThis->m_batches.Init();
    apThis->m_singles.Init();
    return apThis;
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_ctor_hclBendStiffnessConstraintSetMxCpu

// @f4 0x141f7b8e0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu.cpp:34
unsigned char* hclBendStiffnessConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f7b8f0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu.cpp:39
class hclBendStiffnessConstraintSetMx;

unsigned int hclBendStiffnessConstraintSetMx_spuElfsSupported(const hclBendStiffnessConstraintSetMx*)
{
    return 0x1u;
}

// @f4 0x141f7b900  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu.cpp:45
namespace ns_hclBendStiffnessConstraintSetMx_apply {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hclClothInstance;
class hclSimClothInstance {
public:
    hkVector4f* getPositions() { return m_positions; }

private:
    unsigned char m_instanceState[0x18];
    hkVector4f* m_positions;
};

template <class Batch> struct hclMxBatchReaderCpu;

class hclBendStiffnessConstraintSetMx {
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int step,
                       float stiffness, bool finalStep) const;

private:
    struct Batch;
    template <class Reader> void _solveBatches(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    template <class Reader> void _solveBatchesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSinglesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;

    unsigned char m_batchState[0x38];
    bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b900
void hclBendStiffnessConstraintSetMx::apply(hclSimClothInstance* simClothInstance, const hclClothInstance*, int,
                                           float constraintStiffness, bool) const
{
    if (!(constraintStiffness > 0.0f)) {
        return;
    }

    hkVector4f* positions = simClothInstance->getPositions();
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtBend Stiffness MX");

    typedef hclMxBatchReaderCpu<Batch> BatchReader;
    if (!m_useRestPoseConfig) {
        _solveBatches<BatchReader>(positions, hkSimdFloat32(constraintStiffness));
        _solveSingles(positions, hkSimdFloat32(constraintStiffness));
    } else {
        _solveBatchesRestPoseConfig<BatchReader>(positions, hkSimdFloat32(constraintStiffness));
        _solveSinglesRestPoseConfig(positions, hkSimdFloat32(constraintStiffness));
    }

    monitor.addTimerCommand("Et");
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_apply

// @f4 0x141f7ba20  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx.cxx:16
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclBendStiffnessConstraintSetMx_solveBatches {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
        if (m_end < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};


template <class Batch>
struct hclMxBatchReaderCpu {
    const Batch *m_currentBatch;
    const Batch &next() {
        hkMath::forcePrefetch<sizeof(Batch)>(m_currentBatch + 1);
        return *m_currentBatch++;
    }
};

class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    struct Batch {
        float m_weightsA[16], m_weightsB[16], m_weightsC[16], m_weightsD[16];
        float m_bendStiffnesses[16];
        float m_restCurvatures[16];
        float m_invMassesA[16], m_invMassesB[16], m_invMassesC[16], m_invMassesD[16];
        hkUint16 m_particlesA[16], m_particlesB[16], m_particlesC[16], m_particlesD[16];
    };

private:
    hkArray<Batch> m_batches;

    template <class Reader>
    void _solveBatches(hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const;
};

static __forceinline hkVector4f readFour(const float* data) {
    hkVector4f packed;
    packed.load<4>(data);
    return packed;
}

// src: PC_PDB_2019 0x141f7ba20
template <class Reader>
void hclBendStiffnessConstraintSetMx::_solveBatches(
    hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const {
    Reader reader = { m_batches.begin() };
    unsigned count = m_batches.getSize();
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBatched Bend Stiffness");

    for (unsigned block = 0; block < count; ++block) {
        const Batch &batch = reader.next();
        for (unsigned group = 0; group < 4; ++group) {
            const unsigned i = group * 4;
            hkVector4f weightA, weightB, weightC, weightD;
            hkMxRealf<4> wA, wB, wC, wD;
            hkVector4f stiffness, factorA, factorB, factorC, factorD;
            hkMxVectorf<4> a, b, c, d, bend;
            hkMxRealf<4> scaleA, scaleB, scaleC, scaleD;

            weightA = readFour(batch.m_weightsA + i);
            weightB = readFour(batch.m_weightsB + i);
            weightC = readFour(batch.m_weightsC + i);
            weightD = readFour(batch.m_weightsD + i);

            wA.setBroadcast(weightA);
            wB.setBroadcast(weightB);
            wC.setBroadcast(weightC);
            wD.setBroadcast(weightD);

            factorA = readFour(batch.m_invMassesA + i);
            factorA.mul(weightA);
            factorB = readFour(batch.m_invMassesB + i);
            factorB.mul(weightB);
            factorC = readFour(batch.m_invMassesC + i);
            factorC.mul(weightC);
            factorD = readFour(batch.m_invMassesD + i);
            factorD.mul(weightD);

            const hkSimdFloat32 strength = constraintStiffness;
            hkVector4f magnitude;
            magnitude.setAll(strength);
            stiffness.setMul(readFour(batch.m_bendStiffnesses + i), magnitude);

            factorA.mul(stiffness);
            factorB.mul(stiffness);
            factorC.mul(stiffness);
            factorD.mul(stiffness);

            a.gather<16>(positions, batch.m_particlesA + i);
            b.gather<16>(positions, batch.m_particlesB + i);
            c.gather<16>(positions, batch.m_particlesC + i);
            d.gather<16>(positions, batch.m_particlesD + i);

            bend.setMul(wA, a);
            bend.addMul(wB, b);
            bend.addMul(wC, c);
            bend.addMul(wD, d);

            scaleA.setBroadcast(factorA);
            scaleB.setBroadcast(factorB);
            scaleC.setBroadcast(factorC);
            scaleD.setBroadcast(factorD);

            a.addMul(scaleA, bend);
            b.addMul(scaleB, bend);
            c.addMul(scaleC, bend);
            d.addMul(scaleD, bend);

            a.scatter<16>(positions, batch.m_particlesA + i);
            b.scatter<16>(positions, batch.m_particlesB + i);
            c.scatter<16>(positions, batch.m_particlesC + i);
            d.scatter<16>(positions, batch.m_particlesD + i);
        }
    }
    monitor.timer(str_Et);
}

template void hclBendStiffnessConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclBendStiffnessConstraintSetMx::Batch> >(
    hkVector4f *, const hkSimdFloat32 &) const;
}   // namespace ns_hclBendStiffnessConstraintSetMx_solveBatches
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
