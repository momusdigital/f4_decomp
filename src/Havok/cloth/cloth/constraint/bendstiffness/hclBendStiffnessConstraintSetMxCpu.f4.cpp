// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141f7c220  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMx.cxx:104
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// Q14: Keep the math types default-initialized and use explicit vector operations.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

// Q14: Keep the capacity check and timestamp in separate inline methods.
// The timer method and its parameter and local names are ours.
class hkMonitorStream {
public:
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
        __forceinline void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    __forceinline char *getEnd() const { return m_end.val(); }
    __forceinline char *getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *end) { m_end = end; }
    void timer(const char *name) {
        if (memoryAvailable()) {
            TimerCommand *entry = reinterpret_cast<TimerCommand *>(getEnd());
            entry->m_commandAndMonitor = name;
            entry->setTime();
            setEnd(reinterpret_cast<char *>(entry + 1));
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

// Ends the timer when the enclosing block is left, after the local buffers are released.
struct hkTimeFunctionHelper {
    hkMonitorStream *m_stream;
    hkTimeFunctionHelper(hkMonitorStream *stream) : m_stream(stream) {}
    ~hkTimeFunctionHelper() { m_stream->timer(str_Et); }
};

// Q14: hkLocalArray follows the Havok SDK, whose destructor tests `wasReallocated() != true`. A plain negation
// compiles 556 bytes longer.
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return this->m_data != m_localMemory; }
    __forceinline ~hkLocalArray() {
        if (wasReallocated() != true)
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
    T *m_localMemory;
    int m_initialCapacity;
};


// The reader member and next method names are ours.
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
    void _solveBatchesRestPoseConfig(hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f7c220
template <class Reader>
void hclBendStiffnessConstraintSetMx::_solveBatchesRestPoseConfig(
    hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const {
    hkMxVectorf<4> one;
    one.setConstant<HK_QUADREAL_1>();
    hkMxRealf<4> mxTolerance;
    mxTolerance.setBroadcast(hkSimdFloat32::fromFloat(1e-7f));

    // The names reader, count, monitor and timeblock are ours.
    Reader reader = { m_batches.begin() };
    unsigned count = m_batches.getSize();
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBatched Bend Stiffness");
    hkTimeFunctionHelper timeblock(&monitor);

    // Q14: Derive the group count from the lane width and index each batch by group.
    // The names lanes, groups, block, batch, group and i are ours.
    unsigned lanes = 4;
    unsigned groups = 16 / lanes;

    // Q14: Size the eight local arrays within their initial capacities.
    // The scratch array names are ours.
    hkLocalArray<hkMxVectorf<4> > normalCs(groups);
    normalCs.setSizeUnchecked(groups);
    hkLocalArray<hkMxVectorf<4> > normalDs(groups);
    normalDs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> normalCLenSqs(groups);
    normalCLenSqs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> normalCLenInvs(groups);
    normalCLenInvs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> normalDLenSqs(groups);
    normalDLenSqs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> normalDLenInvs(groups);
    normalDLenInvs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> restOffsetLenSqs(groups);
    restOffsetLenSqs.setSizeUnchecked(groups);
    hkLocalArray<hkVector4f> edgeCDLenSqs(groups);
    edgeCDLenSqs.setSizeUnchecked(groups);

    for (unsigned block = 0; block < count; ++block) {
        const Batch &batch = reader.next();

        for (unsigned group = 0; group < groups; ++group) {
            const unsigned i = group * lanes;
            hkMxVectorf<4> positionsA, positionsB, positionsC, positionsD;
            // Q14: Form all four index pointers before the first gather. Their names are ours.
            const hkUint16 *indicesA = batch.m_particlesA + i;
            const hkUint16 *indicesB = batch.m_particlesB + i;
            const hkUint16 *indicesC = batch.m_particlesC + i;
            const hkUint16 *indicesD = batch.m_particlesD + i;
            positionsA.gather<16>(positions, indicesA);
            positionsB.gather<16>(positions, indicesB);
            positionsC.gather<16>(positions, indicesC);
            positionsD.gather<16>(positions, indicesD);

            hkMxVectorf<4> edgeCA, edgeCB, edgeCD;
            edgeCA.setSub(positionsA, positionsC);
            edgeCB.setSub(positionsB, positionsC);
            edgeCD.setSub(positionsD, positionsC);

            hkMxVectorf<4> normalC, normalD;
            normalC.setCross(edgeCD, edgeCA);
            normalD.setCross(edgeCB, edgeCD);

            hkMxRealf<4> dotEdgeCD, dotNormalC, dotNormalD;
            edgeCD.dot<3>(edgeCD, dotEdgeCD);
            normalC.dot<3>(normalC, dotNormalC);
            normalD.dot<3>(normalD, dotNormalD);

            // Q14: Load and store the grouped vectors through the aligned float interface.
            normalC.store(reinterpret_cast<hkFloat32 *>(&normalCs[group]));
            normalD.store(reinterpret_cast<hkFloat32 *>(&normalDs[group]));
            dotNormalC.storePacked(normalCLenSqs[group]);
            dotNormalD.storePacked(normalDLenSqs[group]);
            dotEdgeCD.storePacked(edgeCDLenSqs[group]);
        }

        {
            hkMxVectorf<4> normalCLenSq, normalDLenSq;
            normalCLenSq.load<4>(reinterpret_cast<hkFloat32 *>(normalCLenSqs.begin()));
            normalDLenSq.load<4>(reinterpret_cast<hkFloat32 *>(normalDLenSqs.begin()));

            hkMxVectorf<4> normalCLenInv, normalDLenInv;
            normalCLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(normalCLenSq);
            normalDLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(normalDLenSq);

            // Form the product of lengths from the squared lengths and their reciprocals.
            hkMxVectorf<4> normalCLenNormalDLen;
            normalCLenNormalDLen.setMul(normalDLenSq, normalCLenSq);
            normalCLenNormalDLen.mul(normalCLenInv);
            normalCLenNormalDLen.mul(normalDLenInv);

            normalCLenInv.store(reinterpret_cast<hkFloat32 *>(normalCLenInvs.begin()));
            normalDLenInv.store(reinterpret_cast<hkFloat32 *>(normalDLenInvs.begin()));
            normalCLenNormalDLen.store(reinterpret_cast<hkFloat32 *>(normalCLenSqs.begin()));
        }

        for (unsigned group = 0; group < groups; ++group) {
            // Each lane contains the inverse length of one normal.
            hkMxRealf<4> lengthA, lengthB;
            lengthA.setBroadcast(normalCLenInvs[group]);
            lengthB.setBroadcast(normalDLenInvs[group]);

            // Q14: Load both normals before scaling the first one.
            hkMxVectorf<4> restOffset;
            restOffset.load<4>(reinterpret_cast<const hkFloat32 *>(&normalCs[group]));
            hkMxVectorf<4> normalD;
            normalD.load<4>(reinterpret_cast<const hkFloat32 *>(&normalDs[group]));
            restOffset.mul(lengthA);
            restOffset.addMul(lengthB, normalD);

            hkMxRealf<4> dots;
            restOffset.dot<3>(restOffset, dots);
            dots.add(mxTolerance);

            restOffset.store(reinterpret_cast<hkFloat32 *>(&normalCs[group]));
            dots.storePacked(restOffsetLenSqs[group]);
        }

        {
            hkMxVectorf<4> restCurvature;
            restCurvature.load<4>(batch.m_restCurvatures);

            hkMxVectorf<4> restOffsetLenSq, edgeCDLenSq, normalCLenNormalDLen;
            restOffsetLenSq.load<4>(reinterpret_cast<hkFloat32 *>(restOffsetLenSqs.begin()));
            edgeCDLenSq.load<4>(reinterpret_cast<hkFloat32 *>(edgeCDLenSqs.begin()));
            normalCLenNormalDLen.load<4>(reinterpret_cast<hkFloat32 *>(normalCLenSqs.begin()));

            hkMxVectorf<4> restOffsetLenInv, edgeCDLenSqInv;
            restOffsetLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(restOffsetLenSq);
            edgeCDLenSqInv.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(one, edgeCDLenSq);

            hkMxVectorf<4> restOffsetFactor;
            restOffsetFactor.setMul(restOffsetLenInv, restCurvature);
            restOffsetFactor.mul(normalCLenNormalDLen);
            restOffsetFactor.mul(edgeCDLenSqInv);
            restOffsetFactor.store(reinterpret_cast<hkFloat32 *>(edgeCDLenSqs.begin()));
        }

        for (unsigned group = 0; group < groups; ++group) {
            const unsigned i = group * lanes;
            hkVector4f weightA, weightB, weightC, weightD;
            weightA.load<4>(batch.m_weightsA + i);
            weightB.load<4>(batch.m_weightsB + i);
            weightC.load<4>(batch.m_weightsC + i);
            weightD.load<4>(batch.m_weightsD + i);

            hkMxRealf<4> mxBendWeightA, mxBendWeightB, mxBendWeightC, mxBendWeightD;
            mxBendWeightA.setBroadcast(weightA);
            mxBendWeightB.setBroadcast(weightB);
            mxBendWeightC.setBroadcast(weightC);
            mxBendWeightD.setBroadcast(weightD);

            hkMxVectorf<4> positionsA, positionsB, positionsC, positionsD;
            positionsA.gather<16>(positions, batch.m_particlesA + i);
            positionsB.gather<16>(positions, batch.m_particlesB + i);
            positionsC.gather<16>(positions, batch.m_particlesC + i);
            positionsD.gather<16>(positions, batch.m_particlesD + i);

            hkVector4f invMassA, invMassB, invMassC, invMassD;
            invMassA.load<4>(batch.m_invMassesA + i);
            invMassB.load<4>(batch.m_invMassesB + i);
            invMassC.load<4>(batch.m_invMassesC + i);
            invMassD.load<4>(batch.m_invMassesD + i);

            hkMxRealf<4> restOffsetFactor;
            restOffsetFactor.setBroadcast(edgeCDLenSqs[group]);
            hkMxVectorf<4> restOffset;
            restOffset.load<4>(reinterpret_cast<const hkFloat32 *>(&normalCs[group]));

            hkVector4f bendStiffness;
            bendStiffness.load<4>(batch.m_bendStiffnesses + i);
            bendStiffness.mul(constraintStiffness);

            // Q14: Alternate accumulation with scaling and broadcasting each correction weight.
            hkMxVectorf<4> bendingVector;
            hkMxRealf<4> mxWeightA, mxWeightB, mxWeightC, mxWeightD;
            bendingVector.setMul(mxBendWeightA, positionsA);
            bendingVector.addMul(mxBendWeightB, positionsB);
            weightA.mul(bendStiffness);
            weightA.mul(invMassA);
            mxWeightA.setBroadcast(weightA);

            bendingVector.addMul(mxBendWeightC, positionsC);
            weightB.mul(bendStiffness);
            weightB.mul(invMassB);
            mxWeightB.setBroadcast(weightB);

            bendingVector.addMul(mxBendWeightD, positionsD);
            weightC.mul(bendStiffness);
            weightC.mul(invMassC);
            mxWeightC.setBroadcast(weightC);

            bendingVector.addMul(restOffsetFactor, restOffset);
            weightD.mul(bendStiffness);
            weightD.mul(invMassD);
            mxWeightD.setBroadcast(weightD);

            positionsA.addMul(mxWeightA, bendingVector);
            positionsB.addMul(mxWeightB, bendingVector);
            positionsC.addMul(mxWeightC, bendingVector);
            positionsD.addMul(mxWeightD, bendingVector);

            positionsA.scatter<16>(positions, batch.m_particlesA + i);
            positionsB.scatter<16>(positions, batch.m_particlesB + i);
            positionsC.scatter<16>(positions, batch.m_particlesC + i);
            positionsD.scatter<16>(positions, batch.m_particlesD + i);
        }
    }
}

template void hclBendStiffnessConstraintSetMx::_solveBatchesRestPoseConfig<hclMxBatchReaderCpu<hclBendStiffnessConstraintSetMx::Batch> >(
    hkVector4f *, const hkSimdFloat32 &) const;
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
