// Functions of Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <windows.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "fields/hknpWorld.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

// @f4 0x14176e300  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:99
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCollisionCacheManager_filterBodyPairs {
#define HK_DISABLE_MATH_CONSTRUCTORS





struct hknpBody
{
    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    char m_pad0[0x40];
    unsigned int m_flags;               // +0x40
    char m_pad44[0x6c - 0x44];
    unsigned int m_broadPhaseId;        // +0x6c
    char m_pad70[0x90 - 0x70];
};

struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair, hkContainerHeapAllocator>& pairs);
};

// src: PC_PDB_2019 0x14176e300
void hknpCollisionCacheManager::filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair, hkContainerHeapAllocator>& pairs)
{
    int numOut = 0;
    const int numPairs = pairs.getSize();
    for (int i = 0; i < numPairs; i++)
    {
        const hknpBodyIdPair& pair = pairs[i];
        const hknpBody& bodyA = world->getBody(pair.m_bodyA);
        if (bodyA.isValid() && bodyA.isAddedToWorld())
        {
            const hknpBody& bodyB = world->getBody(pair.m_bodyB);
            if (bodyB.isValid() && bodyB.isAddedToWorld())
            {
                pairs[numOut++] = pair;
            }
        }
    }
    pairs.setSize(numOut);
}
}   // namespace ns_hknpCollisionCacheManager_filterBodyPairs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14176e450  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:123
namespace ns_hknpCollisionCacheManager_appendBodyPairsToStream {
struct hknpBodyIdPair {
    int32_t m_bodyA;
    int32_t m_bodyB;
};

struct PointArray {
    hknpBodyIdPair* items;
    int32_t count;
};

struct Object2 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

void hkBlockStreamBase_Writer_setToEndOfStream(Object2* buffer, void* source);
uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object2* buffer);
void hkBlockStreamBase_Writer_finalize(Object2* buffer);

void hknpCollisionCacheManager_appendBodyPairsToStream(void* threadBlockAllocator, PointArray* pairs)
{
    Object2 pairWriter;
    pairWriter.unk00 = 0;
    hkBlockStreamBase_Writer_setToEndOfStream(&pairWriter, threadBlockAllocator);

    for (int32_t i = 0; i < pairs->count; ++i)
    {
        uint8_t* dest;
        uint32_t offset = pairWriter.unk10;
        if ((int32_t)(offset + 8) <= 0xfe0)
        {
            uint8_t* base = pairWriter.data + 0x20;
            dest = base + (int32_t)offset;
        }
        else
        {
            dest = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&pairWriter);
        }

        hknpBodyIdPair* src = &pairs->items[i];
        *(int32_t*)dest = src->m_bodyA;
        *(int32_t*)(dest + 4) = src->m_bodyB;

        ++pairWriter.unk14;
        pairWriter.unk10 += 8;
    }

    hkBlockStreamBase_Writer_finalize(&pairWriter);
}
}   // namespace ns_hknpCollisionCacheManager_appendBodyPairsToStream

// @f4 0x14176e4f0  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:19
namespace ns_hknpCollisionCacheManager_ctor {
// src: PC_PDB_2019 0x14176e4f0
// hknpCollisionCacheManager: twelve collision cache block streams, the forced new body pairs and three link-cell
// grids of stream ranges (Havok/Physics/Physics/Dynamics/World/CacheManager/hknpCollisionCacheManager.cpp).

class hkMemoryAllocator;


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// default-constructs n elements in place
template <typename T>
__forceinline void hkArrayUtil_construct(T* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new ((t + i)) T;
    }
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    hkArray(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    __forceinline void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void setSize(int n)
    {
        reserve(n);
        hkArrayUtil_construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

// an array whose first N elements live in the object; storage starts 0x20 bytes after the array header
template <typename T, int N>
struct hkInplaceArray : public hkArray<T>
{
    hkInplaceArray() : hkArray<T>(m_storage, 0, N) {}

    char m_storagePad[0x10];
    T m_storage[N];
};

namespace hkBlockStreamBase
{
    struct Block;

    struct Range
    {
        Block* m_startBlock;
        int m_startByteLocation;
        int m_numElements;

        Range() : m_numElements(0) {}
        void setEmpty() { m_startBlock = 0; m_numElements = 0; }
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);

        char m_header[0x20];
        hkInplaceArray<Block*, 24> m_blocks;
    };
}


class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

template <typename T>
struct hknpGrid
{
    hkArray<T> m_entries;

    __forceinline void setSize(int size)
    {
        m_entries.setSize(size);
        for (int i = 0; i < m_entries.getSize(); i++)
        {
            m_entries[i].setEmpty();
        }
    }
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells);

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
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

hknpCollisionCacheManager::hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells)
{
    m_cacheStream.initBlockStream(tlAllocator);
    m_newCacheStream.initBlockStream(tlAllocator);
    m_mergeCacheStream.initBlockStream(tlAllocator);
    m_newUserCacheStream.initBlockStream(tlAllocator);
    m_inactiveCacheStream.initBlockStream(tlAllocator);
    m_crossGridCacheStream.initBlockStream(tlAllocator);

    m_cacheGrid.setSize(numLinkCells);
    m_mergeCacheGrid.setSize(numLinkCells);

    m_childCacheStream.initBlockStream(tlAllocator);
    m_newChildCacheStream.initBlockStream(tlAllocator);
    m_mergeChildCacheStream.initBlockStream(tlAllocator);
    m_newUserChildCacheStream.initBlockStream(tlAllocator);
    m_inactiveChildCacheStream.initBlockStream(tlAllocator);
    m_crossGridChildCacheStream.initBlockStream(tlAllocator);
}
}   // namespace ns_hknpCollisionCacheManager_ctor

// @f4 0x14176ed70  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:47
struct hknpCollisionCacheManager;

struct hknpCollisionCacheManager
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0xff];
    unsigned char m600; // +0x600
    uint8_t pad601[0xff];
    unsigned char m700; // +0x700
    uint8_t pad701[0xff];
    unsigned char m800; // +0x800
    uint8_t pad801[0xff];
    unsigned char m900; // +0x900
    uint8_t pad901[0xff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0xff];
    unsigned char mb00; // +0xb00
    void clear(hkThreadLocalBlockStreamAllocator* apArg2);
};

void hkBlockStreamBase_Stream_clear(void*, void*);

void hknpCollisionCacheManager::clear(hkThreadLocalBlockStreamAllocator* apArg2)
{
    hkBlockStreamBase_Stream_clear(this, apArg2);
    hkBlockStreamBase_Stream_clear(&m400, apArg2);
    hkBlockStreamBase_Stream_clear(&m200, apArg2);
    hkBlockStreamBase_Stream_clear(&m800, apArg2);
    hkBlockStreamBase_Stream_clear(&m600, apArg2);
    hkBlockStreamBase_Stream_clear(&ma00, apArg2);
    hkBlockStreamBase_Stream_clear(&m100, apArg2);
    hkBlockStreamBase_Stream_clear(&m500, apArg2);
    hkBlockStreamBase_Stream_clear(&m300, apArg2);
    hkBlockStreamBase_Stream_clear(&m900, apArg2);
    hkBlockStreamBase_Stream_clear(&m700, apArg2);
    hkBlockStreamBase_Stream_clear(&mb00, apArg2);
}

// @f4 0x14176ee40  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:65
extern void hkBlockStreamBase_Writer_setToEndOfStream(uint64_t, uint64_t, uint64_t);
extern void hkBlockStreamBase_Writer_finalize(uint64_t);
extern void hknpCollisionDispatcher_dispatchBodyPairs(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCollisionCacheManager_dispatchBodyPairs(int64_t self,int64_t world,uint64_t threadBlockAllocator,uint64_t newBodyPairsRange, uint64_t cacheRangesOut)
{
  uint64_t buffer38 [6];

  buffer38[0] = 0;
  hkBlockStreamBase_Writer_setToEndOfStream((uint64_t)(buffer38), (uint64_t)(threadBlockAllocator), (uint64_t)(self + 0x400));
  hknpCollisionDispatcher_dispatchBodyPairs((uint64_t)(*(uint64_t *)&((fields::hknpWorld *)world)->m_collisionDispatcher), (uint64_t)(world), (uint64_t)(newBodyPairsRange), (uint64_t)(buffer38), (uint64_t)(cacheRangesOut));
  hkBlockStreamBase_Writer_finalize((uint64_t)(buffer38));
  return;
}

// @f4 0x14176eeb0  Havok/physics/physics/dynamics/world/cachemanager/hknpCollisionCacheManager.cpp:73
namespace ns_hknpCollisionCacheManager_sortNewCaches {

namespace hkBlockStreamBase {
class Range { public:
    void* m_blocks;
    int m_a;
    int m_numBlocks;
};
class Stream { public:
    void* m_allocator;
    int m_numTotalElements;
    int m_pad;
    char m_rest[0xf0];
    void reset(hkThreadLocalBlockStreamAllocator* __restrict a);
    void append(hkThreadLocalBlockStreamAllocator* __restrict a, Stream* s);
};
}

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

template <class T> class hknpGrid { public:
    T* m_data;
    int m_size;
    int m_cap;
    int m_pad;
};

class hknpSimulationThreadContext { public:
    char pad[0x278];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpCollisionCacheSorter { public:
    static void sortCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* a,
                           hknpCollisionCacheStream* b, hknpGrid<hkBlockStreamBase::Range>* g,
                           hknpGrid<hkBlockStreamBase::Range>* g2);
};

class hknpCollisionCacheManager { public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    char m_pad[0xc20 - 0x600];
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    void sortNewCaches(const hknpSimulationThreadContext& threadContext);
};

// src: PC_PDB_2019 0x14176eeb0
void hknpCollisionCacheManager::sortNewCaches(const hknpSimulationThreadContext& threadContext)
{
    if (m_newCacheStream.m_numTotalElements) {
        hknpGrid<hkBlockStreamBase::Range>& grid = m_mergeCacheGrid;
        for (int i = 0; i < grid.m_size; ++i) {
            hkBlockStreamBase::Range& r = grid.m_data[i];
            r.m_blocks = 0;
            r.m_numBlocks = 0;
        }
        hknpCollisionCacheSorter::sortCaches(threadContext, &m_newCacheStream, &m_newChildCacheStream, &grid, 0);
        m_mergeCacheStream.append(threadContext.m_tempAllocator, &m_newCacheStream);
        m_mergeChildCacheStream.append(threadContext.m_tempAllocator, &m_newChildCacheStream);
        m_newCacheStream.reset(threadContext.m_tempAllocator);
        m_newChildCacheStream.reset(threadContext.m_tempAllocator);
    }
}
}   // namespace ns_hknpCollisionCacheManager_sortNewCaches

// @f4 0x14176f070  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpCollisionCacheManager {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f070)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_dtor_hknpCollisionCacheManager

// @f4 0x14176f0e0
namespace ns_hknpGrid_hkBlockStreamBase_Range_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f0e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hknpGrid_hkBlockStreamBase_Range_dtor

// @f4 0x14176f160  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkBlockStreamBase_Range_clearAndDeallocate_hknpCollisionCacheManager {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14176f160)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_clearAndDeallocate_hknpCollisionCacheManager

// @f4 0x14176f1c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkBlockStreamBase_Range_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14176f1c0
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
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_reserve

// @f4 0x14176f210  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkBlockStreamBase_Range_setSize {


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
    // src: PC_PDB_2019 0x14176f210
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

template void hkArrayBase<hkBlockStreamBase::Range>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_setSize

// @f4 0x14176f2a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCollisionCacheManager {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f2a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpCollisionCacheManager

// @f4 0x14176f310  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_setSize {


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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14176f310
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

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

template void hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkBlockStreamBase_Range_hkContainerHeapAllocator_setSize

// @f4 0x14176f390  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:29
struct Elem16 {
    void* m_ptr;
    int m_8;
    int m_c;
    Elem16() : m_c(0) {}
};

void hknpGrid_hkBlockStreamBase_Range_setSize(hkArray<Elem16>* arr, int n) {
    arr->setSize(n);
    for (int i = 0; i < arr->getSize(); ++i) {
        Elem16& e = (*arr)[i];
        e.m_ptr = 0;
        e.m_c = 0;
    }
}
