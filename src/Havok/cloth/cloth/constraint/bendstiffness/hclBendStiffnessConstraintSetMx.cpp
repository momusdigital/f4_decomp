// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclConstraintSet.h"

// @f4 0x14200fd80  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx.cpp:74
// src: RTTI for hkMonitorStream, reasoned timer record and stream field names.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: PDB, monitor stream thread-local instance.
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
// src: Reasoned from the end command in the monitor stream.
extern const char str_Et[];


// src: PC_PDB_2019 0x14200fd80
class hclBendStiffnessConstraintSetMx : public hclConstraintSet
{
    struct Batch;

    // src: Reasoned names for the coefficients, rest curvature, masses, and particle indices.
    struct Single
    {
        hkReal m_weights[4];
        hkReal m_bendStiffness;
        hkReal m_restCurvature;
        hkReal m_invMasses[4];
        hkUint16 m_particleIndices[4];
    };

    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
    hkBool m_useRestPoseConfig;

    void _solveSinglesRestPoseConfig(hkVector4f* __restrict positions, const hkSimdFloat32& constraintStiffness) const;
};


// src: PC_PDB_2019 0x14200fd80
void hclBendStiffnessConstraintSetMx::_solveSinglesRestPoseConfig(hkVector4f* __restrict positions, const hkSimdFloat32& constraintStiffness) const
{
    const unsigned int numSingles = static_cast<unsigned int>(m_singles.getSize());

    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    char* const start = stream->m_end;
    char* limit;
    if (start < (limit = stream->m_capacityMinus16))
    {
        hkMonitorStream::TimerCommand* const timer =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        timer->m_command = "TtSingle Bend Stiffness";
        timer->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = start + sizeof(*timer);
    }

    if (numSingles != 0)
    {
        const Single* single = m_singles.begin();
        size_t remaining = numSingles;
        do
        {
            const hkUint16 indexA = single->m_particleIndices[0];
            const hkUint16 indexB = single->m_particleIndices[1];
            const hkUint16 indexC = single->m_particleIndices[2];
            const hkUint16 indexD = single->m_particleIndices[3];

            const hkVector4f positionA = positions[indexA];
            const hkVector4f positionB = positions[indexB];
            const hkVector4f positionC = positions[indexC];
            const hkVector4f positionD = positions[indexD];

            hkVector4f edgeA; edgeA.setSub(positionA, positionC);
            hkVector4f edgeB; edgeB.setSub(positionB, positionC);
            hkVector4f edgeD; edgeD.setSub(positionD, positionC);

            hkVector4f normalA; normalA.setCross(edgeD, edgeA);
            hkVector4f normalB; normalB.setCross(edgeB, edgeD);
            const hkSimdFloat32 lengthA = normalA.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
            const hkSimdFloat32 lengthB = normalB.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
            normalB.add(normalA);
            normalB.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

            hkVector4f edgeSquared; edgeSquared.setMul(edgeD, edgeD);
            hkSimdFloat32 edgeLenSquared; edgeLenSquared = edgeSquared.horizontalAdd<3>();
            const hkSimdFloat32 invLengthSquared = edgeLenSquared.reciprocal();
            hkVector4f bend; bend.setMul(normalB, lengthB * lengthA * invLengthSquared);
            hkVector4f weightB; weightB.setAll(single->m_weights[1]);
            hkVector4f weightA; weightA.setAll(single->m_weights[0]);
            hkVector4f weightC; weightC.setAll(single->m_weights[2]);
            hkVector4f weightD; weightD.setAll(single->m_weights[3]);
            hkVector4f deltaA; deltaA.setMul(positionA, weightA);
            hkVector4f deltaB; deltaB.setMul(positionB, weightB);
            hkVector4f delta; delta.setAdd(deltaB, deltaA);
            delta.addMul(positionC, weightC);
            delta.addMul(positionD, weightD);
            delta.addMul(bend, hkSimdFloat32(single->m_restCurvature));
            hkVector4f scale; scale.setAll(constraintStiffness.m_real.m128_f32[0] * single->m_bendStiffness);
            hkVector4f factorA; factorA.setMul(weightA, scale);
            factorA.mul(hkSimdFloat32(single->m_invMasses[0]));
            hkVector4f factorB; factorB.setMul(weightB, scale);
            factorB.mul(hkSimdFloat32(single->m_invMasses[1]));
            positions[indexA].setAddMul(positionA, factorA, delta);
            hkVector4f factorC; factorC.setMul(weightC, scale);
            factorC.mul(hkSimdFloat32(single->m_invMasses[2]));
            positions[indexB].setAddMul(positionB, factorB, delta);
            hkVector4f factorD; factorD.setMul(weightD, scale);
            factorD.mul(hkSimdFloat32(single->m_invMasses[3]));
            positions[indexC].setAddMul(positionC, factorC, delta);
            positions[indexD].setAddMul(positionD, factorD, delta);

            ++single;
        } while (--remaining);
    }

    if (stream->m_end < limit)
    {
        hkMonitorStream::TimerCommand* timer =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        timer->m_command = str_Et;
        timer->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}
