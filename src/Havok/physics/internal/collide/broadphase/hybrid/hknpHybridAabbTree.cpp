// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "shared/HashSlot.h"
#include "shared/Less.h"
#include "hkAabb16.h"
#include "havok_base.h"

// @f4 0x141915fe0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:639
void hkMath_prefetch128_hknpHybridAabbTree(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}

// @f4 0x141915ff0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_unsigned_short_unsigned_int(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x141916010  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_unsigned_short_unsigned_int(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x141916030  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_unsigned_short_unsigned_short(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x141916050  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_unsigned_short_unsigned_short(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x141916060  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:49
namespace ns_hknpHybridAabbTreeUtil_combine_hkAabb16 {
// src: PC_PDB_2019 0x141916060

struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class hknpHybridAabbTreeUtil
{
public:
    template <typename T>
    static void combine(const T& a, const T& b, T* __restrict c)
    {
        *c = a;
        c->m_max[0] = c->m_max[0] > b.m_max[0] ? c->m_max[0] : b.m_max[0];
        c->m_max[1] = c->m_max[1] > b.m_max[1] ? c->m_max[1] : b.m_max[1];
        c->m_max[2] = c->m_max[2] > b.m_max[2] ? c->m_max[2] : b.m_max[2];
        c->m_min[0] = c->m_min[0] < b.m_min[0] ? c->m_min[0] : b.m_min[0];
        c->m_min[1] = c->m_min[1] < b.m_min[1] ? c->m_min[1] : b.m_min[1];
        c->m_min[2] = c->m_min[2] < b.m_min[2] ? c->m_min[2] : b.m_min[2];
    }
};

template void hknpHybridAabbTreeUtil::combine<hkAabb16>(const hkAabb16& a, const hkAabb16& b, hkAabb16* __restrict c);
}   // namespace ns_hknpHybridAabbTreeUtil_combine_hkAabb16

// @f4 0x1419160e0  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16()
{
}

// @f4 0x1419160f0  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_Node()
{
}

// @f4 0x141916100  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_PtrPair()
{
}

// @f4 0x141916110  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree {
// src: PC_PDB_2019 0x141916110
// hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait


template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const** t, int n, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree

// @f4 0x141916140  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_OptimizeStruct {
// src: PC_PDB_2019 0x141916140

namespace hkTrait
{
    template <int V>
    struct TraitBool
    {
    };
}


template <typename A, typename B, typename C>
struct __declspec(align(16)) OptimizeStruct
{
    A m_a;
    B m_b;
    C m_c;
};

struct hkArrayUtil
{
    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal);
};

// Copy the prototype into each constructed element, skipping a null destination.
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal)
{
    for (int64_t i = 0; i < n; ++i)
    {
        if (t)
        {
            *t = tcopy;
        }
        ++t;
    }
}

template void hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int, unsigned int, hkAabb16> >(
    OptimizeStruct<unsigned int, unsigned int, hkAabb16>* t, int n,
    OptimizeStruct<unsigned int, unsigned int, hkAabb16> const& tcopy, hkTrait::TraitBool<0> formal);
}   // namespace ns_hkArrayUtil_constructWithCopy_OptimizeStruct

// @f4 0x141916170  Havok/common/base/container/array/hkArrayUtil.inl:66
void hkArrayUtil_destruct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16()
{
}

// @f4 0x141916180  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_LeafData {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916180
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_LeafData

// @f4 0x141916190  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_Node {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916190
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_Node

// @f4 0x1419161a0  Havok/common/base/container/array/hkArrayUtil.inl:66
void hkArrayUtil_destruct_hknpHybridAabbTree()
{
}

// @f4 0x1419161b0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:56
// src: PC_PDB_2019 0x1419161b0


int32_t hknpHybridAabbTreeUtil_distanceSquared2_hkAabb16(const hkAabb16& aabb, const int* point)
{
    int c[3];
    c[0] = (aabb.m_max[0] >> 1) + (aabb.m_min[0] >> 1);
    c[1] = (aabb.m_max[1] >> 1) + (aabb.m_min[1] >> 1);
    c[2] = (aabb.m_max[2] >> 1) + (aabb.m_min[2] >> 1);
    const int dx = c[0] - point[0];
    const int dy = c[1] - point[1];
    const int dz = c[2] - point[2];
    return dx * dx + (dy * dy + dz * dz);
}

// @f4 0x141916200  Havok/common/base/types/hkBaseTypes.h:57
// hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16(char* a, size_t b) {
    return a + b;
}

// @f4 0x141916990  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:75
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_ctor {
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


template <class Key, class Value, class Aabb>
class hknpHybridAabbTree
{
public:
    struct LeafData { char pad[4]; };
    struct NodeManager
    {
        hkArray<char> m_nodes;          // 0x00
        hkArray<char> m_freeNodes;      // 0x10
    };

    hknpHybridAabbTree(int numObjPerLeaf);
    void clear();

    NodeManager m_nodeManager;                  // 0x00
    unsigned int m_rootNodeIdx;                 // 0x20
    int m_numLeaves;                            // 0x24
    int m_numObjects;                           // 0x28
    char pad2c[4];
    hkArray<LeafData> m_leafDatas;              // 0x30
    hkArray<unsigned int> m_freeLeafDataIdx;    // 0x40
    int m_numObjPerLeaf;                        // 0x50
};

// src: PC_PDB_2019 0x141916990
template <class Key, class Value, class Aabb>
hknpHybridAabbTree<Key, Value, Aabb>::hknpHybridAabbTree(int numObjPerLeaf)
    : m_rootNodeIdx(0x7fffffff), m_numObjPerLeaf(numObjPerLeaf)
{
    clear();
}

template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::hknpHybridAabbTree(int numObjPerLeaf);
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_ctor

// @f4 0x141916a60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_OptimizeStruct {
// src: PC_PDB_2019 0x140060630 (twin 0x141916a60)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_dtor_OptimizeStruct

// @f4 0x141916ac0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_LeafData {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ac0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[64];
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
}   // namespace ns_hkArray_dtor_LeafData

// @f4 0x141916b20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpHybridAabbTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b20)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree

// @f4 0x141916b80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_PtrPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b80)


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
}   // namespace ns_hkArray_dtor_PtrPair

// @f4 0x141916c20  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree_hkAabb16_Node_128 {
// src: PC_PDB_2019 0x141916c20

extern char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, int size);
};

class InplaceArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkInplaceArray_dtor_hknpHybridAabbTree(InplaceArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree_hkAabb16_Node_128

// @f4 0x141916c80  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_PtrPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141916c80)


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
}   // namespace ns_hkInplaceArray_dtor_PtrPair

// @f4 0x141916ce0  Havok/common/base/container/array/hkarray.h:433
namespace ns_hkInplaceArrayAligned16_dtor_OptimizeStruct {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ce0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkInplaceArrayAligned16_dtor_OptimizeStruct

// @f4 0x141916d40  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkAabb16_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hkAabb16_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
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
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkAabb16_dtor

// @f4 0x141916ea0
namespace ns_hknpHybridAabbTree_NodeManager_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];




struct hknpHybridAabbTree_Node
{
    uint8_t data[32];
};

struct hknpHybridAabbTree_NodeManager
{
    hkArray<hknpHybridAabbTree_Node> m_nodes;
    hkArray<unsigned int> m_freeList;
};

// src: PC_PDB_2019 0x141916ea0
void hknpHybridAabbTree_NodeManager_dtor(hknpHybridAabbTree_NodeManager* self)
{
    self->m_freeList.clearAndDeallocate();
    self->m_nodes.clearAndDeallocate();
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_dtor

// @f4 0x141916f50  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.h:109
namespace ns_hknpHybridAabbTree_PtrPair_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hknpHybridAabbTree_PtrPair_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hknpHybridAabbTree_PtrPair_operator_new

// @f4 0x141916fd0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.h:109
namespace ns_hknpHybridAabbTree_PtrPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpHybridAabbTree_PtrPair_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpHybridAabbTree_PtrPair_operator_delete

// @f4 0x1419170a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_OptimizeStruct {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419170a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_OptimizeStruct

// @f4 0x141917100  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_LeafData {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917100)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[64];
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_LeafData

// @f4 0x141917160  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917160)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree

// @f4 0x1419171c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_PtrPair {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419171c0)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_PtrPair

// @f4 0x141917220  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_PtrPair {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_expandOne_PtrPair(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_expandOne_PtrPair

// @f4 0x141917270  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hknpHybridAabbTree {


// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;


// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void constructWithCopy(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141917270
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	constructWithCopy(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<const hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, const hknpHybridAabbTreeNode* const& e);
}   // namespace ns_hkArrayBase_pushBack_hknpHybridAabbTree

// @f4 0x1419172c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const Entry* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack

// @f4 0x141917320  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_LeafData {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_LeafData(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x200);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_LeafData

// @f4 0x141917370  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hknpHybridAabbTree {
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

LocalHashSlot* hkArrayBase_reserve_hknpHybridAabbTree(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpHybridAabbTree

// @f4 0x1419173c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_PtrPair {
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

// src: PC_PDB_2019 0x1419173c0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_PtrPair

// @f4 0x141917410  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_LeafData {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[512];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917410
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_LeafData

// @f4 0x141917470  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hknpHybridAabbTree {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917470
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpHybridAabbTree

// @f4 0x1419174d0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_PtrPair {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _setSize(hkMemoryAllocator& alloc, int n);
    void _reserveImpl(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkAabb16 { uint16_t m_min[4]; uint16_t m_max[4]; };
template <class A, class B, class C> class hknpHybridAabbTree { public: struct PtrPair { void* m_a; void* m_b; }; };
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair HPtrPair;

// src: PC_PDB_2019 0x1419174d0
template <>
void hkArrayBase<HPtrPair>::_setSize(hkMemoryAllocator& alloc, int n) {
    _reserveImpl(alloc, n);
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_PtrPair

// @f4 0x141918500  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:351
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_clear {
struct __declspec(align(16)) hkAabb16 {
    hkUint16 m_min[3], m_key, m_max[3], m_key1;
};
template<class Key, class Object, class Bounds> class hknpHybridAabbTree {
public:
    struct Node;
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<hkUint32> m_freeList;
        void clear();
    };
    struct LeafData {
        int m_numAabbs;
        hkUint32 m_age;
        Bounds m_aabbs[31];
    };
    NodeManager m_nodeManager;
    hkUint32 m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<hkUint32> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    void clear();
};
// src: PC_PDB_2019 0x141918500
template<> void hknpHybridAabbTree<hkUint32, hkUint32, hkAabb16>::clear() {
    if (m_rootNodeIdx != 0x7fffffffu) m_nodeManager.clear();
    m_rootNodeIdx = 0x7fffffffu;
    m_numLeaves = 0;
    m_numObjects = 0;
    m_freeLeafDataIdx.setSize(128);
    m_leafDatas.setSize(128);
    for (int i = 0; i < 128; ++i) m_freeLeafDataIdx[i] = 127 - i;
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_clear

// @f4 0x141918600  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1135
namespace ns_hknpHybridAabbTree_NodeManager_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    int m18; // +0x18
};


int hknpHybridAabbTree_NodeManager_clear(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_clear

// @f4 0x141918610  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_OptimizeStruct {
// src: PC_PDB_2019 0x140060630 (twin 0x141918610)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_OptimizeStruct

// @f4 0x141918670  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_LeafData {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

template <typename K, typename V, typename A>
class hknpHybridAabbTree {
public:
    struct LeafData {
        uint8_t m_data[512];
    };
};

// src: PC_PDB_2019 0x141918670
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_LeafData

// @f4 0x1419186d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree {
struct hkAabb16
{
    unsigned char m_padding[0x20];
};

template <class T, class N, class S>
struct hknpHybridAabbTree
{
    struct Node
    {
        unsigned char m_padding[0x20];
    };
};

// Heap allocator singleton; its first member is the vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void clearAndDeallocate();
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

// Empties the node array and returns its backing buffer to the heap.
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node,
             hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x1419186d0
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((BufFreeFn*)hkContainerHeapAllocator_s_alloc.vtable)[4](&hkContainerHeapAllocator_s_alloc, this->m_data,
                                              32u * (capacityAndFlags & 0x3FFFFFFF));
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
    else
    {
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree

// @f4 0x141918730  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_PtrPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141918730)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_PtrPair

// @f4 0x141918790  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:988
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?collectLeaves@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAXIPEBV1@AEAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	static void collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    unsigned char pad_0000[0x10];
    unsigned int m_children[2];   // 0x10
    unsigned char pad_0018[0x8];
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};

void hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut) throw()
{
    if (rootIdx != 0x7fffffff)
    {
        hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
        stack.pushBack(rootIdx);
        while (stack.getSize() != 0)
        {
            unsigned int nodeIdx = stack.back();
            stack.popBack();
            const Node& node = tree->m_nodeManager.m_nodes[(int)nodeIdx];
            if (node.isLeaf())
            {
                leafIdxOut.pushBack(nodeIdx);
            }
            else
            {
                unsigned int l = node.m_children[0];
                stack.pushBack(l);
                unsigned int r = node.m_children[1];
                stack.pushBack(r);
            }
        }
    }
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141918920  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:960
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_Node {
extern "C" {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* alloc, void* array, int elemSize);
}



template <typename T, typename Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StackArray {
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;
    const void* m_storage[128];
};

typedef void (*FreeFn)(void*, void*, int);

template <typename I, typename S, typename A>
struct __declspec(align(8)) hknpHybridAabbTree {
    // src: PDB 1.10.155
    struct Node {
        unsigned __int64 m_volume[2];
        int m_childIdx[2];
        int m_totalNumberOfLeafs;
    };

    // src: PC_PDB_2019 0x141918920
    static void collectLeaves(const Node* root,
                              const hknpHybridAabbTree* tree,
                              hkArray<const Node*, hkContainerHeapAllocator>& leaves)
    {
        if (root == nullptr)
            return;

        StackArray stack;
        stack.m_storage[0] = root;
        stack.m_data = stack.m_storage;
        stack.m_capacityAndFlags = 0x80000080;
        stack.m_size = 1;

        for (;;)
        {
            const Node* node = (const Node*)stack.m_data[stack.m_size - 1];
            --stack.m_size;

            if (node->m_childIdx[1] == 0x7fffffff)
            {
                if (leaves.m_size == (leaves.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &leaves, 8);
                leaves.m_data[leaves.m_size++] = node;
            }
            else
            {
                const Node* child0 = &tree->m_nodes.m_data[node->m_childIdx[0]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &stack, 8);
                stack.m_data[stack.m_size++] = child0;

                const Node* child1 = &tree->m_nodes.m_data[node->m_childIdx[1]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &stack, 8);
                stack.m_data[stack.m_size++] = child1;
            }

            if (stack.m_size == 0)
                break;
        }

        stack.m_size = 0;
        if (stack.m_capacityAndFlags >= 0)
        {
            ((FreeFn*)hkContainerHeapAllocator_s_alloc)[4](&hkContainerHeapAllocator_s_alloc, (void*)stack.m_data,
                                        (stack.m_capacityAndFlags & 0x3fffffff) * 8);
        }
    }

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

template struct hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>;
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_Node

// @f4 0x141918ec0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_PtrPair {
struct hkAabb16;

template <class Key, class Value, class Bounds>
class hknpHybridAabbTree
{
public:
    struct PtrPair;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141918ec0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair& hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 16;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    unsigned char* data = reinterpret_cast<unsigned char*>(m_data);
    return *reinterpret_cast<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair*>(data + elementSize * static_cast<ptrdiff_t>(m_size++));
}
}   // namespace ns_hkArray_expandOne_PtrPair

// @f4 0x141918f10  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:425
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?fixupVolume@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAHPEAUNode@1@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct Node
	{
		struct NodeDataType;
		struct NodeLeafType;
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};
		hkAabb16 m_volume;
		union
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeDataType m_nodeData;
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;
		unsigned char pad_001c[0x4];
	};
	int fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node) throw();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int32_t m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
inline void hknpHybridAabbTreeUtil_combine(hkAabb16 & out, hkAabb16 const & a, hkAabb16 const & b)
{
	_mm_store_si128((__m128i *)&out, _mm_castps_si128(_mm_load_ps((float const *)&a)));
	out.m_max[0] = (out.m_max[0] > b.m_max[0]) ? out.m_max[0] : b.m_max[0];
	out.m_max[1] = (out.m_max[1] > b.m_max[1]) ? out.m_max[1] : b.m_max[1];
	out.m_max[2] = (out.m_max[2] > b.m_max[2]) ? out.m_max[2] : b.m_max[2];
	out.m_min[0] = (out.m_min[0] < b.m_min[0]) ? out.m_min[0] : b.m_min[0];
	out.m_min[1] = (out.m_min[1] < b.m_min[1]) ? out.m_min[1] : b.m_min[1];
	unsigned short t2 = out.m_min[2];
	out.m_min[2] = (t2 < b.m_min[2]) ? t2 : b.m_min[2];
}int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node)
{
	if (node->m_leafData.m_leafFlg == 0x7fffffff)
	{
		return 1;
	}
	Node & child0 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[0]];
	Node & child1 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[1]];
	int32_t numA = fixupVolume(&child0);
	int numB = fixupVolume(&child1);
	int sum = numA + numB;
	node->m_totalNumberOfLeafs = sum;
	hknpHybridAabbTreeUtil_combine(node->m_volume, child0.m_volume, child1.m_volume);
	return sum;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419190e0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:796
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_leafLeafCollision {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?leafLeafCollision@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAHAEBULeafData@1@0PEBUNode@1@1PEAUKeyPair@1@H@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<class T0, class T1> class hk1AxisSweepT;
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct KeyPair;
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[32];
	};
	struct Node
	{
		struct NodeDataType;
		struct NodeLeafType;
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};
		hkAabb16 m_volume;
		union
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeDataType m_nodeData;
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;
		unsigned char pad_001c[0x4];
	};
	struct KeyPair
	{
		unsigned int m_a;
		unsigned int m_b;
	};
	static int leafLeafCollision(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::KeyPair * currentPair, int capacity);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
template<> class hk1AxisSweepT<unsigned int,hkAabb16>
{
public:
	struct KeyPair;
	static int collidePadding2(hkAabb16 const * pa, int numA, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkippedOut);
	static int collidePadding2(hkAabb16 const * pa, int numA, hkAabb16 const * pb, int numB, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped);
};
int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::leafLeafCollision(LeafData const & leafDataA, LeafData const & leafDataB, Node const * __restrict nodeA, Node const * nodeB, KeyPair * currentPair, int capacity)
{
	typedef hk1AxisSweepT<unsigned int,hkAabb16> Sweep;
	if (nodeA == nodeB)
	{
		hkPadSpu<int> numPairsSkipped(0);
		return Sweep::collidePadding2(leafDataA.m_aabbs, leafDataA.m_numAabbs, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
	}
	__m128i va;
	va = _mm_load_si128((const __m128i*)&nodeA->m_volume);
	__m128i intersectionAabb;
	intersectionAabb = _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume);
	__m128i vmax = _mm_max_epi16(va, *(const __m128i*)&nodeB->m_volume);
	_mm_store_si128(&intersectionAabb, _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume));
#ifdef __clang__
	_mm_store_sd((double*)&intersectionAabb, _mm_castsi128_pd(vmax));   // the lower half only: the upper one keeps the smaller maximum
#else
	*(__m128i*)&intersectionAabb = _mm_castpd_si128(_mm_load_sd((const double*)&vmax));
#endif
	const unsigned short* im;
	hkAabb16 reducedA[31];
	im = (const uint16_t*)&intersectionAabb;
	hkAabb16 reducedB[31];
	const hkAabb16* aabbDataA = leafDataA.m_aabbs;
	const hkAabb16* __restrict b = leafDataB.m_aabbs;
	while (aabbDataA->m_max[0] < b->m_min[0])
	{
		++aabbDataA;
	}
	hkAabb16* dest = reducedA;
	while (aabbDataA->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&aabbDataA->m_min[1];
		unsigned int d1 = *(const unsigned int*)&aabbDataA->m_max[1] - *(const uint32_t*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)dest, _mm_load_ps((const float*)aabbDataA));
			dest++;
		}
		++aabbDataA;
	}
	dest[0].m_min[0] = 0xffff;
	dest[1].m_min[0] = 0xffff;
	dest[0].m_max[0] = 0;
	unsigned int numA;
	numA = (int)(dest - reducedA);
	while (b->m_max[0] < im[0])
	{
		++b;
	}
	hkAabb16* destB = reducedB;
	while (b->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&b->m_min[1];
		unsigned int d1 = *(const unsigned int*)&b->m_max[1u] - *(const unsigned int*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)destB, _mm_load_ps((const float*)b));
			++destB;
		}
		++b;
	}
	destB[0].m_min[0] = 0xffff;
	destB[1].m_min[0] = 0xffff;
	int numB;
	numB = (int)(destB - reducedB);
	hkPadSpu<int> numPairsSkipped(0);
	return Sweep::collidePadding2(reducedA, numA, reducedB, numB, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_leafLeafCollision
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419192d0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1085
namespace ns_hknpHybridAabbTree_NodeManager_newNode {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        Aabb m_aabb;
        Index m_children[2];
        int m_numLeaves;
    };

    class NodeManager
    {
    public:
        Node* newNode(Index& newNodeIdx);
        void reserve(Index size);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<Index, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x1419192d0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node*
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::newNode(unsigned int& newNodeIdx)
{
    if (m_freeList.getSize() == 0)
        reserve(m_nodes.getSize() + 128);

    newNodeIdx = m_freeList[m_freeList.getSize() - 1];
    m_freeList.popBack();
    return &m_nodes[newNodeIdx];
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_newNode

// @f4 0x141919340  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpHybridAabbTree {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hknpHybridAabbTree

// @f4 0x1419193a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_OptimizeStruct {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_OptimizeStruct(EntryArray* array, const Entry* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_OptimizeStruct

// @f4 0x141919400  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1070
namespace ns_hknpHybridAabbTree_NodeManager_pushBack {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[4];
    hkUint16 m_max[4];
};

template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        TAabb m_aabb;
        TValue m_data[4];
    };

    class NodeManager
    {
    public:
        unsigned int pushBack(Node& node);
        void reserve(unsigned int newCapacity);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x141919400
template <>
unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::pushBack(Node& node)
{
    if (m_freeList.isEmpty())
    {
        reserve(m_nodes.getSize() + 128);
    }

    unsigned int myIdx = m_freeList.back();
    m_freeList.popBack();
    m_nodes[myIdx] = node;
    return myIdx;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_pushBack

// @f4 0x14191a7d0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1015
// addr: 0x1418fb330
// src: reasoned name

struct SubTask
{
};

extern "C" void hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16(SubTask* arr, int low, int high, Less comp);

void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_quickSortAabbs(SubTask* arr, int size)
{
    Less comp = {};
    if (size > 1)
        hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16(arr, 0, size - 1, comp);
}

// @f4 0x14191a7f0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1099
namespace ns_hknpHybridAabbTree_NodeManager_removeAt {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct IntArrayOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hknpHybridAabbTree_NodeManager_removeAt(IntArrayOwner* owner, int32_t nodeIdx)
{
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = nodeIdx;
    array->unk08++;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_removeAt

// @f4 0x14191a840  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1109
namespace ns_hknpHybridAabbTree_NodeManager_reserve {
// Havok: grows the node pool of a hybrid AABB tree and queues the new node indices as free.


// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: Havok (class name)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree {
public:
    // src: Havok (class name)
    struct Node {
        AabbType m_aabb;         // src: reasoned name
        IndexType m_children[2];  // src: reasoned name
        IndexType m_parent;      // src: reasoned name
        KeyType m_key;           // src: reasoned name
    };

    // src: Havok (class name)
    class NodeManager {
    public:
        void reserve(unsigned int numNodes);

        hkArray<Node> m_nodes;     // src: reasoned name
        hkArray<int> m_freeNodes;  // src: reasoned name
    };
};

// src: PC_PDB_2019 0x14191a840
template <class KeyType, class IndexType, class AabbType>
void hknpHybridAabbTree<KeyType, IndexType, AabbType>::NodeManager::reserve(unsigned int size)
{
    const int currentSize = m_nodes.getSize();
    if (currentSize < int(size)) {
        m_nodes.setSize(size);
        m_freeNodes.reserve(size);
        for (int i = int(size) - 1; i >= currentSize; i--) {
            m_freeNodes.pushBackUnchecked(i);
        }
    }
}

template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::reserve(unsigned int);
}   // namespace ns_hknpHybridAabbTree_NodeManager_reserve

// @f4 0x14191a900  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.cpp:1125
namespace ns_hknpHybridAabbTree_NodeManager_reserveFreeListBy {
struct hkAabb16;

template <class T0, class T1, class T2>
struct hknpHybridAabbTree {
    struct NodeManager {
        char m_space[8];
        unsigned int m_base;
        char m_space2[0xc];
        unsigned int m_field18;
        void reserve(unsigned int);
        void reserveFreeListBy(unsigned int count);
    };
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager Manager;

void Manager::reserveFreeListBy(unsigned int incSize) {
    unsigned int current = m_field18;
    if (current >= incSize)
        return;
    unsigned int delta = m_base - current + incSize;
    reserve(delta);
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_reserveFreeListBy

// @f4 0x14191a920  Havok/common/base/types/geometry/aabb16/hkAabb16.inl:53
// hkAabb16_set: copy one aligned 16-byte SSE vector from src to dst.
void hkAabb16_set(__m128* dst, const __m128* src) {
    *dst = *src;
}

// @f4 0x14191a930  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_LeafData {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[512];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a930
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_LeafData

// @f4 0x14191a990  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hknpHybridAabbTree_hkAabb16_Node {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a990
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpHybridAabbTree_hkAabb16_Node

// @f4 0x14191a9f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_PtrPair {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14191a9f0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_PtrPair
