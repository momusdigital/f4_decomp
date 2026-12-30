// Functions of Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <windows.h>
#include <cstdint>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/Less.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"

// @f4 0x1418ed640  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:307
namespace ns_hknpCollisionCacheSorter_mergeCacheRanges {

class hkBlockStreamBase
{
public:
    class Stream;

    struct Block
    {
        unsigned char m_header[32];
        unsigned char m_data[4064];
    };

    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteOffset;
        unsigned short m_startBlockCount;
        int m_count;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        const void* advance(int size)
        {
            if (--m_remaining > 0)
            {
                const unsigned char* next = reinterpret_cast<const unsigned char*>(
                    static_cast<ptrdiff_t>(size) + reinterpret_cast<ptrdiff_t>(m_current));
                m_current = next;
                return next;
            }
            return advanceToNewBlock();
        }

        const Block* m_block;
        const unsigned char* m_current;
        int m_remainingInRange;
        int m_remaining;

    protected:
        const void* advanceToNewBlock();
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}
        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void* reserve(int size)
        {
            if (m_offset + size <= sizeofData)
                return m_block->m_data + m_offset;
            return allocateAndAccessNewBlock();
        }

        void advance(int size)
        {
            m_offset += size;
            ++m_count;
        }

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { sizeofData = 4064 };
        Stream* m_stream;
        Block* m_block;
        int m_offset;
        int m_count;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
};

class hkBlockStreamBase::Stream {};
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

class hknpSimulationThreadContext
{
public:
    unsigned char m_context[0x278];
    hkThreadLocalBlockStreamAllocator* m_blockAllocator;
};

template <class T>
class hknpGrid
{
public:
    T* m_entries;
    int m_size;
};

struct CollisionCacheHeader
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned char m_type;
    unsigned char m_sizeInQuads;
};

class hknpCollisionCacheSorter
{
public:
    static void mergeCacheRanges(const hknpSimulationThreadContext& context,
        hknpGrid<hkBlockStreamBase::Range>& ranges, hknpCollisionCacheStream& stream);
};

static void copyCacheQuads(void* destination, const void* source, int count)
{
    const __m128* input = static_cast<const __m128*>(source);
    __m128* output = static_cast<__m128*>(destination);
    do
    {
        *output++ = *input++;
    } while (--count > 0);
}

// src: PC_PDB_2019 0x1418ed640
void hknpCollisionCacheSorter::mergeCacheRanges(const hknpSimulationThreadContext& tl,
    hknpGrid<hkBlockStreamBase::Range>& bodyPairGridIn, hknpCollisionCacheStream& streamOut)
{
    hkBlockStreamBase::Writer writer;
    writer.setToEndOfStream(tl.m_blockAllocator, &streamOut);
    for (int i = 0; i < bodyPairGridIn.m_size; ++i)
    {
        const hkBlockStreamBase::Range& range = bodyPairGridIn.m_entries[i];
        if (range.m_count == 0)
            continue;

        hkBlockStreamBase::Reader reader;
        reader.setToRange(&range);
        const CollisionCacheHeader* cache = reinterpret_cast<const CollisionCacheHeader*>(reader.m_current);
        while (cache)
        {
            const int size = cache->m_sizeInQuads << 4;
            void* destination = writer.reserve(size);
            copyCacheQuads(destination, cache, size >> 4);
            writer.advance(size);
            cache = static_cast<const CollisionCacheHeader*>(reader.advance(cache->m_sizeInQuads << 4));
        }
    }
    writer.finalize();
}
}   // namespace ns_hknpCollisionCacheSorter_mergeCacheRanges

// @f4 0x1418edc40  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:67
namespace ns_hknpCacheSorter_sortCachesByLinkAndBodyId {
struct CacheInfo {
  int m_linkIndex;
  hknpBodyIdPair m_bodyPair;
  const void *m_data;
  struct CompareLinks {};
  struct CompareBodyIds {};
};
extern void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *, int, int, CacheInfo::CompareLinks);
extern void hkAlgorithm_quickSortRecursive_CacheInfo(CacheInfo *, int, int, CacheInfo::CompareBodyIds);

namespace hkAlgorithm {
template <class Compare>
inline void quickSort(CacheInfo *data, int count, Compare comp);
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareLinks comp) {
  if (count > 1)
    hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(data, 0, count - 1, comp);
}
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareBodyIds comp) {
  if (count > 1)
    hkAlgorithm_quickSortRecursive_CacheInfo(data, 0, count - 1, comp);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x1418edc40
void hknpCacheSorter_sortCachesByLinkAndBodyId(CacheInfo *__restrict data,
                                               int numData, int maxKey) {
  if (numData < 50) {
    hkAlgorithm::quickSort(data, numData, CacheInfo::CompareLinks());
    return;
  }
  int *offsets = hkAllocateStack<int>(maxKey);
  CacheInfo *__restrict temp = hkAllocateStack<CacheInfo>(numData);
  for (int i = 0; i < maxKey; ++i)
    offsets[i] = 0;
  for (int i = 0; i < numData; ++i) {
    ++offsets[data[i].m_linkIndex];
    temp[i] = data[i];
  }
  int total = 0;
  for (int i = 0; i < maxKey; ++i) {
    int count = offsets[i];
    offsets[i] = total;
    total += count;
  }
  for (int i = 0; i < numData; ++i)
    data[offsets[temp[i].m_linkIndex]++] = temp[i];
  int start = 0;
  for (int i = 0; i < maxKey; ++i) {
    int end = offsets[i];
    int n = end - start;
    if (n)
      hkAlgorithm::quickSort(data + start, n, CacheInfo::CompareBodyIds());
    start = end;
  }
  hkDeallocateStack(temp, numData);
  hkDeallocateStack(offsets, maxKey);
}
}   // namespace ns_hknpCacheSorter_sortCachesByLinkAndBodyId

// @f4 0x1418eded0  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:399
namespace ns_hknpCacheSorter_sortAndCopyDeactivatedCaches {
class hkThreadLocalBlockStreamAllocator;

// src: PC_PDB_2019 callee symbols
class hknpCollisionCacheRange
{
public:
    struct Block;
    class Stream
    {
    public:
        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void advanceToNewBlock()
        {
            if (m_currentByteOffset != 0) {
                m_currentByteOffset = BLOCK_DATA_SIZE;
                allocateAndAccessNewBlock();
            }
        }

        Stream* m_stream;
        Block* m_currentBlock;
        int m_currentByteOffset;
        int m_currentBlockNumElements;
        hkThreadLocalBlockStreamAllocator* m_allocator;
        Block* m_previousBlock;

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { BLOCK_DATA_SIZE = 4096 - 32 };
    };

    class Range
    {
    public:
        void setStartPoint(const Writer* __restrict writer)
        {
            int totalElements = writer->m_stream->m_numTotalElements;
            const hkUint16 byteLocation = static_cast<hkUint16>(writer->m_currentByteOffset);
            const hkUint16 elementIndex = static_cast<hkUint16>(writer->m_currentBlockNumElements);
            Block* block = writer->m_currentBlock;
            const int startCount = -totalElements - writer->m_currentBlockNumElements;
            m_startBlock = block;
            m_startByteLocation = byteLocation;
            m_startBlockElementIndex = elementIndex;
            m_numElements = startCount;
        }

        void setStartPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setStartPoint(writer);
        }

        void setEndPoint(const Writer* __restrict writer);

        void setEndPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setEndPoint(writer);
        }

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockElementIndex;
        int m_numElements;
    };
};

class hknpCollisionCacheStream : public hknpCollisionCacheRange::Stream
{
};

class hknpCollisionCacheWriter : public hknpCollisionCacheRange::Writer
{
};

// src: reasoned names for the fields used when deactivating collision caches
struct hknpBodyIdPair;

class hknpDeactivatedIsland
{
public:
    hknpCollisionCacheRange::Range m_collisionCaches;
    hknpCollisionCacheRange::Range m_childCollisionCaches;
    hkArray<hkUint32> m_bodyIds;
    hkArray<hkUint32> m_activationInfo;
    hkArray<hknpBodyIdPair> m_deletedCachePairs;
    hkUint16 m_islandId;
    hkUint16 m_unknown052;
    hkUint32 m_unknown054;
    hkBool m_useExclusiveCacheBlocks;
};

class hknpWorld
{
public:
    hkUint64 m_unknown000;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkUint64 m_unknown278;
    hkUint64 m_unknown280;
    hkUint64 m_unknown288;
    hkUint64 m_unknown290;
    hkUint64 m_unknown298;
    hkUint64 m_unknown2a0;
    hkUint64 m_unknown2a8;
    hkUint64 m_unknown2b0;
    hkUint64 m_unknown2b8;
    hkUint64 m_unknown2c0;
    hkUint64 m_unknown2c8;
    hkUint64 m_unknown2d0;
    hkUint64 m_unknown2d8;
    hkUint64 m_unknown2e0;
    hkUint64 m_unknown2e8;
    hkUint64 m_unknown2f0;
    hkUint64 m_unknown2f8;
    hkUint64 m_unknown300;
    hkUint64 m_unknown308;
    hkUint64 m_unknown310;
    hkUint64 m_unknown318;
    hkUint64 m_unknown320;
    hkUint64 m_unknown328;
    hkUint64 m_unknown330;
    hkUint64 m_unknown338;
    hkUint64 m_unknown340;
    hkUint64 m_unknown348;
    hkUint64 m_unknown350;
    hkUint64 m_unknown358;
    hkUint64 m_unknown360;
    hkUint64 m_unknown368;
    hkUint64 m_unknown370;
    hkUint64 m_unknown378;
    hkUint64 m_unknown380;
    hkUint64 m_unknown388;
    hkUint64 m_unknown390;
    hkUint64 m_unknown398;
    hkUint64 m_unknown3a0;
    hkUint64 m_unknown3a8;
    hkUint64 m_unknown3b0;
    hkUint64 m_unknown3b8;
    hkUint64 m_unknown3c0;
    hkUint64 m_unknown3c8;
    hkUint64 m_unknown3d0;
    hkUint64 m_unknown3d8;
    hkUint64 m_unknown3e0;
    hkUint64 m_unknown3e8;
    hkUint64 m_unknown3f0;
    hkUint64 m_unknown3f8;
    hkUint64 m_unknown400;
    hkUint64 m_unknown408;
    hkUint64 m_unknown410;
    hkUint64 m_unknown418;
    hkUint64 m_unknown420;
    hkUint64 m_unknown428;
    hkUint64 m_unknown430;
    hkUint64 m_unknown438;
    hkUint64 m_unknown440;
    hkUint64 m_unknown448;
    hkUint64 m_unknown450;
    hkUint64 m_unknown458;
    hkUint64 m_unknown460;
    hkUint64 m_unknown468;
    hkUint64 m_unknown470;
    hkUint64 m_unknown478;
    hkUint64 m_unknown480;
    hkUint64 m_unknown488;
    hkUint64 m_unknown490;
    hkUint64 m_unknown498;
    hkUint64 m_unknown4a0;
    hkBool m_deleteCachesOnDeactivation;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
};

class hknpDeactivationManager
{
public:
    static void deactivateCaches(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                 bool deleteCaches, const hknpCollisionCache* cache,
                                 hknpCollisionCacheStream& mergedChildCacheStream,
                                 hknpCollisionCacheWriter& writer, hknpCollisionCacheWriter& childWriter,
                                 hkArray<hknpBodyIdPair>& deletedCachePairs);
};

namespace
{
// src: PC_PDB_2019 quickSortRecursive specialization
struct CacheInfo
{
    hkUint32 m_islandId;
    hkUint32 m_unknown004;
    hkUint64 m_unknown008;
    const hknpCollisionCache* m_cache;
};

struct CacheInfoLess
{
    bool operator()(const CacheInfo& left, const CacheInfo& right) const
    {
        return left.m_islandId < right.m_islandId;
    }
};
}

extern "C" void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo* entries, int first, int last, CacheInfoLess less);

namespace hkAlgorithm
{
// src: reasoned wrapper for the recursive quicksort
inline void quickSort(CacheInfo* entries, int size, CacheInfoLess less)
{
    if (size > 1) {
        hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(entries, 0, size - 1, less);
    }
}
}

// src: PC_PDB_2019 0x1418eded0
void hknpCacheSorter_sortAndCopyDeactivatedCaches(const hknpSimulationThreadContext& tl,
                                                 const hknpModifierSharedData& sharedData,
                                                 hkArray<CacheInfo>& cacheInfos,
                                                 hknpDeactivatedIsland** deactivatedIslands, int numIslands,
                                                 hknpCollisionCacheStream& mergedChildCacheStreamIn,
                                                 hknpCollisionCacheStream& inactiveCacheStreamOut,
                                                 hknpCollisionCacheStream& inactiveChildCacheStreamOut)
{
    hkAlgorithm::quickSort(cacheInfos.begin(), cacheInfos.getSize(), CacheInfoLess());

    hknpCollisionCacheWriter writer;
    writer.setToEndOfStream(tl.m_heapAllocator, &inactiveCacheStreamOut);
    hknpCollisionCacheWriter childWriter;
    childWriter.setToEndOfStream(tl.m_heapAllocator, &inactiveChildCacheStreamOut);

    int cacheIndex = 0;
    const int numCaches = cacheInfos.getSize();
    for (int islandIndex = 0; islandIndex < numIslands; ++islandIndex) {
        hknpDeactivatedIsland* island = deactivatedIslands[islandIndex];
        if (!island) {
            continue;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setStartPointExclusive(&writer);
            island->m_childCollisionCaches.setStartPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setStartPoint(&writer);
            island->m_childCollisionCaches.setStartPoint(&childWriter);
        }

        while (cacheIndex < numCaches && cacheInfos[cacheIndex].m_islandId == island->m_islandId) {
            hknpDeactivationManager::deactivateCaches(tl, sharedData, static_cast<bool>(tl.m_world->m_deleteCachesOnDeactivation),
                                                      cacheInfos[cacheIndex].m_cache, mergedChildCacheStreamIn,
                                                      writer, childWriter, island->m_deletedCachePairs);
            ++cacheIndex;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setEndPointExclusive(&writer);
            island->m_childCollisionCaches.setEndPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setEndPoint(&writer);
            island->m_childCollisionCaches.setEndPoint(&childWriter);
        }
    }

    childWriter.finalize();
    writer.finalize();
}
}   // namespace ns_hknpCacheSorter_sortAndCopyDeactivatedCaches

// @f4 0x1418ee160  Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter.cpp:464
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCacheSorter_putCacheInfosIntoArrayForSorting {
// src: PDB facts (PC_PDB_2019 via functions_linked/classes, hknpCacheSorter.obj) and
// Havok 2013.2 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.inl:30 (Reader::advanceAndAccessNext),
// hkBlockStreamBaseIterators.inl:52 (Reader::access), hkBlockStream.inl:149 (Reader::advanceAndAccessNext(data));
// hknpCacheSorter.cpp is not in the 2013.2/2014.1 SDK trees, so the hknp types below are standalone PDB layouts.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif






class hknpMotionManager;




struct CacheInfo
{
    int m_linkIndex; // 0x0
    hknpBodyIdPair m_bodyPair; // 0x4
    const void* m_data; // 0x10
};


struct hknpCollisionCache
{
    hknpBodyId m_bodyA; // 0x0
    hknpBodyId m_bodyB; // 0x4
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type; // 0x8
    unsigned char m_sizeDiv16; // 0x9
    unsigned char m_scratch[2]; // 0xa
    unsigned short m_linearTim; // 0xc
    hkFlags<void, unsigned short> m_qualityFlagsOrTriggerFlags; // 0xe
    int getSizeInBytes() const { return m_sizeDiv16 << 4; }
};

namespace hkBlockStreamBase {
struct Block;
class Reader
{
public:
    const void* access()
    {
        return m_currentByteLocation;
    }
protected:
    const void* advanceAndAccessNext(int thisElemSize)
    {
        m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
        if (m_numElementsToReadInThisBlock > 0)
        {
            const char* nextLocation = m_currentByteLocation + thisElemSize;
            m_currentByteLocation = nextLocation;
            return nextLocation;
        }
        else
        {
            return advanceToNewBlock();
        }
    }
    const void* advanceToNewBlock();
    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
};
}

template<class T>
class hkBlockStream
{
public:
    class Reader : public hkBlockStreamBase::Reader
    {
    public:
        const T* access() { return (const T*)hkBlockStreamBase::Reader::access(); }
        const T* advanceAndAccessNext(const T* data) { return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(data->getSizeInBytes()); }
    };
};


class hknpWorld;

class hknpBodyManager
{
public:
    hknpWorld* m_world; // 0x0
    hknpMotionManager* m_motionManager; // 0x8
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies; // 0x10
};

class hknpWorld
{
public:
    unsigned char pad_0000[16];
    hknpBodyManager m_bodyManager; // 0x10
    unsigned char pad_0030[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world; // 0x0
};

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(hknpWorld* world, hknpBodyId bodyId)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

void hknpCacheSorter_putCacheInfosIntoArrayForSorting(const hknpSimulationThreadContext& tl, hkArray<CacheInfo, hkContainerHeapAllocator>& cacheInfos, hkBlockStream<hknpCollisionCache>::Reader& reader)
{
    const hknpCollisionCache* cache = reader.access();
    while (cache)
    {
        CacheInfo& cacheInfo = *cacheInfos.expandByUnchecked(1);
        hknpBodyId bodyIdA = cache->m_bodyA;
        hknpBodyId bodyIdB = cache->m_bodyB;
        cacheInfo.m_bodyPair.m_bodyA = bodyIdA;
        cacheInfo.m_bodyPair.m_bodyB = bodyIdB;
        cacheInfo.m_data = cache;

        const hknpBody& bodyA = hkl_getBody(tl.m_world, bodyIdA);
        const hknpBody& bodyB = hkl_getBody(tl.m_world, bodyIdB);

        if (0 == (bodyA.m_flags.get() & 9))
            cacheInfo.m_linkIndex = (int)bodyA.m_indexIntoActiveListOrDeactivatedIslandId;
        else
            cacheInfo.m_linkIndex = (int)bodyB.m_indexIntoActiveListOrDeactivatedIslandId;

        cache = reader.advanceAndAccessNext(cache);
    }
}
}   // namespace ns_hknpCacheSorter_putCacheInfosIntoArrayForSorting
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ee2c0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_CacheInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_CacheInfo(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 24);
}
}   // namespace ns_hkAllocateStack_CacheInfo

// @f4 0x1418ee310  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_CacheInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap8ee310
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap8ee310* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 24-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_CacheInfo(void* ptr, int n)
{
	int size = (n * 24 + 0x7f) & ~0x7f;
	ScrapHeap8ee310* heap = static_cast<ScrapHeap8ee310*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(ptr) + aligned == heap->m_top && heap->m_floor != ptr) {
		heap->m_top = static_cast<char*>(ptr);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_CacheInfo

// @f4 0x1418ee3a0  Havok/common/base/algorithm/sort/hkSort.inl:143
// src: PC_PDB_2019 0x1418ee3a0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The element the sort orders.
struct CacheInfo;


// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_CacheInfo(CacheInfo* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_CacheInfo_A0x00f55e97_CacheInfo_CompareBodyIds(CacheInfo* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_CacheInfo(pArr, 0, iSize - 1, cmpLess);
}

// @f4 0x1418ee3c0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo {
// src: REASONED - hkAlgorithm::quickSort over an element type in an anonymous namespace; the shared
// map holds no name for the element or for the recursive helper, so both are placed by address.

struct CacheInfo
{
};

class LessCacheInfo
{
public:
    unsigned char m_compare;   // 0x00
};

void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *pArr, int iLow, int iHigh, unsigned char cmpLess);

void hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *pArr, int iSize, LessCacheInfo cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(pArr, 0, iSize - 1, cmpLess.m_compare);
}
}   // namespace ns_hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo

// @f4 0x1418ee3e0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo {


struct CacheInfo
{
	int m_linkIndex;
	hknpBodyIdPair m_bodyPair;
	const void* m_data;
};

struct CompareBodyIds
{
	bool operator()(const CacheInfo& a, const CacheInfo& b) const
	{
		return *(const unsigned __int64*)&a.m_bodyPair < *(const unsigned __int64*)&b.m_bodyPair;
	}
};

// src: PC_PDB_2019 0x1418ee3e0
void hkAlgorithm_quickSortRecursive_CacheInfo(CacheInfo* pArr, int d, int h, CompareBodyIds cmpLess)
{
	int i, j;
	__declspec(align(16)) CacheInfo str;
begin:
	i = h;
	j = d;

	str = pArr[(d + h) >> 1];

	do
	{
		while (cmpLess(pArr[j], str)) { j++; }
		while (cmpLess(str, pArr[i])) { i--; }

		if (i >= j)
		{
			if (i != j)
			{
				__declspec(align(16)) CacheInfo zal;
				CacheInfo& pi = pArr[i];
				CacheInfo& pj = pArr[j];
				zal = pi; pi = pj, pj = zal;
			}

			i--;
			j++;
		}
	} while (j <= i);

	if (d < i)
	{
		hkAlgorithm_quickSortRecursive_CacheInfo(pArr, d, i, cmpLess);
	}

	if (j < h)
	{
		d = j;
		goto begin;
	}
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo

// @f4 0x1418ee560  Havok/common/base/algorithm/sort/hkSort.inl:92
#pragma push_macro("HK_ALIGN16")
namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo {
#define HK_ALIGN16(x) __declspec(align(16)) x

// src: PDB 1.10.155
struct CacheInfo
{
    int m_linkIndex;
    unsigned int m_bodyAValue;
    unsigned int m_bodyBValue;
    const void* m_data;

    CacheInfo() {}

    CacheInfo(const CacheInfo& o)
        : m_linkIndex(o.m_linkIndex), m_bodyAValue(o.m_bodyAValue),
          m_bodyBValue(o.m_bodyBValue), m_data(o.m_data)
    {
    }

    CacheInfo& operator=(const CacheInfo& o)
    {
        m_linkIndex = o.m_linkIndex;
        m_bodyAValue = o.m_bodyAValue;
        m_bodyBValue = o.m_bodyBValue;
        m_data = o.m_data;
        return *this;
    }
};

// src: PDB 1.10.155
struct CacheInfoLess
{
    int operator()(const CacheInfo& a, const CacheInfo& b) const
    {
        if (a.m_linkIndex != b.m_linkIndex)
            return a.m_linkIndex < b.m_linkIndex;
        return *(const unsigned long long*)&a.m_bodyAValue < *(const unsigned long long*)&b.m_bodyAValue;
    }
};

void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo* pArr, int d, int h, CacheInfoLess cmpLess) // src: PC_PDB_2019 0x1418ee560
{
    int i, j;
    HK_ALIGN16(CacheInfo str);

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str))
            ++j;
        while (cmpLess(str, pArr[i]))
            --i;

        if (i >= j)
        {
            if (i != j)
            {
                HK_ALIGN16(CacheInfo zal);
                CacheInfo& pi = pArr[i];
                CacheInfo& pj = pArr[j];
                zal = pi;
                pi = pj, pj = zal;
            }
            --i;
            ++j;
        }
    } while (j <= i);

    if (d < i)
        hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(pArr, d, i, cmpLess);

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo
#pragma pop_macro("HK_ALIGN16")

// @f4 0x1418ee770  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_CacheInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot holding the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stack-like (last in, first out) allocator: bump pointer inside the current slab.
class hkLifoAllocator
{

public:
    virtual ~hkLifoAllocator();

    void* BlockAlloc(int numBytes)
    {
        int alignedSize = (numBytes + 127) & ~127;
        void* block = m_cur;
        void* next = static_cast<char*>(block) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            block = allocateFromNewSlab(alignedSize);
        }
        return block;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_data;      // +0x08
    int m_slabSize;    // +0x10
    void* m_cur;       // +0x18
    void* m_end;       // +0x20
};

// Per-thread memory router; its stack allocator is the first member.
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;

    static hkMemoryRouter& GetThreadRouter() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
};

template <class T>
inline T* AllocateStack(int count)
{
    return static_cast<T*>(hkMemoryRouter::GetThreadRouter().stack().BlockAlloc(count * static_cast<int>(sizeof(T))));
}


template <class T, class Allocator>
class hkArray
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace
{
    struct CacheInfo
    {
        void* m_cache;
        int m_key;
        int m_index;
        void* m_extra;
    };
}

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418ee770
template <>
hkLocalArray<CacheInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    CacheInfo* memory = capacity ? AllocateStack<CacheInfo>(capacity) : 0;
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_CacheInfo_ctor

// @f4 0x1418ee800  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_CacheInfo_ctor {
// src: PC_PDB_2019 0x1418ee800
// hkLocalBuffer<`anonymous namespace'::CacheInfo>::hkLocalBuffer

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

namespace
{
class CacheInfo
{
public:
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<CacheInfo>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_CacheInfo_ctor

// @f4 0x1418ee890  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418ee890)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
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
}   // namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418ee900  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_CacheInfo_dtor {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is
// the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class LifoStack
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class MemRouter
{
public:
    static MemRouter& getInstance() { return *(MemRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    LifoStack& stack() { return m_stack; }

    LifoStack m_stack;   // 00
};

template <class T>
void LocalHkDeallocateStack(T* p, int n)
{
    MemRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0x18];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class LocalHkArray
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~LocalHkArray() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class LocalHkLocalArray : public LocalHkArray<T>
{
public:
    ~LocalHkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        LocalHkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class LocalHkLocalArray<Element>;
}   // namespace ns_hkLocalArray_CacheInfo_dtor

// @f4 0x1418ee9c0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_CacheInfo_dtor {
// Thread-local heap state used by the scrap-allocation fast path.
struct ScrapHeapTls {
    uint64_t unk00;
    uint64_t unk08;
    int capacity;          // 0x10: largest scrap block this heap can serve
    int unk14;
    char* cacheEnd;        // 0x18: end of the last cached allocation
    uint64_t unk20;
    char* currentBlock;    // 0x28: block currently owned by this heap
};

// A scrap request: the buffer to place and its element count.
struct ScrapRequest {
    char* data;            // 0x00
    int count;             // 0x08
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkLifoAllocator_slowBlockFree(void* tls, char* data, int aligned);

void hkLocalBuffer_CacheInfo_dtor(ScrapRequest* request)
{
    int count = request->count;
    char* data = request->data;
    uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;

    // Round the 24-byte-per-element request up to a 128-byte block.
    int rounded = ((count + count + count) * 8 + 127) & ~127;

    ScrapHeapTls* tls = (ScrapHeapTls*)TlsGetValue(tlsIndex);
    int aligned = (rounded + 15) & ~15;

    // Reuse the cached block when it still ends exactly at this buffer and
    // the buffer is not already the heap's current block; otherwise grow.
    if (rounded > tls->capacity ||
        data + aligned != tls->cacheEnd ||
        tls->currentBlock == data)
    {
        hkLifoAllocator_slowBlockFree(tls, data, aligned);
    }
    else
    {
        tls->cacheEnd = data;
    }
}
}   // namespace ns_hkLocalBuffer_CacheInfo_dtor

// @f4 0x1418eeb00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_CacheInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x1418eeb00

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_CacheInfo_clearAndDeallocate

// @f4 0x1418eeb70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418eeb70)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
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
}   // namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418eec40  Havok/common/base/container/blockstream/hkBlockStreamBaseRange.inl:70
namespace ns_hkBlockStreamBase_Range_setEndPointExclusive {
struct Writer {
    uint8_t unk00[0x10];
    int32_t m_currentByteLocation;
};

void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Writer* data);
void hkBlockStreamBase_Range_setEndPoint(void* object, Writer* data);

void hkBlockStreamBase_Range_setEndPointExclusive(void* object, Writer* it)
{
    if (it->m_currentByteLocation != 0) {
        it->m_currentByteLocation = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock(it);
    }
    return hkBlockStreamBase_Range_setEndPoint(object, it);
}
}   // namespace ns_hkBlockStreamBase_Range_setEndPointExclusive

// @f4 0x1418eec80  Havok/common/base/container/blockstream/hkBlockStreamBaseRange.inl:64
namespace ns_hkBlockStreamBase_Range_setStartPointExclusive {
struct Data;

struct Writer {
    void* m_blockStream;
    void* m_currentBlock;
    uint32_t m_currentByteLocation;
    uint32_t m_currentBlockNumElems;
};

struct Range {
    void* m_startBlock;
    uint16_t m_startByteLocation;
    uint16_t m_startBlockNumElements;
    int32_t m_numElements;
    void setStartPointExclusive(Writer* source);
};
void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Data*);

void Range::setStartPointExclusive(Writer* it)
{
    if (it->m_currentByteLocation != 0)
    {
        it->m_currentByteLocation = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock((Data*)it);
    }

    int32_t offset = *(int32_t*)((uint8_t*)*(void**)it + 8);
    offset += it->m_currentBlockNumElems;

    m_startBlock = it->m_currentBlock;
    m_startByteLocation = (uint16_t)it->m_currentByteLocation;
    m_startBlockNumElements = (uint16_t)it->m_currentBlockNumElems;
    m_numElements = -offset;
}
}   // namespace ns_hkBlockStreamBase_Range_setStartPointExclusive
