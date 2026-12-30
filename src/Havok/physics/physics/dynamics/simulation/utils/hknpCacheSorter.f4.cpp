// Functions of Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdPair.h"

// @f4 0x1418ed0e0  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:131
namespace ns_hknpCollisionCacheSorter_sortCaches {

// src: PC_PDB_2019 0x1418ed0e0
// hknpCollisionCacheSorter::sortCaches: sorts the collision caches of a stream by space splitter link and body ids,
// drops duplicate pairs, rewrites the stream in that order and records the range of every link.

extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        // Q14: Explicitly reset the local array header before binding its stack storage.
        this->setSize(0);
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
        m_initialCapacity = capacity;
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    // Q14: Clamp a cursor to the captured length of the sorted range.
    __forceinline const T* atOrEnd(hkLong index, hkLong count) const
    {
        return this->begin() + (count > index ? index : count);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint64 m_header;
        int m_numElementsAndBytes;
    };

    class Writer;

    class Stream
    {
    public:
        __forceinline Stream() {}
        __forceinline ~Stream() {}

        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);
        void append(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Stream* inStream);
        __forceinline int getTotalNumElems() const { return m_numTotalElements; }

        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        Block* m_consumedBlocks;
        Block* m_lastBlock;
        hkInplaceArrayAligned16<Block*, 24> m_blocks;
    };

    class Range
    {
    public:
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict writer);

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class Writer
    {
    public:
        __forceinline Writer() : m_blockStream(0) {}

        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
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

        __forceinline const void* access() const { return m_currentByteLocation; }

        __forceinline const void* advanceAndAccessNext(int numBytes)
        {
            m_numElementsToRead--;
            if (m_numElementsToRead > 0)
            {
                const void* data = hkAddByteOffsetConst(m_currentByteLocation, numBytes);
                m_currentByteLocation = data;
                return data;
            }
            return advanceToNewBlock();
        }

    protected:
        const void* advanceToNewBlock();

    public:
        const Block* m_currentBlock;
        const void* m_currentByteLocation;
        int m_currentBlockIndex;
        int m_numElementsToRead;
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

template <typename T>
class hknpGrid
{
public:
    hkArray<T> m_entries;
};

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};
struct hknpBodyIdPair
{
    __forceinline hknpBodyIdPair() {}
    static __forceinline hknpBodyIdPair invalid()
    {
        hknpBodyIdPair p;
        p.m_bodyB.m_serialAndIndex = 0x7fffffff;
        p.m_bodyA.m_serialAndIndex = 0x7fffffff;
        return p;
    }

    __forceinline bool operator==(const hknpBodyIdPair& other) const
    {
        return *reinterpret_cast<const __unaligned hkUint64*>(this) == *reinterpret_cast<const __unaligned hkUint64*>(&other);
    }
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hknpSimulationThreadContext;
class hknpCollisionCacheStream;

struct hknpCollisionCacheDestructReason
{
    enum Enum
    {
        CACHE_DUPLICATED = 7
    };
};

struct hknpCollisionCacheType
{
    enum Enum
    {
        CONVEX_CONVEX = 1
    };
};

class hknpCollisionCache
{
public:
    void destructAndKillJacobian(const hknpSimulationThreadContext& threadContext, hknpCollisionCacheStream* cacheStream,
        hknpCollisionCacheStream* childCacheStream, hknpBodyId bodyIdA, hknpBodyId bodyIdB,
        hknpCollisionCacheDestructReason::Enum reason);

    __forceinline int getSizeInBytes() const { return m_sizeInQuads << 4; }

    hknpBodyIdPair m_bodyIds;
    hkUint8 m_type;
    hkUint8 m_sizeInQuads;
    hkUint16 m_unk0a;
    hkUint16 m_unk0c;
    hkUint16 m_manifoldFlags;
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

class hknpManifoldCollisionCache : public hknpCollisionCache
{
public:
    hkUint64 m_unk10;
    hkUint64 m_unk18;
    hkUint64 m_unk20;
    hkUint8* m_jacobian;
    hkUint16 m_jacobianOffset;
};

struct CacheInfo
{
    struct CompareBodyIds
    {
    };

    int m_linkIndex;
    hknpBodyIdPair m_bodyIds;
    hknpCollisionCache* m_cache;
};

void hknpCacheSorter_sortCachesByLinkAndBodyId(CacheInfo* __restrict cacheInfos, int numCacheInfos, int numLinks);

// hkAlgorithm::quickSortRecursive<CacheInfo, CacheInfo::CompareBodyIds>
void hkAlgorithm_quickSortRecursive_CacheInfo(CacheInfo* pArr, int d, int h, CacheInfo::CompareBodyIds cmpLess);

namespace hkAlgorithm
{
    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int numElements, L cmpLess)
    {
        if (numElements > 1)
        {
            hkAlgorithm_quickSortRecursive_CacheInfo(pArr, 0, numElements - 1, cmpLess);
        }
    }
}

class hknpSpaceSplitter
{
public:
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    int m_type;
    int m_spaceSplitterFlags;
    int m_unused;
    int m_numCells;
    int m_numLinks;
};


class hknpWorld
{
public:
    struct ScopedReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        __forceinline ScopedReadAccess(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
        __forceinline ~ScopedReadAccess() { m_check.releaseReadAccess(); }
    };
    __forceinline int getSimulationType()
    {
        ScopedReadAccess lock(m_threadSafetyCheck);
        return m_simulationType;
    }

    uint8_t m_pad0[0x88];
    const hkUint8* m_bodyIdToCellIndexMap;                  // 0x88
    char m_pad90[0x170 - 0x90];
    hknpSpaceSplitter* m_spaceSplitter;                     // 0x170
    char m_pad178[0x310 - 0x178];
    int m_simulationType;                                   // 0x310
    char m_pad314[0x690 - 0x314];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    char m_pad8[0x270 - 0x8];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;     // 0x270
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;     // 0x278
};

// the solver data a manifold cache points back from
struct hknpManifoldJacobianLink
{
    hkUint64 m_unk00;
    hkUint64 m_unk08;
    hkUint64 m_unk10;
    hkUint64 m_unk18;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hknpManifoldCollisionCache* m_cache;                    // 0x38
};

class hknpCollisionCacheSorter
{
public:
    static void sortCaches(const hknpSimulationThreadContext& threadContext, hknpCollisionCacheStream* cacheStreamInOut,
        hknpCollisionCacheStream* childCacheStream, hknpGrid<hkBlockStreamBase::Range>* gridOut,
        hknpGrid<hkBlockStreamBase::Range>* gridPpuOut);
};

__forceinline int getLinkIndex(int cellA, int cellB)
{
    const int b = (cellB + 1) & 0xff;
    const int a = (cellA + 1) & 0xff;
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[b][a];
}

void hknpCollisionCacheSorter::sortCaches(const hknpSimulationThreadContext& threadContext,
    hknpCollisionCacheStream* cacheStreamInOut, hknpCollisionCacheStream* childCacheStream,
    hknpGrid<hkBlockStreamBase::Range>* gridOut, hknpGrid<hkBlockStreamBase::Range>* gridPpuOut)
{
    const int numCaches = cacheStreamInOut->getTotalNumElems();
    if (numCaches == 0)
    {
        return;
    }

    // Q14: the splitter read ahead of the world local
    const hknpSpaceSplitter* spaceSplitter = threadContext.m_world->m_spaceSplitter;
    hknpWorld* world = threadContext.m_world;

    hkLocalArray<CacheInfo> cacheInfos(numCaches);
    {
        hkBlockStreamBase::Reader cacheReader;
        cacheReader.setToStartOfStream(cacheStreamInOut);
        for (const hknpCollisionCache* cache = static_cast<const hknpCollisionCache*>(cacheReader.access()); cache;
             cache = static_cast<const hknpCollisionCache*>(cacheReader.advanceAndAccessNext(cache->getSizeInBytes())))
        {
            // Q14: restrict-qualified element pointer: the element stores do not reload the reader or the array header
            CacheInfo* __restrict info = cacheInfos.expandByUnchecked(1);
            const hknpBodyId bodyIdA = cache->m_bodyIds.m_bodyA;
            const hknpBodyId bodyIdB = cache->m_bodyIds.m_bodyB;
            const int cellA = world->m_bodyIdToCellIndexMap[int(bodyIdA.m_serialAndIndex)];
            const int cellB = world->m_bodyIdToCellIndexMap[int(bodyIdB.m_serialAndIndex)];
            info->m_bodyIds.m_bodyA = bodyIdA;
            info->m_bodyIds.m_bodyB = bodyIdB;
            int linkIndex = 0;
            info->m_cache = const_cast<hknpCollisionCache*>(cache);
            if ((cellA != 0xff || cellB != 0xff) && gridOut)
            {
                linkIndex = getLinkIndex(cellA, cellB);
            }
            info->m_linkIndex = linkIndex;
        }
    }

    hknpCollisionCacheStream cacheStreamOut;
    cacheStreamOut.initBlockStream(threadContext.m_heapAllocator);

    hkBlockStreamBase::Writer cacheWriter;
    cacheWriter.setToStartOfStream(threadContext.m_heapAllocator, &cacheStreamOut);

    if (cacheInfos.getSize())
    {
        if (gridOut)
        {
            hknpCacheSorter_sortCachesByLinkAndBodyId(cacheInfos.begin(), cacheInfos.getSize(), spaceSplitter->m_numLinks);
        }
        else
        {
            hkAlgorithm::quickSort(cacheInfos.begin(), cacheInfos.getSize(), CacheInfo::CompareBodyIds());
        }

        int currentLinkIndex = gridOut ? -1 : 0;
        hkBlockStreamBase::Range* currentRange = 0;
        hknpBodyIdPair lastPair = hknpBodyIdPair::invalid();

        const hkLong count = cacheInfos.getSize();
        if (count > 0)
        {
            const CacheInfo* info = cacheInfos.atOrEnd(0, count);
            hkLong left = count;
            do
            {
                if (info->m_bodyIds == lastPair)
                {
                    info->m_cache->destructAndKillJacobian(threadContext, childCacheStream, childCacheStream,
                        lastPair.m_bodyA, lastPair.m_bodyB, hknpCollisionCacheDestructReason::CACHE_DUPLICATED);
                }
                else
                {
                    if (currentLinkIndex != info->m_linkIndex)
                    {
                        currentLinkIndex = info->m_linkIndex;
                        if (currentRange)
                        {
                            currentRange->setEndPoint(&cacheWriter);
                        }
                        currentRange = &gridOut->m_entries[currentLinkIndex];
                        cacheWriter.reserve(0x180);
                        currentRange->setStartPoint(&cacheWriter);
                    }

                    const hknpCollisionCache* cache = info->m_cache;
                    lastPair.m_bodyA = info->m_bodyIds.m_bodyA;
                    lastPair.m_bodyB = info->m_bodyIds.m_bodyB;
                    const int numBytes = cache->getSizeInBytes();
                    hknpManifoldCollisionCache* newCache = static_cast<hknpManifoldCollisionCache*>(cacheWriter.reserve(numBytes));
                    // Q14: inline copy matches hkString::memCpy16NonEmpty with [rax+rcx-0x10] operand order
                    {
                        const hkQuadFloat32* srcQuad = reinterpret_cast<const hkQuadFloat32*>(cache);
                        hkQuadFloat32* dstQuad = reinterpret_cast<hkQuadFloat32*>(newCache);
                        int numQuads = numBytes >> 4;
                        do
                        {
                            *(dstQuad++) = *(srcQuad++);
                        }
                        while (--numQuads > 0);
                    }
                    cacheWriter.advance(numBytes);

                    if (world->getSimulationType() == 0 && cache->m_type == hknpCollisionCacheType::CONVEX_CONVEX &&
                        cache->m_sizeInQuads > 2)
                    {
                        if (newCache->m_jacobian && (newCache->m_manifoldFlags & 0x400))
                        {
                            reinterpret_cast<hknpManifoldJacobianLink*>(newCache->m_jacobian + newCache->m_jacobianOffset)->m_cache = newCache;
                        }
                    }
                }
                ++info;
            }
            while (--left);
        }

        if (currentRange)
        {
            currentRange->setEndPoint(&cacheWriter);
        }
    }

    cacheWriter.finalize();
    hkThreadLocalBlockStreamAllocator* heapAllocator = threadContext.m_heapAllocator;
    cacheStreamInOut->clear(heapAllocator);
    cacheStreamInOut->append(heapAllocator, &cacheStreamOut);
}
}   // namespace ns_hknpCollisionCacheSorter_sortCaches

// @f4 0x1418ed7b0  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:496
namespace ns_hknpCollisionCacheSorter_deactivateCache_hknpGrid {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hknpSimulationThreadContext;
class hknpDeactivatedIsland;
class hknpCollisionCacheStream;
namespace hkBlockStreamBase {
class Writer;
class Stream {
public:
  char state[8];
  int m_numTotalElements;
};
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  void setEndPoint(const Writer *__restrict);
  void setStartPoint(const Writer &);
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);

protected:
  const void *advanceToNewBlock();

public:
  const void *advance(int bytes) {
    if (--m_numElementsToReadInThisBlock > 0) {
      m_currentByteLocation =
          static_cast<const char *>(m_currentByteLocation) + bytes;
      return m_currentByteLocation;
    }
    return advanceToNewBlock();
  }
};
} // namespace hkBlockStreamBase
namespace hkBlockStreamBase {
class Writer {
public:
  Stream *m_stream;
  void *m_block;
  int m_currentByteLocation, m_currentBlockNumElems;
  hkThreadLocalBlockStreamAllocator *m_allocator;
  hkBool m_finalized;
  int m_accessSize;
  Writer() : m_stream(0) {}
  void setToEndOfStream(hkThreadLocalBlockStreamAllocator *, Stream *);

protected:
  void *allocateAndAccessNewBlock();

public:
  void finalize();
  void newBlockIfUsed() {
    if (m_currentByteLocation) {
      m_currentByteLocation = 4064;
      allocateAndAccessNewBlock();
    }
  }
};
inline void Range::setStartPoint(const Writer &writer) {
  m_startBlock = writer.m_block;
  m_startByteLocation = (unsigned short)writer.m_currentByteLocation;
  m_startBlockNumElements = (unsigned short)writer.m_currentBlockNumElems;
  m_numElements =
      -(writer.m_stream->m_numTotalElements + writer.m_currentBlockNumElems);
}
} // namespace hkBlockStreamBase
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};
struct hknpBody {
  char m_transform[64];
  unsigned m_flags;
  char m_attributes[52];
  int m_indexIntoActiveListOrDeactivatedIslandId;
  char m_remaining[20];
};
class hknpWorld {
public:
  char m_managers[32];
  hknpBody *m_bodies;
  char m_solverData[1152];
  hkBool m_deleteCachesOnDeactivation;
  char m_secondarySystems[487];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpBody &body(int index) const {
    m_threadSafetyCheck.acquireReadAccess();
    const hknpBody &b = m_bodies[index];
    m_threadSafetyCheck.releaseReadAccess();
    return b;
  }
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char m_simulationData[624];
  hkThreadLocalBlockStreamAllocator *m_heapAllocator;
};
struct hknpCollisionCache {
  int m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16;
};
class hknpDeactivatedIsland {
public:
  hkBlockStreamBase::Range m_inactiveCaches, m_inactiveChildCaches;
  char m_bodiesAndListeners[32];
  hkArray<hknpBodyIdPair> m_bodyPairsWithoutCache;
  unsigned short m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId,
      m_garbageIndex;
  hkBool m_useExclusiveCacheRanges;
};
class hknpDeactivationManager {
public:
  static void deactivateCaches(const hknpSimulationThreadContext &,
                               const hknpModifierSharedData &, bool,
                               const hknpCollisionCache *,
                               hknpCollisionCacheStream &,
                               hknpCollisionCacheWriter &,
                               hknpCollisionCacheWriter &,
                               hkArray<hknpBodyIdPair> &);
};
template <class T> class hknpGrid : public hkArray<T> {};
struct CacheInfo {
  int m_islandId, m_bodyA, m_bodyB;
  const hknpCollisionCache *m_cache;
};
extern void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *, int, int, bool);
static inline void hknpCacheSorter_putCacheInfosIntoArrayForSorting(
    const hknpSimulationThreadContext &tl, hkArray<CacheInfo> &cacheInfos,
    hkBlockStreamBase::Reader &reader) {
  const hknpCollisionCache *cache =
      static_cast<const hknpCollisionCache *>(reader.m_currentByteLocation);
  while (cache) {
    int next = cacheInfos.getSize();
    cacheInfos.setSizeUnchecked(next + 1);
    CacheInfo &info = cacheInfos[next];
    info.m_bodyA = cache->m_bodyA;
    info.m_bodyB = cache->m_bodyB;
    info.m_cache = cache;
    const hknpBody &a = tl.m_world->body(info.m_bodyA);
    const hknpBody &b = tl.m_world->body(info.m_bodyB);
    info.m_islandId = (a.m_flags & 9)
                          ? b.m_indexIntoActiveListOrDeactivatedIslandId
                          : a.m_indexIntoActiveListOrDeactivatedIslandId;
    cache = static_cast<const hknpCollisionCache *>(
        reader.advance(cache->m_sizeDiv16 * 16));
  }
}
static inline void hknpCacheSorter_sortAndCopyDeactivatedCaches_2(
    const hknpSimulationThreadContext &tl,
    const hknpModifierSharedData &sharedData, hkArray<CacheInfo> &cacheInfos,
    hknpDeactivatedIsland **deactivatedIslands, int numIslands,
    hknpCollisionCacheStream &mergedChildCacheStreamIn,
    hknpCollisionCacheStream &inactiveCacheStreamOut,
    hknpCollisionCacheStream &inactiveChildCacheStreamOut) {
  if (cacheInfos.getSize() > 1)
    hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(cacheInfos.begin(), 0, cacheInfos.getSize() - 1, false);
  hknpCollisionCacheWriter writer, childWriter;
  writer.setToEndOfStream(tl.m_heapAllocator, &inactiveCacheStreamOut);
  childWriter.setToEndOfStream(tl.m_heapAllocator,
                               &inactiveChildCacheStreamOut);
  int current = 0, numCaches = cacheInfos.getSize();
  for (int i = 0; i < numIslands; ++i) {
    hknpDeactivatedIsland *island = deactivatedIslands[i];
    if (!island)
      continue;
    if (island->m_useExclusiveCacheRanges)
      writer.newBlockIfUsed();
    island->m_inactiveCaches.setStartPoint(writer);
    if (island->m_useExclusiveCacheRanges)
      childWriter.newBlockIfUsed();
    island->m_inactiveChildCaches.setStartPoint(childWriter);
    while (current < numCaches &&
           cacheInfos[current].m_islandId == island->m_islandId) {
      hknpDeactivationManager::deactivateCaches(
          tl, sharedData, tl.m_world->m_deleteCachesOnDeactivation,
          cacheInfos[current].m_cache, mergedChildCacheStreamIn, writer,
          childWriter, island->m_bodyPairsWithoutCache);
      ++current;
    }
    if (island->m_useExclusiveCacheRanges)
      writer.newBlockIfUsed();
    island->m_inactiveCaches.setEndPoint(&writer);
    if (island->m_useExclusiveCacheRanges)
      childWriter.newBlockIfUsed();
    island->m_inactiveChildCaches.setEndPoint(&childWriter);
  }
  childWriter.finalize();
  writer.finalize();
}
class hknpCollisionCacheSorter {
public:
  static void deactivateCache(const hknpSimulationThreadContext &,
                              const hknpModifierSharedData &,
                              hknpGrid<hkBlockStreamBase::Range> **, int,
                              hknpDeactivatedIsland **, int,
                              hknpCollisionCacheStream &,
                              hknpCollisionCacheStream &,
                              hknpCollisionCacheStream &);
};
// src: PC_PDB_2019 0x1418ed7b0
void hknpCollisionCacheSorter::deactivateCache(
    const hknpSimulationThreadContext &tl,
    const hknpModifierSharedData &sharedData,
    hknpGrid<hkBlockStreamBase::Range> **cacheToDeactivateGrids, int numGrids,
    hknpDeactivatedIsland **deactivatedIslands, int numIslands,
    hknpCollisionCacheStream &mergedChildCacheStreamIn,
    hknpCollisionCacheStream &inactiveCacheStreamOut,
    hknpCollisionCacheStream &inactiveChildCacheStreamOut) {
  int count = 0;
  for (int i = 0; i < numGrids; ++i) {
    const hknpGrid<hkBlockStreamBase::Range> &grid = *cacheToDeactivateGrids[i];
    for (int j = 0; j < grid.getSize(); ++j)
      count += grid[j].m_numElements;
  }
  hkLocalArray<CacheInfo> cacheInfos(count);
  for (int i = 0; i < numGrids; ++i) {
    const hknpGrid<hkBlockStreamBase::Range> &grid = *cacheToDeactivateGrids[i];
    for (int j = 0; j < grid.getSize(); ++j) {
      hkBlockStreamBase::Reader reader;
      reader.setToRange(&grid[j]);
      hknpCacheSorter_putCacheInfosIntoArrayForSorting(tl, cacheInfos, reader);
    }
  }
  hknpCacheSorter_sortAndCopyDeactivatedCaches_2(
      tl, sharedData, cacheInfos, deactivatedIslands, numIslands,
      mergedChildCacheStreamIn, inactiveCacheStreamOut,
      inactiveChildCacheStreamOut);
}
}   // namespace ns_hknpCollisionCacheSorter_deactivateCache_hknpGrid

// @f4 0x1418edab0  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:533
namespace ns_hknpCollisionCacheSorter_deactivateCache_hknpCacheSorter {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpDeactivatedIsland;
class hknpCollisionCache;
class hkBlockStreamAllocator;

namespace hkBlockStreamBase
{
// src: PC_PDB_2019 0x14175ddd0
class Stream
{
public:
    hkBlockStreamAllocator* m_allocator;
    int m_numTotalElements;
};

struct Block;

class Reader
{
public:
    void setToStartOfStream(const Stream* stream);

    const Block* uiUnknown00;  // meaning unknown
    const char* uiUnknown08;   // meaning unknown
    int uiUnknown10;           // meaning unknown
    int uiUnknown14;           // meaning unknown
};
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
};

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

namespace
{
struct CacheInfo
{
    hkUint32 uiUnknown00;  // meaning unknown
    hkUint32 uiUnknown04;  // meaning unknown
    hkUint32 uiUnknown08;  // meaning unknown
    const hknpCollisionCache* uiUnknown10;  // meaning unknown
};
}

template <typename T>
class hkLocalArray
{
public:
    __forceinline explicit hkLocalArray(int capacity) : m_size(0), m_initialCapacity(capacity)
    {
        m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = m_data;
        m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        int numBytes = (m_initialCapacity * hkSizeOfTypeOrVoid<T>::val + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(m_localMemory, numBytes);
        if ((m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = (m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T);
            hkContainerHeapAllocator().get(this).bufFree(m_data, numBytes);
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;
};

void hknpCacheSorter_putCacheInfosIntoArrayForSorting(const hknpSimulationThreadContext& tl, hkArray<CacheInfo>& cacheInfos,
                   hkBlockStreamBase::Reader& reader);
void hknpCacheSorter_sortAndCopyDeactivatedCaches(const hknpSimulationThreadContext& tl,
                                                 const hknpModifierSharedData& sharedData,
                                                 hkArray<CacheInfo>& cacheInfos,
                                                 hknpDeactivatedIsland** deactivatedIslands,
                                                 int numIslands,
                                                 hknpCollisionCacheStream& childCacheStreamIn,
                                                 hknpCollisionCacheStream& inactiveCacheStreamOut,
                                                 hknpCollisionCacheStream& inactiveChildCacheStreamOut);

class hknpCollisionCacheSorter
{
public:
    static void deactivateCache(const hknpSimulationThreadContext& tl,
                                const hknpModifierSharedData& sharedData,
                                hknpCollisionCacheStream& cacheStreamIn,
                                hknpCollisionCacheStream& childCacheStreamIn,
                                hknpDeactivatedIsland** deactivatedIslands,
                                int numIslands,
                                hknpCollisionCacheStream& inactiveCacheStreamOut,
                                hknpCollisionCacheStream& inactiveChildCacheStreamOut);
};

// src: PC_PDB_2019 0x1418edab0
void hknpCollisionCacheSorter::deactivateCache(const hknpSimulationThreadContext& tl,
                                               const hknpModifierSharedData& sharedData,
                                               hknpCollisionCacheStream& cacheStreamIn,
                                               hknpCollisionCacheStream& childCacheStreamIn,
                                               hknpDeactivatedIsland** deactivatedIslands,
                                               int numIslands,
                                               hknpCollisionCacheStream& inactiveCacheStreamOut,
                                               hknpCollisionCacheStream& inactiveChildCacheStreamOut)
{
    hkLocalArray<CacheInfo> cacheInfos(cacheStreamIn.m_numTotalElements);
    hkBlockStreamBase::Reader reader;
    reader.setToStartOfStream(&cacheStreamIn);
    hknpCacheSorter_putCacheInfosIntoArrayForSorting(tl, reinterpret_cast<hkArray<CacheInfo>&>(cacheInfos), reader);
    hknpCacheSorter_sortAndCopyDeactivatedCaches(tl, sharedData, reinterpret_cast<hkArray<CacheInfo>&>(cacheInfos), deactivatedIslands,
                                                numIslands, childCacheStreamIn, inactiveCacheStreamOut,
                                                inactiveChildCacheStreamOut);
}
}   // namespace ns_hknpCollisionCacheSorter_deactivateCache_hknpCacheSorter
