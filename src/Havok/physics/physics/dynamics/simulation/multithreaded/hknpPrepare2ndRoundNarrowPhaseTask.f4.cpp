// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpConstraint.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hkCommand.h"
#include "types/hkTaskGraph.h"
#include "types/hkTask.h"

// @f4 0x1418fc970  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.cpp:47
#pragma push_macro("HK_TIMER_CMD")
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_process {
extern unsigned long hkThreadNumber;   // hkThreadNumber thread-local slot
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_Et[];    // timer end command
extern const char str_lt[];    // timer end-of-list command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    struct AddValueCommand
    {
        const char* m_commandAndMonitor;
        float m_value;
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }
    __forceinline char* expandby(int size) { m_end += size; return m_end - size; }

    __forceinline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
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

    class __declspec(align(16)) Range
    {
    public:
        __forceinline Range() { m_numElements = 0; }

        __forceinline void setStartPoint(const Writer* __restrict writer);
        __forceinline void setStartPoint2(const Writer* __restrict writer);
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
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        Block* m_finalizedBlock;
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInThisBlock;
        int m_numElementsToReadInOtherBlocks;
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

__forceinline void hkBlockStreamBase::Range::setStartPoint2(const Writer* __restrict writer)
{
    Block* block = writer->m_currentBlock;
    const int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
    const hkUint16 byteLocation = hkUint16(writer->m_currentByteLocation);
    const hkUint16 blockNumElems = hkUint16(writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_numElements = numElements;
    m_startByteLocation = byteLocation;
    m_startBlockNumElements = blockNumElems;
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



typedef hkHandle<hkUint16, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class __declspec(align(16)) hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};


class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

class hknpWorld;
class hknpSimulationThreadContext;

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair>& pairs);
    static void appendBodyPairsToStream(hkThreadLocalBlockStreamAllocator* tlAllocator, const hkArrayBase<hknpBodyIdPair>& pairs, hkBlockStream<hknpBodyIdPair>* stream);
    void dispatchBodyPairs(const hknpWorld* world, hkThreadLocalBlockStreamAllocator* tlAllocator, const hkBlockStreamBase::Range& range, hkArray<hknpCollisionCacheRange>* cacheRanges);

    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
};

class hknpDeactivationManager
{
public:
    void markIslandsForActivationFromNewPairs(hkBlockStream<hknpBodyIdPair>::Reader* reader);
    bool isNewlyDeactivatedIslandScheduledForActivation();
    void activateMarkedIslands(bool b);
    void moveActivatedCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* cacheStream, hknpCollisionCacheStream* childCacheStream,
        hkBlockStream<hknpBodyIdPair>* newPairs, hkArray<hknpCollisionCacheRange>* cacheRanges);
    void sortIslandsMarkedForActivation();

    hkUint8 m_data0[0x58];
    hkArray<hknpIslandId> m_islandsMarkedForActivation;
    hkUint8 m_data1[0xb0 - 0x68];
    int m_numActivatedCaches;
};


class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraints;
    hkUint8 m_data0[0x20 - 0x10];
    int m_numConstraints;
};

class hknpThreadSafetyReadScope
{
public:
    __forceinline hknpThreadSafetyReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpThreadSafetyReadScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline int getNumConstraints()
    {
        hknpThreadSafetyReadScope scope(m_threadSafetyCheck);
        return m_constraintManager.m_numConstraints;
    }

    hkUint8 m_data0[0x120];
    hknpConstraintManager m_constraintManager;
    hkUint8 m_data1[0x1f0 - 0x120 - sizeof(hknpConstraintManager)];
    hknpCollisionCacheManager* m_collisionCacheManager;
    hkUint8 m_data2[0x498 - 0x1f8];
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_data3[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCommandGrid;
class __declspec(align(16)) hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_data0[0x270 - 0x8];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_data1[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
};


class hknpNarrowPhaseTask : public hkTask
{
public:
    struct NewPairSubTask
    {
        __forceinline NewPairSubTask() : m_p20(0), m_b30(false), m_i50(0), m_i54(0), m_p70(0) {}

        hknpCollisionCacheRange m_cacheRange;
        hkBlockStreamBase::Range m_r10;
        void* m_p20;
        hkUint64 m_u28;
        hkBool m_b30;
        hkUint8 m_pad31[0xf];
        hkBlockStreamBase::Range m_r40;
        int m_i50;
        int m_i54;
        hkUint64 m_u58;
        hkBlockStreamBase::Range m_r60;
        void* m_p70;
        hkUint64 m_u78;
    };

    hkUint8 m_data0[0xd8 - 0x10];
    hkArray<NewPairSubTask> m_newPairSubTasks;
    hkUint8 m_data1[0x122 - 0xe8];
    hkBool m_waitForCacheDeactivation;
};

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintStates
    {
        void sortReactivated(hknpWorld* world, const hknpConstraint* constraints, const hkArray<hknpIslandId>& islands);

        hkUint8 m_data0[0x10];
        __forceinline int getLastReactivated() const { return m_firstReactivated + m_numReactivated - 1; }
        int m_firstReactivated;
        int m_numReactivated;
    };

    class ConstraintGroups
    {
    public:
        void init(hknpWorld* world, const ConstraintStates& states, int first, int last, const hknpConstraint* constraints);
    };
};

class hknpPrepare2ndRoundNarrowPhaseTask : public hkTask
{
public:
    virtual void process();

    hknpSimulationContext& m_simulationContext;
    hkBlockStream<hknpBodyIdPair>& m_newBodyPairsStream;
    hknpConstraintAtomSolverSetup::ConstraintStates* m_constraintStates;
    hknpNarrowPhaseTask* m_2ndRoundNarrowPhaseTask;
    hkBlockStreamBase::LinkedRange m_commandRange;
    hknpConstraintAtomSolverSetup::ConstraintGroups* m_reactivatedConstraintGroups;
    bool m_runningInParallelWithFirstRound;
};

#define HK_TIMER_CMD(NAME) { if (timerStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); timerStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

struct hknpWorkerTimers
{
    __forceinline hknpWorkerTimers(hkMonitorStream& stream, int threadIdx) : m_stream(stream), m_threadIdx(threadIdx)
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand("TtPhysics");
            m_stream.timerCommand("TtCollide");
        }
    }
    __forceinline ~hknpWorkerTimers()
    {
        if (m_threadIdx > 0)
        {
            m_stream.timerCommand(str_Et);
            m_stream.timerCommand(str_Et);
        }
    }
    hkMonitorStream& m_stream;
    int m_threadIdx;
};

// src: PC_PDB_2019 0x1418fc970
void hknpPrepare2ndRoundNarrowPhaseTask::process()
{
    const int threadIdx = int(hkUlong(TlsGetValue(hkThreadNumber)));
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();

    hknpWorkerTimers workerTimers(timerStream, threadIdx);

    hknpSimulationThreadContext* threadContext = &m_simulationContext.m_threadContexts[threadIdx];
    hknpWorld* world = threadContext->m_world;
    hknpDeactivationManager* deactivationMgr = world->m_deactivationManager;

    if (world->m_deactivationEnabled && m_runningInParallelWithFirstRound)
    {
        hkBlockStream<hknpBodyIdPair>::Reader newPairsReader;
        newPairsReader.setToStartOfStream(&m_newBodyPairsStream);
        deactivationMgr->markIslandsForActivationFromNewPairs(&newPairsReader);
        if (deactivationMgr->isNewlyDeactivatedIslandScheduledForActivation())
        {
            m_2ndRoundNarrowPhaseTask->m_waitForCacheDeactivation = true;
            return;
        }
    }

    m_2ndRoundNarrowPhaseTask->m_waitForCacheDeactivation = false;

    if (timerStream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(timerStream.getEnd());
        h->m_commandAndMonitor = "LtPrepare2ndRoundNarrowPhase";
        h->m_nameOfFirstSplit = "StActivation";
        h->setTime();
        timerStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    hknpCollisionCacheManager* cdCacheMgr = world->m_collisionCacheManager;
    hkArray<hknpCollisionCacheRange> cacheRanges;
    cacheRanges.reserve(m_newBodyPairsStream.getTotalNumElems() + cdCacheMgr->m_newCacheStream.getTotalNumElems()
        + deactivationMgr->m_numActivatedCaches + cdCacheMgr->m_forcedNewBodyPairs.getSize());

    if (world->m_deactivationEnabled)
    {
        hkBlockStreamBase::LinkedRange& range = threadContext->m_currentGridEntryRange;
        range.setStartPoint2(&threadContext->m_commandWriter->m_writer);

        HK_TIMER_CMD("TtActivateIslands");
        deactivationMgr->activateMarkedIslands(false);
        deactivationMgr->moveActivatedCaches(*threadContext, &cdCacheMgr->m_newCacheStream, &cdCacheMgr->m_newChildCacheStream,
            &m_newBodyPairsStream, &cacheRanges);
        HK_TIMER_CMD(str_Et);

        range.setEndPoint(&threadContext->m_commandWriter->m_writer);
        m_commandRange = range;
        range.setStartPoint(&threadContext->m_commandWriter->m_writer);

        if (world->getNumConstraints() && world->m_deactivationManager->m_islandsMarkedForActivation.getSize())
        {
            HK_TIMER_CMD("TtPrepareConstraints");
            world->m_deactivationManager->sortIslandsMarkedForActivation();
            const hknpConstraint* constraints = world->m_constraintManager.m_constraints;
            m_constraintStates->sortReactivated(world, constraints, world->m_deactivationManager->m_islandsMarkedForActivation);
            m_reactivatedConstraintGroups->init(world, *m_constraintStates, m_constraintStates->m_firstReactivated,
                m_constraintStates->getLastReactivated(), constraints);
            HK_TIMER_CMD(str_Et);
        }
        world->m_deactivationManager->m_islandsMarkedForActivation.clear();
    }

    HK_TIMER_CMD("StCreateNewCollisionCaches");

    if (cdCacheMgr->m_forcedNewBodyPairs.getSize())
    {
        HK_TIMER_CMD("TtAppendForcedBodyPairs");
        hknpCollisionCacheManager::filterBodyPairs(world, cdCacheMgr->m_forcedNewBodyPairs);
        hknpCollisionCacheManager::appendBodyPairsToStream(threadContext->m_tempAllocator, cdCacheMgr->m_forcedNewBodyPairs, &m_newBodyPairsStream);
        cdCacheMgr->m_forcedNewBodyPairs.clear();
        HK_TIMER_CMD(str_Et);
    }

    const int numNewPairs = m_newBodyPairsStream.getTotalNumElems();
    if (numNewPairs > 0)
    {
        HK_TIMER_CMD("TtDispatchBodyPairs");
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "MiNumNewBodyPairs";
                h->m_value = float(numNewPairs);
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
        hkBlockStreamBase::Range newBodyPairsRange;
        newBodyPairsRange.setEntireStream(&m_newBodyPairsStream);
        cdCacheMgr->dispatchBodyPairs(world, threadContext->m_heapAllocator, newBodyPairsRange, &cacheRanges);
        HK_TIMER_CMD(str_Et);
    }

    m_newBodyPairsStream.clear(threadContext->m_tempAllocator);

    hkArray<hknpNarrowPhaseTask::NewPairSubTask>& subTasks = m_2ndRoundNarrowPhaseTask->m_newPairSubTasks;
    subTasks.reserve(cacheRanges.getSize());
    int i = 0;
    if (0 < cacheRanges.getSize())
    {
        hkLong off = 0;
        do {
            hkArrayUtil::constructWithCopy(&subTasks.expandByUnchecked(1)->m_cacheRange, 1, *(const hknpCollisionCacheRange*)((const char*)cacheRanges.begin() + off), hkTrait::TypeIsPod());
            i++; off += 16;
        } while (i < cacheRanges.getSize());
    }

    if (cdCacheMgr->m_newUserCacheStream.getTotalNumElems())
    {
        cdCacheMgr->m_newCacheStream.append(threadContext->m_heapAllocator, &cdCacheMgr->m_newUserCacheStream);
        cdCacheMgr->m_newChildCacheStream.append(threadContext->m_heapAllocator, &cdCacheMgr->m_newUserChildCacheStream);
        cdCacheMgr->m_newUserCacheStream.reset(threadContext->m_heapAllocator);
        cdCacheMgr->m_newUserChildCacheStream.reset(threadContext->m_heapAllocator);
    }

    HK_TIMER_CMD(str_lt);
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_process
#pragma pop_macro("HK_TIMER_CMD")
