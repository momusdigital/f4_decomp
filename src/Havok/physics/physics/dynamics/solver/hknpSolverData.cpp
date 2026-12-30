// Functions of Havok/physics/physics/dynamics/solver/hknpSolverData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "havok_base.h"
#include "shared/HashSlot.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "hknpCollisionTypes.h"
#include "shared/hkCachedHashMap.h"
#include "fields/hknpSolverData.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkTaskGraph.h"

// @f4 0x1418f42f0  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:74
extern void hkBlockStreamBase_Stream_clear(uint64_t, uint64_t);

void hknpSolverData_clear(int64_t self,uint64_t jacobianAllocator,uint64_t tempAllocator)
{
  int64_t value1;
  int64_t index;
  uint64_t value3;

  if (0 < (int)*(uint32_t *)&((fields::hknpSolverData *)self)->m_threadData_m_size) {
    value3 = (uint64_t)*(uint32_t *)&((fields::hknpSolverData *)self)->m_threadData_m_size;
    index = 0;
    do {
      value1 = *(int64_t *)&((fields::hknpSolverData *)self)->m_threadData_m_data + index;
      hkBlockStreamBase_Stream_clear((uint64_t)(value1 + 0x100), (uint64_t)(jacobianAllocator));
      hkBlockStreamBase_Stream_clear((uint64_t)(value1 + 0x200), (uint64_t)(jacobianAllocator));
      hkBlockStreamBase_Stream_clear((uint64_t)(value1), (uint64_t)(tempAllocator));
      hkBlockStreamBase_Stream_clear((uint64_t)(value1 + 0x300), (uint64_t)(tempAllocator));
      hkBlockStreamBase_Stream_clear((uint64_t)(value1 + 0x400), (uint64_t)(tempAllocator));
      index = index + 0x500;
      value3 = value3 - 1;
    } while (value3 != 0);
  }
  hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x40), (uint64_t)(tempAllocator));
  return;
}

// @f4 0x1418f43c0  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:95
namespace ns_hknpSolverData_addImmediateContactConstraint {
extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[][17];   // grid cell pair to link index


class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);
        __forceinline void setEntireStream(const Stream* stream);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }
        __forceinline bool isEmpty() const { return m_numTotalElements == 0; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        hkUint8 m_readerData[0x30];
    };
};

__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
    m_numElements = numElements;
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(const Stream* stream)
{
    const bool isEmpty = stream->isEmpty();
    m_startBlock = !isEmpty ? stream->m_blocks[0] : 0;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? m_startBlock->m_numElements : 0;
    m_numElements = stream->getTotalNumElems();
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpBodyId
{
    __forceinline int value() const { return m_value; }

    hkUint32 m_value;
};

class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
template <int N> struct hknpMxContactJacobianBase;
class hknpCsContactJac;

struct hknpCollisionFlags
{
    __forceinline hknpCollisionFlags(hkUint32 bits) : m_bits(bits) {}

    hkUint32 m_bits;
};

class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
public:
    struct SolveStateInfo
    {
        __forceinline void clear() { m_words[0] = 0; m_words[1] = 0; }

        int m_words[2];
    };

    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    SolveStateInfo m_solveStateInfo;
};

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsContactJacRange()
    {
        m_next = 0;
        m_isFirst = 0;
        m_solveStateIndex = 0;
        m_solveStateInfo.clear();
    }

    __forceinline void setStartPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    __forceinline void setEndPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    __declspec(align(16)) hkUint8 m_isFirst;
    hkUint8 m_rangeData[0x3c - 0x21];
    int m_solveStateIndex;
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacGrid
{
public:
    __forceinline void addRange(hknpCsContactJacWriter& writer, int index, const hknpCsContactJacRange& range)
    {
        if (!range.isEmpty())
        {
            hknpCsContactJacRange& head = m_entries[index];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hknpCsContactJacRange* entry = static_cast<hknpCsContactJacRange*>(writer.reserve(sizeof(hknpCsContactJacRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hknpCsContactJacRange));
            }
        }
    }

    hkArray<hknpCsContactJacRange> m_entries;
};

struct hknpStoredBodyId
{
    __forceinline hknpStoredBodyId(const hknpBodyId& id) : m_value(id.m_value) {}
    hkUint32 m_value;
};

class hkCommand
{
public:
    __forceinline hkCommand(hkUint8 filter, hkUint8 type, hkUint16 subType, int sizeInBytes) : m_filter(filter), m_type(type), m_subType(subType)
    {
        setSizeInBytes(sizeInBytes);
    }
    __forceinline void setSizeInBytes(int sizeInBytes) { m_sizeInBytes = hkUint16(sizeInBytes); }
    hkUint16 m_sizeInBytes;
    hkUint8 m_filter;
    hkUint8 m_type;
    hkUint16 m_subType;
};

class hknpBodyCommand : public hkCommand
{
public:
    __forceinline hknpBodyCommand(hknpBodyId bodyId, int sizeInBytes) : hkCommand(1, 2, 4, sizeInBytes), m_bodyId(bodyId) {}

    hknpStoredBodyId m_bodyId;
};

class hknpAddContactRangeCommand : public hknpBodyCommand
{
public:
    __forceinline hknpAddContactRangeCommand(hknpBodyId bodyId) : hknpBodyCommand(bodyId, sizeof(hknpAddContactRangeCommand)) {}

    hknpCsContactJacRange m_range;
    hknpCsContactJacGrid* m_jacGrid;
    int m_gridIndex;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpBody
{
public:
    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }

    hkUint8 m_bodyData0[0x40];
    hkUint32 m_flags;
    hkUint8 m_bodyData1[0x68 - 0x44];
    int m_motionId;
    hkUint8 m_bodyData2[4];
    hkUint16 m_materialId;
    hkUint8 m_bodyData3[0x90 - 0x72];
};



class hknpMaterialLibrary
{
public:
    __forceinline const hknpMaterial& getEntry(hkUint16 id) const { return m_entries[id]; }

    hkUint8 m_libraryData[0x28];
    hknpMaterial* m_entries;
};

class hknpBodyManager
{
public:
    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x78 - 0x18];
    hkUint8* m_bodyCellIndices;
    hkUint8 m_bodyManagerData2[0xc8 - 0x80];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpDeactivationManager
{
public:
    void activateMarkedIslands(bool force);
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(int id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motions[id];
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline int getContactSolverType()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    void activateBody(hknpBodyId id);

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0xe0 - 0xd8];
    hknpMotion* m_motions;
    hkUint8 m_worldData2[0x310 - 0xe8];
    int m_contactSolverType;
    hkUint8 m_worldData3[0x330 - 0x314];
    hknpSolverInfo m_solverInfo;
    hkUint8 m_worldData4[0x4a0 - 0x330 - sizeof(hknpSolverInfo)];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_worldData5[0x5c8 - 0x4a8];
    hknpMaterialLibrary* m_materialLibrary;
    hkUint8 m_worldData6[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x280 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_commandWriter;
    hkUint8 m_threadData3[0x3e0 - 0x3a8];
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    __forceinline hknpSimulationThreadContext* getThreadContext(int index) { return &m_threadContexts[index]; }

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[1];
};

class hknpMxJacobianSorter
{
public:
    __forceinline hknpMxJacobianSorter(hknpCsContactJacWriter* jacWriter) { m_jacWriter = jacWriter; m_numOpen = 0; }

    int getJacobianLocation(hkUint32 key, hknpMxContactJacobianBase<1>** mxJac0, hknpMxContactJacobianBase<1>** mxJac1);

    hkUint8 m_sorterData[0x800];
    hkUint64 m_numOpen;
    hkUint64 m_sorterData1;
    hknpCsContactJacWriter* m_jacWriter;
    hkUint64 m_sorterData2;
};

class hknpMxContactSolverSetup
{
public:
    struct BuildContactInput
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    static void buildContactJacobian(const hknpSimulationThreadContext* tl, const hknpManifold& manifold, const hknpSolverInfo& solverInfo,
        const BuildContactInput& input, const hknpBody* __restrict bodyA, const hknpMotion* motionA, const hknpMaterial* materialA,
        const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* materialB,
        hknpMxContactJacobianBase<1>* __restrict mxJac0, hknpMxContactJacobianBase<1>* __restrict mxJac1, int mxId);
};

class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* buildJacobianCacheless(const hknpManifold& manifold, const hknpSolverInfo& solverInfo,
        const hknpModifierManager* modifierManager, float friction, float maxImpulse, float fractionOfClippedImpulseToApply,
        hknpCollisionFlags flags, hkUint16 userData, const hknpBody* __restrict bodyA, const hknpMotion* motionA,
        const hknpMaterial* materialA, const hknpBody* __restrict bodyB, const hknpMotion* motionB, const hknpMaterial* materialB,
        hknpCsContactJacWriter* jacWriter);
};

__forceinline int getLinkIndex(int cellA, int cellB) { const int a = (cellA + 1) & 0xff; const int b = (cellB + 1) & 0xff; return hknpSpaceSplitter_s_cellPairToLinkIdlookup[b][a]; }

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void addImmediateContactConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpManifold& manifold,
        const hknpMaterial* childMaterialA, const hknpMaterial* childMaterialB, const SimpleMaterial& material,
        hknpMxContactJacobianBase<1>** mxJacOut, int* mxIdOut);

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hkUint8 m_jacConstraintsGrid[0x10];
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

// src: PC_PDB_2019 0x1418f43c0
void hknpSolverData::addImmediateContactConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, const hknpManifold& manifold,
    const hknpMaterial* childMaterialA, const hknpMaterial* childMaterialB, const SimpleMaterial& material,
    hknpMxContactJacobianBase<1>** mxJacOut, int* mxIdOut)
{
    const int threadIndex = hknpSimulationContext::getCurrentThreadNumber();
    hknpSimulationThreadContext* tl = m_simulationContext->getThreadContext(threadIndex);
    ThreadData& threadData = m_threadData.getSize() == 1 ? m_threadData[0] : m_threadData[threadIndex];
    hknpWorld* world = tl->m_world;

    const int cellA = world->m_bodyManager.m_bodyCellIndices[bodyIdA.value()];
    const int cellB = world->m_bodyManager.m_bodyCellIndices[bodyIdB.value()];
    if (cellA == 0xff && cellB == 0xff)
    {
        return;
    }
    const int linkIndex = getLinkIndex(cellA, cellB);

    hknpCsContactJacWriter jacWriter;
    jacWriter.setToEndOfStream(tl->m_jacobianAllocator, &threadData.m_jacMovingStream);
    hknpCsContactJacRange jacobianRange;
    jacobianRange.setStartPoint(&jacWriter);

    const hknpBody& bodyA = world->getBody(bodyIdA);
    const hknpBody& bodyB = world->getBody(bodyIdB);
    const hknpMotion& motionA = world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world->getMotion(bodyB.m_motionId);

    if (!bodyA.testFlags(9))
    {
        world->activateBody(bodyIdA);
        world->m_deactivationManager->activateMarkedIslands(true);
    }
    else if (!bodyB.testFlags(9))
    {
        world->activateBody(bodyIdB);
        world->m_deactivationManager->activateMarkedIslands(true);
    }

    const hknpMaterialLibrary* materialLibrary = world->getMaterialLibrary();
    const hknpMaterial* materialA = childMaterialA ? childMaterialA : &materialLibrary->getEntry(bodyA.m_materialId);
    const hknpMaterial* materialB = childMaterialB ? childMaterialB : &materialLibrary->getEntry(bodyB.m_materialId);

    if (world->getContactSolverType() == 1)
    {
        hknpMxJacobianSorter sorter(&jacWriter);
        hknpMxContactJacobianBase<1>* mxJac;
        const int mxId = sorter.getJacobianLocation(0, &mxJac, &mxJac);

        hknpMxContactSolverSetup::BuildContactInput input;
        input.m_friction = material.m_friction;
        input.m_maxImpulse = material.m_maxImpulse;
        input.m_fractionOfClippedImpulseToApply = material.m_fractionOfClippedImpulseToApply;

        hknpMxContactSolverSetup::buildContactJacobian(tl, manifold, world->m_solverInfo, input, &bodyA, &motionA, materialA,
            &bodyB, &motionB, materialB, mxJac, mxJac, mxId);

        if (mxJacOut)
        {
            *mxJacOut = mxJac;
            *mxIdOut = mxId;
        }
    }
    else
    {
        hknpStreamContactSolver::buildJacobianCacheless(manifold, world->m_solverInfo, tl->m_modifierManager, material.m_friction,
            material.m_maxImpulse, material.m_fractionOfClippedImpulseToApply, 0, 0, &bodyA, &motionA, materialA,
            &bodyB, &motionB, materialB, &jacWriter);
    }

    jacobianRange.setEndPoint(&jacWriter);

    if (m_threadData.getSize() == 1)
    {
        m_jacMovingGrid.addRange(jacWriter, linkIndex, jacobianRange);
    }
    else
    {
        hknpAddContactRangeCommand* __restrict command = new (tl->m_commandWriter->m_writer.reserve(sizeof(hknpAddContactRangeCommand))) hknpAddContactRangeCommand(bodyIdA);
        command->m_range = jacobianRange;
        command->m_jacGrid = &m_jacMovingGrid;
        command->m_gridIndex = linkIndex;
        tl->m_commandWriter->m_writer.advance(sizeof(hknpAddContactRangeCommand));
    }

    jacWriter.finalize();
}
}   // namespace ns_hknpSolverData_addImmediateContactConstraint

// @f4 0x1418f4990  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:225
namespace ns_hknpSolverData_addImmediateContactConstraintUsingJacobian {
extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[][17];   // grid cell pair to link index

class hkThreadLocalBlockStreamAllocator
{
public:
    void clear();
};

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);
        __forceinline void setEntireStream(const Stream* stream);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range
    {
    public:
        LinkedRange* m_next;
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void reset(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }
        __forceinline bool isEmpty() const { return m_numTotalElements == 0; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        void* m_consumedBlocks;
        void* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return reinterpret_cast<hkUint8*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        hkUint8 m_readerData[0x30];
    };
};

__forceinline void hkBlockStreamBase::Range::setStartPoint(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
    m_numElements = numElements;
}

__forceinline void hkBlockStreamBase::Range::setEntireStream(const Stream* stream)
{
    const bool isEmpty = stream->isEmpty();
    m_startBlock = !isEmpty ? stream->m_blocks[0] : 0;
    m_startByteLocation = 0;
    m_startBlockNumElements = !isEmpty ? m_startBlock->m_numElements : 0;
    m_numElements = stream->getTotalNumElems();
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline int value() const { return m_value; }

    hkUint32 m_value;
};

class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
template <int N> struct hknpMxContactJacobianBase;
class hknpCsContactJac;
class hknpWorld;
class hknpCsUint8Reader;

namespace hknpContactSolverType
{
    enum Enum
    {
        CONTACT_SOLVER_STREAM,
        CONTACT_SOLVER_MX
    };
}

struct hknpContactJacobian;


class hknpCsContactJacWriter : public hkBlockStream<hknpCsContactJac>::Writer
{
public:
    struct SolveStateInfo
    {
        __forceinline void clear() { m_words[0] = 0; m_words[1] = 0; }

        int m_words[2];
    };

    __forceinline hknpCsContactJacWriter() { m_solveStateInfo.clear(); }

    SolveStateInfo m_solveStateInfo;
};

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsContactJacRange()
    {
        m_next = 0;
        m_isFirst = 0;
        m_solveStateIndex = 0;
        m_solveStateInfo.clear();
    }

    __forceinline void setStartPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    __forceinline void setEndPoint(hknpCsContactJacWriter* writer)
    {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    __declspec(align(16)) hkUint8 m_isFirst;
    hkUint8 m_rangeData[0x3c - 0x21];
    int m_solveStateIndex;
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpCsContactJacGrid
{
public:
    __forceinline void addRange(hknpCsContactJacWriter& writer, int index, const hknpCsContactJacRange& range)
    {
        if (!range.isEmpty())
        {
            hknpCsContactJacRange& head = m_entries[index];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hknpCsContactJacRange* entry = static_cast<hknpCsContactJacRange*>(writer.reserve(sizeof(hknpCsContactJacRange)));
                *entry = range;
                if (head.isEmpty())
                {
                    head = *entry;
                }
                else
                {
                    entry->m_next = head.m_next;
                    head.m_next = entry;
                }
                writer.advance(sizeof(hknpCsContactJacRange));
            }
        }
    }

    hkArray<hknpCsContactJacRange> m_entries;
};

struct hknpStoredBodyId
{
    __forceinline hknpStoredBodyId(const hknpBodyId& id) : m_value(id.m_value) {}
    hkUint32 m_value;
};

class hkCommand
{
public:
    __forceinline hkCommand(hkUint8 filter, hkUint8 type, hkUint16 subType, int sizeInBytes) : m_filter(filter), m_type(type), m_subType(subType)
    {
        setSizeInBytes(sizeInBytes);
    }
    __forceinline void setSizeInBytes(int sizeInBytes) { m_sizeInBytes = hkUint16(sizeInBytes); }
    hkUint16 m_sizeInBytes;
    hkUint8 m_filter;
    hkUint8 m_type;
    hkUint16 m_subType;
};

class hknpBodyCommand : public hkCommand
{
public:
    __forceinline hknpBodyCommand(hknpBodyId bodyId, int sizeInBytes) : hkCommand(1, 2, 4, sizeInBytes), m_bodyId(bodyId) {}

    hknpStoredBodyId m_bodyId;
};

class hknpAddContactRangeCommand : public hknpBodyCommand
{
public:
    __forceinline hknpAddContactRangeCommand(hknpBodyId bodyId) : hknpBodyCommand(bodyId, sizeof(hknpAddContactRangeCommand)) {}

    hknpCsContactJacRange m_range;
    hknpCsContactJacGrid* m_jacGrid;
    int m_gridIndex;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpBody
{
public:
    hkUint8 m_bodyData0[0x60];
    __forceinline hknpBodyId getId() const { return m_id; }

    hknpBodyId m_id;
    hkUint8 m_bodyData1[0x90 - 0x64];
};

class hknpBodyManager
{
public:
    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x78 - 0x18];
    hkUint8* m_bodyCellIndices;
    hkUint8 m_bodyManagerData2[0xc8 - 0x80];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    __forceinline hknpContactSolverType::Enum getContactSolverType()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0x310 - 0xd8];
    hknpContactSolverType::Enum m_contactSolverType;
    hkUint8 m_worldData2[0x690 - 0x314];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkUint8 hknpContactJacobianUtil_getCellIndexA(hknpContactSolverType::Enum type, const hknpWorld* world, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);

class hknpContactJacobianUtil
{
public:
    static hkUint8 getCellIndexB(hknpContactSolverType::Enum type, const hknpWorld* world, const hknpContactJacobian* jac);
};

class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x280 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_commandWriter;
    hkUint8 m_threadData3[0x3e0 - 0x3a8];
};

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    __forceinline hknpSimulationThreadContext* getThreadContext(int index) { return &m_threadContexts[index]; }

    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[1];
};

class hknpMxJacobianSorter
{
public:
    enum { NUM_KEY_GROUPS = 1 };

    __forceinline hknpMxJacobianSorter(hknpCsContactJacWriter* jacWriter)
    {
        m_jacWriter = jacWriter;
        for (int i = 0; i < NUM_KEY_GROUPS; i++)
        {
            m_numOpen[i] = 0;
            m_numUsed[i] = 0;
        }
    }

    int getJacobianLocation(hkUint32 key, hknpMxContactJacobianBase<1>** mxJac0, hknpMxContactJacobianBase<1>** mxJac1);

    hkUint8 m_sorterData[0x800];
    int m_numOpen[NUM_KEY_GROUPS];
    int m_numUsed[NUM_KEY_GROUPS];
    hkUint64 m_sorterData1;
    hknpCsContactJacWriter* m_jacWriter;
    hkUint64 m_sorterData2;
};

struct hknpContactHeaderData
{
    __forceinline void operator=(const hknpContactHeaderData& other)
    {
        m_bodyIdA = other.m_bodyIdA;
        m_bodyIdB = other.m_bodyIdB;
        m_materialIdA = other.m_materialIdA;
        m_materialIdB = other.m_materialIdB;
        m_shapeKeyA = other.m_shapeKeyA;
        m_shapeKeyB = other.m_shapeKeyB;
        for (int i = 0; i < 8; i++)
        {
            m_pointData[i] = other.m_pointData[i];
        }
        m_flags = other.m_flags;
        m_solverFlags = other.m_solverFlags;
        m_userData = other.m_userData;
    }

    hkUint32 m_bodyIdA;
    hkUint32 m_bodyIdB;
    hkUint32 m_materialIdA;
    hkUint32 m_materialIdB;
    hkUint32 m_shapeKeyA;
    hkUint32 m_shapeKeyB;
    hkUint8 m_pointData[8];
    hkUint32 m_flags;
    hkUint32 m_solverFlags;
    hkUint64 m_userData;
};

struct hknpContactFrictionJacobian
{
    __forceinline void operator=(const hknpContactFrictionJacobian& other)
    {
        hkString::memCpy16(this, &other, sizeof(hknpContactFrictionJacobian) / 16);
    }

    hkVector4f m_data[7];
};

template <int N>
struct hknpContactPointData
{
    hkVector4f m_angular[N];
    float m_rhs[N];
    float m_effMass[N];
};

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactHeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip;
    hkUint8 m_useIncreasedIterations;
    hkUint8 m_maxNumContactPoints;
    hkUint8 m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];
};

struct hknpContactJacobian : public hknpMxContactJacobianBase<1>
{
};

class hknpStreamContactSolver
{
public:
    static hknpStreamContactJacobian* cloneJacobianIntoStream(const void* jac, hknpManifoldCollisionCache* cache,
        hknpCsUint8Reader* reader, hknpCsContactJacWriter* writer, hkBlockStreamBase::Block** blockOut);
};

__forceinline int getLinkIndex(int cellA, int cellB) { const int a = (cellA + 1) & 0xff; const int b = (cellB + 1) & 0xff; return hknpSpaceSplitter_s_cellPairToLinkIdlookup[b][a]; }

__forceinline void copyContactJacobian(const hknpContactJacobian* __restrict jac, hknpMxContactJacobianBase<1>* __restrict mxJac, int mxId)
{
    mxJac->m_manifoldData[mxId] = jac->m_manifoldData[0];
    mxJac->m_disableNegImpulseClip &= ~(1 << mxId);
    mxJac->m_useIncreasedIterations &= ~(1 << mxId);
    mxJac->m_disableNegImpulseClip |= (jac->m_disableNegImpulseClip & 1) << mxId;
    mxJac->m_useIncreasedIterations |= (jac->m_useIncreasedIterations & 1) << mxId;
    mxJac->m_maxImpulsePerStep[mxId] = jac->m_maxImpulsePerStep[0];
    mxJac->m_massChangerData[mxId] = jac->m_massChangerData[0];
    mxJac->m_linear0[mxId] = jac->m_linear0[0];
    mxJac->m_friction[mxId] = jac->m_friction[0];
    mxJac->m_maxNumContactPoints = hkMath::max2(mxJac->m_maxNumContactPoints, jac->m_manifoldData[0].m_pointData[4]);
    for (int i = 0; i < 4; i++)
    {
        const hknpContactPointData<1>& source = jac->m_contactPointData[i];
        hknpContactPointData<1>& dest = mxJac->m_contactPointData[i];
        dest.m_rhs[mxId] = source.m_rhs[0];
        dest.m_effMass[mxId] = source.m_effMass[0];
        hkString::memCpy(&dest.m_angular[mxId], &source.m_angular[0], sizeof(hkVector4f));
    }
}

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    virtual void addImmediateContactConstraintUsingJacobian(const hknpContactJacobian* jac);

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hkUint8 m_jacConstraintsGrid[0x10];
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

// src: PC_PDB_2019 0x1418f4990
void hknpSolverData::addImmediateContactConstraintUsingJacobian(const hknpContactJacobian* jac)
{
    const int threadIndex = hknpSimulationContext::getCurrentThreadNumber();
    hknpSimulationThreadContext* tl = m_simulationContext->getThreadContext(threadIndex);
    ThreadData& threadData = m_threadData.getSize() == 1 ? m_threadData[0] : m_threadData[threadIndex];
    hknpWorld* world = tl->m_world;

    const int linkIndex = getLinkIndex(hknpContactJacobianUtil_getCellIndexA(world->getContactSolverType(), world, jac),
        hknpContactJacobianUtil::getCellIndexB(world->getContactSolverType(), world, jac));

    hknpCsContactJacWriter jacWriter;
    jacWriter.setToEndOfStream(tl->m_jacobianAllocator, &threadData.m_jacMovingStream);
    hknpCsContactJacRange jacobianRange;
    jacobianRange.setStartPoint(&jacWriter);

    const hknpBody& bodyA = world->getBody(hknpContactJacobianUtil_getBodyIdA(world->getContactSolverType(), jac));
    const hknpBody& bodyB = world->getBody(hknpContactJacobianUtil_getBodyIdB(world->getContactSolverType(), jac));

    if (world->getContactSolverType() == hknpContactSolverType::CONTACT_SOLVER_MX)
    {
        hknpMxJacobianSorter sorter(&jacWriter);
        hknpMxContactJacobianBase<1>* mxJac;
        const int mxId = sorter.getJacobianLocation(0, &mxJac, &mxJac);

        copyContactJacobian(jac, mxJac, mxId);
    }
    else
    {
        hknpStreamContactSolver::cloneJacobianIntoStream(jac, 0, 0, &jacWriter, 0);
    }

    jacobianRange.setEndPoint(&jacWriter);

    if (m_threadData.getSize() == 1)
    {
        m_jacMovingGrid.addRange(jacWriter, linkIndex, jacobianRange);
    }
    else
    {
        hknpAddContactRangeCommand* __restrict command = new (tl->m_commandWriter->m_writer.reserve(sizeof(hknpAddContactRangeCommand))) hknpAddContactRangeCommand(bodyA.getId());
        command->m_range = jacobianRange;
        command->m_jacGrid = &m_jacMovingGrid;
        command->m_gridIndex = linkIndex;
        tl->m_commandWriter->m_writer.advance(sizeof(hknpAddContactRangeCommand));
    }

    jacWriter.finalize();
}
}   // namespace ns_hknpSolverData_addImmediateContactConstraintUsingJacobian

// @f4 0x1418f5130  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:68
struct SolverData
{
    const void* vtable;
};

extern const char hknpSingleThreadedSolverData_vftable;

void hknpSolverData_ctor(SolverData* self, void* arg2, void* arg3, void* arg4, int arg5, int arg6, int arg7);

SolverData* hknpSingleThreadedSolverData_ctor(SolverData* self, void* tl, void* jacobianAllocator, void* tempAllocator)
{
    hknpSolverData_ctor(self, tl, jacobianAllocator, tempAllocator, 1, 1, 1);
    self->vtable = &hknpSingleThreadedSolverData_vftable;
    return self;
}

// @f4 0x1418f52b0  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.inl:195
namespace ns_hknpMxContactJacobianBase_1_copyFrom_1 {
void hkString_memCpy(void* destination, const void* source, int byteCount);

namespace hknpContactJacobianTypes
{
// src: HeaderData layout from symbols, member names inferred from the manifold copy.
struct HeaderData
{
    uint32_t m_bodyIdA;
    uint32_t m_bodyIdB;
    uint32_t m_motionIdA;
    uint32_t m_motionIdB;
    uint32_t m_shapeKeyA;
    uint32_t m_shapeKeyB;
    uint8_t m_solverFlags;
    uint8_t m_manifoldType;
    uint8_t m_materialFlags;
    uint8_t m_contactFlags;
    uint8_t m_numContactPoints;
    uint8_t m_solverPriority;
    uint8_t m_bodyFlagsA;
    uint8_t m_bodyFlagsB;
    uint32_t m_materialIdA;
    uint32_t m_materialIdB;
    const void* m_collisionCache;

    // Q14: Copy the header members in declaration order.
    HeaderData& operator=(const HeaderData& source)
    {
        m_bodyIdA = source.m_bodyIdA;
        m_bodyIdB = source.m_bodyIdB;
        m_motionIdA = source.m_motionIdA;
        m_motionIdB = source.m_motionIdB;
        m_shapeKeyA = source.m_shapeKeyA;
        m_shapeKeyB = source.m_shapeKeyB;
        m_solverFlags = source.m_solverFlags;
        m_manifoldType = source.m_manifoldType;
        m_materialFlags = source.m_materialFlags;
        m_contactFlags = source.m_contactFlags;
        m_numContactPoints = source.m_numContactPoints;
        m_solverPriority = source.m_solverPriority;
        m_bodyFlagsA = source.m_bodyFlagsA;
        m_bodyFlagsB = source.m_bodyFlagsB;
        m_materialIdA = source.m_materialIdA;
        m_materialIdB = source.m_materialIdB;
        m_collisionCache = source.m_collisionCache;
        return *this;
    }
};

// src: ContactPointData layout inferred from the aligned Jacobian and scalar contact data.
template <int NumManifolds>
struct ContactPointData
{
    hkVector4f m_angular[NumManifolds];
    float m_effectiveMass[NumManifolds];
    float m_rhs[NumManifolds];

    // src: Copy one manifold's contact point values.
    void copyFrom(const ContactPointData& source, int srcManifoldIdx, int dstManifoldIdx)
    {
        float* dstRhs = m_rhs + dstManifoldIdx;
        // Q14: Copy effective mass as one word before updating the other lanes.
        hkString::memCpy4(m_effectiveMass + dstManifoldIdx,
                          source.m_effectiveMass + srcManifoldIdx, 1);
        *dstRhs = source.m_rhs[srcManifoldIdx];
        hkString_memCpy(&m_angular[dstManifoldIdx], &source.m_angular[srcManifoldIdx],
                      sizeof(hkVector4f));
    }
};
}

// src: Friction Jacobian size and aligned vector storage.
struct hknpContactFrictionJacobian
{
    hkVector4f m_solverVectors[7];
};

// src: PC_PDB_2019 0x1418f52b0
template <int NumManifolds>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[NumManifolds];
    uint8_t m_disableNegImpulseClip;
    uint8_t m_useIncreasedIterations;
    uint8_t m_maxNumContactPoints;
    uint8_t m_executeLastIterationOnly;
    float m_maxImpulsePerStep[NumManifolds];
    __declspec(align(16)) float m_massChangerData[NumManifolds];
    hkVector4f m_linear0[NumManifolds];
    hknpContactJacobianTypes::ContactPointData<NumManifolds> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[NumManifolds];

    template <int SrcNumManifolds>
    void copyFrom(const hknpMxContactJacobianBase<SrcNumManifolds>& srcJac,
                  int srcManifoldIdx, int dstManifoldIdx);
};

// src: PC_PDB_2019 0x1418f52b0
template <>
template <>
void hknpMxContactJacobianBase<1>::copyFrom<1>(const hknpMxContactJacobianBase<1>& srcJac,
                                              int srcManifoldIdx, int dstManifoldIdx)
{
    m_manifoldData[dstManifoldIdx] = srcJac.m_manifoldData[srcManifoldIdx];

    const uint8_t clearMask = static_cast<uint8_t>(~(1 << dstManifoldIdx));
    m_disableNegImpulseClip &= clearMask;
    m_useIncreasedIterations &= clearMask;
    m_disableNegImpulseClip |= static_cast<uint8_t>(
        ((srcJac.m_disableNegImpulseClip >> srcManifoldIdx) & 1) << dstManifoldIdx);
    m_useIncreasedIterations |= static_cast<uint8_t>(
        ((srcJac.m_useIncreasedIterations >> srcManifoldIdx) & 1) << dstManifoldIdx);

    m_maxImpulsePerStep[dstManifoldIdx] = srcJac.m_maxImpulsePerStep[srcManifoldIdx];
    m_massChangerData[dstManifoldIdx] = srcJac.m_massChangerData[srcManifoldIdx];
    m_linear0[dstManifoldIdx] = srcJac.m_linear0[srcManifoldIdx];
    hkString::memCpy16(&m_friction[dstManifoldIdx], &srcJac.m_friction[srcManifoldIdx],
                       sizeof(hknpContactFrictionJacobian) / 16);

    const uint8_t srcPointCount = srcJac.m_manifoldData[srcManifoldIdx].m_numContactPoints;
    m_maxNumContactPoints = hkMath::max2(m_maxNumContactPoints, srcPointCount);

    for (int i = 0; i < 4; i++)
    {
        hknpContactJacobianTypes::ContactPointData<1>& d = m_contactPointData[i];
        const hknpContactJacobianTypes::ContactPointData<1>& s = srcJac.m_contactPointData[i];
        hkString::memCpy4(d.m_effectiveMass + dstManifoldIdx, s.m_effectiveMass + srcManifoldIdx, 1);
        d.m_rhs[dstManifoldIdx] = s.m_rhs[srcManifoldIdx];
        hkString_memCpy(&d.m_angular[dstManifoldIdx], &s.m_angular[srcManifoldIdx], sizeof(hkVector4f));
    }
}
}   // namespace ns_hknpMxContactJacobianBase_1_copyFrom_1

// @f4 0x1418f54e0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpSolverData_ThreadData {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}
namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[0x500];
	};
}

struct Elem
{
	hknpSolverData::ThreadData m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpSolverData_ThreadData

// @f4 0x1418f5820  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSolverData_ThreadData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418f5820
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418f5820
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolverData::ThreadData, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hknpSolverData_ThreadData_hkContainerHeapAllocator_dtor

// @f4 0x1418f58b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f58b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_dtor

// @f4 0x1418f5910  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpSolverData {
// src: PC_PDB_2019 0x1418f5910
// Destructor of the contact jacobian range array used by the solver data: it empties the array and
// gives the element block back to the heap allocator that serves Havok containers.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);                // +0x08
    virtual void blockFree(void* memory, int numBytes);    // +0x10
    virtual void* bufAlloc(int& reqSizeInOut);             // +0x18
    virtual void bufFree(void* memory, int numBytes);      // +0x20
};

struct hkContainerHeapAllocator
{
    // The allocator that serves containers out of the process heap.
    class Allocator : public hkMemoryAllocator
    {
    public:
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* memory, int numBytes);
        virtual void* bufAlloc(int& reqSizeInOut);
        virtual void bufFree(void* memory, int numBytes);
    };

    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // the heap container allocator

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// One contact jacobian range of the constraint solver; the layout is not used here, only its size.
class hknpCsContactJacRange
{
public:
    uint64_t m_startBlock;
    uint64_t unk08;
    uint64_t m_next;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_tempsRange_m_startBlock;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // Empties the array and releases its element block.
    ~hkArray();
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        Allocator::getAllocator().bufFree(this->m_data,
                                          (capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpSolverData

// @f4 0x1418f5a10
namespace ns_hknpGrid_hknpCsAtomJacRange_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f5a10)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpGrid_hknpCsAtomJacRange_dtor

// @f4 0x1418f5a70
namespace ns_hknpGrid_hknpCsContactJacRange_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f5a70)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpGrid_hknpCsContactJacRange_dtor

// @f4 0x1418f5c40
namespace ns_hknpCdPairStream_dtor {
struct hknpCdPairStream;
struct hkMemoryAllocator;

struct hknpCdPairStream
{
    uint8_t pad0[0x20];
    void* m_blocks_m_data; // +0x20
    int m_blocks_m_size; // +0x28
    int m_blocks_m_capacityAndFlags; // +0x2c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hknpCdPairStream_dtor(hknpCdPairStream* apArg1)
{
    int value = apArg1->m_blocks_m_capacityAndFlags;
    apArg1->m_blocks_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_blocks_m_data, (value & 0x3fffffff) * 8);
    }
    apArg1->m_blocks_m_data = 0;
    apArg1->m_blocks_m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hknpCdPairStream_dtor

// @f4 0x1418f5cb0
namespace ns_hknpCsAtomJacGrid_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f5cb0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpCsAtomJacGrid_dtor

// @f4 0x1418f5d10
namespace ns_hknpCsContactJacGrid_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f5d10)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpCsContactJacGrid_dtor

// @f4 0x1418f5f40  Havok/physics/physics/dynamics/solver/hknpSolverData.h:27
namespace ns_hknpSolverData_ThreadData_operator_delete {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint64_t unk00[0xb];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, unsigned int size);
};

void hknpSolverData_ThreadData_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)context->unk58;
        allocator->blockFree(p, 0x500);
    }
}
}   // namespace ns_hknpSolverData_ThreadData_operator_delete

// @f4 0x1418f5f80  Havok/physics/physics/dynamics/solver/hknpSolverData.h:130
namespace ns_hknpSingleThreadedSolverData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSingleThreadedSolverData_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x160));
  }
  return;
}
}   // namespace ns_hknpSingleThreadedSolverData_operator_delete

// @f4 0x1418f5fc0  Havok/physics/physics/dynamics/solver/hknpSolverData.h:55
namespace ns_hknpSolverData_operator_delete {
// src: PC_PDB_2019 0x1418f5fc0
// Returns a solver data block to the heap allocator owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index



class hknpSolverData
{
public:
    static void operator delete(void* p, unsigned __int64 size);
};

// The solver data block is 352 bytes (the recorded size of the class).
void hknpSolverData::operator delete(void* p, unsigned __int64)
{
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, 352);
}
}   // namespace ns_hknpSolverData_operator_delete

// @f4 0x1418f6090
namespace ns_hknpSolverData_ThreadData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_ThreadData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpSolverData_ThreadData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x500);
    }
    return self;
}
}   // namespace ns_hknpSolverData_ThreadData_scalar_deleting_dtor

// @f4 0x1418f60e0
namespace ns_hknpSingleThreadedSolverData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpSolverData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x160);
    }
    return self;
}
}   // namespace ns_hknpSingleThreadedSolverData_scalar_deleting_dtor

// @f4 0x1418f6130
namespace ns_hknpSolverData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpSolverData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x160);
    }
    return self;
}
}   // namespace ns_hknpSolverData_scalar_deleting_dtor

// @f4 0x1418f6180  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSolverData_ThreadData_clearAndDeallocate {
// src: PC_PDB_2019 0x1418f6180
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418f6180
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hknpSolverData::ThreadData>;
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_clearAndDeallocate

// @f4 0x1418f6210  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCsAtomJacRange_clearAndDeallocate {
class hknpCsAtomJacRange;

class hkMemoryAllocator
{
public:
    virtual void Slot0() = 0;
    virtual void blockAlloc() = 0;
    virtual void Slot2() = 0;
    virtual void bufAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpCsAtomJacRange>
{
public:
    hknpCsAtomJacRange* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418f6210
void hkArrayBase<hknpCsAtomJacRange>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    int capacityAndFlags = m_capacityAndFlags;
    m_size = 0;
    if (capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (capacityAndFlags & 0x3fffffff) * 64);
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_clearAndDeallocate

// @f4 0x1418f6270  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpSolverData {
// src: PC_PDB_2019 0x1418f6270

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_clearAndDeallocate_hknpSolverData

// @f4 0x1418f62c0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData

// @f4 0x1418f6390  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpSolverData_ThreadData_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpSolverData_ThreadData_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x500);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_reserve

// @f4 0x1418f63e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCsAtomJacRange_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f63e0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_reserve

// @f4 0x1418f6430  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCsContactJacRange_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpCsContactJacRange_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_reserve

// @f4 0x1418f65f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpCsAtomJacRange_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1418f65f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

// A constraint-solver Jacobian range (64 bytes): a linked block-stream range plus solver data.
class hknpConstraintSolverJacobianRange2 : public hkBlockStreamBase::LinkedRange
{
public:
    hknpConstraintSolverJacobianRange2() : m_solverId(1), unk3c(0) {}

    unsigned char m_solverId;
    unsigned char unk21;
    unsigned short unk22;
    unsigned int  unk24;
    uint64_t      unk28;
    uint64_t      unk30;
    unsigned int  unk38;
    unsigned int  unk3c;
};

class hknpCsAtomJacRange : public hknpConstraintSolverJacobianRange2
{
};

template void hkArrayBase<hknpCsAtomJacRange>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpCsAtomJacRange_setSize

// @f4 0x1418f6680  Havok/common/base/container/array/hkarray.inl:310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArrayBase_hknpCsContactJacRange_setSize {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


class hknpCsContactJacRange
{
public:
    hknpCsContactJacRange()
    {
        m_headerHi = 0;
        m_headerLo = 0;
        m_contactPtr = 0;
        m_activeFlag = 0;
        m_tempsRange_m_numElements = 0;
        m_solveStateInfo_totalBytes = 0;
        m_solveStateInfo_maxNumPoints = 0;
    }

    uint8_t pad00[0x0c];
    uint16_t m_headerLo;
    uint16_t m_headerHi;
    uint64_t m_contactPtr;
    uint8_t pad18[0x08];
    uint8_t m_activeFlag;
    uint8_t pad21[0x1b];
    uint32_t m_tempsRange_m_numElements;
    uint32_t m_solveStateInfo_totalBytes;
    uint32_t m_solveStateInfo_maxNumPoints;
    uint8_t pad48[0x08];
};

struct hknpCsContactJacRangeArray : public hkArrayBase<hknpCsContactJacRange>
{
    using hkArrayBase<hknpCsContactJacRange>::m_data;
    using hkArrayBase<hknpCsContactJacRange>::m_size;
    using hkArrayBase<hknpCsContactJacRange>::m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418f6680
void hkArrayBase_hknpCsContactJacRange_setSize(hkArrayBase<hknpCsContactJacRange>* self, hkMemoryAllocator& alloc, int n)
{
    hknpCsContactJacRangeArray* arr = static_cast<hknpCsContactJacRangeArray*>(self);
    const int capacity = static_cast<int>(arr->m_capacityAndFlags & 0x3FFFFFFF);
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, self, newSize, static_cast<int>(sizeof(hknpCsContactJacRange)));
    }

    int oldSize = arr->m_size;
    int count = n - oldSize;
    hknpCsContactJacRange* dst = arr->m_data + oldSize;
    for (int i = 0; i < count; ++i)
    {
        ::new (dst + i) hknpCsContactJacRange();
    }
    arr->m_size = n;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_setSize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f6720  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpSolverData_ThreadData_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1418f6720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpSolverData { struct ThreadData
{
    ~ThreadData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
};
}

template void hkArrayBase<hknpSolverData::ThreadData>::clear();
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_clear

// @f4 0x1418f67a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpSolverData {
// src: PC_PDB_2019 0x1418f67a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418f67a0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolverData::ThreadData, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverData

// @f4 0x1418f6830  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f6830)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418f6890  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCsContactJacRange_hknpSolverData {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f6890)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCsContactJacRange_hknpSolverData

// @f4 0x1418f6970  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2(uint64_t* head, void* p0, void* p1)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, p0, p1);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraint_fire_hknpSolverData_2

// @f4 0x1418f6be0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpCsAtomJacRange
{
    int m_a;
    int m_b;
    int m_c;
    int m_offsetC;
    unsigned __int64 m_offset10;
    unsigned char m_pad18[8];
    unsigned char m_offset20;
    unsigned char m_pad21[27];
    int m_offset3C;

    hknpCsAtomJacRange()
        : m_offsetC(0), m_offset10(0), m_offset20(1), m_offset3C(0)
    {
    }
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418f6be0
template <>
void hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hknpCsAtomJacRange));
    }
    int count = size - m_size;
    hknpCsAtomJacRange* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hknpCsAtomJacRange();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_setSize

// @f4 0x1418f6c70  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

// The first two initialized fields of hknpCsContactJacRange form a packed
// sub-record: a 32-bit range field followed by a 64-bit range field at +4.
#pragma pack(push, 4)
struct hknpCsJacRange
{
    int m_first;
    unsigned __int64 m_second;

    hknpCsJacRange() : m_first(0), m_second(0) {}
};
#pragma pack(pop)

struct hknpCsContactJacRange
{
    int m_a;
    int m_b;
    int m_c;
    hknpCsJacRange m_range;
    unsigned char m_pad18[8];
    unsigned char m_offset20;
    unsigned char m_pad21[27];
    int m_offset3C;
    int m_offset40;
    int m_offset44;
    unsigned char m_pad48[8];

    hknpCsContactJacRange()
        : m_offset20(0), m_offset3C(0), m_offset40(0), m_offset44(0)
    {
    }
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418f6c70
template <>
void hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hknpCsContactJacRange));
    }
    int count = size - m_size;
    hknpCsContactJacRange* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hknpCsContactJacRange();
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_setSize

// @f4 0x1418f6d10  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:29
namespace ns_hknpGrid_hknpCsAtomJacRange_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


hkResult hkArrayUtil_reserve(hkMemoryAllocator& arAlloc, void* apArray, int32_t aiCapacity, int32_t aiElemSize);

struct hknpCsAtomJacRange {
    void* pBlock;          // 0x00
    int32_t iCount;        // 0x08
    int32_t iTotal;        // 0x0c
    void* pBodyData;       // 0x10
    void* pBodyOther;      // 0x18
    uint8_t ucFlag;        // 0x20
    uint8_t ucPad21[0x1b]; // 0x21
    int32_t iLast;         // 0x3c

    hknpCsAtomJacRange()
        : iTotal(0), pBodyData(0), ucFlag(1), iLast(0) {}

    void Clear() {
        pBlock = 0;
        iTotal = 0;
        pBodyData = 0;
    }
};

template <class T>
inline void ConstructArray(T* apBase, int32_t aiCount) {
    for (int32_t i = 0; i < aiCount; ++i) {
        new (apBase + i) T();
    }
}

struct RangeArray {
    hknpCsAtomJacRange* pData;
    int32_t iSize;
    int32_t iCapacityAndFlags;

    void Reserve(int32_t aiMinCapacity) {
        int32_t iCap = iCapacityAndFlags & 0x3fffffff;
        if (iCap < aiMinCapacity) {
            int32_t iDouble = iCap * 2;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, aiMinCapacity < iDouble ? iDouble : aiMinCapacity, sizeof(hknpCsAtomJacRange));
        }
    }

    void SetSize(int32_t aiNewSize) {
        Reserve(aiNewSize);
        ConstructArray(pData + iSize, aiNewSize - iSize);
        iSize = aiNewSize;
    }
};

struct hknpGridRanges {
    RangeArray kEntries;

    void hknpGrid_hknpCsAtomJacRange_setSize(int32_t aiSize);
};

void hknpGridRanges::hknpGrid_hknpCsAtomJacRange_setSize(int32_t size) {
    kEntries.Reserve(size);
    ConstructArray(kEntries.pData + kEntries.iSize, size - kEntries.iSize);
    kEntries.iSize = size;
    for (int32_t i = 0; i < kEntries.iSize; ++i) {
        kEntries.pData[i].Clear();
    }
}
}   // namespace ns_hknpGrid_hknpCsAtomJacRange_setSize

// @f4 0x1418f6dd0  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:29
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpGrid_hknpCsContactJacRange_setSize {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setSize@?$hknpGrid@VhknpCsContactJacRange@@@@QEAAXH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Solver/hknpSolverData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hknpGrid;
template<class T0> class hkBlockStream;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	void setSize(int size);
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
		SolveStateInfo() throw() : totalBytes(0), maxNumPoints(0) {}
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
		Range() throw() : m_numElements(0) {}
	};
}
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		LinkedRange() throw() : m_next(0) {}
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	hknpCsJacRange() throw() : m_solverId(0) {}
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned int m_numElementsAndBytesUsed;
		int m_blockIndexInStream;
		hkBlockStreamBase::Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		hkBlockStreamBase::Stream* m_blockStream;
		unsigned char m_data[4064];
	};
}
void hknpGrid<hknpCsContactJacRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        hknpCsContactJacRange& e = m_entries[i];
        e.m_startBlock = 0;
        e.m_numElements = 0;
        e.m_next = 0;
    }
}
}   // namespace ns_hknpGrid_hknpCsContactJacRange_setSize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
