// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclConstraintSet.h"

// @f4 0x14200fb40  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx.cpp:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: reasoned from the timer entries and the thread-local monitor stream
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;


// src: PC_PDB_2019 0x14200fb40
class hclBendStiffnessConstraintSetMx : public hclConstraintSet
{
    struct Batch;

    // src: reasoned from the weighted bend and particle corrections
    struct Single
    {
        hkReal m_weight0, m_weight1, m_weight2, m_weight3;
        hkReal m_stiffness;
        hkReal m_restCurvature;
        hkReal m_invMass0, m_invMass1, m_invMass2, m_invMass3;
        hkUint16 m_particleIndex0, m_particleIndex1, m_particleIndex2, m_particleIndex3;
    };

    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
    hkBool m_useRestPoseConfig;

    void _solveSingles(hkVector4f* __restrict positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x14200fb40
void hclBendStiffnessConstraintSetMx::_solveSingles(hkVector4f* __restrict positions, const hkSimdFloat32& constraintStiffness) const
{
    const unsigned int numSingles = m_singles.getSize();
    hkMonitorStream* __restrict stream = hkMonitorStream__m_instance.getData();
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* timer = stream->m_end;
        timer->m_commandAndMonitor = "TtSingle Bend Stiffness";
        timer->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = timer + 1;
    }

    for (unsigned int i = 0; i < numSingles; ++i) {
        const Single& single = m_singles[i];
        hkVector4f* __restrict p0 = &positions[single.m_particleIndex0];
        hkVector4f* __restrict p1 = &positions[single.m_particleIndex1];
        hkVector4f* __restrict p2 = &positions[single.m_particleIndex2];
        hkVector4f* __restrict p3 = &positions[single.m_particleIndex3];

        const hkSimdFloat32 w0 = hkSimdFloat32::convert(_mm_set1_ps(single.m_weight0));
        const hkSimdFloat32 w1 = hkSimdFloat32::convert(_mm_set1_ps(single.m_weight1));
        const hkSimdFloat32 w2 = hkSimdFloat32::convert(_mm_set1_ps(single.m_weight2));
        const hkSimdFloat32 w3 = hkSimdFloat32::convert(_mm_set1_ps(single.m_weight3));

        hkVector4f curvature;
        curvature.setMul(*p0, w0);
        curvature.addMul(*p1, w1);
        curvature.addMul(*p2, w2);
        curvature.addMul(*p3, w3);

        const hkSimdFloat32& stiffness = hkSimdFloat32::convert(_mm_set1_ps(constraintStiffness.getReal() * single.m_stiffness));

        p0->addMul(curvature, stiffness * w0 * hkSimdFloat32::convert(_mm_set1_ps(single.m_invMass0)));
        p1->addMul(curvature, stiffness * w1 * hkSimdFloat32::convert(_mm_set1_ps(single.m_invMass1)));
        p2->addMul(curvature, stiffness * w2 * hkSimdFloat32::convert(_mm_set1_ps(single.m_invMass2)));
        p3->addMul(curvature, stiffness * w3 * hkSimdFloat32::convert(_mm_set1_ps(single.m_invMass3)));
    }

    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* timer = stream->m_end;
        timer->m_commandAndMonitor = "Et";
        timer->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = timer + 1;
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
