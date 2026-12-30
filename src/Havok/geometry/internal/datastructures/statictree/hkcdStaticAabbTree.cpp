// Functions of Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <hkPlanarPrelude.h>
#include <intrin.h>
#include "hkcdRay.h"
#include <cstdint>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/SlotPair.h"
#include "shared/ThreadData.h"
#include "hkbGeneratorOutput.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x141f3c8a0  Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree.cpp:27
namespace ns_hkcdStaticAabbTree_ctor {
struct hkcdStaticAabbTree;

struct hkcdStaticAabbTree
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m_shouldDeleteTree; // +0x10
};

extern unsigned char hkcdStaticAabbTree_vftable[];

hkcdStaticAabbTree* hkcdStaticAabbTree_ctor(hkcdStaticAabbTree* apArg1, int f)
{
    apArg1->m0 = hkcdStaticAabbTree_vftable;
    if (f != 0)
    {
        apArg1->m_shouldDeleteTree = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace ns_hkcdStaticAabbTree_ctor

// @f4 0x141f3c8d0  Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree.cpp:35
namespace ns_hkcdStaticAabbTree_dtor {
struct hkcdStaticAabbTree;

struct hkcdStaticAabbTree
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m_shouldDeleteTree; // +0x10
    uint8_t pad11[0x7];
    void* m_treePtr; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdStaticAabbTree_vftable[];
void hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_dtor(void*, int);

void* hkcdStaticAabbTree_dtor(hkcdStaticAabbTree* apArg1)
{
    apArg1->m0 = hkcdStaticAabbTree_vftable;
    if (apArg1->m_treePtr != 0)
    {
        if (apArg1->m_shouldDeleteTree != 0)
        {
            hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_dtor(apArg1->m_treePtr, 1);
        }
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdStaticAabbTree_dtor

// @f4 0x141f3c920  Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree.cpp:43
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern const hkVector4 g_vectorfConstants_33_m128_f32_0;

namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

struct NodeAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class DynamicStorage6
{
    hkArray<Codec3Axis6, NodeAllocator> m_nodes;

protected:
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    template <class DynamicTree>
    void convertFromDynamicTree(const DynamicTree& tree);
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
public:
    inline DefaultTreeStorage6()
    {
        m_domain.m_min = g_vectorfConstants_33_m128_f32_0;
        m_domain.m_max.setNeg<4>(m_domain.m_min);
    }

    static inline void* operator new(hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router.heap().blockAlloc(static_cast<int>(size));
    }

    static inline void operator delete(void* block, hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router.heap().blockFree(block, static_cast<int>(size));
    }
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
    friend class hkcdStaticAabbTree;

    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

class hkcdStaticAabbTree : public hkReferencedObject
{
public:
    void buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree);

private:
    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

// src: PC_PDB_2019 0x141f3c920
void hkcdStaticAabbTree::buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree)
{
    using hkcdStaticTree::DefaultTreeStorage6;
    delete static_cast<DefaultTreeStorage6*>(m_treePtr);
    DefaultTreeStorage6* tree = new DefaultTreeStorage6;
    m_treePtr = tree;
    tree->convertFromDynamicTree(*static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(dynTree->m_treePtr));
}

// @f4 0x141f3ca50  Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree.cpp:84
namespace ns_hkcdStaticAabbTree_queryAabb {
struct hkcdStaticAabbTree;

struct hkcdStaticAabbTree
{
    uint8_t pad0[0x18];
    void* m_treePtr; // +0x18
    void queryAabb(void* apArg2, void* apArg3);
};

void hkcdAabbTree_queryAabbHits_hkcdStaticTree_DefaultTreeStorage6(void*, void*, void*, void*);

void hkcdStaticAabbTree::queryAabb(void* aabb, void* hits)
{
    __int64 tmp;
    hkcdAabbTree_queryAabbHits_hkcdStaticTree_DefaultTreeStorage6(&tmp, m_treePtr, aabb, hits);
}
}   // namespace ns_hkcdStaticAabbTree_queryAabb

// @f4 0x141f3cb50  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:240
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdStaticTree_WrappedAabbHitsQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}


struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_WrappedAabbHitsQuery(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141f3cb50
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap masterQuery;
    masterQuery.query = query;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_WrappedAabbHitsQuery(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdStaticTree_WrappedAabbHitsQuery

// @f4 0x141f3cc90  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkcdStaticTree {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery(void* tree, void* stack, void* query);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Aabb {
    __m128 min;
    __m128 max;
};
struct Query {
    void* cb;
    uint32_t flag;
    uint32_t pad0c;
    Aabb aabb;
};

// Runs a Havok tree AABB overlap query with early-exit support using a LIFO stack.
// src: PC_PDB_2019 0x141f3cc90
void TreeQuery(void* tree, const Aabb* aabb, void* query) {
    Query masterQuery;
    masterQuery.cb = query;
    masterQuery.flag = 1;
    masterQuery.aabb = *aabb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery(tree, &stack, &masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkcdStaticTree

// @f4 0x141f3cde0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:448
namespace ns_hkcdTreeQueries_allPairs_hkcdStaticAabbTree {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary_DefaultTreeStorage6(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[96];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary tree query.
// src: PC_PDB_2019 0x141f3cde0
void hkcdStaticTree_allPairs_self(void* tree, void* query) {
    void* localCb = query;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTreeStorage6(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdStaticAabbTree

// @f4 0x141f3cf30  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:457
namespace ns_hkcdTreeQueries_allPairs_hkcdStaticAabbTree_2 {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary_DefaultTreeStorage6(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[96];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a two-tree binary overlap query.
// src: PC_PDB_2019 0x141f3cf30
void hkcdStaticTree_allPairs_pair(void* treeA, void* treeB, void* query) {
    void* localCb = query;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTreeStorage6(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdStaticAabbTree_2

// @f4 0x141f3d080  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:221
namespace ns_hkcdTreeQueries_binary_hkcdStaticTree_DefaultTreeStorage6_AllPairsWrapper {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary_DefaultTreeStorage6(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[96];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f3d080
void hkcdDynamicTree_binary(bool self, void* treeA, void* treeB, void* query, void* rootContextA, void* rootContextB) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTreeStorage6(self, treeA, treeB, &stack, query, rootContextA, rootContextB);
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdStaticTree_DefaultTreeStorage6_AllPairsWrapper

// @f4 0x141f3d1f0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_binary_hkcdStaticTree_DefaultTreeStorage6_SlotPair {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree {
struct Codec3Axis {
  hkUint8 m_xyz[3];
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  static __forceinline void unpack(const hkAabb &parent,
                                   const Codec3Axis &leftNode,
                                   const Codec3Axis &rightNode, hkAabb &leftOut,
                                   hkAabb &rightOut) {
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    const hkIntVector &mask = hkcdStaticTree_Codec3Axis_v_mask;

    hkIntVector v0;
    v0.loadNotAligned<1>((const hkUint32 *)leftNode.m_xyz);
    v0.setSplit8To32(v0);
    hkIntVector hi0;
    hi0.setShiftRight32<4>(v0);
    hkIntVector lo0;
    lo0.setAnd(v0, mask);

    hkIntVector v1;
    v1.loadNotAligned<1>((const hkUint32 *)rightNode.m_xyz);
    v1.setSplit8To32(v1);
    hkIntVector hi1;
    hi1.setShiftRight32<4>(v1);
    hkIntVector lo1;
    lo1.setAnd(v1, mask);

    hkVector4f fLo0, fHi0, fLo1, fHi1;
    hi0.convertS32ToF32(fHi0);
    lo0.convertS32ToF32(fLo0);
    hi1.convertS32ToF32(fHi1);
    lo1.convertS32ToF32(fLo1);

    fLo0.mul(fLo0);
    fHi0.mul(fHi0);
    fLo1.mul(fLo1);
    fHi1.mul(fHi1);
    leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
    leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
    rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
    rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
  }
};

struct Codec3Axis6 : Codec3Axis {
  hkUint8 m_hiData;
  hkUint16 m_loData;
  hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  __forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
  __forceinline int getDelta() const {
    return m_loData | ((m_hiData & 0x7F) << 16);
  }
  __forceinline int getData() const { return m_loData | (m_hiData << 16); }
};

template <typename CODEC> struct DynamicStorage {
  typedef CODEC Codec;
  typedef int Handle;
  hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
  __forceinline int getNumNodes() const { return m_nodes.getSize(); }
  __forceinline const CODEC *getNode(int i, bool prefetch = true) const {
    (void)prefetch;
    return &m_nodes[i];
  }
};

class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

template <typename STORAGE> class Tree : public STORAGE {
public:
  typedef typename STORAGE::Codec Codec;
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    const Codec *m_node;
  };
  hkAabb m_domain;
  __forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
  __forceinline void initializeRootContext(NodeContext &context,
                                           bool prefetch = true) const {
    context.m_aabb = m_domain;
    context.m_node = this->getNode(0, prefetch);
    context.m_index = 0;
  }
  __forceinline hkBool32 isInternal(const NodeContext &context) const {
    return context.m_node->isInternal();
  }
  __forceinline void setContextFromSlot(const Slot &slot, NodeContext &context,
                                        bool prefetch = true) const {
    context.m_aabb = slot.m_aabb;
    context.m_index = slot.m_index;
    context.m_node = this->getNode(slot.m_index, prefetch);
  }
  __forceinline void setSlotFromContext(const NodeContext &context,
                                        Slot &slot) const {
    slot = context;
  }
  __forceinline void fetchChildren(const NodeContext &parent,
                                   NodeContext *children,
                                   bool prefetch = true) const {
    const int leftIdx = (int)parent.m_index + 1;
    const int rightIdx = (int)parent.m_index + parent.m_node->getDelta() * 2;
    children[0].m_index = leftIdx;
    children[1].m_index = rightIdx;
    const Codec *left = this->getNode(leftIdx, prefetch);
    const Codec *right = this->getNode(rightIdx, prefetch);
    children[0].m_node = left;
    children[1].m_node = right;
    Codec3Axis::unpack(parent.m_aabb, *left, *right, children[0].m_aabb,
                       children[1].m_aabb);
  }
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hkcdAabbTreeQueries {
class AllPairsCollector {
public:
  virtual ~AllPairsCollector();
  virtual void addPair(hkUint32, const hkAabb &, hkUint32, const hkAabb &);
};
}

template <class Tree> struct WrappedAllPairsQuery {
  hkcdAabbTreeQueries::AllPairsCollector *m_collector;
  __forceinline void processLeaves(const typename Tree::NodeContext &a,
                                   const typename Tree::NodeContext &b) {
    m_collector->addPair(a.m_node->getData(), a.m_aabb,
                         b.m_node->getData(), b.m_aabb);
  }
};

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Pair> struct Dynamic {
  hkArray<Pair> m_stack;
  template <class SlotA, class SlotB>
  __forceinline void push(const SlotA &a, const SlotB &b) {
    Pair &pair = m_stack.expandOne();
    pair.m_nodeA = a;
    pair.m_nodeB = b;
  }
  template <class SlotA, class SlotB>
  __forceinline void pop(SlotA &a, SlotB &b) {
    const Pair &pair = m_stack.back();
    m_stack.popBack();
    a = pair.m_nodeA;
    b = pair.m_nodeB;
  }
};
}

template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class A, class B> struct SlotPair {
    typename A::Slot m_nodeA;
    typename B::Slot m_nodeB;
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
  };
  template <class Q> struct AllPairsWrapper {
    Q &m_query;
    template <class A, class B>
    __forceinline hkBool32 processNodes(const A &a, const B &b) const {
      return a.m_aabb.overlaps(b.m_aabb);
    }
  };
  template <class A, class B, class Stack, class Query>
  static void binary(bool, const A &, const B &, Stack &, Query &,
                     const typename A::NodeContext *, const typename B::NodeContext *);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticTree::DefaultTreeStorage6 StaticTree;
typedef Queries::SlotPair<StaticTree, StaticTree> StaticPair;
typedef hkcdTreeQueriesStacks::Dynamic<64, StaticPair> PairStack;
typedef Queries::AllPairsWrapper<WrappedAllPairsQuery<StaticTree> > PairQuery;

// src: PC_PDB_2019 0x141f3d1f0
template <> template <>
void Queries::binary<StaticTree, StaticTree, PairStack, PairQuery>(
    bool self, const StaticTree &treeA, const StaticTree &treeB,
    PairStack &stackInstance, PairQuery &query,
    const StaticTree::NodeContext *rootContextA,
    const StaticTree::NodeContext *rootContextB) {
  StaticTree::NodeContext contextA, contextB;
  StaticTree::Slot slotA, slotB;
  if (treeA.isEmpty() | treeB.isEmpty())
    return;
  const int stackBase = stackInstance.m_stack.getSize();
  if (rootContextA)
    contextA = *rootContextA;
  else
    treeA.initializeRootContext(contextA);
  if (rootContextB)
    contextB = *rootContextB;
  else
    treeB.initializeRootContext(contextB);
  treeA.setSlotFromContext(contextA, slotA);
  treeB.setSlotFromContext(contextB, slotB);
  hkVector4Comparison upperRoot = contextB.m_aabb.m_min.lessEqual(contextA.m_aabb.m_max);
  hkVector4Comparison lowerRoot = contextA.m_aabb.m_min.lessEqual(contextB.m_aabb.m_max);
  hkVector4Comparison overlapRoot;
  overlapRoot.setAnd(lowerRoot, upperRoot);
  if (!self && !(overlapRoot.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() > 0))
    return;

  for (;;) {
    if (self && contextA.m_node == contextB.m_node) {
      if (treeA.isInternal(contextA)) {
        StaticTree::NodeContext children[2];
        treeA.fetchChildren(contextA, children);
        stackInstance.push(children[1], children[1]);
        if (query.processNodes(children[0], children[1]) > 0)
          stackInstance.push(children[0], children[1]);
        treeA.setSlotFromContext(children[0], slotA);
        treeB.setSlotFromContext(children[0], slotB);
        contextA = children[0];
        contextB = children[0];
        continue;
      }
    } else if (treeA.isInternal(contextA)) {
      StaticTree::NodeContext childrenA[2];
      treeA.fetchChildren(contextA, childrenA);
      if (treeB.isInternal(contextB)) {
        StaticTree::NodeContext childrenB[2];
        treeB.fetchChildren(contextB, childrenB);
        hkBool32 c00 = query.processNodes(childrenA[0], childrenB[0]);
        hkBool32 c01 = query.processNodes(childrenA[0], childrenB[1]);
        hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
        hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
        if (c11 > 0)
          stackInstance.push(childrenA[1], childrenB[1]);
        if (c10 > 0)
          stackInstance.push(childrenA[1], childrenB[0]);
        if (c01)
          stackInstance.push(childrenA[0], childrenB[1]);
        if (c00)
          stackInstance.push(childrenA[0], childrenB[0]);
      } else {
        const hkAabb boundsA0 = childrenA[0].m_aabb;
        const hkAabb boundsB = contextB.m_aabb;
        hkBool32 c0 = boundsA0.overlaps(boundsB);
        const hkAabb boundsA1 = childrenA[1].m_aabb;
        hkBool32 c1 = boundsA1.overlaps(boundsB);
        if (c1 > 0)
          stackInstance.push(childrenA[1], slotB);
        if (c0 > 0)
          stackInstance.push(childrenA[0], slotB);
      }
    } else if (treeB.isInternal(contextB)) {
      StaticTree::NodeContext childrenB[2];
      treeB.fetchChildren(contextB, childrenB);
      const hkAabb boundsA = contextA.m_aabb;
      hkVector4Comparison lowerLeft = boundsA.m_min.lessEqual(childrenB[0].m_aabb.m_max);
      hkVector4Comparison upperLeft = childrenB[0].m_aabb.m_min.lessEqual(boundsA.m_max);
      hkVector4Comparison overlapLeft;
      overlapLeft.setAnd(lowerLeft, upperLeft);
      hkBool32 c0 = overlapLeft.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
      hkBool32 c1 = boundsA.overlaps(childrenB[1].m_aabb);
      if (c1 > 0)
        stackInstance.push(slotA, childrenB[1]);
      if (c0 > 0)
        stackInstance.push(slotA, childrenB[0]);
    } else {
      query.m_query.processLeaves(contextA, contextB);
    }
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    stackInstance.pop(slotA, slotB);
    treeA.setContextFromSlot(slotA, contextA);
    treeB.setContextFromSlot(slotB, contextB);
  }
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdStaticTree_DefaultTreeStorage6_SlotPair
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3df10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_call_RayCastWrapper_WrappedRaycastQuery {
// twin propagate: copied from matched 0x141f3e4e0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int hkcdTreeQueries_IfProcessChildren_call_RayCastWrapper_WrappedRaycastQuery(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* c)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, c[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, c[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_RayCastWrapper_WrappedRaycastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3e4e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_RayCastWrapper_WrappedRaycastQuery {
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int hkcdTreeQueries_IfProcessChildren_Member_call_RayCastWrapper_WrappedRaycastQuery(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_RayCastWrapper_WrappedRaycastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3e610  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_SphereCastWrapper_WrappedRaycastQuery {
// src: PC_PDB_2019 0x141f3e610
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer), reached through IfProcessChildren<...>::Member::call (forced inline).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            const hkSimdReal earlyOut = m_ray.getFraction();
            hkAabb aabbs[2];
            aabbs[0] = children[0].m_aabb;
            aabbs[1] = children[1].m_aabb;
            aabbs[0].m_min.sub(m_radius);
            aabbs[0].m_max.add(m_radius);
            aabbs[1].m_min.sub(m_radius);
            aabbs[1].m_max.add(m_radius);
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContextT>(SphereCastW& q, const NodeContextT* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_SphereCastWrapper_WrappedRaycastQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3f240  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkcdStaticTree {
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

void* hkAllocateStack_hkcdStaticTree(int n)
{
    hkLifoAllocator* mem = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return mem->fastBlockAlloc(n * 96);
}
}   // namespace ns_hkAllocateStack_hkcdStaticTree

// @f4 0x141f3f290  Havok/common/base/memory/router/hkMemoryRouter.h:383
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x141f3f290
void hkDeallocateStack_DefaultTreeStorage6(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 96 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}

// @f4 0x141f3f300  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:53
namespace ns_hkcdAabbTree_castRay_hkcdStaticTree_DefaultTreeStorage6 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }


template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector; // inferred name
    unsigned int m_result; // inferred name
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
};

// src: PC_PDB_2019 0x141f3f300
template <class Tree>
unsigned int hkcdAabbTree_castRay(const void* treePtr, const hkVector4f& start,
                                  const hkVector4f& end, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    WrappedRaycastQuery<Tree> wrq = { collector, 0 };
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = start;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast(*static_cast<const Tree*>(treePtr), ray, wrq);
    return wrq.m_result;
}
template unsigned int hkcdAabbTree_castRay<hkcdStaticTree::DefaultTreeStorage6>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace ns_hkcdAabbTree_castRay_hkcdStaticTree_DefaultTreeStorage6

// @f4 0x141f3f3d0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:64
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdAabbTree_castSphere_hkcdStaticTree_DefaultTreeStorage6 {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t hkMath_hkSse_floatTwo[4];
}
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{

}
namespace hkcdStaticTree
{
class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
class RaycastCollector;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
struct hkcdRay
{
    hkVector4f m_origin;  // src: reasoned from the ray endpoints
    hkVector4f m_direction;  // src: reasoned from the endpoint difference
    hkVector4f m_invDirection;  // src: reasoned from the reciprocal direction

    // src: PC_PDB_2019 0x140027460
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction);
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic;  // src: PC_PDB_2019
}

// src: PC_PDB_2019
template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;  // src: reasoned from the collector argument
    unsigned int m_numHits;  // src: reasoned from the returned hit count

    explicit WrappedRaycastQuery(hkcdAabbTreeQueries::RaycastCollector* collector)
    {
        m_numHits = 0;
        m_collector = collector;
    }
};

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 0x141f390e0
    template <class Tree, class Query>
    static hkSimdFloat32 sphereCast(const Tree& tree, const hkcdRay& ray,
                                   const hkSimdFloat32& radius, Query& query);
};

extern "C" const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0;

inline void hkcdRay::setEndPoints(const hkVector4f& start, const hkVector4f& end,
                                  const hkSimdFloat32& fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());

    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_origin = start;
    m_direction = direction;
    m_invDirection = inverse;
}

template <class Tree>
unsigned int hkcdAabbTree_castSphere(const void* treePtr, const hkVector4f& start, const hkVector4f& end,
                                    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector);

// src: PC_PDB_2019 0x141f38110
template <>
unsigned int hkcdAabbTree_castSphere<hkcdStaticTree::DefaultTreeStorage6>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdStaticTree::DefaultTreeStorage6 Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, g_vectorfConstants_3_m128_f32_0);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace ns_hkcdAabbTree_castSphere_hkcdStaticTree_DefaultTreeStorage6
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f3f4b0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:235
void hkcdTreeQueries_allPairs_hkcdStaticTree(void* owner, void* value, void* valuePtr);

void hkcdAabbTree_getAllPairs_hkcdStaticTree_DefaultTreeStorage6(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    hkcdTreeQueries_allPairs_hkcdStaticTree(owner, value, &saved);
}

// @f4 0x141f3f4d0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:223
namespace ns_hkcdAabbTree_getAllPairs_hkcdStaticTree_DefaultTreeStorage6_hkcdStaticAabbTree_2 {
// src: PC_PDB_2019 0x141f3f4d0
// hkcdAabbTree_getAllPairs
// Wraps the collector in the query object the tree query expects and hands the whole
// tree to the all-pairs traversal.

namespace hkcdStaticTree
{
    class DefaultTreeStorage6;
}

namespace hkcdAabbTreeQueries
{
    class AllPairsCollector;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
}

template <typename TREE>
struct WrappedAllPairsQuery
{
    WrappedAllPairsQuery(hkcdAabbTreeQueries::AllPairsCollector* collector) : m_collector(collector) {}

    hkcdAabbTreeQueries::AllPairsCollector* m_collector;   // 0x00
};

template <typename STACK, int N_STACK_SIZE, int N_SIMD>
class hkcdTreeQueries
{
public:
    template <typename TREE, typename QUERY>
    static void allPairs(TREE const& tree, QUERY& query);
};

template <typename TREE>
void hkcdAabbTree_getAllPairs(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector)
{
    TREE const& tree = *static_cast<TREE const*>(treePtr);
    WrappedAllPairsQuery<TREE> query(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::allPairs(tree, query);
}

template void hkcdAabbTree_getAllPairs<hkcdStaticTree::DefaultTreeStorage6>(void const* treePtr, hkcdAabbTreeQueries::AllPairsCollector* collector);
}   // namespace ns_hkcdAabbTree_getAllPairs_hkcdStaticTree_DefaultTreeStorage6_hkcdStaticAabbTree_2

// @f4 0x141f3f4f0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:188
namespace ns_hkcdAabbTree_getClosestPoint_hkcdStaticTree_DefaultTreeStorage6 {


namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery
{
    unsigned int m_closestKey;
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    __forceinline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_closestKey(0xffffffff), m_collector(collector)
    {
    }
};

template <typename Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        const TreeStorage& tree,
        const hkVector4f& point,
        Query& query,
        const hkSimdFloat32& maxDistanceSquared);
};

// src: PC_PDB_2019 0x141f3f4f0
template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_closestPoint = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_closestPoint.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_closestPoint;
    return query.m_closestKey;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdStaticTree::DefaultTreeStorage6>(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut);
}   // namespace ns_hkcdAabbTree_getClosestPoint_hkcdStaticTree_DefaultTreeStorage6

// @f4 0x141f3f560  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:94
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdAabbTree_queryAabb_hkcdStaticTree_DefaultTreeStorage6 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbQuery {
    hkcdAabbTreeQueries::AabbCollector* m_collector;
    __forceinline explicit WrappedAabbQuery(hkcdAabbTreeQueries::AabbCollector* collector) : m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;
        int m_earlyOut;
        hkAabb m_aabb;

        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query), m_earlyOut(1)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsWithEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsWithEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
void hkcdAabbTree_queryAabb(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw();

// src: PC_PDB_2019 0x141f3f560
template <>
void hkcdAabbTree_queryAabb<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace ns_hkcdAabbTree_queryAabb_hkcdStaticTree_DefaultTreeStorage6
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f6c0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:135
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdAabbTree_queryAabbHits_hkcdStaticTree_DefaultTreeStorage6 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[16*4]; }

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) throw()
        : hkArray<T>(), m_initialCapacity(capacity)
    {
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray() throw()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data)
            this->m_size = 0;
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, bytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdAabbTreeQueries {
    class AabbCollector {
    public:
        virtual ~AabbCollector();
    };
}

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    class Tree {
    public:
        struct Slot {
            hkUint32 m_data[12];
        };
    };
    class DefaultTreeStorage6 {
    public:
        typedef Tree<DynamicStorage6>::Slot NodeHandle;
    };
}

template <class TREE>
struct WrappedAabbHitsQuery {
    hkArray<hkUint32, hkContainerTempAllocator>* m_hits;
    hkResult* m_result;
    __forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& result) : m_hits(&hits), m_result(&result) {}
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() throw() : m_stack(N) {}
        __forceinline ~Dynamic() throw() {}
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper) throw();

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query) throw()
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> wrapper(aabb, query);
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }
};

template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw();

// src: PC_PDB_2019 0x141f3f6c0
template <>
hkResult hkcdAabbTree_queryAabbHits<hkcdStaticTree::DefaultTreeStorage6>(const void* treePtr, const hkAabb& aabb, hkArray<hkUint32, hkContainerTempAllocator>& hits) throw()
{
    hkResult result = HK_SUCCESS;
    const hkcdStaticTree::DefaultTreeStorage6& tree = *static_cast<const hkcdStaticTree::DefaultTreeStorage6*>(treePtr);
    WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> wahq(hits, result);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(tree, aabb, wahq);
    return result;
}
}   // namespace ns_hkcdAabbTree_queryAabbHits_hkcdStaticTree_DefaultTreeStorage6
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f3f8d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:799
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapper_processChildren_hkcdStaticTree {
// twin propagate: copied from matched 0x141f3e4e0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f3e4e0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141f3e4e0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTreeStorage6@hkcdStaticTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTreeStorage6@hkcdStaticTree@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> >,class hkcdStaticTree::DefaultTreeStorage6>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdStaticTree::DefaultTreeStorage6> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f3e4d0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdStaticAabbTree.obj  (module hkcdStaticAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/StaticTree/hkcdStaticAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      18 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:16  (size 0x1)
class hkcdAabbTreeQueries
{
public:
    class RaycastCollector;
    // Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreequeries.h:22  (size 0x8)
    class RaycastCollector
    {
    public:
        virtual ~RaycastCollector();   // the vptr at 0 (declared only)
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:27  (size 0x10)
template<> struct WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >,hkcdStaticTree::DefaultTreeStorage6> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 6 ? 1 : -1];
typedef char hkl_off6_m_hiData[offsetof(hkl_t6, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off6_m_loData[offsetof(hkl_t6, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3 ? 1 : -1];
typedef char hkl_off7_m_xyz[offsetof(hkl_t7, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_nodes[offsetof(hkl_t8, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 48 ? 1 : -1];
typedef char hkl_off9_m_domain[offsetof(hkl_t9, m_domain) == 16 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_collector[offsetof(hkl_t10, m_collector) == 0 ? 1 : -1];
typedef char hkl_off10_m_hasHit[offsetof(hkl_t10, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 80 ? 1 : -1];
typedef char hkl_off13_m_ray[offsetof(hkl_t13, m_ray) == 16 ? 1 : -1];
typedef char hkl_off13_m_selectResult[offsetof(hkl_t13, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef hkcdRay hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 48 ? 1 : -1];
typedef char hkl_off15_m_origin[offsetof(hkl_t15, m_origin) == 0 ? 1 : -1];
typedef char hkl_off15_m_direction[offsetof(hkl_t15, m_direction) == 16 ? 1 : -1];
typedef char hkl_off15_m_invDirection[offsetof(hkl_t15, m_invDirection) == 32 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 64 ? 1 : -1];
typedef char hkl_off16_m_node[offsetof(hkl_t16, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_aabb[offsetof(hkl_t17, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off17_m_index[offsetof(hkl_t17, m_index) == 32 ? 1 : -1];
// src: Havok 2014 SDK hkcdIntersectRayAabb.inl (hkcdRayDirectionAabbIntersect, hkcdIntersectRayAabb)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkVector4 dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4 dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4 dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4 dFar;   dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdReal fraction = *fractionInOut;

    hkSimdReal nearMax = dNear.horizontalMax<3>();
    hkSimdReal farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, (hkSimdReal::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > RayCastQ;

// src: PC_PDB_2019 0x141f3e4e0
int hkcdTreeQueries_RayCastWrapper_processChildren_hkcdStaticTree(RayCastQ& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* nodes)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, nodes[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, nodes[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapper_processChildren_hkcdStaticTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3fa00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1019
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_SphereCastWrapper_processChildren_hkcdStaticTree {
// src: PC_PDB_2019 0x141f3fa00
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTreeStorage6>>::processChildren: the ray cast
// against both child AABBs expanded by the sphere radius (bit i of the result: child i hit; when both are hit,
// remember which one is nearer).
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;     // .w = the hit fraction limit
    hkVector4 m_invDirection;
};

// Private stand-in: the ray-vs-AABB slab test, split so the caller clamps the exits at the ray fraction
// (entry fraction clamped at 0; the exit slabs are returned).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

// Private stand-in: the wrapped raycast query (not read here).
template <typename TREE>
struct WrappedRaycastQuery
{
    void* m_impl;
};

// Private stand-in for the body of SphereCastWrapper::processChildren.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdSphereCastProcessChildrenStandIn(WRAPPER& w, const NODE_CONTEXT* children)
{
    hkAabb aabbs[2];
    aabbs[0] = children[0].m_aabb;
    aabbs[1] = children[1].m_aabb;
    aabbs[0].m_min.sub(w.m_radius);
    aabbs[0].m_max.add(w.m_radius);
    aabbs[1].m_min.sub(w.m_radius);
    aabbs[1].m_max.add(w.m_radius);
    const hkSimdReal& earlyOut = w.m_ray.getFraction();
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[0], entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, aabbs[1], entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
        w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children);

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > SphereCastW;
typedef hkcdStaticTree::DefaultTreeStorage6::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_SphereCastWrapper_processChildren_hkcdStaticTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3fb60  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_AabbOverlapsWithEarlyExitWrapper {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Codec3Axis6
{
    uint8_t unknown000[3];
    uint8_t value3;
    uint16_t value4;
};

struct Tree
{
    virtual void unknown000();
    virtual uint32_t processLeaf(uint32_t key);
};

struct NodeHolder
{
    Tree* unknown000;
};

struct Query
{
    uint8_t unknown000[0x30];
    Codec3Axis6* unknown030;
};

struct Wrapper
{
    NodeHolder* unknown000;
    uint32_t active;
};

void hkcdStaticTree_Tree_processLeaf_AabbOverlapsWithEarlyExitWrapper(Tree* tree, Wrapper* q, Query* leaf)
{
    if (q->active != NVAPI_INACTIVE)
    {
        NodeHolder* holder = q->unknown000;
        Codec3Axis6* node = leaf->unknown030;
        uint32_t key = ((uint32_t)node->value3 << 16) | node->value4;
        if (holder->unknown000->processLeaf(key) != 0)
        {
            q->active = NVAPI_ACTIVE;
            return;
        }
    }
    q->active = NVAPI_INACTIVE;
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_AabbOverlapsWithEarlyExitWrapper

// @f4 0x141f3fbd0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_RayCastWrapper {
struct Context;

struct RaycastCollector {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t code, Context* context, float* saved) = 0;
};

struct Inner {
    RaycastCollector* object;
    uint32_t flags;
};

struct Codec3Axis6 {
    uint8_t unk00[3];
    uint8_t code;
    uint16_t value;
};

struct Context {
    uint8_t unk00[0x30];
    Codec3Axis6* tag;
};

struct Data {
    Inner* inner;
    uint8_t unk08[0x18];
    __m128 vec;
};

uint32_t hkcdStaticTree_Tree_processLeaf_RayCastWrapper(void* unused, Data* q, Context* leaf)
{
    __m128 vec = q->vec;
    Inner* inner = q->inner;
    Codec3Axis6* tag = leaf->tag;
    RaycastCollector* object = inner->object;
    __m128 saved = _mm_shuffle_ps(vec, vec, 0xff);
    float* savedPtr = saved.m128_f32;
    uint32_t code = ((uint32_t)tag->code << 16) | tag->value;
    uint32_t result = object->unk08(code, leaf, savedPtr);
    inner->flags |= result;
    __m128 current = q->vec;
    __m128 combined = _mm_unpackhi_ps(current, _mm_load_ps(savedPtr));
    q->vec = _mm_shuffle_ps(current, combined, 0xc4);
    return result;
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_RayCastWrapper

// @f4 0x141f3fc30  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
namespace ns_hkcdStaticTree_Tree_processLeaf_SphereCastWrapper {
struct hkSimdReal {
    __m128 m_quad;
};

struct hkVector4 {
    __m128 m_quad;

    hkSimdReal getW() const {
        hkSimdReal w;
        w.m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        return w;
    }

    void setW(const hkSimdReal& w) {
        m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }
};

struct Codec3Axis6 {
    uint8_t  m_pad[3];
    uint8_t  m_type;
    uint16_t m_index;
};

struct RaycastCollector {
    virtual uint32_t castA(uint32_t key, const void* data, hkSimdReal& radius) = 0;
    virtual uint32_t castB(uint32_t key, const void* data, hkSimdReal& radius) = 0;
};

struct hkcdQueryState {
    RaycastCollector* m_query;
    uint32_t          m_flags;
};

struct hkcdSphereCastWrapper {
    hkcdQueryState* m_state;
    uint64_t        m_handle;
    hkVector4       m_offset;
    hkVector4       m_sphere;
};

struct hkcdTreeStorage {
    uint64_t               m_data0;
    uint64_t               m_data1;
    uint64_t               m_data2;
    uint64_t               m_data3;
    uint64_t               m_data4;
    uint64_t               m_data5;
    Codec3Axis6*    m_node;
};

uint32_t hkcdStaticTree_Tree_processLeaf_SphereCastWrapper(void* tree, hkcdSphereCastWrapper* q, hkcdTreeStorage* leaf)
{
    (void)tree;
    hkcdQueryState* state = q->m_state;
    RaycastCollector* query = state->m_query;
    hkSimdReal radius = q->m_sphere.getW();
    uint32_t key = ((uint32_t)leaf->m_node->m_type << 16) | leaf->m_node->m_index;
    uint32_t result = query->castB(key, leaf, radius);
    state->m_flags |= result;
    q->m_sphere.setW(radius);
    return result;
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_SphereCastWrapper

// @f4 0x141f3fca0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:539
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkcdStaticTree {
struct Codec3Axis6
{
    uint8_t aUnk00[3];
    uint8_t ucHigh;
    uint16_t usLow;

    uint32_t getData() const
    {
        return (static_cast<uint32_t>(ucHigh) << 16) | usLow;
    }
};

struct NodeContext
{
    uint8_t aUnk00[0x30];
    const Codec3Axis6* m_node;
};

struct AabbCollector
{
    virtual void VFunc00();
    virtual int processLeaf(uint32_t auiData, const NodeContext& arLeaf);
};

struct WrappedAabbQuery
{
    AabbCollector* m_pQuery;

    int processLeaf(const NodeContext& arLeaf)
    {
        return m_pQuery->processLeaf(arLeaf.m_node->getData(), arLeaf);
    }
};

struct Wrapper
{
    WrappedAabbQuery* m_query;
    uint32_t m_continue;

    void hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_WrappedAabbQuery(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141f3fca0
void Wrapper::hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_WrappedAabbQuery(const NodeContext& leaf)
{
    if (m_continue && m_query->processLeaf(leaf))
        m_continue = 1u;
    else
        m_continue = 0u;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkcdStaticTree

// @f4 0x141f3fd00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:828
struct Arg2;

struct Target {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t value, Arg2* arg, __m128* buffer) = 0;
};

struct Middle {
    Target* target;
    uint32_t flags;
};

struct Packed {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t alpha;
    uint16_t color;
};

struct Arg2 {
    uint8_t unk00[0x30];
    Packed* packed;
};

struct Outer {
    Middle* middle;
    uint8_t unk08[0x20 - 0x08];
    float values[4];
};

void hkcdTreeQueries_RayCastWrapper_processLeaf_hkcdStaticTree(Outer* outer, Arg2* leaf)
{
    Packed* packed = leaf->packed;
    __m128 initial = _mm_load_ps(outer->values);
    Middle* middle = outer->middle;
    Target* target = middle->target;
    __m128 broadcast = _mm_shuffle_ps(initial, initial, 0xff);
    __m128 buffer = broadcast;

    uint32_t value = ((uint32_t)packed->alpha << 16) | packed->color;
    uint32_t result = target->unk08(value, leaf, &buffer);
    middle->flags |= result;

    __m128 original = _mm_load_ps(outer->values);
    __m128 high = _mm_unpackhi_ps(original, buffer);
    __m128 updated = _mm_shuffle_ps(original, high, 0xc4);
    _mm_store_ps(outer->values, updated);
}

// @f4 0x141f3fd70  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1050
namespace ns_hkcdTreeQueries_SphereCastWrapper_processLeaf_hkcdStaticTree {



namespace hkcdStaticTree {
struct Codec3Axis6
{
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
};
class DynamicStorage6;
class DefaultTreeStorage6;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        char pad[0x10];
        const Codec3Axis6* m_node; // 0x30
        unsigned int m_index;
    };
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}


namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius, bool enabled = true)
    {
        if (!enabled)
            return;
        hkSimdFloat32 fraction;
        fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
        m_hasHit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
        __m128 d = ray.m_direction.m_quad;
        ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
    }
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};


namespace hkcdTreeQueriesStacks { struct Dynamic; }

template <class STACK, int N, int M> struct hkcdTreeQueries
{
    template <class QUERY> struct SphereCastWrapper
    {
        template <class NODE> void processLeaf(const NODE& leaf) { m_query->processLeaf(leaf, m_ray, m_radius); }
        QUERY* m_query;
        char pad[8];
        hkcdRay m_ray;           // 0x10
        hkSimdFloat32 m_radius;  // 0x40
        int m_selectResult;      // 0x50
    };
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext&);
}   // namespace ns_hkcdTreeQueries_SphereCastWrapper_processLeaf_hkcdStaticTree

// @f4 0x141f3fdf0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery {
namespace hkcdStaticTree {
struct Codec3Axis6 {
    int getData() const { return (m_hiData << 16) | m_loData; }
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};
class DefaultTreeStorage6 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class DynamicStorage6 {};
template <class S>
class Tree {
public:
    struct Slot { const void* m_node; int m_index; };
    struct NodeContext {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        const Codec3Axis6* m_node;   // 30
        uint64_t unk38;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;
class AabbCollector {
public:
    virtual ~AabbCollector();
    virtual int processLeaf(int leafIndex, const NodeContext6& context) = 0;   // 08
};
template <class TREE>
struct WrappedAabbQuery {
    int processLeaf(const NodeContext6& context) { return m_collector->processLeaf(context.m_node->getData(), context); }
    AabbCollector* m_collector;
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic { uint64_t m_stack[4]; };
}
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        QUERY* m_query;          // 00
        unsigned int m_continue; // 08
        hkAabb m_aabb;           // 10
    };
    template <class Q, int I>
    struct UnaryTrampoline {
        template <class TREE, class STACKT, class QUERY>
        static void processLeaf(const TREE& tree, STACKT&, QUERY& query, const NodeContext6& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TQ;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> TQStack;
typedef TQ::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> > TQWrapper;

// src: PC_PDB_2019 0x141f3fdf0
template <>
template <>
template <>
void TQ::UnaryTrampoline<TQ, 0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6, TQStack, TQWrapper>(const hkcdStaticTree::DefaultTreeStorage6& tree, TQStack&, TQWrapper& query, const NodeContext6& context) {
    query.m_continue = query.m_continue && query.m_query->processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery

// @f4 0x141f3fe60  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_RayCastWrapper_WrappedRaycastQuery {
// src: PC_PDB_2019 0x141f3fe60

struct Codec3Axis6 {
    uint8_t pad[3];
    uint8_t m_keyHi;
    uint16_t m_keyLo;
};

struct Ray {
    __m128 m_from;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdStaticTree {
    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

struct RaycastCollector {
    virtual ~RaycastCollector();
    virtual int castRay(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128& hitFraction) = 0;
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename Slot>
    struct Dynamic {
        char m_stack[32];
    };
}

template <typename TreeStorage>
struct WrappedRaycastQuery {
    RaycastCollector* m_castQuery;
    int m_result;

    __forceinline void processLeaf(const typename TreeStorage::NodeContext& context, Ray& ray) {
        __m128 fraction = _mm_shuffle_ps(ray.m_direction, ray.m_direction, 0xff);
        const Codec3Axis6* node = context.m_node;
        unsigned int primitiveKey = ((unsigned int)node->m_keyHi << 16) | node->m_keyLo;
        m_result |= m_castQuery->castRay(primitiveKey, context, fraction);
        __m128 unpck = _mm_unpackhi_ps(ray.m_direction, fraction);
        ray.m_direction = _mm_shuffle_ps(ray.m_direction, unpck, 0xc4);
    }
};

template <template <int, typename> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct RayCastWrapper {
        Query* m_query;
        char pad[8];
        Ray m_ray;
        int m_selectResult;

        template <typename Context>
        __forceinline void processLeaf(const Context& context) {
            m_query->processLeaf(context, m_ray);
        }
    };

    template <typename TreeQueries, int IntParam>
    struct UnaryTrampoline {
        template <typename Tree, typename StackType, typename Query>
        static void processLeaf(const Tree& tree, StackType& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};

typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > QueryType;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext ContextType;

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<TreeType, StackType, QueryType>(const TreeType&, StackType&, QueryType&, const ContextType&);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_RayCastWrapper_WrappedRaycastQuery

// @f4 0x141f3fed0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_SphereCastWrapper_WrappedRaycastQuery {
// src: PC_PDB_2019 0x141f3fed0

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree {
    public:
        struct Slot {};
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        char pad[32];
    };
}

struct RaycastCollector {
    virtual ~RaycastCollector();
    virtual int processLeaf(unsigned int primitiveKey, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context, __m128* fraction);
};

template <typename Tree>
struct WrappedRaycastQuery {
    RaycastCollector* m_target;
    int m_hasHit;
};



template <template <int, typename> class StackPolicy, int N, int M>
struct hkcdTreeQueries {
    template <typename Child>
    struct BaseWrapper {
        Child* m_query;
        char pad[8];
    };

    template <typename Child>
    struct SphereCastWrapper : public BaseWrapper<Child> {
        hkcdRay m_ray;
        char pad2[32];
    };

    template <typename Impl, int Mode>
    struct UnaryTrampoline {
        template <typename Tree, typename Stack, typename Query>
        static void processLeaf(const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};

template <template <int, typename> class StackPolicy, int N, int M>
template <typename Impl, int Mode>
template <typename Tree, typename Stack, typename Query>
void hkcdTreeQueries<StackPolicy, N, M>::UnaryTrampoline<Impl, Mode>::processLeaf(
    const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context)
{
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>* q = query.m_query;
    RaycastCollector* target = q->m_target;
    __m128 hitFraction = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, query.m_ray.m_direction.m_quad, 0xff);
    unsigned int primitiveKey = ((unsigned int)context.m_node->m_keyHi << 16) | context.m_node->m_keyLo;
    int hit = target->processLeaf(primitiveKey, context, &hitFraction);
    q->m_hasHit |= hit;
    __m128 unpck = _mm_unpackhi_ps(query.m_ray.m_direction.m_quad, hitFraction);
    query.m_ray.m_direction.m_quad = _mm_shuffle_ps(query.m_ray.m_direction.m_quad, unpck, 0xc4);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::UnaryTrampoline<Queries, 0> Trampoline;
typedef hkcdStaticTree::DefaultTreeStorage6 TreeType;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackType;
typedef Queries::SphereCastWrapper<WrappedRaycastQuery<TreeType> > QueryType;

template void Trampoline::processLeaf<TreeType, StackType, QueryType>(
    const TreeType&, StackType&, QueryType&, const TreeType::NodeContext&);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_SphereCastWrapper_WrappedRaycastQuery

// @f4 0x141f3ff40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1265
namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_hkcdStaticTree {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct NodeContext
{
    uint8_t unknown000[3];
    uint8_t unknown003;
    uint16_t unknown004;
};

struct Stack
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct Query
{
    uint8_t unknown000[0x30];
    NodeContext* unknown030;
};

struct AllPairsCollector
{
    virtual void unknown000() = 0;
    virtual void unknown008(uint32_t stackValue, Stack* stack, uint32_t queryValue, Query* query) = 0;
};

struct Owner
{
    AllPairsCollector* unknown000;
};

struct Wrapper
{
    Owner* unknown000;
};

void hkcdTreeQueries_AllPairsWrapper_processLeaves_hkcdStaticTree(Wrapper* object, Stack* leafA, Query* leafB)
{
    NodeContext* stackContext = leafA->unknown030;
    NodeContext* queryContext = leafB->unknown030;
    Owner* owner = object->unknown000;
    AllPairsCollector* vobject = owner->unknown000;
    uint32_t queryValue = (uint32_t)queryContext->unknown003 << 0x10 | queryContext->unknown004;
    uint32_t stackValue = (uint32_t)stackContext->unknown003 << 0x10 | stackContext->unknown004;
    vobject->unknown008(stackValue, leafA, queryValue, leafB);
}
}   // namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_hkcdStaticTree

// @f4 0x141f3ffa0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:378
namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_DefaultTreeStorage6 {
struct Codec3Axis6
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint16_t unk04;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Codec3Axis6* payload;
};

struct AllPairsCollector
{
    virtual void unk00() = 0;
    virtual void unk08(int first, Holder* second, int third, Holder* fourth) = 0;
};

struct Handle
{
    AllPairsCollector* target;
};

void hkcdTreeQueries_BinaryTrampoline_processLeaves_hkcdStaticTree(uint64_t self, uint64_t treeA, uint64_t treeB, uint64_t unused3,
                   Handle** query, Holder* contextA,
                   Holder* contextB)
{
    AllPairsCollector* obj = (*query)->target;
    int first = (uint32_t)contextA->payload->unk03 << 16 | contextA->payload->unk04;
    int third = (uint32_t)contextB->payload->unk03 << 16 | contextB->payload->unk04;
    obj->unk08(first, contextA, third, contextB);
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_DefaultTreeStorage6

// @f4 0x141f401e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:322
namespace ns_hkcdTreeQueries_rayCast_hkcdStaticTree_DefaultTreeStorage6_hkcdRay {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct SimdFloat {
    float v[4];
};

struct RayData {
    SimdFloat origin;
    SimdFloat direction;
    SimdFloat extra;
};

struct LifoAllocator {
    uint8_t pTraits[0x10];
    int32_t slabSize;
    uint8_t unk14[4];
    uint8_t* stackTop;
    uint8_t* stackEnd;
    void* lastBlock;
};

void* hkLifoAllocator_allocateFromNewSlab(LifoAllocator* allocator, int32_t size);
void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* ptr, int32_t size);

struct QueryStack {
    void* base;
    uint32_t count;
    int32_t flags;
    void* current;
    int32_t capacity;
};

struct WrappedQuery {
    void* callback;
    uint8_t VTMethods_Data_Data[8];
    RayData ray;
    int32_t result;
};

void hkcdTreeQueries_unary_RayCastWrapper(void* tree, QueryStack* stack, WrappedQuery* query);

struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void (*unk20)(void* self, void* buffer, int32_t byteCount);
};

struct HitProcessor {
    VTable* vtable;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

SimdFloat* hkcdTreeQueries_rayCast(SimdFloat* output, void* tree,
                                   const RayData* ray, void* query)
{
    QueryStack stack;
    WrappedQuery masterQuery;

    masterQuery.callback = query;
    masterQuery.result = -1;
    stack.flags = 0x80000000;
    _mm_store_ps(masterQuery.ray.origin.v, _mm_load_ps(ray->origin.v));
    _mm_store_ps(masterQuery.ray.direction.v, _mm_load_ps(ray->direction.v));
    stack.base = 0;
    stack.count = 0;
    stack.capacity = 0x40;
    _mm_store_ps(masterQuery.ray.extra.v, _mm_load_ps(ray->extra.v));

    LifoAllocator* allocator =
        (LifoAllocator*)TlsGetValue((*&hkMemoryRouter_s_memoryRouter));
    uint8_t* top = allocator->stackTop;
    uint8_t* newTop = top + 0xc00;
    if (allocator->slabSize < 0xc00 || newTop > allocator->stackEnd)
        top = (uint8_t*)hkLifoAllocator_allocateFromNewSlab(allocator, 0xc00);
    else
        allocator->stackTop = newTop;
    stack.base = top;
    stack.current = top;
    stack.flags = 0x80000040;

    hkcdTreeQueries_unary_RayCastWrapper(tree, &stack, &masterQuery);

    uint32_t count = stack.count;
    void* current = stack.current;
    if (current == stack.base)
        count = 0;
    stack.count = count;

    int32_t freeSize = (stack.capacity * 48 + 127) & ~127;
    LifoAllocator* allocator2 =
        (LifoAllocator*)TlsGetValue((*&hkMemoryRouter_s_memoryRouter));
    int32_t alignedSize = (freeSize + 15) & ~15;
    if (freeSize <= allocator2->slabSize &&
        (uint8_t*)current + alignedSize == allocator2->stackTop &&
        allocator2->lastBlock != current)
        allocator2->stackTop = (uint8_t*)current;
    else
        hkLifoAllocator_slowBlockFree(allocator2, current, alignedSize);

    int32_t flags = stack.flags;
    stack.count = 0;
    if (flags >= 0) {
        int32_t index = flags & 0x3fffffff;
        (*reinterpret_cast<HitProcessor*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(&hkContainerHeapAllocator_s_alloc, stack.base, index * 48);
    }

    __m128 d = _mm_load_ps(masterQuery.ray.direction.v);
    _mm_store_ps(output->v, _mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 3, 3, 3)));
    return output;
}
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdStaticTree_DefaultTreeStorage6_hkcdRay

// @f4 0x141f40360  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:333
namespace ns_hkcdTreeQueries_rayCast_hkcdStaticTree_DefaultTreeStorage6_hkVector4f {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }


template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to, Query& query,
                                 const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f40360
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = from;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    return rayCast(tree, ray, query);
}

template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdStaticTree::DefaultTreeStorage6, WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >(
    const hkcdStaticTree::DefaultTreeStorage6&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>&, const hkSimdFloat32&);
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdStaticTree_DefaultTreeStorage6_hkVector4f

// @f4 0x141f40450  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:381
namespace ns_hkcdTreeQueries_sphereCast_hkcdStaticTree {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};


struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 v3;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: reasoned name
hkSimdFloat32 hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, const __m128& radius, void* query) {
    Wrapper masterQuery;
    masterQuery.collector = query;
    masterQuery.ray = ray;
    masterQuery.v3 = radius;
    masterQuery.pad50 = 0xffffffffu;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery(tree, &stack, &masterQuery);
    }
    hkSimdFloat32 res;
    res.m_real = _mm_shuffle_ps(masterQuery.ray.v1, masterQuery.ray.v1, _MM_SHUFFLE(3, 3, 3, 3));
    return res;
}
}   // namespace ns_hkcdTreeQueries_sphereCast_hkcdStaticTree

// @f4 0x141f405e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbOverlapsNoEarlyExitWrapper_WrappedAabbHitsQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_WrappedAabbHitsQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f405e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_WrappedAabbHitsQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbOverlapsNoEarlyExitWrapper_WrappedAabbHitsQuery

// @f4 0x141f40710  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbOverlapsWithEarlyExitWrapper {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f40710
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_AabbOverlapsWithEarlyExitWrapper_WrappedAabbQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_AabbOverlapsWithEarlyExitWrapper

// @f4 0x141f40840  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_ClosestFromPointWrapper {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_ClosestFromPointWrapper_WrappedClosestPointQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f40840
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_ClosestFromPointWrapper_WrappedClosestPointQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_ClosestFromPointWrapper

// @f4 0x141f40970  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree {
// src: PC_PDB_2019 0x141f40970
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*&m_nodes[(int)idx] = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *&m_nodes[(int)node];
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBase = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBase)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> >
>(
    const hkcdStaticTree::DefaultTreeStorage6&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6> >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f40c90  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_AabbOverlapsWithEarlyExitWrapper {
// src: PC_PDB_2019 0x141f40c90
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*&m_nodes[(int)idx] = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *&m_nodes[(int)node];
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 overlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && overlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBase = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBase)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> >
>(
    const hkcdStaticTree::DefaultTreeStorage6&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdStaticTree::DefaultTreeStorage6> >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_AabbOverlapsWithEarlyExitWrapper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f40fc0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_ClosestFromPointWrapper {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hkcdStaticAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

	class RaycastCollector
	{
		public:

			virtual ~RaycastCollector() {}

			virtual hkBool32 processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& fractionInOut) = 0;
	};
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& leaf, hkVector4Parameter point, hkSimdReal& pointAabbDistanceSquared)
	{
		hkVector4 closest = point;
		hkSimdReal d;
		if (m_collector)
		{
			d = m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, point, closest, pointAabbDistanceSquared);
		}
		else
		{
			leaf.m_aabb.projectPoint(closest, closest);
			d = closest.distanceToSquared(point);
		}
		if (d.isLess(pointAabbDistanceSquared))
		{
			pointAabbDistanceSquared = d;
			m_closestPoint = closest;
			m_key = leaf.m_node->getData();
		}
		return 1;
	}

	// Per-child node filter the AABB-distance wrappers call after their distance test (the compound-shape queries test
	// their enabled-node mask here, e.g. ClosestFromAabbWrapper::processChildren 0x14154d030); every node is enabled here.
	template <typename NODE_CONTEXT>
	__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
	{
		return true;
	}

	hkUint32 m_key;
	hkVector4 m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

template <typename TREE>
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray, hkSimdReal& radius)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkBool32 m_hit;
};

// Ray against AABB: true when the ray enters the box before fraction; tNearOut is the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdRealParameter fraction, hkSimdReal& tNearOut)
{
	hkVector4 d1; d1.setSub(aabb.m_max, ray.m_origin);
	hkVector4 d0; d0.setSub(aabb.m_min, ray.m_origin);
	hkVector4 t1; t1.setMul(d1, ray.m_invDirection);
	hkVector4 t0; t0.setMul(d0, ray.m_invDirection);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	tNearOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	return tNearOut.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal pointAabbDistanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 cp; cp.setMax(context.m_aabb.m_min, m_point);
			cp.setMin(context.m_aabb.m_max, cp);
			return m_point.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return pointAabbDistanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = pointAabbDistanceSquared(children[0]);
			const hkSimdReal d1 = pointAabbDistanceSquared(children[1]);
			const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
		}

		hkVector4 m_point;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename QUERY>
	struct RayCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal tNear;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, m_ray.m_direction.getComponent<3>(), tNear) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkSimdReal t0, t1;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, fraction, t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, fraction, t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	template <typename QUERY>
	struct SphereCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, m_radius);
			hkSimdReal tNear;
			return hkcdIntersectRayAabb(m_ray, expanded, m_ray.m_direction.getComponent<3>(), tNear) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkAabb expanded0; expanded0.setExpandBy(children[0].m_aabb, m_radius);
			hkAabb expanded1; expanded1.setExpandBy(children[1].m_aabb, m_radius);
			hkSimdReal t0, t1;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, fraction, t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, fraction, t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray, m_radius);
		}

		hkcdRay m_ray;
		hkSimdReal m_radius;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141f40fc0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6> > >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6> >& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_Tree_DynamicStorage6_Slot_ClosestFromPointWrapper
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f41420  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_DefaultTreeStorage6_DynamicStorage6_RayCastWrapper_WrappedRaycastQuery {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hkcdStaticAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		// Node index held as a small value type.
		struct Index
		{
			__forceinline operator int() const { return m_value; }
			__forceinline Index& operator=(int value) { m_value = value; return *this; }

			int m_value;
		};

		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			Index m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

	class RaycastCollector
	{
		public:

			virtual ~RaycastCollector() {}

			virtual hkBool32 processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& fractionInOut) = 0;
	};
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& leaf, hkVector4Parameter point, hkSimdReal& distanceSquared)
	{
		hkVector4 closest = point;
		hkSimdReal d;
		if (m_collector)
		{
			d = m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, point, closest, distanceSquared);
		}
		else
		{
			leaf.m_aabb.projectPoint(closest, closest);
			d = closest.distanceToSquared(point);
		}
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_closestPoint = closest;
			m_key = leaf.m_node->getData();
		}
		return 1;
	}

	hkUint32 m_key;
	hkVector4 m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

template <typename TREE>
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray, hkSimdReal& radius)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkBool32 m_hit;
};

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 cp; cp.setMax(context.m_aabb.m_min, m_point);
			cp.setMin(context.m_aabb.m_max, cp);
			return m_point.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return distanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = distanceSquared(children[0]);
			const hkSimdReal d1 = distanceSquared(children[1]);
			const int mask = (d0.isLessEqual(m_distanceSquared) ? 1 : 0) | (d1.isLessEqual(m_distanceSquared) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
		}

		hkVector4 m_point;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename QUERY>
	struct RayCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	template <typename QUERY>
	struct SphereCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, m_radius);
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkAabb expanded0; expanded0.setExpandBy(children[0].m_aabb, m_radius);
			hkAabb expanded1; expanded1.setExpandBy(children[1].m_aabb, m_radius);
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray, m_radius);
		}

		hkcdRay m_ray;
		hkSimdReal m_radius;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141f41420
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >& query);
}   // namespace ns_hkcdTreeQueries_unary_DefaultTreeStorage6_DynamicStorage6_RayCastWrapper_WrappedRaycastQuery
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f418f0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_DefaultTreeStorage6_DynamicStorage6_SphereCastWrapper_WrappedRaycastQuery {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hkcdStaticAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		// Node index held as a small value type.
		struct Index
		{
			__forceinline operator int() const { return m_value; }
			__forceinline Index& operator=(int value) { m_value = value; return *this; }

			int m_value;
		};

		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			Index m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

	class RaycastCollector
	{
		public:

			virtual ~RaycastCollector() {}

			virtual hkBool32 processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& fractionInOut) = 0;
	};
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& leaf, hkVector4Parameter point, hkSimdReal& distanceSquared)
	{
		hkVector4 closest = point;
		hkSimdReal d;
		if (m_collector)
		{
			d = m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, point, closest, distanceSquared);
		}
		else
		{
			leaf.m_aabb.projectPoint(closest, closest);
			d = closest.distanceToSquared(point);
		}
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_closestPoint = closest;
			m_key = leaf.m_node->getData();
		}
		return 1;
	}

	hkUint32 m_key;
	hkVector4 m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

template <typename TREE>
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray, hkSimdReal& radius)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkBool32 m_hit;
};

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 cp; cp.setMax(context.m_aabb.m_min, m_point);
			cp.setMin(context.m_aabb.m_max, cp);
			return m_point.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return distanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = distanceSquared(children[0]);
			const hkSimdReal d1 = distanceSquared(children[1]);
			const int mask = (d0.isLessEqual(m_distanceSquared) ? 1 : 0) | (d1.isLessEqual(m_distanceSquared) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
		}

		hkVector4 m_point;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename QUERY>
	struct RayCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	template <typename QUERY>
	struct SphereCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			const hkSimdReal& radius = m_radius;
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, radius);
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			const hkSimdReal& radius = m_radius;
			hkAabb expanded0; expanded0.setExpandBy(children[0].m_aabb, radius);
			hkAabb expanded1; expanded1.setExpandBy(children[1].m_aabb, radius);
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray, m_radius);
		}

		hkcdRay m_ray;
		hkSimdReal m_radius;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141f418f0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >& query);
}   // namespace ns_hkcdTreeQueries_unary_DefaultTreeStorage6_DynamicStorage6_SphereCastWrapper_WrappedRaycastQuery
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f41df0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_RayCastWrapper_WrappedRaycastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_RayCastWrapper(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f41df0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_RayCastWrapper(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_RayCastWrapper_WrappedRaycastQuery

// @f4 0x141f41f20  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[48]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* fastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void fastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)fastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    fastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f41f20
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticTree_DefaultTreeStorage6_SphereCastWrapper_WrappedRaycastQuery

// @f4 0x141f420e0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:61
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DefaultTreeStorage6 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PC_PDB_2019 0x1415d5050

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct LifoAlloc {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(LifoAlloc* alloc, int32_t size);

struct Elem {
    uint8_t data[0x60];
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray* hkcdTreeQueriesStacks_Dynamic_ctor_DefaultTreeStorage6(hkLocalArray* self, int32_t reserve) {
    int32_t cap = (reserve > 0x40) ? reserve : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    Elem* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 0x60 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DefaultTreeStorage6

// @f4 0x141f422f0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:62
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DefaultTreeStorage6 {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor_DefaultTreeStorage6 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 5) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 5));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DefaultTreeStorage6

// @f4 0x141f423b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DefaultTreeStorage6 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f423b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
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
}   // namespace ns_hkArray_dtor_DefaultTreeStorage6

// @f4 0x141f424e0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.h:304
namespace ns_hkcdStaticTree_DefaultTreeStorage6_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

namespace hkcdStaticTree {

class DefaultTreeStorage6 {
public:
    uint8_t data[0x30];
    static void* operator new(unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141f424e0
void* DefaultTreeStorage6::operator new(unsigned __int64 nbytes) {
    (void)nbytes;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->m_heap->blockAlloc(sizeof(DefaultTreeStorage6));
}

}  // namespace hkcdStaticTree
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage6_operator_new

// @f4 0x141f42510  Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdStaticAabbTree_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f425a0
namespace ns_hkcdStaticAabbTree_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkcdStaticAabbTree_dtor(hkReferencedObject* self);

void* hkcdStaticAabbTree_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkcdStaticAabbTree_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkcdStaticAabbTree_scalar_deleting_dtor

// @f4 0x141f42600  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DefaultTreeStorage6 {
// src: PC_PDB_2019 0x141f42600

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 96u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_DefaultTreeStorage6

// @f4 0x141f42650  Havok/common/base/container/array/hkarray.inl:361
struct PtrArray;

struct Entry
{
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
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PtrArray*,uint32_t);

Entry* hkArrayBase_expandOne_DefaultTreeStorage6(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PtrArray*)array, 0x60);

    return array->data + array->size++;
}

// @f4 0x141f426b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DefaultTreeStorage6 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f426b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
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
}   // namespace ns_hkArray_clearAndDeallocate_DefaultTreeStorage6

// @f4 0x141f42760  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_DefaultTreeStorage6 {
namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class FirstTree, class SecondTree>
    struct SlotPair;
};
namespace hkcdStaticTree { class DefaultTreeStorage6; }

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141f42760
template <>
hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>&
hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 96;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    char* data = reinterpret_cast<char*>(m_data);
    const __int64 index = m_size;
    auto* element = reinterpret_cast<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6>*>(data + index * elementSize);
    ++m_size;
    return *element;
}
}   // namespace ns_hkArray_expandOne_DefaultTreeStorage6

// @f4 0x141f42880  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:115
namespace ns_WrappedAabbHitsQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf {
// src: reasoned alias for hkContainerTempAllocator::s_alloc.
extern "C" hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

namespace hkcdStaticTree
{
class DefaultTreeStorage6;
class DynamicStorage6;

// src: PC_PDB_2019, with reasoned names for the packed bounds and data fields.
struct Codec3Axis6
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;

    unsigned int getData() const
    {
        return (static_cast<unsigned int>(m_hiData) << 16) | m_loData;
    }
};

template <class Storage>
class Tree
{
public:
    // src: PC_PDB_2019 for Slot and NodeContext, with reasoned names for traversal fields.
    struct Slot
    {
        hkAabb m_aabb;
        unsigned int m_nodeIndex;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;

        const Codec3Axis6* operator->() const
        {
            return m_node;
        }
    };
};
}

template <class Storage>
struct WrappedAabbHitsQuery
{
    WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator>& hits, hkResult& resultOut);
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkArray<unsigned int, hkContainerTempAllocator>& m_hits;
    hkResult& m_resultOut;
};

// src: PC_PDB_2019 0x141f42880
template <>
void WrappedAabbHitsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    if (m_resultOut == HK_SUCCESS)
    {
        hkResult res = m_hits._reserve(hkContainerTempAllocator_s_alloc, m_hits.getSize() + 1);
        if (res != HK_SUCCESS)
        {
            m_resultOut = HK_FAILURE;
            return;
        }

        m_hits.pushBackUnchecked(leaf->getData());
    }
}
}   // namespace ns_WrappedAabbHitsQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf

// @f4 0x141f42950  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:156
namespace ns_WrappedClosestPointQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf {
// src: PC_PDB_2019 0x141f42950
//
// Closest-point leaf query over a static AABB tree: clamp the point into the
// node box, take the squared distance to the clamped point, and keep the
// better candidate in the query object.




static inline void setMax(hkVector4f& v, const hkVector4f& p)
{
	v.m_quad = _mm_max_ps(v.m_quad, p.m_quad);
}

static inline void setMin(hkVector4f& v, const hkVector4f& p)
{
	v.m_quad = _mm_min_ps(v.m_quad, p.m_quad);
}

namespace hkcdStaticTree {

class Codec3Axis6
{
public:
	unsigned int getData() const { return ((unsigned int)m_axisByte << 16) | m_axisWord; }

private:
	unsigned char m_pad[3];
	unsigned char m_axisByte;    // +3
	unsigned short m_axisWord;   // +4
};

class DynamicStorage6;
class DefaultTreeStorage6;

template <class Storage>
class Tree;

template <>
class Tree<DynamicStorage6>
{
public:
	struct NodeContext
	{
		hkVector4f m_min;            // +0
		hkVector4f m_max;            // +0x10
		unsigned char m_slotPad[0x10];
		const Codec3Axis6* m_node;   // +0x30
	};
};

} // namespace hkcdStaticTree

class ClosestPointCollector
{
public:
	virtual void unusedSlot() = 0;
	virtual hkSimdFloat32 addClosestPoint(unsigned int key, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
	                                      const hkVector4f& point, hkVector4f& closestPoint, hkSimdFloat32& distanceSquared) = 0;
};

static inline hkSimdFloat32 distanceToSquared(const hkVector4f& a, const hkVector4f& b)
{
	hkVector4f d;
	d.m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
	d.m_quad = _mm_mul_ps(d.m_quad, d.m_quad);

	__m128 yPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	__m128 xPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	__m128 zPart = _mm_shuffle_ps(d.m_quad, d.m_quad, _MM_SHUFFLE(2, 2, 2, 2));

	hkSimdFloat32 result;
	result.m_real = _mm_add_ps(_mm_add_ps(yPart, xPart), zPart);
	return result;
}

template <class Storage>
class WrappedClosestPointQuery
{
public:
	unsigned int processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkVector4f& point,
	                         hkSimdFloat32& distanceSquared);

private:
	int m_bestIndex;               // +0
	hkVector4f m_closestPoint;     // +0x10
	ClosestPointCollector* m_collector;   // +0x20
};

template <class Storage>
unsigned int WrappedClosestPointQuery<Storage>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf,
                                                            const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
	hkSimdFloat32 dsq;
	hkVector4f cp(point);

	if (m_collector)
	{
		dsq = m_collector->addClosestPoint(leaf.m_node->getData(), leaf, point, cp, distanceSquared);
	}
	else
	{
		setMax(cp, leaf.m_min);
		setMin(cp, leaf.m_max);
		dsq = distanceToSquared(cp, point);
	}

	if (_mm_ucomilt_ss(dsq.m_real, distanceSquared.m_real) != 0)
	{
		distanceSquared = dsq;
		m_closestPoint = cp;
		m_bestIndex = (int)leaf.m_node->getData();
	}

	return 1;
}

template class WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6>;
}   // namespace ns_WrappedClosestPointQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf

// @f4 0x141f42a20  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:34
namespace ns_WrappedRaycastQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf_hkcdStaticAabbTree {
// src: PC_PDB_2019 0x141f42a20

namespace hkcdStaticTree
{
    class Codec3Axis6
    {
    public:
        unsigned char m_reserved[3];
        unsigned char m_axisCode;
        unsigned short m_axisWord;
    };

    template <class TStorage>
    class Tree
    {
    public:
        struct NodeContext
        {
            unsigned char m_reserved[0x30];
            Codec3Axis6 const* m_node;
        };
    };

    class DynamicStorage6;
    class DefaultTreeStorage6;
}



class RaycastCollector
{
public:
    virtual void Unused();

    virtual unsigned int Raycast(unsigned int aPacked, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& aLeaf,
                                 __m128& arDirectionW);
};

template <class TStorage>
class WrappedRaycastQuery
{
public:
    void processLeaf(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& leaf, hkcdRay& ray);

    RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class TStorage>
void WrappedRaycastQuery<TStorage>::processLeaf(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const& leaf,
                                                hkcdRay& ray)
{
    hkcdStaticTree::Codec3Axis6 const* pNode = leaf.m_node;

    __m128 hitFraction = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xFF);

    unsigned int const packed = (static_cast<unsigned int>(pNode->m_axisCode) << 16) | pNode->m_axisWord;

    m_hasHit |= m_collector->Raycast(packed, leaf, hitFraction);

    ray.m_direction.m_quad = _mm_shuffle_ps(ray.m_direction.m_quad,
                                            _mm_unpackhi_ps(ray.m_direction.m_quad, hitFraction), 0xC4);
}

template class WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>;
}   // namespace ns_WrappedRaycastQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf_hkcdStaticAabbTree

// @f4 0x141f42a90  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:42
namespace ns_WrappedRaycastQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf_hkSimdFloat32 {



namespace hkcdStaticTree {
struct Codec3Axis6
{
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
};
class DynamicStorage6;
class DefaultTreeStorage6;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        char pad[0x10];
        const Codec3Axis6* m_node; // 0x30
        unsigned int m_index;
    };
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}


namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
    {
        hkSimdFloat32 fraction;
        fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
        m_hasHit |= m_collector->processLeaf(leaf.m_node->getData(), leaf.m_aabb, fraction);
        __m128 d = ray.m_direction.m_quad;
        ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
    }
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};


template void WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace ns_WrappedRaycastQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaf_hkSimdFloat32

// @f4 0x141f42b00  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:211
namespace ns_WrappedAllPairsQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaves {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkcdStaticTree {
class DefaultTreeStorage6;
class DynamicStorage6;

struct Codec3Axis6
{
    unsigned int getData() const { return (m_hiData << 16) | m_loData; }
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned short m_loData;
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        uint8_t pad0[0x30];
        const Codec3Axis6* m_node;
    };
};
}

namespace hkcdAabbTreeQueries {
struct AllPairsCollector
{
    virtual void vf0();
    virtual void vf1(unsigned int leafA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, unsigned int leafB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b);
};
}

template <class Storage>
struct WrappedAllPairsQuery
{
    void processLeaves(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b);
    hkcdAabbTreeQueries::AllPairsCollector* m_collector;
};

// src: PC_PDB_2019 0x141f42b00
template <>
void WrappedAllPairsQuery<hkcdStaticTree::DefaultTreeStorage6>::processLeaves(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& a, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& b)
{
    unsigned int leafDataB = b.m_node->getData();
    unsigned int leafDataA = a.m_node->getData();
    m_collector->vf1(leafDataA, a, leafDataB, b);
}
}   // namespace ns_WrappedAllPairsQuery_hkcdStaticTree_DefaultTreeStorage6_processLeaves

// @f4 0x141f42b50  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DefaultTreeStorage6 {
// src: PC_PDB_2019 0x141f42b50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141f42b50
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair, hkContainerHeapAllocator>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DefaultTreeStorage6
