// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <hkPlanarPrelude.h>
#include "hkcdRay.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "fields/hkcdDynamicAabbTree.h"

// @f4 0x141f35040  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:17
namespace ns_hkcdDynamicAabbTree_ctor {
// src: PC_PDB_2019 0x141f35040
// hkcdDynamicAabbTree::hkcdDynamicAabbTree

extern "C" DWORD hkMemoryRouter_s_memoryRouter;



class hkLifoAllocator
{
public:
    virtual void* allocateFromNewSlab(int size);
    virtual void* allocate(int size);
};

struct hkThreadTls
{
    char m_padding[0x58];
    hkLifoAllocator* m_lifoAllocator;
};

namespace hkcdDynamicTree
{
class DefaultTree48Storage
{
public:
    static void* operator new(size_t size)
    {
        hkThreadTls* tls = (hkThreadTls*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkLifoAllocator* allocator = tls->m_lifoAllocator;
        return allocator->allocate(0x28);
    }
    DefaultTree48Storage();
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    hkcdDynamicAabbTree() throw();

private:
    bool m_shouldDeleteTree;
    hkcdDynamicTree::DefaultTree48Storage* m_treePtr;
};

hkcdDynamicAabbTree::hkcdDynamicAabbTree() throw()
{
    m_treePtr = new hkcdDynamicTree::DefaultTree48Storage();
    bool& flag = m_shouldDeleteTree;
    flag = true;
}
}   // namespace ns_hkcdDynamicAabbTree_ctor

// @f4 0x141f350b0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:24
namespace ns_hkcdDynamicAabbTree_ctor_hkFinishLoadedObjectFlag {
struct hkcdDynamicAabbTree;

struct hkcdDynamicAabbTree
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m_shouldDeleteTree; // +0x10
};

extern unsigned char hkcdDynamicAabbTree_vftable[];

hkcdDynamicAabbTree* hkcdDynamicAabbTree_ctor(hkcdDynamicAabbTree* apArg1, int f)
{
    apArg1->m0 = hkcdDynamicAabbTree_vftable;
    if (f != 0)
    {
        apArg1->m_shouldDeleteTree = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace ns_hkcdDynamicAabbTree_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f350e0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:32
namespace ns_hkcdDynamicAabbTree_dtor {
struct hkcdDynamicAabbTree;

struct hkcdDynamicAabbTree
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m_shouldDeleteTree; // +0x10
    uint8_t pad11[0x7];
    void* m_treePtr; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdDynamicAabbTree_vftable[];
void hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor(void*, int);

void* hkcdDynamicAabbTree_dtor(hkcdDynamicAabbTree* apArg1)
{
    apArg1->m0 = hkcdDynamicAabbTree_vftable;
    if (apArg1->m_treePtr != 0)
    {
        if (apArg1->m_shouldDeleteTree != 0)
        {
            hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor(apArg1->m_treePtr, 1);
        }
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdDynamicAabbTree_dtor

// @f4 0x141f35130  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:40
namespace ns_hkcdDynamicAabbTree_reserveLeaves {
uint32_t hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(uint32_t* holder, uint32_t* result, uint32_t value);

struct State
{
    char unk00[0x18];
    uint32_t* holder;
};

uint32_t* hkcdDynamicAabbTree_reserveLeaves(State* state, uint32_t* result, uint32_t numLeaves)
{
    uint32_t* holder = state->holder;
    if (!holder) {
        *result = 1;
        return result;
    }
    hkcdDynamicTree_DynamicStorage_reserveNodes_CodecRawUint(holder, result, numLeaves + numLeaves);
    return result;
}
}   // namespace ns_hkcdDynamicAabbTree_reserveLeaves

// @f4 0x141f35480  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:57
namespace ns_hkcdDynamicAabbTree_insertPoint {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35480



class hkcdDynamicAabbTree
{
public:
    unsigned int insertPoint(const hkVector4f& point, unsigned int key);
    unsigned int insert(const hkAabb& aabb, unsigned int key);
};

unsigned int hkcdDynamicAabbTree::insertPoint(const hkVector4f& point, unsigned int key)
{
    hkAabb pointAabb;
    pointAabb.m_min.m_quad = point.m_quad;
    pointAabb.m_max.m_quad = point.m_quad;
    return insert(pointAabb, key);
}
}   // namespace ns_hkcdDynamicAabbTree_insertPoint

// @f4 0x141f35810  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:74
namespace ns_hkcdDynamicAabbTree_tryInsertPoint {
// Havok compressed-dispatch dynamic tree types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141f35810





class hkcdDynamicAabbTree
{
public:
    unsigned int tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res);
    unsigned int tryInsert(const hkAabb& aabb, unsigned int key, hkResult& res);
};

unsigned int hkcdDynamicAabbTree::tryInsertPoint(const hkVector4f& point, unsigned int key, hkResult& res)
{
    hkAabb pointAabb;
    pointAabb.m_min.m_quad = point.m_quad;
    pointAabb.m_max.m_quad = point.m_quad;
    return tryInsert(pointAabb, key, res);
}
}   // namespace ns_hkcdDynamicAabbTree_tryInsertPoint

// @f4 0x141f35cc0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:86
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicAabbTree_remove {
// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl:255 remove, h:307 and inl:1119 internalRemove, inlined)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateAabbFromChildrenAndCheckContainement(PtrTree* t, unsigned int index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

}

class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    void remove(unsigned int handle);   // the target
    hkBool m_shouldDeleteTree;   // 0x10
    void* m_treePtr;   // 0x18
};
// src: rebuilt from the listing and PDB layouts
void hkcdDynamicAabbTree::remove(unsigned int handle) {
    using namespace hkcdDynamicTree;
    PtrTree* tree = (PtrTree*)m_treePtr;
    unsigned int leafIndex = handle;
    hkAabb aabb;
    aabb.m_min = getNode(tree, leafIndex)->m_aabb.m_min;
    aabb.m_max = getNode(tree, leafIndex)->m_aabb.m_max;
    if (leafIndex != tree->m_root) {
        Node* lf = getNode(tree, leafIndex);
        Node* parent = getNode(tree, lf->m_parent);
        Node* sibling = getNode(tree, parent->m_children[1 - internalIndex(tree, lf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(tree, parent->m_parent, lf->m_parent, getIndex(tree, sibling));
            releaseNode(tree, lf->m_parent);
            parent = getNode(tree, sibling->m_parent);
            do {
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(tree, parent);
                if (updateAabbFromChildrenAndCheckContainement(tree, index, aabb))
                    break;
                parent = newParent ? getNode(tree, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(tree, tree->m_root);
            tree->m_root = getIndex(tree, sibling);
            sibling->m_parent = 0;
        }
    } else {
        tree->m_root = 0;
    }
    releaseNode(tree, handle);
    --tree->m_numLeaves;
}
}   // namespace ns_hkcdDynamicAabbTree_remove
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f35ed0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:104
namespace ns_hkcdDynamicAabbTree_rebuild {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


extern int hkMonitorStream_m_instance;
void* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(void*, void*, int, unsigned char, int, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkcdDynamicAabbTree_rebuild(Object3* apArg1, Object5* apArg2)
{
    int tmp;
    Object* _timerStreamPtr105 = TlsGetValue(hkMonitorStream_m_instance);
    if (_timerStreamPtr105->m8 < _timerStreamPtr105->m18)
    {
        Object2* h = _timerStreamPtr105->m8;
        _timerStreamPtr105->m8->m0 = "TtREBUILD";
        h->m8 = (int)__rdtsc();
        _timerStreamPtr105->m8 = (Object2*)&h->m10;
    }
    hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(apArg1->m18, &tmp, apArg1->m18->m20, 1, 0x20, 0x10);
    Object6* value6;
    if (tmp != 0)
    {
        void* value4 = _timerStreamPtr105->m8;
        apArg2->m0 = 1;
        value6 = (Object6*)value4;
    }
    else
    {
        void* value5 = _timerStreamPtr105->m8;
        apArg2->m0 = 0;
        value6 = (Object6*)value5;
    }
    if (value6 < _timerStreamPtr105->m18)
    {
        value6->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        _timerStreamPtr105->m8 = (Object2*)&value6->m10;
    }
    return apArg2;
}
}   // namespace ns_hkcdDynamicAabbTree_rebuild

// @f4 0x141f35fd0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:92
namespace ns_hkcdDynamicAabbTree_clear {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct Inner {
    void* data;
    uint32_t size;
    int32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct hkcdDynamicAabbTree {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner* m_treePtr;
    void clear();
};

void hkcdDynamicAabbTree::clear()
{
    Inner* tree = m_treePtr;
    int32_t count = tree->count;
    tree->size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(tree->data, bytes);
    }
    tree->data = 0;
    tree->count = static_cast<int32_t>(0x80000000u);
    tree->unk10 = 0;
    tree->unk1c = 0;
    tree->unk20 = 0;
    tree->unk18 = 0;
}
}   // namespace ns_hkcdDynamicAabbTree_clear

// @f4 0x141f36080  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:148
namespace ns_hkcdDynamicAabbTree_queryAabb {
// addr: 0x141f36080
// src: reasoned

typedef struct
{
    int m_enum;
} hkResult;

class hkAabb;
struct hkContainerTempAllocator;
template <typename T, typename A> class hkArray;

namespace hkcdDynamicTree { class DefaultTree48Storage; }

template <typename T>
hkResult hkcdAabbTree_queryAabbHits(const void*, const hkAabb&, hkArray<unsigned int, hkContainerTempAllocator>&);

struct hkcdDynamicAabbTree
{
    char unk00[0x18];
    const void* m_treePtr;
    void* queryAabb(void* out, hkArray<unsigned int, hkContainerTempAllocator>& arr);
};

void* hkcdDynamicAabbTree::queryAabb(void* out, hkArray<unsigned int, hkContainerTempAllocator>& aabb)
{
    const void* tree = m_treePtr;
    if (!tree)
    {
        *(int*)out = 1;
        return out;
    }
    hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(out, *reinterpret_cast<const hkAabb*>(tree), aabb);
    return out;
}
}   // namespace ns_hkcdDynamicAabbTree_queryAabb

// @f4 0x141f360d0  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:163
extern void hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkcdDynamicAabbTree_getClosestPoint(int64_t self,uint64_t point,uint64_t maxDistance,uint64_t closestPointOut)
{
  hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage((uint64_t)(*(uint64_t *)&((fields::hkcdDynamicAabbTree *)self)->m_treePtr), (uint64_t)(point), (uint64_t)(maxDistance), (uint64_t)(0), (uint64_t)(closestPointOut));
  return;
}

// @f4 0x141f361c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:240
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdDynamicTree {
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
void __fastcall hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(void* tree, void* stack, void* query);
}

struct Elem {
    uint8_t raw[4];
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
    uint64_t pad08;
    Aabb aabb;
};

// Runs a Havok tree AABB overlap query using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x141f361c0
void TreeQuery(void* tree, const Aabb* aabb, void* query) {
    Query masterQuery;
    masterQuery.cb = query;
    masterQuery.aabb = *aabb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(tree, &stack, &masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdDynamicTree

// @f4 0x141f36300  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_DefaultTree48Storage {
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

typedef uint32_t Slot;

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


struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbQuery(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141f36300
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap masterQuery;
    masterQuery.query = query;
    masterQuery.earlyExit = 1;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbQuery(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_DefaultTree48Storage

// @f4 0x141f36450  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:448
namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree {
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
void __fastcall hkcdTreeQueries_binary_DefaultTree48Storage(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[8];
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

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary dynamic tree query.
// src: PC_PDB_2019 0x141f36450
void hkcdDynamicTree_self(void* tree, void* query) {
    void* localCb = query;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTree48Storage(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree

// @f4 0x141f365a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:457
namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree_2 {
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
void __fastcall hkcdTreeQueries_binary_DefaultTree48Storage(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[8];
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

// Allocates a LIFO-backed traversal stack and runs a two-tree binary dynamic tree query.
// src: PC_PDB_2019 0x141f365a0
void hkcdDynamicTree_pair(void* treeA, void* treeB, void* query) {
    void* localCb = query;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTree48Storage(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree_2

// @f4 0x141f366f0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:221
namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DefaultTree48Storage_AllPairsWrapper {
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
void __fastcall hkcdTreeQueries_binary_DefaultTree48Storage(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[8];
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
// src: PC_PDB_2019 0x141f366f0
void hkcdDynamicTree_binary(bool self, void* treeA, void* treeB, void* query, void* rootContextA, void* rootContextB) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DefaultTree48Storage(self, treeA, treeB, &stack, query, rootContextA, rootContextB);
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DefaultTree48Storage_AllPairsWrapper

// @f4 0x141f36860  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DefaultTree48Storage_SlotPair {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
template<class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<hkUint32> {};
struct DynamicStorage32 {
    typedef CodecRawUint Node;
    hkArray<Node> m_nodes;
    hkUint32 m_firstFree;
};

template<class Storage> struct Tree : Storage {
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;

    struct NodeContext {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
        hkUint32 m_index;
    };

    __forceinline void setContextFromSlot(NodeContext& context, hkUint32 index) const {
        context.m_index = index;
        context.m_node = this->m_nodes.begin() + index;
        context.m_aabb = context.m_node->m_aabb;
    }
};
class DefaultTree48Storage : public Tree<DynamicStorage32> {};
}

namespace hkcdAabbTreeQueries {
class AllPairsCollector {
public:
    virtual ~AllPairsCollector();
    virtual void addPair(hkUint32, const hkAabb&, hkUint32, const hkAabb&);
};
}

template<class Tree> struct WrappedAllPairsQuery {
    hkcdAabbTreeQueries::AllPairsCollector* m_collector;
    __forceinline void processLeaves(const typename Tree::NodeContext& a, const typename Tree::NodeContext& b) {
        m_collector->addPair(a.m_node->m_children[1], a.m_aabb, b.m_node->m_children[1], b.m_aabb);
    }
};

template<class T> struct hkLocalArray : hkArray<T> {
    __forceinline void popBack() { --this->m_size; }
    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks {
template<int Capacity, class Slot> struct Dynamic {
    hkLocalArray<Slot> m_stack;
    __forceinline const Slot& pop() {
        const Slot& slot = m_stack.back();
        m_stack.popBack();
        return slot;
    }
    __forceinline void push(const Slot& slot) {
        Slot& dest = m_stack.expandOne();
        hkArrayUtil::constructWithArray(&dest, 1, &slot, hkTrait::TypeIsPod());
    }
};
}

template<template<int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class A, class B> struct SlotPair {
        hkUint32 m_nodeA, m_nodeB;
    };
    template<class Q> struct BaseWrapper {
        Q& m_query;
    };
    template<class Q> struct AllPairsWrapper : BaseWrapper<Q> {
        template<class C> __forceinline hkBool32 processNodes(const C& first, const C& second) const {
            return first.m_aabb.overlaps(second.m_aabb);
        }
    };
    template<class A, class B, class Stack, class Query>
    static void binary(bool, const A&, const B&, Stack&, Query&,
                       const typename A::NodeContext*, const typename B::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::DefaultTree48Storage Tree48;
typedef Queries::SlotPair<Tree48, Tree48> Pair;
typedef hkcdTreeQueriesStacks::Dynamic<64, Pair> PairStack;
typedef Queries::AllPairsWrapper<WrappedAllPairsQuery<Tree48> > PairQuery;

// src: PC_PDB_2019 0x141f36860
template<> template<>
void Queries::binary<Tree48, Tree48, PairStack, PairQuery>(
    bool self, const Tree48& treeA, const Tree48& treeB, PairStack& stackInstance, PairQuery& query,
    const Tree48::NodeContext* rootContextA, const Tree48::NodeContext* rootContextB)
{
    if (bool((!treeA.m_root) | (!treeB.m_root)))
        return;

    const int stackBase = stackInstance.m_stack.getSize();
    Tree48::NodeContext contextA, contextB;
    if (rootContextA)
        contextA = *rootContextA;
    else
        treeA.setContextFromSlot(contextA, treeA.m_root);
    if (rootContextB)
        contextB = *rootContextB;
    else
        treeB.setContextFromSlot(contextB, treeB.m_root);
    hkUint32 slotA = contextA.m_index;
    hkUint32 slotB = contextB.m_index;
    if (!self && !(query.processNodes(contextB, contextA) > 0))
        return;

    for (;;) {
        if (self && contextA.m_node == contextB.m_node) {
            if (contextA.m_node->m_children[0]) {
                Tree48::NodeContext children[2];
                treeA.setContextFromSlot(children[0], contextA.m_node->m_children[0]);
                treeA.setContextFromSlot(children[1], contextA.m_node->m_children[1]);
                Pair rr = { children[1].m_index, children[1].m_index };
                stackInstance.push(rr);
                if (query.processNodes(children[0], children[1]) > 0) {
                    Pair lr = { children[0].m_index, children[1].m_index };
                    stackInstance.push(lr);
                }
                slotA = children[0].m_index;
                slotB = children[0].m_index;
                contextA = children[0];
                contextB = children[0];
                continue;
            }
        } else if (contextA.m_node->m_children[0]) {
            Tree48::NodeContext childrenA[2];
            treeA.setContextFromSlot(childrenA[0], contextA.m_node->m_children[0]);
            treeA.setContextFromSlot(childrenA[1], contextA.m_node->m_children[1]);
            if (contextB.m_node->m_children[0]) {
                Tree48::NodeContext childrenB[2];
                treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
                treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
                hkBool32 c00 = query.processNodes(childrenA[0], childrenB[0]);
                hkBool32 c01 = query.processNodes(childrenA[0], childrenB[1]);
                hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
                hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
                if (c11 > 0) {
                    Pair p11 = { childrenA[1].m_index, childrenB[1].m_index };
                    stackInstance.push(p11);
                }
                if (c10 > 0) {
                    Pair p10 = { childrenA[1].m_index, childrenB[0].m_index };
                    stackInstance.push(p10);
                }
                if (c01) {
                    Pair p01 = { childrenA[0].m_index, childrenB[1].m_index };
                    stackInstance.push(p01);
                }
                if (c00) {
                    Pair p00 = { childrenA[0].m_index, childrenB[0].m_index };
                    stackInstance.push(p00);
                }
            } else {
                hkBool32 c0 = query.processNodes(childrenA[0], contextB);
                hkBool32 c1 = query.processNodes(childrenA[1], contextB);
                if (c1 > 0) {
                    Pair p1 = { childrenA[1].m_index, slotB };
                    stackInstance.push(p1);
                }
                if (c0 > 0) {
                    Pair p0 = { childrenA[0].m_index, slotB };
                    stackInstance.push(p0);
                }
            }
        } else if (contextB.m_node->m_children[0]) {
            Tree48::NodeContext childrenB[2];
            treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
            treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
            hkBool32 c0 = query.processNodes(contextA, childrenB[0]);
            hkBool32 c1 = query.processNodes(contextA, childrenB[1]);
            if (c1 > 0) {
                Pair p1 = { slotA, childrenB[1].m_index };
                stackInstance.push(p1);
            }
            if (c0 > 0) {
                Pair p0 = { slotA, childrenB[0].m_index };
                stackInstance.push(p0);
            }
        } else {
            query.m_query.processLeaves(contextA, contextB);
        }
        if (stackInstance.m_stack.getSize() <= stackBase)
            break;
        const Pair& pair = stackInstance.pop();
        slotA = pair.m_nodeA;
        slotB = pair.m_nodeB;
        treeA.setContextFromSlot(contextA, slotA);
        treeB.setContextFromSlot(contextB, slotB);
    }
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DefaultTree48Storage_SlotPair
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37200  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_call_RayCastWrapper_DefaultTree48Storage {
// twin propagate: copied from matched 0x141f377d0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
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
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int hkcdTreeQueries_IfProcessChildren_call_DefaultTree48Storage(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* c)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, c[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, c[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_RayCastWrapper_DefaultTree48Storage
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f377d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_RayCastWrapper_DefaultTree48Storage {
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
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
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int hkcdTreeQueries_IfProcessChildren_Member_call_DefaultTree48Storage(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* children)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, children[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, children[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_RayCastWrapper_DefaultTree48Storage
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37900  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_SphereCastWrapper_DefaultTree48Storage {
// src: PC_PDB_2019 0x141f37900
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<SphereCastW, hkcdDynamicTree::DefaultTree48Storage>::Member::call<NodeContextT>(SphereCastW& q, const NodeContextT* c)
{
    return q.processChildren<hkcdDynamicTree::DefaultTree48Storage>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_SphereCastWrapper_DefaultTree48Storage
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f37f80  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_DefaultTree48Storage {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f37f80)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_DefaultTree48Storage(int n, const char*) {
    StackAlloc* mem = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = mem->cur;
    char* next = p + sz;
    if (sz <= mem->maxSize && next <= mem->end) {
        mem->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(mem, sz);
}
}   // namespace ns_hkAllocateStack_DefaultTree48Storage

// @f4 0x141f37fd0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_DefaultTree48Storage {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f37fd0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_DefaultTree48Storage(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_DefaultTree48Storage

// @f4 0x141f38040  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:53
namespace ns_hkcdAabbTree_castRay_hkcdDynamicTree_DefaultTree48Storage {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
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

// src: PC_PDB_2019 0x141f38040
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
template unsigned int hkcdAabbTree_castRay<hkcdDynamicTree::DefaultTree48Storage>(
    const void*, const hkVector4f&, const hkVector4f&, hkcdAabbTreeQueries::RaycastCollector*);
}   // namespace ns_hkcdAabbTree_castRay_hkcdDynamicTree_DefaultTree48Storage

// @f4 0x141f38110  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:64
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdAabbTree_castSphere_hkcdDynamicTree_DefaultTree48Storage {
namespace hkMath
{
extern "C" __declspec(align(16)) const int32_t hkMath_hkSse_floatTwo[4];
}
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo

namespace hkcdDynamicTree
{
class DefaultTree48Storage;  // src: PC_PDB_2019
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
unsigned int hkcdAabbTree_castSphere<hkcdDynamicTree::DefaultTree48Storage>(
    const void* treePtr, const hkVector4f& start, const hkVector4f& end,
    const hkSimdFloat32& radius, hkcdAabbTreeQueries::RaycastCollector* collector)
{
    typedef hkcdDynamicTree::DefaultTree48Storage Tree;
    WrappedRaycastQuery<Tree> wrq(collector);
    hkcdRay ray;
    ray.setEndPoints(start, end, g_vectorfConstants_3_m128_f32_0);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::sphereCast(
        *static_cast<const Tree*>(treePtr), ray, radius, wrq);
    return wrq.m_numHits;
}
}   // namespace ns_hkcdAabbTree_castSphere_hkcdDynamicTree_DefaultTree48Storage
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f381f0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:235
void hkcdTreeQueries_allPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree_2(void* owner, void* value, void* valuePtr);

void hkcdAabbTree_getAllPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree(void* owner, void* value, void* third)
{
    void* saved = owner;
    saved = third;
    hkcdTreeQueries_allPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree_2(owner, value, &saved);
}

// @f4 0x141f38210  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:223
void hkcdTreeQueries_allPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree(uint8_t*, uint8_t*);
void hkcdAabbTree_getAllPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree_2(uint64_t treePtr, uint64_t collector)
{
    uint64_t t = treePtr;
    treePtr = collector;
    hkcdTreeQueries_allPairs_hkcdDynamicTree_DefaultTree48Storage_hkcdDynamicAabbTree((uint8_t*)t, (uint8_t*)&treePtr);
}

// @f4 0x141f38230  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:188
namespace ns_hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage {
// src: PC_PDB_2019 0x141f38230


class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }

    inline void setW(const hkSimdFloat32& w);
};


inline void hkVector4f::setW(const hkSimdFloat32& w) {
    m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
}

namespace hkcdAabbTreeQueries {
    class ClosestPointCollector {
    public:
        virtual ~ClosestPointCollector();
    };
}

namespace hkcdDynamicTree {
    class DefaultTree48Storage {};
}

template <typename TreeStorage>
struct WrappedClosestPointQuery {
    unsigned int m_key;
    hkVector4f m_point;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;

    inline WrappedClosestPointQuery(hkcdAabbTreeQueries::ClosestPointCollector* collector)
        : m_key(0xffffffff), m_collector(collector) {}
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic {};
}

template <typename Stack, int N, int M>
class hkcdTreeQueries {
public:
    template <typename TreeStorage, typename Query>
    static hkSimdFloat32 closest(
        TreeStorage const& tree,
        hkVector4f const& point,
        Query& query,
        hkSimdFloat32 const& maxDistanceSquared);
};

template <typename TreeStorage>
unsigned int hkcdAabbTree_getClosestPoint(
    void const* treePtr,
    hkVector4f const& point,
    hkSimdFloat32 const& maxDistance,
    hkcdAabbTreeQueries::ClosestPointCollector* collector,
    hkVector4f& closestPointOut)
{
    WrappedClosestPointQuery<TreeStorage> query(collector);
    query.m_point = point;
    hkSimdFloat32 distanceSquared = maxDistance * maxDistance;
    query.m_point.setW(distanceSquared);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        *reinterpret_cast<TreeStorage const*>(treePtr),
        point,
        query,
        distanceSquared);

    closestPointOut = query.m_point;
    return query.m_key;
}

template unsigned int hkcdAabbTree_getClosestPoint<hkcdDynamicTree::DefaultTree48Storage>(
    void const*,
    hkVector4f const&,
    hkSimdFloat32 const&,
    hkcdAabbTreeQueries::ClosestPointCollector*,
    hkVector4f&);
}   // namespace ns_hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage

// @f4 0x141f382a0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:94
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdAabbTree_queryAabb_hkcdDynamicTree_DefaultTree48Storage {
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

namespace hkcdDynamicTree {
    class DefaultTree48Storage {
    public:
        typedef unsigned int NodeHandle;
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

// src: PC_PDB_2019 0x141f382a0
template <>
void hkcdAabbTree_queryAabb<hkcdDynamicTree::DefaultTree48Storage>(const void* treePtr, const hkAabb& aabb, hkcdAabbTreeQueries::AabbCollector* collector) throw()
{
    const hkcdDynamicTree::DefaultTree48Storage& tree = *static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(treePtr);
    WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> waq(collector);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(tree, aabb, waq);
}
}   // namespace ns_hkcdAabbTree_queryAabb_hkcdDynamicTree_DefaultTree48Storage
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141f38610  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:799
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapper_processChildren_hkcdDynamicTree {
// twin propagate: copied from matched 0x141f377d0 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141f377d0
// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl (logic), hkcdTreeQueriesInternals.inl:781 RayCastWrapper::processChildren
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext> (0x141f377d0, 291 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Member@?$IfProcessChildren@U?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@VDefaultTree48Storage@hkcdDynamicTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$RayCastWrapper@U?$WrappedRaycastQuery@VDefaultTree48Storage@hkcdDynamicTree@@@@@2@PEBUNodeContext@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> >,class hkcdDynamicTree::DefaultTree48Storage>::Member::call<struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<struct WrappedRaycastQuery<class hkcdDynamicTree::DefaultTree48Storage> > &,struct hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1f377c0, relocations only)
//   +0x00..+0x122 hkcdtreequeriesinternals.inl:133  81 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      19 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct WrappedRaycastQuery;
class hkcdAabbTreeQueries;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    class DefaultTree48Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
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
template<> struct WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;   // 0x0
    unsigned int m_hasHit;   // 0x8
};
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        struct NodeContext;
        // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:358  (size 0x30)
        struct NodeContext
        {
            hkAabb m_aabb;   // 0x0
            const hkcdDynamicTree::CodecRawUint* m_node;   // 0x20
            unsigned int m_index;   // 0x28
        };
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:514  (size 0x28)
    class DefaultTree48Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>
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
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(T0 & q, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const * children)
            template<class T0> static int call(T0 & q, T0 const * children);   // the target (member template declaration)
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:781  (size 0x50)
    template<class T0> struct RayCastWrapper : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        int m_selectResult;   // 0x40
    };
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >,hkcdDynamicTree::DefaultTree48Storage> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DefaultTree48Storage hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 40 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 48 ? 1 : -1];
typedef char hkl_off7_m_aabb[offsetof(hkl_t7, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off7_m_parent[offsetof(hkl_t7, m_parent) == 32 ? 1 : -1];
typedef char hkl_off7_m_children[offsetof(hkl_t7, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_nodes[offsetof(hkl_t10, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off10_m_firstFree[offsetof(hkl_t10, m_firstFree) == 16 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_numLeaves[offsetof(hkl_t11, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off11_m_path[offsetof(hkl_t11, m_path) == 28 ? 1 : -1];
typedef char hkl_off11_m_root[offsetof(hkl_t11, m_root) == 32 ? 1 : -1];
typedef WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_collector[offsetof(hkl_t12, m_collector) == 0 ? 1 : -1];
typedef char hkl_off12_m_hasHit[offsetof(hkl_t12, m_hasHit) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries::RaycastCollector hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 8 ? 1 : -1];
typedef hkcdAabbTreeQueries hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 80 ? 1 : -1];
typedef char hkl_off15_m_ray[offsetof(hkl_t15, m_ray) == 16 ? 1 : -1];
typedef char hkl_off15_m_selectResult[offsetof(hkl_t15, m_selectResult) == 64 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkcdRay hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 48 ? 1 : -1];
typedef char hkl_off17_m_origin[offsetof(hkl_t17, m_origin) == 0 ? 1 : -1];
typedef char hkl_off17_m_direction[offsetof(hkl_t17, m_direction) == 16 ? 1 : -1];
typedef char hkl_off17_m_invDirection[offsetof(hkl_t17, m_invDirection) == 32 ? 1 : -1];
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 48 ? 1 : -1];
typedef char hkl_off18_m_aabb[offsetof(hkl_t18, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off18_m_node[offsetof(hkl_t18, m_node) == 32 ? 1 : -1];
typedef char hkl_off18_m_index[offsetof(hkl_t18, m_index) == 40 ? 1 : -1];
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > RayCastQ;

// src: PC_PDB_2019 0x141f377d0
int hkcdTreeQueries_RayCastWrapper_processChildren_hkcdDynamicTree(RayCastQ& q, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext* nodes)
{
    hkSimdReal fraction0 = q.m_ray.m_direction.getComponent<3>();
    hkSimdReal fraction1 = fraction0;
    int ret = (hkcdIntersectRayAabb(q.m_ray, nodes[0].m_aabb, &fraction0) ? 1 : 0) | (hkcdIntersectRayAabb(q.m_ray, nodes[1].m_aabb, &fraction1) ? 2 : 0);
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapper_processChildren_hkcdDynamicTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f38740  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1019
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_SphereCastWrapper_processChildren_hkcdDynamicTree {
// src: PC_PDB_2019 0x141f38740
// hkcdTreeQueries<Dynamic,64,0>::SphereCastWrapper<WrappedRaycastQuery<DefaultTree48Storage>>::processChildren: the ray cast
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

class hkcdDynamicTree
{
public:
    struct Codec32;

    struct DynamicStorage32
    {
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for NodeContext (0x30 bytes, the node AABB first).
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint32 m_index;
        };
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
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
typedef hkcdDynamicQueries64::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > SphereCastW;
typedef hkcdDynamicTree::DefaultTree48Storage::NodeContext NodeContextT;

template <>
template <>
template <>
int SphereCastW::processChildren<hkcdDynamicTree::DefaultTree48Storage, NodeContextT>(const NodeContextT* children)
{
    return hkcdSphereCastProcessChildrenStandIn(*this, children);
}
}   // namespace ns_hkcdTreeQueries_SphereCastWrapper_processChildren_hkcdDynamicTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f388a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_WrappedAabbQuery {

struct AabbCollector
{
    virtual void Reserved0();
    virtual int processLeaf(uint32_t leafData, const hkAabb& aabb);
};

struct CodecRawUint
{
    char pad00[0x28];
    uint32_t m_data;                // 0x28

    uint32_t getLeafData() const { return m_data; }
};

struct NodeContext
{
    hkAabb m_aabb;                // 0x00
    const CodecRawUint* m_node;   // 0x20
    uint32_t m_index;                       // 0x28
};

struct WrappedAabbQuery
{
    AabbCollector* m_query;

    int processLeaf(const NodeContext& leaf) { return m_query->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb); }
};

struct AabbOverlapsWithEarlyExitWrapper
{
    WrappedAabbQuery* m_query;    // 0x00
    uint32_t m_continue;                    // 0x08

    void processLeaf(const NodeContext& leaf) { m_continue = m_continue && m_query->processLeaf(leaf); }
};

void hkcdDynamicTree_Tree_processLeaf_DynamicStorage32(const void* tree, AabbOverlapsWithEarlyExitWrapper& q, const NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_WrappedAabbQuery

// @f4 0x141f38910  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_RayCastWrapper {




namespace hkcdDynamicTree {
    struct CodecRawUint {
        hkAabb m_aabb;
        unsigned int m_children[2];
        unsigned int m_userData;
    };

    struct DynamicStorage32 {
        unsigned char m_pad[24];
    };

    class DefaultTree48Storage {};

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned int m_root;

        struct NodeContext {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

struct RaycastCollector {
    virtual void unused0();
    virtual unsigned int processLeaf(unsigned int userData, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkSimdFloat32& maxFraction);
};

template <typename Storage>
struct WrappedRaycastQuery {
    RaycastCollector* m_target;
    unsigned int m_flags;
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct BaseWrapper {
        Query* m_query;
        unsigned char m_pad[8];
    };

    template <typename Query>
    struct RayCastWrapper : public BaseWrapper<Query> {
        hkcdRay m_ray;
        int m_selectResult;
    };
};

// src: PC_PDB_2019 0x141f38910
template <typename Storage>
template <typename Query>
void hkcdDynamicTree::Tree<Storage>::processLeaf(Query& q, const NodeContext& leaf) const
{
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>* query = q.m_query;
    RaycastCollector* target = query->m_target;
    hkSimdFloat32 maxFraction;
    maxFraction.m_real = _mm_shuffle_ps(q.m_ray.m_direction.m_quad, q.m_ray.m_direction.m_quad, 0xff);
    query->m_flags |= target->processLeaf(leaf.m_node->m_userData, leaf, maxFraction);
    q.m_ray.m_direction.m_quad = _mm_shuffle_ps(
        q.m_ray.m_direction.m_quad,
        _mm_unpackhi_ps(q.m_ray.m_direction.m_quad, maxFraction.m_real),
        0xc4);
}

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf<
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& q,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf) const;
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_RayCastWrapper

// @f4 0x141f38970  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_SphereCastWrapper {
namespace hkcdDynamicTree {

struct DynamicStorage32
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_leafData;
    };
};

template <class Storage>
struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const typename Storage::Node* m_node;
    };

    template <class Query>
    void processLeaf(Query& query, const NodeContext& context) const;
};

class DefaultTree48Storage
{
public:
    typedef Tree<DynamicStorage32>::NodeContext NodeContext;
};

} // namespace hkcdDynamicTree


template <class Tree>
struct WrappedRaycastQuery
{
    struct Collector
    {
        virtual ~Collector();
        virtual hkUint32 processLeaf(hkUint32 leafData, const typename Tree::NodeContext& context,
                                    hkSimdFloat32& fraction) = 0;
    };

    Collector* m_collector;
    hkUint32 m_hit;

    void processLeaf(const typename Tree::NodeContext& context, hkcdRay& ray)
    {
        hkSimdFloat32 fraction = ray.m_direction.getComponent<3>();
        m_hit |= m_collector->processLeaf(context.m_node->m_leafData, context, fraction);
        ray.m_direction.setXYZ_W(ray.m_direction, fraction);
    }
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct SphereCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
    };
};

// src: PC_PDB_2019 0x141f38970
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::processLeaf(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>>& query,
    const NodeContext& context) const
{
    query.m_query.processLeaf(context, query.m_ray);
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_SphereCastWrapper

// @f4 0x141f38a40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:828
namespace ns_hkcdTreeQueries_RayCastWrapper_processLeaf_hkcdDynamicTree {
struct RaycastCollector {
    virtual void unk00() = 0;
    virtual uint32_t unk08(uint32_t arg, void* source, __m128* w) = 0;
};

struct Inner {
    RaycastCollector* holder;
    uint32_t flags;
};

struct CodecRawUint {
    uint8_t unk00[0x28];
    uint32_t value;
};

struct BStruct {
    uint8_t unk00[0x20];
    CodecRawUint* unk20;
};

struct Outer {
    Inner* inner;
    uint8_t unk08[0x18];
    __m128 vec;
};

void hkcdTreeQueries_RayCastWrapper_processLeaf_hkcdDynamicTree(Outer* outer, BStruct* leaf)
{
    __m128 vec = outer->vec;
    Inner* inner = outer->inner;
    CodecRawUint* sub = leaf->unk20;
    RaycastCollector* holder = inner->holder;
    __m128 w = _mm_shuffle_ps(vec, vec, 0xff);
    uint32_t value = sub->value;
    uint32_t result = holder->unk08(value, leaf, &w);
    inner->flags |= result;
    __m128 reloaded = outer->vec;
    __m128 temp = _mm_unpackhi_ps(reloaded, w);
    outer->vec = _mm_shuffle_ps(reloaded, temp, 0xc4);
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapper_processLeaf_hkcdDynamicTree

// @f4 0x141f38aa0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1050
namespace ns_hkcdTreeQueries_SphereCastWrapper_processLeaf_hkcdDynamicTree {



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
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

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

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >::processLeaf<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace ns_hkcdTreeQueries_SphereCastWrapper_processLeaf_hkcdDynamicTree

// @f4 0x141f38b10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_WrappedAabbQuery {

namespace hkcdDynamicTree
{
    struct CodecRawUint
    {
        char pad[0x28];
        unsigned int m_value;

        unsigned int getLeafData() const { return m_value; }
    };
    struct DynamicStorage32 {};

    template <class S>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUint* m_node;
            unsigned int m_index;
        };

        template <class Q>
        void processLeaf(Q& q, const NodeContext& leaf) const { q.processLeaf(leaf); }
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    public:
        char data[40];
    };
}

namespace hkcdTreeQueriesStacks
{
    template <int N, class T>
    struct Dynamic
    {
        T data[N];
    };
}

class AabbCollector
{
public:
    virtual void dummy0();
    virtual int collect(unsigned int index, const hkAabb& aabb);
};

class hkCollectorOwner
{
public:
    AabbCollector* collector;
};

template <class Storage>
struct WrappedAabbQuery
{
    AabbCollector* collector;

    int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
    {
        return collector->collect(leaf.m_node->getLeafData(), leaf.m_aabb);
    }
};

template <template <int, class> class Stack, int N, int M>
struct hkcdTreeQueries
{
    template <class Q>
    struct BaseWrapper
    {
        Q* m_query;
    };

    template <class Q>
    struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<Q>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        void processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }
    };

    template <class T, int Dummy>
    struct UnaryTrampoline
    {
        template <class Storage, class S, class Q>
        static void processLeaf(const Storage& tree, S&, Q& query,
                                const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
    };
};

// src: PC_PDB_2019 0x141f38b10
template <template <int, class> class Stack, int N, int M>
template <class T, int Dummy>
template <class Storage, class S, class Q>
void hkcdTreeQueries<Stack, N, M>::UnaryTrampoline<T, Dummy>::processLeaf(const Storage& tree, S&, Q& query,
        const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
    tree.processLeaf(query, context);
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage&, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >&, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_WrappedAabbQuery

// @f4 0x141f38b80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_RayCastWrapper {
struct RaycastCollector
{
    virtual void unk00() = 0;
    virtual uint32_t calculate(int value, void* context, __m128& out) = 0;
};

struct Holder
{
    RaycastCollector* object;
    uint32_t flags;
    uint32_t unk0c;
};

struct ValueHolder
{
    uint64_t map_;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t value;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t valueHolderAddress;
};

struct Wrapper
{
    Holder* holder;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec;
};

void hkcdTreeQueries_UnaryTrampoline_processLeaf_RayCastWrapper(void* tree, void* unused2, Wrapper* query, Context* context)
{
    Holder* holder = query->holder;
    __m128 original = query->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    RaycastCollector* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder*)valueHolderAddress)->value;
    uint32_t result = object->calculate(value, context, out);
    holder->flags |= result;

    __m128 fresh = query->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    query->vec = fresh;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_RayCastWrapper

// @f4 0x141f38be0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_SphereCastWrapper {
struct RaycastCollector
{
    virtual void unk00() = 0;
    virtual uint32_t processLeaf(int value, void* context, __m128& out) = 0;
};

struct Holder
{
    RaycastCollector* object;
    uint32_t flags;
    uint32_t unk0c;
};

struct ValueHolder
{
    uint64_t map_;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t value;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t valueHolderAddress;
};

struct Wrapper
{
    Holder* holder;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec;
};

void hkcdTreeQueries_UnaryTrampoline_processLeaf_SphereCastWrapper(void* tree, void* unused2, Wrapper* query, Context* context)
{
    Holder* holder = query->holder;
    __m128 original = query->vec;
    uint64_t valueHolderAddress = context->valueHolderAddress;
    RaycastCollector* object = holder->object;

    __m128 out = _mm_shuffle_ps(original, original, 0xff);
    int value = ((ValueHolder*)valueHolderAddress)->value;
    uint32_t result = object->processLeaf(value, context, out);
    holder->flags |= result;

    __m128 fresh = query->vec;
    __m128 mixed = _mm_unpackhi_ps(fresh, out);
    fresh = _mm_shuffle_ps(fresh, mixed, 0xc4);
    query->vec = fresh;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_DefaultTree48Storage_SphereCastWrapper

// @f4 0x141f38c40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1265
namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_DefaultTree48Storage {
struct CodecRawUint {
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Context {
    uint8_t unknown000[0x20];
    CodecRawUint* unknown020;
};

struct AllPairsCollector {
    virtual void unknown000();
    virtual void unknown008(uint32_t firstValue, Context* context, uint32_t secondValue, Context* source);
};

struct Holder {
    AllPairsCollector* unknown000;
};

struct Wrapper {
    Holder* unknown000;
};

void hkcdTreeQueries_AllPairsWrapper_processLeaves_DefaultTree48Storage(Wrapper* wrapper, Context* leafA, Context* leafB)
{
    Holder* holder = wrapper->unknown000;
    CodecRawUint* inner = leafA->unknown020;
    AllPairsCollector* target = holder->unknown000;
    CodecRawUint* sourceInner = leafB->unknown020;
    uint32_t firstValue = inner->unknown028;
    target->unknown008(firstValue, leafA, sourceInner->unknown028, leafB);
}
}   // namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_DefaultTree48Storage

// @f4 0x141f38ff0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:333
namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicTree_DefaultTree48Storage_hkVector4f {
namespace hkcdDynamicTree { class DefaultTree48Storage; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        direction.setXYZ_W(direction, fraction);
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_origin = start;
        m_direction = direction;
        m_invDirection = inverse;
    }
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree&, const hkcdRay&, Query&);
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to,
                                 Query& query, const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f38ff0
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    ray.setEndPoints(from, to, fraction);
    return rayCast(tree, ray, query);
}
template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>&, const hkSimdFloat32&);
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicTree_DefaultTree48Storage_hkVector4f

// @f4 0x141f395a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_AabbOverlapsNoEarlyExitWrapper {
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

typedef uint32_t Slot;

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

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f395a0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_AabbOverlapsNoEarlyExitWrapper

// @f4 0x141f396d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_AabbOverlapsWithEarlyExitWrapper {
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

typedef uint32_t Slot;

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

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f396d0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_AabbOverlapsWithEarlyExitWrapper

// @f4 0x141f39800  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_ClosestFromPointWrapper {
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

typedef uint32_t Slot;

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

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_WrappedClosestPointQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f39800
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTree48Storage_WrappedClosestPointQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_ClosestFromPointWrapper

// @f4 0x141f39930  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_AabbOverlapsNoEarlyExitWrapper {
// src: PC_PDB_2019 0x141f39930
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
    hkcdDynamicTree::DefaultTree48Storage,
    hkcdTreeQueriesStacks::Dynamic<64, hkUint32>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQuery<hkcdDynamicTree::DefaultTree48Storage> >
>(
    const hkcdDynamicTree::DefaultTree48Storage&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUint32>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<WrappedAabbHitsQuery<hkcdDynamicTree::DefaultTree48Storage> >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_AabbOverlapsNoEarlyExitWrapper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f39b40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_AabbOverlapsWithEarlyExitWrapper {
// src: PC_PDB_2019 0x141f39b40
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
			context.m_index = 0;
			context.m_node = this->getNode(0, prefetch);
			context.m_aabb = m_domain;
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
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && m_aabb.overlaps(context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Default
		{
			static __forceinline hkUint32 call(QUERY& query, const typename TREE::NodeContext* children)
			{
				return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
			}
		};
		static __forceinline hkUint32 call(QUERY& query, const typename TREE::NodeContext* children)
		{
			return Default::call(query, children);
		}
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
					const int mask = IfProcessChildren<QUERY, TREE>::call(query, children);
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
    hkcdDynamicTree::DefaultTree48Storage,
    hkcdTreeQueriesStacks::Dynamic<64, hkUint32>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >
>(
    const hkcdDynamicTree::DefaultTree48Storage&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUint32>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<WrappedAabbQuery<hkcdDynamicTree::DefaultTree48Storage> >&
);
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_AabbOverlapsWithEarlyExitWrapper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f39da0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_ClosestFromPointWrapper {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			const Index index1 = context.m_node->m_children[1];
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &getNode(index0);
			children[1].m_node = &getNode(index1);
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		// A slot is the node index, copied as one aligned POD element.
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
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
			d = m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, point, closest, pointAabbDistanceSquared);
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
			m_key = leaf.m_node->getLeafData();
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

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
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

// src: PC_PDB_2019 0x141f39da0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage> >& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_ClosestFromPointWrapper
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3a150  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_RayCastWrapper {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			const Index index1 = context.m_node->m_children[1];
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &getNode(index0);
			children[1].m_node = &getNode(index1);
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		// A slot is the node index, copied as one aligned POD element.
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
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
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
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

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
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

// src: PC_PDB_2019 0x141f3a150
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_RayCastWrapper
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3a570  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_SphereCastWrapper {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			const Index index1 = context.m_node->m_children[1];
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &getNode(index0);
			children[1].m_node = &getNode(index1);
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		// A slot is the node index, copied as one aligned POD element.
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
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
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray, hkSimdReal& radius)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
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
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, m_radius);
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

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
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

// src: PC_PDB_2019 0x141f3a570
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_uint_SphereCastWrapper
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3aaf0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_SphereCastWrapper {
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

typedef uint32_t Slot;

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

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_SphereCastWrapper_WrappedRaycastQuery(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f3aaf0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DefaultTree48Storage_SphereCastWrapper_WrappedRaycastQuery(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_SphereCastWrapper

// @f4 0x141f3acb0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:61
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DefaultTree48Storage {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <typename T>
inline T* hkAllocateStack(int n) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <typename T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
        T* p = n ? hkAllocateStack<T>(n) : 0;
        this->m_data = p;
        m_localMemory = p;
        this->m_capacityAndFlags = n | 0x80000000;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdDynamicTree { class DefaultTree48Storage; }
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B>
    struct SlotPair { int m_a; int m_b; };
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic {
    Dynamic(int reserve);
    hkLocalArray<T> m_stack;   // 00
};
}
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> SlotPair48;

// src: PC_PDB_2019 0x141f3acb0
template <>
hkcdTreeQueriesStacks::Dynamic<64, SlotPair48>::Dynamic(int reserve) : m_stack(reserve > 64 ? reserve : 64) {}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DefaultTree48Storage

// @f4 0x141f3ae10  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_ctor_DefaultTree48Storage {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141f3ae10
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint64_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_ctor_DefaultTree48Storage

// @f4 0x141f3afd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DefaultTree48Storage {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3afd0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_DefaultTree48Storage

// @f4 0x141f3b100  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:518
namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_DefaultTree48Storage_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_new

// @f4 0x141f3b130  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.h:25
namespace ns_hkcdDynamicAabbTree_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdDynamicAabbTree_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkcdDynamicAabbTree_operator_delete

// @f4 0x141f3b190
namespace ns_hkcdDynamicAabbTree_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkcdDynamicAabbTree_dtor(hkReferencedObject* self);

void* hkcdDynamicAabbTree_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkcdDynamicAabbTree_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkcdDynamicAabbTree_scalar_deleting_dtor

// @f4 0x141f3b1f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DefaultTree48Storage {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_DefaultTree48Storage(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t numBytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, numBytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_DefaultTree48Storage

// @f4 0x141f3b250  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_DefaultTree48Storage {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f3b250
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_DefaultTree48Storage

// @f4 0x141f3b2b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DefaultTree48Storage {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3b2b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_DefaultTree48Storage

// @f4 0x141f3b360  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_DefaultTree48Storage {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_DefaultTree48Storage(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_DefaultTree48Storage

// @f4 0x141f3b440  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:307
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalRemove_hkcdDynamicAabbTree {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
    template<class T0> struct CodecRaw;
    template<class T0> struct DefaultDynamicStorage;
    template<int V0, class T1, class T2> struct DynamicStorage;
    struct AnisotropicMetric;
    struct CodecRawUint;
    struct DynamicStorage32;
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
    struct AnisotropicMetric
    {
    };
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
    protected:
        unsigned int internalRemove(unsigned int leafIndex);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateAabbFromChildrenAndCheckContainement(PtrTree* t, unsigned int index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove, leaf-aabb wrapper inlined)
unsigned int Tree<DynamicStorage32>::internalRemove(unsigned int leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb.m_min = getNode(t, leafIndex)->m_aabb.m_min;
    aabb.m_max = getNode(t, leafIndex)->m_aabb.m_max;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(t, parent);
                if (updateAabbFromChildrenAndCheckContainement(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_internalRemove_hkcdDynamicAabbTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3b870  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:311
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_optimizeIncremental_DynamicStorage32 {
// src: rebuilt from the listing and PDB layouts (hkcdDynamicTree.inl optimizeIncremental, nextOptimizationNode/getAnscenstor/internalRemove/internalInsert inlined; idioms from work 141f35cc0 remove, 141f35170 insert, 141f3c350 update)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::optimizeIncremental (0x141f3b870, 1345 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?optimizeIncremental@?$Tree@UDynamicStorage32@hkcdDynamicTree@@@hkcdDynamicTree@@QEAAXHH@Z
// signature:  public: void __cdecl hkcdDynamicTree::Tree<struct hkcdDynamicTree::DynamicStorage32>::optimizeIncremental(int,int)
// params:     int passes, int lookahead
// locals:     ins  (names only: the PDB facts carry no local types)
// inlined:    getNode, internalRemove, nextOptimizationNode, getAnscenstor, internalInsert
//   inlined callee candidates (same object file, by name): hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::internalRemove
// callee:     0x141696c00 hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::reserveNodes
// lines:      10 statement groups from the dev PDB line table (1.10.155 rva 0x1f3b860, identical)
//   +0x00..+0x00 hkcddynamictree.inl:311  0 ins  INLINED from hkcddynamictree.inl
//   +0x00..+0x7f hkcddynamictree.inl:312  31 ins  INLINED from hkcddynamictree.inl
//   +0x80..+0xd5 hkcddynamictree.inl:316  26 ins  INLINED from hkcddynamictree.inl
//   +0xd6..+0x271 hkcddynamictree.inl:317  117 ins  INLINED from hkcddynamictree.inl
//   +0x272..+0x275 hkcddynamictree.inl:318  2 ins  INLINED from hkcddynamictree.inl
//   +0x276..+0x2ab hkcddynamictree.inl:320  17 ins  INLINED from hkcddynamictree.inl
//   +0x2ac..+0x2ae hkcddynamictree.inl:321  1 ins  INLINED from hkcddynamictree.inl
//   +0x2af..+0x4e5 hkcddynamictree.inl:323  157 ins  calls ?reserveNodes@?$DynamicStorage@$0A@UAnisotropicMetric@hkcdDy  INLINED from hkcddynamictree.inl
//   +0x4e6..+0x532 hkcddynamictree.inl:324  12 ins  INLINED from hkcddynamictree.inl
//   +0x533..+0x540 hkcddynamictree.inl:326  5 ins  INLINED from hkcddynamictree.inl
//   statement order: 311 312 316 317 318 320 321 323 324 326
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdDynamicAabbTree.obj  (module hkcdDynamicAabbTree.obj, compiler 17.0.60610.1, build_diff identical, tier high)
// source:     Havok/Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicAabbTree.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83
// types:      7 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:23  (size 0x30)
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h:80  (size 0x30)
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h:84  (size 0x1)
    struct AnisotropicMetric
    {
        struct MetricData { hkVector4f m_center; hkVector4f m_extents; };   // PDB local type (hkcddynamictreemetrics.h); members inferred from metricInitialize
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:130  (size 0x18)
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkResult reserveNodes(int numAdditionalNodes);   // callee 0x141696c00
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:238  (size 0x18)
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h:256  (size 0x18)
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    // Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:83  (size 0x28)
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        void optimizeIncremental(int passes, int lookahead);   // the target
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 40 ? 1 : -1];
typedef char hkl_off0_m_numLeaves[offsetof(hkl_t0, m_numLeaves) == 24 ? 1 : -1];
typedef char hkl_off0_m_path[offsetof(hkl_t0, m_path) == 28 ? 1 : -1];
typedef char hkl_off0_m_root[offsetof(hkl_t0, m_root) == 32 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage32 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef hkcdDynamicTree::CodecRawUint hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 48 ? 1 : -1];
typedef hkcdDynamicTree::CodecRaw<unsigned int> hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 48 ? 1 : -1];
typedef char hkl_off3_m_aabb[offsetof(hkl_t3, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off3_m_parent[offsetof(hkl_t3, m_parent) == 32 ? 1 : -1];
typedef char hkl_off3_m_children[offsetof(hkl_t3, m_children) == 36 ? 1 : -1];
typedef hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 24 ? 1 : -1];
typedef hkcdDynamicTree::AnisotropicMetric hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 1 ? 1 : -1];
typedef hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 24 ? 1 : -1];
typedef char hkl_off6_m_nodes[offsetof(hkl_t6, m_nodes) == 0 ? 1 : -1];
typedef char hkl_off6_m_firstFree[offsetof(hkl_t6, m_firstFree) == 16 ? 1 : -1];

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateAabbFromChildrenAndCheckContainement(PtrTree* t, unsigned int index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    hkVector4Comparison mincomp = u.m_min.lessEqual(aabb.m_min);
    hkVector4Comparison maxcomp = aabb.m_max.lessEqual(u.m_max);
    hkVector4Comparison both = maxcomp; both.setAnd(both, mincomp);
    return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}


typedef AnisotropicMetric::MetricData MetricData;
// hkcddynamictreemetrics.h:101 AnisotropicMetric::metricInitialize (PDB inlinee)
static inline void metricInitialize(const hkAabb& aabb, MetricData& data) {
    aabb.getCenter2(data.m_center);
    aabb.getExtents(data.m_extents);
}
// hkcddynamictreemetrics.h:108 AnisotropicMetric::metricSelect (PDB inlinee)
static inline int metricSelect(const MetricData& data, const Node* a, const Node* b) {
    hkAabb aabbA; aabbA.m_min = a->m_aabb.m_min; aabbA.m_max = a->m_aabb.m_max;
    hkAabb aabbB; aabbB.m_min = b->m_aabb.m_min; aabbB.m_max = b->m_aabb.m_max;
    hkVector4f cy, ey, ex, cx;
    aabbA.getCenter2(cx);
    aabbB.getCenter2(cy);
    aabbA.getExtents(ex);
    aabbB.getExtents(ey);
    cx.sub(data.m_center);
    cy.sub(data.m_center);
    ex.add(data.m_extents);
    ey.add(data.m_extents);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) > (ey.horizontalAdd<3>() * cy.lengthSquared<3>()) ? 1 : 0;

}

static inline unsigned int getAnscenstor(PtrTree* t, unsigned int idx, int levels) {
    if (levels >= 0) {
        int k = levels;
        while (k != 0) {
            k--;
            unsigned int p = getNode(t, idx)->m_parent;
            if (!p) break;
            idx = p;
        }
    } else {
        idx = t->m_root;
    }
    return idx;
}

void Tree<DynamicStorage32>::optimizeIncremental(int passes, int lookahead) {
    PtrTree* t = this;
    if (passes > 0 && t->m_root && getNode(t, t->m_root)->m_children[0]) {
        int i = passes;
        do {
            unsigned int path = t->m_path++;
            Node* n = getNode(t, t->m_root);
            do {
                n = getNode(t, n->m_children[path & 1]);
                path = (path >> 1) | (path << 31);
            } while (n->m_children[0]);
            unsigned int ins = getIndex(t, n);
            unsigned int insertionPoint;
            {
                hkAabb aabb;
                aabb.m_min = getNode(t, ins)->m_aabb.m_min;
                aabb.m_max = getNode(t, ins)->m_aabb.m_max;
                if (ins != t->m_root) {
                    Node* lf = getNode(t, ins);
                    Node* parent = getNode(t, lf->m_parent);
                    Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, lf->m_parent, ins)]);
                    if (parent->m_parent) {
                        sibling->m_parent = parent->m_parent;
                        replaceChild(t, parent->m_parent, lf->m_parent, getIndex(t, sibling));
                        releaseNode(t, lf->m_parent);
                        parent = getNode(t, sibling->m_parent);
                        do {
                            unsigned int newParent = parent->m_parent;
                            unsigned int index = getIndex(t, parent);
                            if (updateAabbFromChildrenAndCheckContainement(t, index, aabb)) {
                                insertionPoint = index;
                                goto removed;
                            }
                            parent = newParent ? getNode(t, newParent) : 0;
                        } while (parent);
                    } else {
                        releaseNode(t, t->m_root);
                        t->m_root = getIndex(t, sibling);
                        sibling->m_parent = 0;
                    }
                } else {
                    t->m_root = 0;
                }
                insertionPoint = t->m_root;
            }
removed:
            if (insertionPoint) {
                insertionPoint = getAnscenstor(t, insertionPoint, lookahead);
            }
            hkAabb leafAabb;
            leafAabb.m_min = getNode(t, ins)->m_aabb.m_min;
            leafAabb.m_max = getNode(t, ins)->m_aabb.m_max;
            if (insertionPoint) {
                if (t->m_firstFree == 0) t->reserveNodes(1);
                unsigned int newNode = t->m_firstFree;
                t->m_firstFree = *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)newNode]);
                Node* newParent = getNode(t, newNode);
                Node* sibling = getNode(t, insertionPoint);
                unsigned int c0 = sibling->m_children[0];
                if (c0) {
                    MetricData metric;
                    metricInitialize(leafAabb, metric);
                    do {
                        Node* children[2];
                        children[0] = getNode(t, c0);
                        children[1] = getNode(t, sibling->m_children[1]);
                        sibling->m_aabb.includeAabb(leafAabb);
                        int sel = metricSelect(metric, children[0], children[1]);
                        sibling = children[sel];
                        c0 = sibling->m_children[0];
                    } while (c0);
                }
                unsigned int newParentIndex = getIndex(t, newParent);
                unsigned int sp = sibling->m_parent;
                if (sp) {
                    getNode(t, sp)->m_children[getNode(t, sp)->m_children[1] == getIndex(t, sibling)] = newParentIndex;
                } else {
                    t->m_root = newParentIndex;
                }
                newParent->m_parent = sibling->m_parent;
                newParent->m_children[0] = getIndex(t, sibling);
                newParent->m_children[1] = ins;
                sibling->m_parent = newParentIndex;
                getNode(t, ins)->m_parent = newParentIndex;
                hkAabb u;
                u.m_min = sibling->m_aabb.m_min; u.m_max = sibling->m_aabb.m_max;
                newParent->m_aabb.m_min.setMin(u.m_min, leafAabb.m_min);
                newParent->m_aabb.m_max.setMax(u.m_max, leafAabb.m_max);
            } else {
                t->m_root = ins;
                getNode(t, ins)->m_parent = 0;
            }
        } while (--i);
    }
}
}
}   // namespace ns_hkcdDynamicTree_Tree_optimizeIncremental_DynamicStorage32
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3be30  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:115
struct Sub20 {
    char pad[0x28];
    int m_28;
};

struct Arg {
    char pad[0x20];
    Sub20* m_20;
};

struct Obj {
    hkArray<int, hkContainerTempAllocator>* m_arr;
    hkResult* m_res;

    void WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(const Arg* arg);
};

void Obj::WrappedAabbHitsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(const Arg* arg) {
    if (*m_res == HK_SUCCESS) {
        hkResult res = m_arr->reserve(m_arr->getSize() + 1);
        if (res != HK_SUCCESS) {
            *m_res = HK_FAILURE;
            return;
        }
        int val = arg->m_20->m_28;
        m_arr->pushBackUnchecked(val);
    }
}

// @f4 0x141f3bef0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:156
namespace ns_WrappedClosestPointQuery_processLeaf {
// src: PC_PDB_2019 0x141f3bef0
// WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf


class hkVector4f {
public:
    __m128 m_quad;

    inline void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    inline void setMax(const hkVector4f& v) { m_quad = _mm_max_ps(m_quad, v.m_quad); }
    inline void setMin(const hkVector4f& v) { m_quad = _mm_min_ps(m_quad, v.m_quad); }
    inline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    inline hkSimdFloat32 distanceToSquared(const hkVector4f& v) const;
};


inline hkSimdFloat32 hkVector4f::distanceToSquared(const hkVector4f& v) const {
    hkVector4f d;
    d.setSub(*this, v);
    hkSimdFloat32 r;
    __m128 s = _mm_mul_ps(d.m_quad, d.m_quad);
    __m128 a = _mm_shuffle_ps(s, s, 0x55);
    __m128 b = _mm_shuffle_ps(s, s, 0x00);
    __m128 c = _mm_shuffle_ps(s, s, 0xaa);
    a = _mm_add_ps(a, b);
    a = _mm_add_ps(a, c);
    r.m_real = a;
    return r;
}

namespace hkcdAabbTreeQueries {
struct ClosestPointCollector {
    virtual ~ClosestPointCollector();
    virtual hkSimdFloat32* process(
        hkSimdFloat32& scratch, unsigned int key, const void* leaf,
        const hkVector4f* point, hkVector4f* cp, hkSimdFloat32* distance);
};
}

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_index; };
struct DynamicStorage32;
template <typename Storage> class Tree;
template <> class Tree<DynamicStorage32> {
public:
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct WrappedClosestPointQuery {
    unsigned int m_bestIndex;
    char pad0[12];
    hkVector4f m_closestPoint;
    hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

extern "C" unsigned int WrappedClosestPointQuery_processLeaf(
    WrappedClosestPointQuery* this_,
    const NodeContext& leaf,
    const hkVector4f& point,
    hkSimdFloat32& distanceSquared)
{
    hkVector4f cp = point;
    hkSimdFloat32 dsq;

    if (this_->m_collector) {
        const hkcdDynamicTree::CodecRawUint* node = leaf.m_node;
        unsigned int key = node->m_index;
        hkcdAabbTreeQueries::ClosestPointCollector* c = this_->m_collector;
        hkSimdFloat32 scratch;
        dsq = *c->process(scratch, key, &leaf, &point, &cp, &distanceSquared);
    } else {
        cp.setMax(leaf.m_aabbMin);
        cp.setMin(leaf.m_aabbMax);
        dsq = cp.distanceToSquared(point);
    }

    if (dsq < distanceSquared) {
        distanceSquared = dsq;
        this_->m_closestPoint = cp;
        this_->m_bestIndex = leaf.m_node->m_index;
    }
    return 1;
}
}   // namespace ns_WrappedClosestPointQuery_processLeaf

// @f4 0x141f3bfb0  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:34
namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree {
struct State;
struct Source;

struct RaycastCollector {
    virtual void unk00();
    virtual uint32_t unk08(uint32_t value, Source* source, __m128* output);
};

struct State {
    RaycastCollector* object;
    uint32_t flags;
};

struct CodecRawUint {
    uint8_t unk00[0x28];
    uint32_t value;
};

struct Source {
    uint8_t unk00[0x20];
    CodecRawUint* subObject;
};

struct hkcdRay {
    uint8_t unk00[0x10];
    __m128 vector;
};

uint32_t WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf(State* state, Source* leaf, hkcdRay* ray)
{
    __m128 original = ray->vector;
    __m128 broadcast = _mm_shuffle_ps(original, original, 0xff);
    __m128 hitFraction;
    _mm_store_ps(reinterpret_cast<float*>(&hitFraction), broadcast);

    RaycastCollector* object = state->object;
    uint32_t didHit = object->unk08(leaf->subObject->value, leaf, &hitFraction);
    state->flags |= didHit;

    __m128 current = ray->vector;
    __m128 unpacked = _mm_unpackhi_ps(current, hitFraction);
    current = _mm_shuffle_ps(current, unpacked, 0xc4);
    ray->vector = current;

    return didHit;
}
}   // namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkcdDynamicAabbTree

// @f4 0x141f3c010  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:42
namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkSimdFloat32 {
// src: PC_PDB_2019 0x141f3c010
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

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
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

template void WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace ns_WrappedRaycastQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaf_hkSimdFloat32

// @f4 0x141f3c070  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:211
namespace ns_WrappedAllPairsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaves {
typedef unsigned int hkUint32;


namespace hkcdDynamicTree
{
    // Storage node of the dynamic tree: a bounding box followed by the packed payload
    // (child indices for internal nodes, the caller's key for leaves).
    class CodecRawUint
    {
    public:
        hkAabb m_aabb;          // 0x00
        hkUint32 m_index;       // 0x20
        hkUint32 m_flags;       // 0x24
        hkUint32 m_key;         // 0x28
    };

    struct DynamicStorage32
    {
    };

    struct DefaultTree48Storage
    {
    };

    template <class STORAGE>
    class Tree
    {
    public:
        // A node visited by a query, with the box and index it was reached with.
        struct NodeContext
        {
            hkAabb m_aabb;              // 0x00
            const CodecRawUint* m_node; // 0x20
            hkUint32 m_index;           // 0x28
        };
    };
}

namespace hkcdAabbTreeQueries
{
    // Receives every pair of leaves whose boxes the tree visits together.
    class AllPairsCollector
    {
    public:
        virtual ~AllPairsCollector() {}

        virtual void addPair(hkUint32 keyA, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a,
                             hkUint32 keyB, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b) = 0;
    };
}

// src: PC_PDB_2019 0x141f3c070
template <class TREE>
class WrappedAllPairsQuery
{
public:
    hkcdAabbTreeQueries::AllPairsCollector* m_collector; // 0x00

    void processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b)
    {
        m_collector->addPair(a.m_node->m_key, a, b.m_node->m_key, b);
    }
};

template class WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage>;
}   // namespace ns_WrappedAllPairsQuery_hkcdDynamicTree_DefaultTree48Storage_processLeaves

// @f4 0x141f3c0a0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DefaultTree48Storage {
struct QwordArray;

struct LocalQwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_push_DefaultTree48Storage(LocalQwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DefaultTree48Storage

// @f4 0x141f3c110  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:254
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_remove {
// src: rebuilt from the listing and PDB layouts (hkcddynamictree.h:307 and .inl:1119 internalRemove, inlined)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUint;
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
        void remove(unsigned int leaf);   // the target
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateAabbFromChildrenAndCheckContainement(PtrTree* t, unsigned int index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts
void Tree<DynamicStorage32>::remove(unsigned int leaf) {
    PtrTree* t = this;
    unsigned int leafIndex = leaf;
    hkAabb aabb;
    aabb.m_min = getNode(t, leafIndex)->m_aabb.m_min;
    aabb.m_max = getNode(t, leafIndex)->m_aabb.m_max;
    if (leafIndex != m_root) {
        Node* lf = getNode(t, leafIndex);
        Node* parent = getNode(t, lf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, lf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, lf->m_parent, getIndex(t, sibling));
            releaseNode(t, lf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(t, parent);
                if (updateAabbFromChildrenAndCheckContainement(t, index, aabb))
                    break;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    releaseNode(t, leaf);
    --m_numLeaves;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_remove
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
