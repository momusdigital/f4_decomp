// Functions of Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpSimulation.h"
#include "shared/hkBitFieldStorage.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpIdxRange.h"
#include "types/hknpCsJacGridSchedulerInfo.h"

// @f4 0x141775710  Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation.cpp:183
#pragma push_macro("HK_TIMER_CMD")
namespace ns_hknpSingleThreadedSimulation_collide {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_Et[];    // end-of-timer command

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

#define HK_TIMER_CMD(NAME) { hkMonitorStream& timerStream = hkMonitorStream::getInstance(); if (timerStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); timerStream.setEnd(reinterpret_cast<char*>(h + 1)); } }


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
        Block* m_finalizedBlock;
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

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

class hknpCollisionCacheRange;
class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair>& pairs);
    static void appendBodyPairsToStream(hkThreadLocalBlockStreamAllocator* allocator, const hkArrayBase<hknpBodyIdPair>& pairs,
        hkBlockStream<hknpBodyIdPair>* stream);
    void dispatchBodyPairs(const hknpWorld* world, hkThreadLocalBlockStreamAllocator* allocator,
        const hkBlockStreamBase::Range& pairs, hkArray<hknpCollisionCacheRange>* rangesOut);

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

class hknpCollisionCacheSorter
{
public:
    static void sortCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* cacheStream,
        hknpCollisionCacheStream* childCacheStream, hknpGrid<hkBlockStreamBase::Range>* cacheGrid,
        hknpGrid<hkBlockStreamBase::Range>* childCacheGrid);
};

class hknpDeactivationManager
{
public:
    void markIslandsForActivationFromNewPairs(hkBlockStream<hknpBodyIdPair>::Reader* newPairReader);
    void activateMarkedIslands(bool addCaches);
    void moveActivatedCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* cacheStream,
        hknpCollisionCacheStream* childCacheStream, hkBlockStream<hknpBodyIdPair>* newPairsStream,
        hkArray<hknpCollisionCacheRange>* rangesOut);
};


class hknpBodyManager
{
public:
    void prefetchActiveBodies();
    void updatePreviousAabbsOfActiveBodies();

    __forceinline hknpBody* accessBodyBuffer() { return m_bodies; }

    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0x28 - 0x18];
    hknpMotion* m_motions;
};

class hknpBroadPhase : public hkReferencedObject
{
public:
    virtual void markDirtyBodies(hknpBody* bodies, void* unused) = 0;
    virtual void virtualFunction5();
    virtual void virtualFunction6();
    virtual void virtualFunction7();
    virtual void virtualFunction8();
    virtual void findNewPairs(const hknpSimulationThreadContext& tl, hknpBody* bodies, hknpMotion* motions,
        hkBlockStream<hknpBodyIdPair>::Writer* newPairWriter) = 0;
};


class hknpWorld
{
public:
    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0x178 - 0x10 - sizeof(hknpBodyManager)];
    hknpBroadPhase* m_broadPhase;
    hkUint8 m_worldData2[0x1f0 - 0x180];
    hknpCollisionCacheManager* m_collisionCacheManager;
    hkUint8 m_worldData3[0x498 - 0x1f8];
    hkBool m_deactivationEnabled;
    hkUint8 m_worldData4[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_worldData5[0x690 - 0x4a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext
{
public:
    __forceinline void addCacheRange(const hkBlockStreamBase::LinkedRange& range) const
    {
        hkBlockStreamBase::Writer& writer = m_cacheRangeWriter->m_writer;
        if (!range.isEmpty())
        {
            hkBlockStreamBase::LinkedRange& head = m_cacheRangeGrid->m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hkBlockStreamBase::LinkedRange* entry = static_cast<hkBlockStreamBase::LinkedRange*>(writer.reserve(sizeof(hkBlockStreamBase::LinkedRange)));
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
                writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
            }
        }
    }

    __forceinline void beginCacheRange()
    {
        m_cacheRange.setStartPoint(&m_cacheRangeWriter->m_writer);
    }

    __forceinline void endCacheRange()
    {
        m_cacheRange.setEndPoint(&m_cacheRangeWriter->m_writer);
        addCacheRange(m_cacheRange);
    }

    hknpWorld* m_world;
    hkUint8 m_threadData0[0x270 - 0x8];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_cacheRangeWriter;
    hknpGrid<hkBlockStreamBase::LinkedRange>* m_cacheRangeGrid;
    hkBlockStreamBase::LinkedRange m_cacheRange;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
};

class hknpCsContactJacRange;
class hknpCdPairStream;

class hknpCsContactJacGrid
{
public:
    hkArray<hkBlockStreamBase::Range> m_entries;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hkBlockStream<hkUint8> m_solverTempsStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
    };

    hkUint64 m_solverDataFlags;
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsContactJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};

class hknpSingleThreadedSolverData : public hknpSolverData
{
public:
    __forceinline void* operator new(hk_size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(numBytes)); }
    __forceinline void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpSingleThreadedSolverData)); }

    hknpSingleThreadedSolverData(const hknpSimulationThreadContext& tl, hkThreadLocalBlockStreamAllocator* heapAllocator,
        hkThreadLocalBlockStreamAllocator* tempAllocator);
};

void hknpSingleThreadedSimulation_collideInternal(const hknpSimulationThreadContext& tl, hknpCollisionCacheManager* cacheManager,
    hkBlockStream<hkUint8>* solverTempsStream, hkBlockStream<hkUint8>* jacMovingStream, hkBlockStream<hkUint8>* jacFixedStream,
    hkBlockStreamBase::Range* jacMovingRanges, hkBlockStreamBase::Range* jacFixedRanges);


class hknpSingleThreadedSimulation : public hknpSimulation
{
public:
    virtual void collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut);
};

// src: PC_PDB_2019 0x141775710
void hknpSingleThreadedSimulation::collide(hknpSimulationContext& simulationContext, hknpSolverData*& solverDataOut)
{
    hknpSimulationThreadContext* tl = simulationContext.getThreadContext();
    hknpWorld* world = tl->m_world;
    tl->beginCacheRange();

    HK_TIMER_CMD("TtBroadPhase");
    {
        hkBlockStream<hknpBodyIdPair> newPairsStream;
        newPairsStream.initBlockStream(tl->m_tempAllocator);

        world->m_bodyManager.prefetchActiveBodies();
        world->m_broadPhase->markDirtyBodies(world->m_bodyManager.accessBodyBuffer(), 0);

        {
            hkBlockStream<hknpBodyIdPair>::Writer pairWriter;
            pairWriter.setToEndOfStream(tl->m_tempAllocator, &newPairsStream);
            world->m_broadPhase->findNewPairs(*tl, world->m_bodyManager.accessBodyBuffer(), world->m_bodyManager.m_motions, &pairWriter);
            pairWriter.finalize();
        }

        world->m_bodyManager.updatePreviousAabbsOfActiveBodies();

        hknpCollisionCacheManager* cacheManager = world->m_collisionCacheManager;
        if (world->m_deactivationEnabled)
        {
            HK_TIMER_CMD("StActivateIslands");
            hknpDeactivationManager* deactivationManager = world->m_deactivationManager;
            {
                hkBlockStream<hknpBodyIdPair>::Reader newPairReader;
                newPairReader.setToStartOfStream(&newPairsStream);
                deactivationManager->markIslandsForActivationFromNewPairs(&newPairReader);
            }
            deactivationManager->activateMarkedIslands(true);
            deactivationManager->moveActivatedCaches(*tl, &cacheManager->m_newCacheStream, &cacheManager->m_newChildCacheStream, &newPairsStream, 0);
        }

        HK_TIMER_CMD("StAppendNewBodyPairs");
        if (cacheManager->m_forcedNewBodyPairs.getSize())
        {
            hknpCollisionCacheManager::filterBodyPairs(world, cacheManager->m_forcedNewBodyPairs);
            hknpCollisionCacheManager::appendBodyPairsToStream(tl->m_tempAllocator, cacheManager->m_forcedNewBodyPairs, &newPairsStream);
            cacheManager->m_forcedNewBodyPairs.clear();
        }

        hkBlockStreamBase::Range newPairsRange;
        newPairsRange.setEntireStream(&newPairsStream);
        cacheManager->dispatchBodyPairs(tl->m_world, tl->m_heapAllocator, newPairsRange, 0);
        newPairsStream.clear(tl->m_tempAllocator);
    }

    hknpSolverData* solverData = new hknpSingleThreadedSolverData(*tl, tl->m_jacobianAllocator, tl->m_tempAllocator);
    hknpSolverData::ThreadData& threadData = solverData->m_threadData[0];

    HK_TIMER_CMD("StNarrowPhase");
    hknpCollisionCacheManager* cacheManager = world->m_collisionCacheManager;
    if (!cacheManager->m_newUserCacheStream.isEmpty())
    {
        cacheManager->m_newCacheStream.append(tl->m_heapAllocator, &cacheManager->m_newUserCacheStream);
        cacheManager->m_newChildCacheStream.append(tl->m_heapAllocator, &cacheManager->m_newUserChildCacheStream);
        cacheManager->m_newUserCacheStream.reset(tl->m_heapAllocator);
        cacheManager->m_newUserChildCacheStream.reset(tl->m_heapAllocator);
    }

    if (!cacheManager->m_newCacheStream.isEmpty())
    {
        HK_TIMER_CMD("TtSortNewCaches");
        hknpCollisionCacheSorter::sortCaches(*tl, &cacheManager->m_newCacheStream, &cacheManager->m_newChildCacheStream, 0, 0);
        HK_TIMER_CMD(str_Et);
    }

    hknpSingleThreadedSimulation_collideInternal(*tl, cacheManager, &threadData.m_solverTempsStream, &threadData.m_jacMovingStream, &threadData.m_jacFixedStream,
        solverData->m_jacMovingGrid.m_entries.begin(), solverData->m_jacFixedGrid.m_entries.begin());

    world->m_threadSafetyCheck.acquireReadAccess();
    world->m_threadSafetyCheck.releaseReadAccess();

    HK_TIMER_CMD(str_Et);

    tl->endCacheRange();
    tl->beginCacheRange();
    solverDataOut = solverData;
}
}   // namespace ns_hknpSingleThreadedSimulation_collide
#pragma pop_macro("HK_TIMER_CMD")

// @f4 0x141775d00  Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation.cpp:306
#pragma push_macro("HK_TIMER_CMD")
#pragma push_macro("HK_TIMER_STREAM_CMD")
#pragma push_macro("HK_TIMER_STREAM_LIST")
namespace ns_hknpSingleThreadedSimulation_solve {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream thread-local slot
extern const char str_lt[];    // end-of-list timer command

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

    static __forceinline hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

#define HK_TIMER_STREAM_CMD(STREAM, NAME) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_STREAM_LIST(STREAM, NAME, SPLIT) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = NAME; h->m_nameOfFirstSplit = SPLIT; h->setTime(); STREAM.setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_CMD(NAME) { hkMonitorStream& stream = hkMonitorStream::getInstance(); HK_TIMER_STREAM_CMD(stream, NAME); }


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

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

class hknpCollisionCacheRange;
class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};



class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hkIntSpaceUtil;
class hknpCsContactJac;

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
};

class hknpCdPairStream : public hkBlockStream<hkUint64>
{
};

class hknpCdPairWriter : public hkBlockStream<hkUint64>::Writer
{
};

class hknpCsAtomJacWriter : public hkBlockStream<hkUint32>::Writer
{
};

class hknpCsUint8Writer : public hkBlockStream<hkUint8>::Writer
{
};

class __declspec(align(16)) hknpCsAtomJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsAtomJacRange() { m_next = 0; m_isFirst = true; }

    __declspec(align(16)) hkBool m_isFirst;
    __declspec(align(16)) hkBlockStreamBase::Range m_temps;
};

class hknpCsAtomJacGrid
{
public:
    hkArray<hknpCsAtomJacRange> m_entries;
};

class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<hkUint8> m_jacMovingStream;
        hkBlockStream<hkUint8> m_jacFixedStream;
        hkBlockStream<hkUint32> m_constraintSchemaStream;
        hkBlockStream<hkUint8> m_solverTempsStream;
    };

    hkUint64 m_solverDataFlags;
    hkUint8 m_jacMovingGrid[0x10];
    hkUint8 m_jacFixedGrid[0x10];
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<hkUint8> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext* m_simulationContext;
};


template <typename Storage>
class hkBitFieldBase
{
public:
    void setSizeAndFill(int bitStart, int numBits, int fillValue);

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;
};

class hknpDeactivationStepInfo
{
public:
    __forceinline void* operator new(hk_size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(numBytes)); }
    __forceinline void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivationStepInfo)); }

    hknpDeactivationStepInfo(int numMotions, int numThreads);
    ~hknpDeactivationStepInfo();
    void addAllBodyLinksSt(const hknpWorld& world, const hkPointerMap<hkUint64, int>& links);
    hknpDeactivationThreadData& getThreadData(int threadIndex);
    void addActiveBodyPairsBegin();
    void addActiveBodyPairs(const hknpCdPairStream& pairStream);
    void addActiveBodyPairsEnd();
    void createDeactivatedIslands(const hknpSimulationThreadContext& tl, const hknpWorld& world, const hkBitField& okToDeactivate,
        hknpGrid<hknpIdxRange>* solverIdRanges, bool deactivateAll);

    hkUint8 m_stepData[0x1a0];
};

class hknpDeactivationManager
{
public:
    void clearAndTrackIslandForDeactivatingCaches();
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveCacheStream,
        hknpCollisionCacheStream* inactiveChildCacheStream, bool force);

    hkUint8 m_deactivationData[0x38];
    hkPointerMap<hkUint64, int> m_constraintLinks;
};

class hknpBodyManager
{
public:
    const hkArray<hknpBodyId>& getActiveBodies();
    void resetPreviousAabbsAndFlagsOfStaticBodies();

    hkUint8 m_bodyManagerData0[0x10];
    hknpBody* m_bodies;
    hkUint8 m_bodyManagerData1[0xc8 - 0x18];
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

struct hknpWriteAccess
{
    __forceinline hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpConstraintAtomSolver
{
public:
    void setupConstraints(hknpSimulationThreadContext* tl, hknpCsAtomJacWriter& schemaWriter, hknpCsUint8Writer& solverTempsWriter,
        hknpCdPairWriter* activePairWriter);
};

class hknpBodyQualityLibrary
{
public:
    __forceinline const hknpBodyQuality* getBuffer() const { return reinterpret_cast<const hknpBodyQuality*>(m_qualities); }

    hkUint8 m_header[0x20];
    hkUint8 m_qualities[1];
};

class hknpWorld
{
public:
    __forceinline int isDeactivationEnabled()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_deactivationEnabled ? 1 : 0;
    }

    __forceinline int getNumConstraints()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_numConstraints;
    }

    __forceinline const hknpBodyQualityLibrary* getBodyQualityLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_qualityLibrary;
    }

    __forceinline const hkArray<hknpBodyId>& getActiveBodies()
    {
        hknpWriteAccess access(m_threadSafetyCheck);
        return m_bodyManager.getActiveBodies();
    }

    hkUint8 m_worldData0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_worldData1[0xe0 - 0xd8];
    hknpMotion* m_motions;
    hkUint8 m_worldData2[0x108 - 0xe8];
    hkArray<hknpMotionId>* m_activeMotions;
    hkUint8 m_worldData3[0x140 - 0x110];
    int m_numConstraints;
    hkUint8 m_worldData4[0x180 - 0x144];
    hkUint8 m_intSpaceUtil[0x1f0 - 0x180];
    hknpCollisionCacheManager* m_collisionCacheManager;
    hkUint8 m_worldData5[0x320 - 0x1f8];
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hkUint8 m_worldData6[0x330 - 0x328];
    hknpSolverInfo m_solverInfo;
    hkUint8 m_worldData7[0x478 - 0x330 - sizeof(hknpSolverInfo)];
    hkArray<hknpSolverVelocity*> m_solverVelocities;
    hkArray<hknpSolverSumVelocity*> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hkUint8 m_worldData8[7];
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_worldData9[0x5d8 - 0x4a8];
    hknpBodyQualityLibrary* m_qualityLibrary;
    hkUint8 m_worldData10[0x690 - 0x5e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext
{
public:
    __forceinline void addCacheRange(const hkBlockStreamBase::LinkedRange& range) const
    {
        hkBlockStreamBase::Writer& writer = m_cacheRangeWriter->m_writer;
        if (!range.isEmpty())
        {
            hkBlockStreamBase::LinkedRange& head = m_cacheRangeGrid->m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hkBlockStreamBase::LinkedRange* entry = static_cast<hkBlockStreamBase::LinkedRange*>(writer.reserve(sizeof(hkBlockStreamBase::LinkedRange)));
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
                writer.advance(sizeof(hkBlockStreamBase::LinkedRange));
            }
        }
    }

    __forceinline void beginCacheRange()
    {
        m_cacheRange.setStartPoint(&m_cacheRangeWriter->m_writer);
    }

    __forceinline void endCacheRange()
    {
        m_cacheRange.setEndPoint(&m_cacheRangeWriter->m_writer);
        addCacheRange(m_cacheRange);
    }

    hknpWorld* m_world;
    hkUint8 m_threadData0[0x240 - 0x8];
    hknpDeactivationThreadData* m_deactivationData;
    hkUint8 m_threadData1[0x270 - 0x248];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    hkUint8 m_threadData2[0x3a0 - 0x288];
    hkBlockStreamCommandWriter* m_cacheRangeWriter;
    hknpGrid<hkBlockStreamBase::LinkedRange>* m_cacheRangeGrid;
    hkBlockStreamBase::LinkedRange m_cacheRange;
};

class hknpSimulationContext
{
public:
    hknpSimulationThreadContext* getThreadContext();
};

class hknpMotionUtil
{
public:
    static void buildSolverVelocities(hknpSimulationThreadContext* tl, hknpWorld* world, const hkArray<hknpMotionId>& motionIds,
        hkArray<hknpSolverVelocity>& solverVelocities, hkArray<hknpSolverSumVelocity>& solverSumVelocities);
    static void updateAllBodies(const hknpSimulationThreadContext* tl, const hknpBodyId* bodyIds, int numBodyIds,
        hknpBody* __restrict bodies, hknpMotion* __restrict motions, const hknpBodyQuality* __restrict qualities,
        const hknpSolverInfo& solverInfo, const hkIntSpaceUtil& intSpaceUtil);
};

class hknpCsAbstractJacGrid
{
public:
    __forceinline hknpCsAbstractJacGrid() : m_numEntries(0) {}

    int m_type;
    int m_numEntries;
    void* m_entries;
};


class hknpSolverUtil
{
public:
    static void initSolverJacGrids(hknpSolverData* solverData, hknpCsAbstractJacGrid* jacGrids, hknpCsJacGridSchedulerInfo* jacGridInfos);
    static void solveSt(hknpSimulationContext& simulationContext, hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, hknpSolverVelocity* __restrict solverVelocities, hknpSolverSumVelocity* __restrict solverSumVelocities,
        int numSolverVelocities, hkBlockStream<hkUint8>* __restrict solverTempsStream, hkBlockStream<hkUint8>* __restrict contactSolverTempsStream);
};


class hknpSingleThreadedSimulation : public hknpSimulation
{
public:
    virtual void solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData);
};

// src: PC_PDB_2019 0x141775d00
void hknpSingleThreadedSimulation::solve(hknpSimulationContext& simulationContext, hknpSolverData* solverData)
{
    hknpSimulationThreadContext* tl = simulationContext.getThreadContext();
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    hknpWorld* world = tl->m_world;
    hknpSolverData::ThreadData* threadData = solverData->m_threadData.begin();
    hknpDeactivationStepInfo* deactivationStepInfo = 0;

    HK_TIMER_STREAM_LIST(timerStream, "LtPreSolve", "StSetupDeactivation");
    world->m_deactivationManager->clearAndTrackIslandForDeactivatingCaches();

    if (world->isDeactivationEnabled())
    {
        const int numMotions = world->m_activeMotions->getSize();
        deactivationStepInfo = new hknpDeactivationStepInfo(numMotions, 1);
        deactivationStepInfo->addAllBodyLinksSt(*world, world->m_deactivationManager->m_constraintLinks);
        deactivationStepInfo->getThreadData(0).m_solverVelOkToDeactivate.setSizeAndFill(0, HK_NEXT_MULTIPLE_OF(4, numMotions) + 4, 0);
        tl->m_deactivationData = &deactivationStepInfo->getThreadData(0);
    }

    HK_TIMER_STREAM_CMD(timerStream, "StSetupConstraints");
    if (world->getNumConstraints())
    {
        const bool useActivePairs = world->isDeactivationEnabled() != 0;

        hknpCsAtomJacWriter schemaWriter;
        schemaWriter.setToEndOfStream(tl->m_tempAllocator, &threadData->m_constraintSchemaStream);
        hknpCsUint8Writer solverTempsWriter;
        solverTempsWriter.setToEndOfStream(tl->m_tempAllocator, &threadData->m_solverTempsStream);
        hknpCdPairWriter activePairWriter;
        if (useActivePairs)
        {
            activePairWriter.setToEndOfStream(tl->m_tempAllocator, &threadData->m_activePairStream);
        }

        hknpCsAtomJacRange range;
        range.setStartPoint(&schemaWriter);
        range.m_temps.setStartPoint(&solverTempsWriter);

        world->m_constraintAtomSolver->setupConstraints(tl, schemaWriter, solverTempsWriter, useActivePairs ? &activePairWriter : 0);

        range.setEndPoint(&schemaWriter);
        range.m_temps.setEndPoint(&solverTempsWriter);

        if (!range.isEmpty())
        {
            hknpCsAtomJacRange& head = solverData->m_jacConstraintsGrid.m_entries[0];
            if (head.isEmpty())
            {
                head = range;
            }
            else
            {
                hknpCsAtomJacRange* entry = static_cast<hknpCsAtomJacRange*>(schemaWriter.reserve(sizeof(hknpCsAtomJacRange)));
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
                schemaWriter.advance(sizeof(hknpCsAtomJacRange));
            }
        }

        if (useActivePairs)
        {
            activePairWriter.finalize();
        }
        solverTempsWriter.finalize();
        schemaWriter.finalize();
    }
    HK_TIMER_STREAM_CMD(timerStream, str_lt);

    tl->beginCacheRange();

    HK_TIMER_STREAM_LIST(timerStream, "LtPreSolve", "StPrepareMotions");
    hknpMotionUtil::buildSolverVelocities(tl, world, *world->m_activeMotions,
        reinterpret_cast<hkArray<hknpSolverVelocity>&>(world->m_solverVelocities),
        reinterpret_cast<hkArray<hknpSolverSumVelocity>&>(world->m_solverSumVelocities));
    HK_TIMER_STREAM_CMD(timerStream, str_lt);

    {
        hknpCsAbstractJacGrid jacGrids[3];
        hknpCsJacGridSchedulerInfo jacGridInfos[3];
        hknpSolverUtil::initSolverJacGrids(solverData, jacGrids, jacGridInfos);
        hknpSolverUtil::solveSt(simulationContext, *tl, jacGridInfos, jacGrids,
            reinterpret_cast<hknpSolverVelocity*>(world->m_solverVelocities.begin()),
            reinterpret_cast<hknpSolverSumVelocity*>(world->m_solverSumVelocities.begin()),
            world->m_solverVelocities.getSize(), &threadData->m_solverTempsStream, &solverData->m_contactSolverTempsStream);
    }

    HK_TIMER_STREAM_LIST(timerStream, "LtPostSolve", "StUpdateBodies");
    world->m_threadSafetyCheck.acquireWriteAccess();
    hknpBodyManager& bodyManager = world->m_bodyManager;
    const hkArray<hknpBodyId>& activeBodies = bodyManager.getActiveBodies();
    world->m_threadSafetyCheck.releaseWriteAccess();
    {
        const int numActiveBodies = activeBodies.getSize();
        hknpMotion* motions = world->m_motions;
        const hknpBodyQuality* qualities = world->getBodyQualityLibrary()->getBuffer();
        hknpMotionUtil::updateAllBodies(tl, activeBodies.begin(), HK_NEXT_MULTIPLE_OF(4, numActiveBodies),
            bodyManager.m_bodies, motions, qualities, world->m_solverInfo,
            *reinterpret_cast<const hkIntSpaceUtil*>(world->m_intSpaceUtil));
    }
    bodyManager.resetPreviousAabbsAndFlagsOfStaticBodies();

    if (world->m_deactivationEnabled)
    {
        HK_TIMER_CMD("StGarbageCollectInactive");
        world->m_deactivationManager->garbageCollectInactiveCaches(*tl, &world->m_collisionCacheManager->m_inactiveCacheStream,
            &world->m_collisionCacheManager->m_inactiveChildCacheStream, false);
    }
    HK_TIMER_STREAM_CMD(timerStream, str_lt);

    if (world->isDeactivationEnabled())
    {
        HK_TIMER_STREAM_LIST(timerStream, "LtPostSolve", "StUnionFind");
        deactivationStepInfo->addActiveBodyPairsBegin();
        deactivationStepInfo->addActiveBodyPairs(threadData->m_activePairStream);
        deactivationStepInfo->addActiveBodyPairsEnd();
        HK_TIMER_STREAM_CMD(timerStream, "StFindIsland");
        deactivationStepInfo->createDeactivatedIslands(*tl, *world, tl->m_deactivationData->m_solverVelOkToDeactivate, 0, false);
        delete deactivationStepInfo;
        HK_TIMER_STREAM_CMD(timerStream, str_lt);
    }

    tl->endCacheRange();
    tl->beginCacheRange();
    tl->m_tempAllocator->clear();
}
}   // namespace ns_hknpSingleThreadedSimulation_solve
#pragma pop_macro("HK_TIMER_CMD")
#pragma pop_macro("HK_TIMER_STREAM_CMD")
#pragma pop_macro("HK_TIMER_STREAM_LIST")

// @f4 0x141776590  Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation.cpp:36
namespace ns_hknpSingleThreadedSimulation_collideInternal {

class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint16 m_numElements;
    };

    class Stream;
    class Writer;
    class Consumer;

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

        __forceinline void clearAndAppend(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream)
        {
            clear(tlAllocator);
            append(tlAllocator, inStream);
        }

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
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
            {
                return m_currentBlock + BLOCK_HEADER_SIZE + m_currentByteLocation;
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

    class Consumer
    {
    public:
        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream, Stream* consumedStream = 0);

        hkUint8 m_consumerData[0x30];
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

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

class hknpCollisionCacheRange;
class hknpWorld;
class hknpSimulationThreadContext;
class hknpSimulationContext;

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

class hknpCollisionCacheManager
{
public:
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

class hknpModifierSharedData
{
public:
    hkUint8 m_sharedData[0x70];
};

class __declspec(align(16)) hknpInternalCollideSharedData : public hknpModifierSharedData
{
public:
    hknpInternalCollideSharedData(hknpWorld* world);
};

class hknpDeactivatedIsland;

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
        hknpCollisionCacheStream& cacheStream, hknpCollisionCacheStream& childCacheStream,
        hknpDeactivatedIsland** islands, int numIslands,
        hknpCollisionCacheStream& inactiveCacheStream, hknpCollisionCacheStream& inactiveChildCacheStream);
};

class hknpDeactivationManager
{
public:
    hkUint8 m_deactivationData[0x68];
    hkArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
};

class hknpWorld
{
public:
    hkUint8 m_worldData0[0x4a0];
    hknpDeactivationManager* m_deactivationManager;
};

struct hknpCsContactJacInjector;
class hknpCsContactJac;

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

class __declspec(align(16)) hknpCsContactJacRange : public hkBlockStreamBase::Range
{
public:
    hkUint8 m_rangeData[0x40 - sizeof(hkBlockStreamBase::Range)];
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

class hknpConstraintSolver
{
public:
    virtual ~hknpConstraintSolver();
    virtual void virtualFunction1();
    virtual void virtualFunction2();
    virtual void virtualFunction3();
    virtual void virtualFunction4();
    virtual void virtualFunction5();
    virtual void virtualFunction6();
    virtual void virtualFunction7();
    virtual void virtualFunction8();
    virtual void setupInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numWriters) = 0;
    virtual void finalizeInjectors(hknpCsContactJacInjector** injectors, int numInjectors) = 0;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifierData[0x568];
    hknpConstraintSolver* m_contactSolver;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint8 m_threadData0[0x30 - 0x8];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_threadData1[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    hkThreadLocalBlockStreamAllocator* m_jacobianAllocator;
    mutable hknpCsContactJacInjector* m_jacInjectors[3];
};

class hknpCdPairStream : public hkBlockStream<hkUint64>
{
};

class hknpCdPairWriter : public hkBlockStream<hkUint64>::Writer
{
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer
{
};

class hknpCollideTimers
{
public:
    hkUint8 m_timers[0x420];
};

class hknpCollidePipeline
{
public:
    static void mergeAndCollide2Streams(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
        int cellIndex, hknpCollisionCacheConsumer& cacheConsumer, hknpCollisionCacheStream& childCacheStream,
        hknpCollisionCacheStream* childCacheStreamB, hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* childCacheStream2, hknpCollisionCacheStream* childCacheStream2B,
        hknpCollisionCacheWriter& cacheWriter, hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter, hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter, hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter, hknpCsContactJacInjector* __restrict movingJacInjector,
        hknpCsContactJacInjector* __restrict fixedJacInjector, hknpCsContactJacInjector* __restrict crossGridJacInjector,
        hknpCollideTimers* __restrict timers);
};

// src: PC_PDB_2019 0x141776590
void hknpSingleThreadedSimulation_collideInternal(const hknpSimulationThreadContext& threadContext, hknpCollisionCacheManager* cacheManager,
    hknpCdPairStream* activePairStreamOut, hkBlockStream<unsigned char>* movingJacStreamOut, hkBlockStream<unsigned char>* fixedJacStreamOut,
    hknpCsContactJacRange* movingJacRangeOut, hknpCsContactJacRange* fixedJacRangeOut)
{
    if (cacheManager->m_cacheStream.isEmpty() && cacheManager->m_newCacheStream.isEmpty())
    {
        return;
    }

    hknpWorld* world = threadContext.m_world;

    hknpCdPairWriter activePairWriter;
    activePairWriter.setToEndOfStream(threadContext.m_tempAllocator, activePairStreamOut);

    hknpCollisionCacheStream updateCacheStream;
    updateCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheWriter cacheWriter;
    cacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &updateCacheStream);

    hknpCollisionCacheStream updatedChildCacheStream;
    updatedChildCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheStream inactiveCacheStream;
    inactiveCacheStream.initBlockStream(threadContext.m_heapAllocator);
    hknpCollisionCacheStream inactiveChildCacheStream;
    inactiveChildCacheStream.initBlockStream(threadContext.m_heapAllocator);

    hknpInternalCollideSharedData collideSharedData(world);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToStartOfStream(threadContext.m_heapAllocator, &cacheManager->m_cacheStream);
    hknpCollisionCacheConsumer cacheConsumer2;
    cacheConsumer2.setToStartOfStream(threadContext.m_heapAllocator, &cacheManager->m_newCacheStream);

    hknpCsContactJacWriter jacMovingWriter;
    jacMovingWriter.setToEndOfStream(threadContext.m_jacobianAllocator, movingJacStreamOut);
    hknpCsContactJacWriter fixedJacWriter;
    fixedJacWriter.setToEndOfStream(threadContext.m_jacobianAllocator, fixedJacStreamOut);

    hknpCsContactJacWriter* writers[] = { &jacMovingWriter, &fixedJacWriter };
    threadContext.m_modifierManager->m_contactSolver->setupInjectors(threadContext.m_jacInjectors, writers, 2);

    hknpCollisionCacheWriter inactiveCacheWriter;
    inactiveCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &inactiveCacheStream);
    hknpCollisionCacheWriter inactiveChildCacheWriter;
    inactiveChildCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &inactiveChildCacheStream);
    hknpCollisionCacheWriter childCacheWriter;
    childCacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &updatedChildCacheStream);

    movingJacRangeOut->setStartPoint(&jacMovingWriter);
    jacMovingWriter.m_solveStateInfo.clear();
    fixedJacRangeOut->setStartPoint(&fixedJacWriter);
    fixedJacWriter.m_solveStateInfo.clear();

    hknpCollideTimers collideTimers;
    hknpCollidePipeline::mergeAndCollide2Streams(threadContext, collideSharedData, 0, cacheConsumer,
        cacheManager->m_childCacheStream, 0, &cacheConsumer2, &cacheManager->m_newChildCacheStream, 0,
        cacheWriter, childCacheWriter, &inactiveCacheWriter, &inactiveChildCacheWriter, 0, 0,
        activePairWriter, threadContext.m_jacInjectors[0], threadContext.m_jacInjectors[1], 0, &collideTimers);

    threadContext.m_modifierManager->m_contactSolver->finalizeInjectors(threadContext.m_jacInjectors, 2);

    childCacheWriter.finalize();
    inactiveCacheWriter.finalize();
    inactiveChildCacheWriter.finalize();

    movingJacRangeOut->setEndPoint(&jacMovingWriter);
    movingJacRangeOut->m_solveStateInfo = jacMovingWriter.m_solveStateInfo;
    fixedJacRangeOut->setEndPoint(&fixedJacWriter);
    fixedJacRangeOut->m_solveStateInfo = fixedJacWriter.m_solveStateInfo;

    jacMovingWriter.finalize();
    fixedJacWriter.finalize();
    cacheWriter.finalize();
    activePairWriter.finalize();

    cacheManager->m_childCacheStream.clearAndAppend(threadContext.m_heapAllocator, &updatedChildCacheStream);
    updatedChildCacheStream.clear(threadContext.m_heapAllocator);
    cacheManager->m_cacheStream.clearAndAppend(threadContext.m_heapAllocator, &updateCacheStream);
    updateCacheStream.clear(threadContext.m_heapAllocator);

    cacheManager->m_newCacheStream.reset(threadContext.m_heapAllocator);
    cacheManager->m_newChildCacheStream.reset(threadContext.m_heapAllocator);

    hknpDeactivationManager* deactivationManager = threadContext.m_world->m_deactivationManager;
    if (deactivationManager->m_newlyDeactivatedIslands.getSize())
    {
        hknpCollisionCacheSorter::deactivateCache(threadContext, collideSharedData, inactiveCacheStream, inactiveChildCacheStream,
            deactivationManager->m_newlyDeactivatedIslands.begin(), deactivationManager->m_newlyDeactivatedIslands.getSize(),
            cacheManager->m_inactiveCacheStream, cacheManager->m_inactiveChildCacheStream);
    }

    inactiveChildCacheStream.clear(threadContext.m_heapAllocator);
    inactiveCacheStream.clear(threadContext.m_heapAllocator);
}
}   // namespace ns_hknpSingleThreadedSimulation_collideInternal
