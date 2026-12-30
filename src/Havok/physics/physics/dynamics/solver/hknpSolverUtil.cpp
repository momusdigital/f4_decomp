// Functions of Havok/physics/physics/dynamics/solver/hknpSolverUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "shared/ByteBuffer.h"
#include "hknpCollisionTypes.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpCsJacGridSchedulerInfo.h"
#include "types/hknpSolverUtil.h"

// @f4 0x141894b90  Havok/physics/physics/dynamics/solver/hknpSolverUtil.cpp:38
namespace ns_hknpSolverUtil_initSolverJacGrids {
struct hknpCsAbstractJacGrid;
struct hknpSolverData;
struct hknpCsJacGridSchedulerInfo;

struct hknpCsAbstractJacGrid
{
    int m_stride;
    int m_size;
    void* m_ranges;
    int m10;
    int m14;
    void* m18;
    int m20;
    int m24;
    void* m28;
};

class hknpCsContactJacRange;
class hknpCsAtomJacRange;
struct hknpSolverData
{
    uint8_t pad0[0x10];
    hknpCsContactJacRange* m_jacMovingGrid_m_entries_m_data;
    int m_jacMovingGrid_m_entries_m_size;
    uint8_t pad1c[0x4];
    hknpCsContactJacRange* m_jacFixedGrid_m_entries_m_data;
    int m_jacFixedGrid_m_entries_m_size;
    uint8_t pad2c[0x4];
    hknpCsAtomJacRange* m_jacConstraintsGrid_m_entries_m_data;
    int m_jacConstraintsGrid_m_entries_m_size;
};

struct hknpCsJacGridSchedulerInfo
{
    int m_flags_m_storage;
    unsigned char m_priority;
    uint8_t pad5[0x3];
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    int m10;
    unsigned char m14;
};

void hknpSolverUtil_initSolverJacGrids(hknpSolverData* solverData, hknpCsAbstractJacGrid* grids, hknpCsJacGridSchedulerInfo* infos)
{
    grids->m_stride = 0x40;
    grids->m_size = solverData->m_jacConstraintsGrid_m_entries_m_size;
    (&grids->m_ranges)[0] = solverData->m_jacConstraintsGrid_m_entries_m_data;
    grids->m10 = 0x50;
    grids->m14 = solverData->m_jacMovingGrid_m_entries_m_size;
    grids->m18 = solverData->m_jacMovingGrid_m_entries_m_data;
    (&grids->m20)[0] = 0x50;
    grids->m24 = solverData->m_jacFixedGrid_m_entries_m_size;
    grids->m28 = solverData->m_jacFixedGrid_m_entries_m_data;
    infos->m_flags_m_storage = (infos->m_flags_m_storage & ~1) | 2;
    (&infos->m_priority)[0] = 0xa;
    infos->m8 = (infos->m8 & ~1) | 2;
    (&infos->mc)[0] = 0x14;
    infos->m10 = (infos->m10 & ~3) | 1;
    infos->m14 = 0x1e;
}
}   // namespace ns_hknpSolverUtil_initSolverJacGrids

// @f4 0x1418951a0  Havok/physics/physics/dynamics/solver/hknpSolverUtil.cpp:57
namespace ns_hknpSolverUtil_allocateSolverTemps {
class hknpSolverStepInfo;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream;

    class Range
    {
    public:
        bool isEmpty() const { return m_numElements == 0; }

        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
        uint8_t m_pad18[0x8];
    };

    class Writer
    {
    public:
        Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        bool m_finalized;
        int m_accessSize;
    };
};

class hkBlockStreamBase::Stream
{
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
    uint8_t m_pad21[0xf];
};

class hknpConstraintSolver : public hkReferencedObject
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* range, hknpCsUint8Writer** tempsWriters);
};

class hknpThreadSafetyCheck
{
public:
    template <int WRITE_ACCESS>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
        ~Accessor() { m_owner.releaseWriteAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpModifierManager
{
public:
    uint8_t m_pad000[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hknpWorld
{
public:
    hknpModifierManager* getModifierManager()
    {
        hknpThreadSafetyCheck::Accessor<1> accessor(m_threadSafetyCheck);
        return m_modifierManager;
    }

    uint8_t m_pad000[0x150];
    hknpModifierManager* m_modifierManager;
    uint8_t m_pad158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    uint8_t m_pad008[0x268];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
};


class hknpCsAbstractJacGrid
{
public:
    hknpCsJacRange* getEntry(int index) { return reinterpret_cast<hknpCsJacRange*>(m_ranges + m_stride * index); }

    int m_stride;
    int m_size;
    unsigned char* m_ranges;
};

class hknpSolverUtil
{
public:
    static void allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
        hkBlockStream<unsigned char>* __restrict contactSolverTempsStream);
};

// src: PC_PDB_2019 0x1418951a0
void hknpSolverUtil::allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
    hknpCsAbstractJacGrid* jacGrids, int jacGridCount, hkBlockStream<unsigned char>* __restrict solverTempsStream,
    hkBlockStream<unsigned char>* __restrict contactSolverTempsStream)
{
    hknpModifierManager* modifierManager = tl.m_world->getModifierManager();

    hknpCsUint8Writer sharedTempsWriter;
    sharedTempsWriter.setToEndOfStream(tl.m_tempAllocator, solverTempsStream);
    hknpCsUint8Writer contactTempsWriter;
    contactTempsWriter.setToEndOfStream(tl.m_tempAllocator, contactSolverTempsStream);

    hknpCsUint8Writer* tempsWriters[8];
    tempsWriters[0] = &contactTempsWriter;
    tempsWriters[1] = &sharedTempsWriter;
    for (int i = 2; i < 8; i++)
    {
        tempsWriters[i] = 0;
    }

    for (int gridIndex = 0; gridIndex < jacGridCount; gridIndex++)
    {
        hknpCsAbstractJacGrid& grid = jacGrids[gridIndex];
        for (int entryIndex = 0; entryIndex < grid.m_size; entryIndex++)
        {
            hknpCsJacRange* range = grid.getEntry(entryIndex);
            if (!range->isEmpty())
            {
                do
                {
                    range = modifierManager->m_constraintSolvers[range->m_solverId]->allocateTemps(range, tempsWriters);
                } while (range);
            }
        }
    }

    contactTempsWriter.finalize();
    sharedTempsWriter.finalize();
}
}   // namespace ns_hknpSolverUtil_allocateSolverTemps

// @f4 0x141895300  Havok/physics/physics/dynamics/solver/hknpSolverUtil.cpp:266



// src: PC_PDB_2019 0x141895300
void hknpSolverUtil::calculateProjectedPointVelocitiesUsingIntegratedVelocities(
    const hkcdManifold4& manifold, const hknpMotion* motionA, const hknpMotion* motionB,
    hkVector4f* __restrict projectedPointVelocitiesOut)
{
    hkMxVectorf<4> positions, armA, armB;
    positions.moveLoad(manifold.m_positions);
    hkMxSinglef<4> centerA(motionA->m_centerOfMassAndMassFactor);
    hkMxSinglef<4> centerB(motionB->m_centerOfMassAndMassFactor);
    armA.setSub(positions, centerA);
    armB.setSub(positions, centerB);

    hkVector4f angularA, angularB;
    angularA._setRotatedDir(motionA->m_orientation, motionA->m_previousStepAngularVelocity);
    hkMxSinglef<4> spinA(angularA);
    angularB._setRotatedDir(motionB->m_orientation, motionB->m_previousStepAngularVelocity);
    hkMxSinglef<4> spinB(angularB);

    hkVector4f linear;
    linear.setSub(motionA->m_previousStepLinearVelocity, motionB->m_previousStepLinearVelocity);
    hkSimdFloat32 speed = linear.dot<3>(manifold.m_normal);

    hkMxVectorf<4> velocityA, velocityB, relative;
    velocityA.setCross(spinA, armA);
    velocityB.setCross(spinB, armB);
    relative.setSub(velocityA, velocityB);

    hkMxRealf<4> projected;
    projected.setDot<3>(hkMxSinglef<4>(manifold.m_normal), relative);
    hkVector4f rotational;
    projected.storePacked(rotational);

    projectedPointVelocitiesOut->setAdd(rotational, speed);
}

// @f4 0x141895660  Havok/physics/physics/dynamics/solver/hknpSolverUtil.cpp:298



// src: PC_PDB_2019 0x141895660
void hknpSolverUtil::calculateProjectedPointVelocities(const hkcdManifold4& manifold,
    const hknpMotion* motionA, const hknpMotion* motionB,
    hkVector4f* __restrict projectedPointVelocitiesOut)
{
    hkMxVectorf<4> positions, armA, armB;
    positions.moveLoad(manifold.m_positions);
    hkMxSinglef<4> centerA(motionA->m_centerOfMassAndMassFactor);
    hkMxSinglef<4> centerB(motionB->m_centerOfMassAndMassFactor);
    armA.setSub(positions, centerA);
    armB.setSub(positions, centerB);

    hkVector4f angularA, angularB;
    angularA._setRotatedDir(motionA->m_orientation, motionA->m_angularVelocity);
    hkMxSinglef<4> spinA(angularA);
    angularB._setRotatedDir(motionB->m_orientation, motionB->m_angularVelocity);
    hkMxSinglef<4> spinB(angularB);

    hkVector4f linear;
    linear.setSub(motionA->m_linearVelocity, motionB->m_linearVelocity);
    hkSimdFloat32 speed = linear.dot<3>(manifold.m_normal);

    hkMxVectorf<4> velocityA, velocityB, relative;
    velocityA.setCross(spinA, armA);
    velocityB.setCross(spinB, armB);
    relative.setSub(velocityA, velocityB);

    hkMxRealf<4> projected;
    projected.setDot<3>(hkMxSinglef<4>(manifold.m_normal), relative);
    hkVector4f rotational;
    projected.storePacked(rotational);

    projectedPointVelocitiesOut->setAdd(rotational, speed);
}

// @f4 0x141895a80  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverUtil {
// The priority comparator the Jacobian grid sorter orders its entries with.
struct JacGridPrioritySorter {
    const void* m_pOwner;   // +0x00
};

void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(unsigned char* pArr, int lb, int ub, JacGridPrioritySorter cmpLess);

// src: PC_PDB_2019 0x141895a80
void hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(unsigned char* pArr, int iSize, JacGridPrioritySorter cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_unsigned_char_JacGridPrioritySorter_hknpSolverUtil

// @f4 0x141895aa0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil {
// src: PDB 1.10.155 (hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter>, sort/hksort.inl)


struct JacGridPrioritySorter
{
    const hknpCsJacGridSchedulerInfo* entries;

    bool operator()(unsigned char a, unsigned char b) const
    {
        return entries[a].m_priority < entries[b].m_priority;
    }
};

void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i;
    int j;

begin:
    i = h;
    j = d;

    unsigned char cmpValue = pArr[(i + j) >> 1];

    do
    {
        while (cmpLess(pArr[j], cmpValue))
        {
            j++;
        }
        while (cmpLess(cmpValue, pArr[i]))
        {
            i--;
        }

        if (i >= j)
        {
            if (i != j)
            {
                unsigned char tmp = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = tmp;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(pArr, d, i, cmpLess);
    }

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil

// @f4 0x141895f20  Havok/common/base/container/array/hkarray.h:389
// addr: 0x141895f20
// src: reasoned buffer release sequence

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_unsigned_char_3_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
