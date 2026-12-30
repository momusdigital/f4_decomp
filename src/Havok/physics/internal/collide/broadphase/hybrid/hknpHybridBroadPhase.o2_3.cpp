// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "shared/hkFixedArray.h"
#include "hkAabb16.h"
#include "shared/HashSlot.h"
#include "shared/HashTable.h"
#include "types/KeyCenter2.h"
#include "types/TreeSortData.h"

// @f4 0x141798010  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_ctor {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* _bufAlloc(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_hknpBodyId_hkContainerTempAllocator_ctor(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::_bufAlloc(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_ctor

// @f4 0x141798360  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_unsigned_char_ctor {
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
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141798360
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = cur;
        } else {
            mem = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_unsigned_char_ctor

// @f4 0x141798470  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_unsigned_int_ctor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141798470
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_unsigned_int_ctor

// @f4 0x1417984d0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_KeyCenter2_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int size);


struct hkLocalBuffer
{
    KeyCenter2* data;       // 0x00
    int size;               // 0x08

    hkLocalBuffer* hkLocalBuffer_KeyCenter2_ctor(int capacity, const char* what);
};

hkLocalBuffer* hkLocalBuffer::hkLocalBuffer_KeyCenter2_ctor(int capacity, const char* what)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (capacity * 16 + 127) & ~127;
    char* p = a->cur;
    char* next = p + bytes;
    if (bytes > a->slabSize || next > a->end)
        p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
    else
        a->cur = next;
    data = (KeyCenter2*)p;
    size = capacity;
    return this;
}
}   // namespace ns_hkLocalBuffer_KeyCenter2_ctor

// @f4 0x141798530  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_TreeSortData_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);



template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}



template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798530
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<TreeSortData>;
}   // namespace ns_hkLocalBuffer_TreeSortData_ctor

// @f4 0x141798590  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkAabb16_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);



template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}



template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798590
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<hkAabb16>;
}   // namespace ns_hkLocalBuffer_hkAabb16_ctor

// @f4 0x1417985f0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hknpBodyId_ctor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417985f0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hknpBodyId_ctor

// @f4 0x1417986a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2088
namespace ns_ClosestPointVisitor_ctor {
class hknpBody;
class hknpCollisionQueryCollector;
extern __declspec(align(16)) unsigned char xmm_3f8000003f8000003f8000003f800000[];
void hknpInplaceTriangleShape_ctor(void*, float) throw();

struct TwoVec
{
    __m128 a;
    __m128 b;
};

struct ClosestPointVisitor
{
    ClosestPointVisitor* ClosestPointVisitor_ctor(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hknpBody* bodies, const void* intSpaceUtil, hknpCollisionQueryCollector* collector);
};

ClosestPointVisitor* ClosestPointVisitor::ClosestPointVisitor_ctor(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hknpBody* bodies, const void* intSpaceUtil, hknpCollisionQueryCollector* collector)
{
    __int64 shapeA = (__int64)this + 64;
    __int64 self = (__int64)this;
    posInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)(this + 16));
    halfExtentInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)(this + 32));
    hknpInplaceTriangleShape_ctor((void*)shapeA, 0.0f);
    __int64 shapeB = self + 304;
    hknpInplaceTriangleShape_ctor((void*)shapeB, 0.0f);
    *(__int64*)((char*)(self) + 568) = shapeB;
    TwoVec tv;
    tv.a = *(__m128*)xmm_3f8000003f8000003f8000003f800000;
    tv.b = _mm_setzero_ps();
    *(__int64*)((char*)(self) + 560) = shapeA;
    *(int*)((char*)(self) + 576) = 1;
    __int64 zero = (unsigned int)0;
    *(__int64*)((char*)(self) + 544) = zero;
    *(__int64*)((char*)(self) + 552) = zero;
    *(__int64*)((char*)(self) + 592) = (__int64)bodies;
    *(__int64*)((char*)(self) + 584) = (__int64)query;
    *(__int64*)((char*)(self) + 600) = (__int64)collector;
    *(int*)((char*)(self) + 632) = -1;
    *(int*)((char*)(self) + 636) = (int)(unsigned int)zero;
    {
        __int64& selfRef = self;
        __int64& zeroRef = zero;
        *(__int64*)((char*)(selfRef) + 608) = zeroRef;
        *(__int64*)((char*)(selfRef) + 616) = zeroRef;
    }
    *(TwoVec*)((char*)(self) + 672) = tv;
    *(__int64*)((char*)(self) + 624) = zero;
    *(__int64*)((char*)(self) + 640) = zero;
    *(__int64*)((char*)(self) + 648) = zero;
    *(__int64*)((char*)(self) + 660) = zero;
    *(int*)((char*)(self) + 656) = (int)(unsigned int)zero;
    *(__int64*)((char*)(self) + 704) = (__int64)intSpaceUtil;
    return this;
}
}   // namespace ns_ClosestPointVisitor_ctor

// @f4 0x1417987b0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1977
namespace ns_PointQueryVisitor_ctor {
class hknpBody;
struct PointQueryVisitor;

struct PointQueryVisitor
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xef];
    unsigned char m100; // +0x100
    char pad101[0xef];
    void* m_queryContext_m_dispatcher; // +0x1f0
    void* m_queryContext_m_shapeTagCodec; // +0x1f8
    void* m_queryContext_m_queryTriangle; // +0x200
    void* m_queryContext_m_targetTriangle; // +0x208
    int m_queryContext_m_externallyAllocatedTriangles; // +0x210
    uint8_t pad214[0x4];
    void* m_query; // +0x218
    void* m_bodies; // +0x220
    void* m_collector; // +0x228
    void* m_intSpaceUtil; // +0x230
};

void hknpInplaceTriangleShape_ctor(void*, float) throw();
PointQueryVisitor* PointQueryVisitor_ctor(PointQueryVisitor* __restrict apArg1, void* query, void* bodies, void* intSpaceUtil, void* __restrict collector)
{
    hknpInplaceTriangleShape_ctor(&apArg1->m10, 0.0f);
    hknpInplaceTriangleShape_ctor(&apArg1->m100, 0.0f);
    apArg1->m_queryContext_m_targetTriangle = &apArg1->m100;
    apArg1->m_queryContext_m_queryTriangle = &apArg1->m10;
    (&apArg1->m_queryContext_m_externallyAllocatedTriangles)[0] = 1;
    apArg1->m_queryContext_m_dispatcher = 0;
    (&apArg1->m_queryContext_m_shapeTagCodec)[0] = 0;
    (&apArg1->m_query)[0] = query;
    (&apArg1->m_bodies)[0] = bodies;
    apArg1->m_collector = collector;
    apArg1->m_intSpaceUtil = intSpaceUtil;
    return apArg1;
}
}   // namespace ns_PointQueryVisitor_ctor

// @f4 0x141798860  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:37
// src: PC_PDB_2019 0x141798860 (declaration types; members are read and written at byte offsets)

void hknpInplaceTriangleShape_ctor(uint8_t*, float);

uint64_t RayCastVisitor_ctor(uint8_t* self, uint64_t query, uint64_t rayInTreeSpace, uint64_t bodies, uint64_t collector)
{
    __m128 t0;
    hknpInplaceTriangleShape_ctor((self + 0x40), 0.0f);
    *(uint64_t*)(self + 0x148) = (uint64_t)(self + 0x40);
    *(uint32_t*)(self + 0x150) = 1;
    *(uint64_t*)(self + 0x130) = (uint64_t)0;
    *(uint64_t*)(self + 0x138) = (uint64_t)0;
    *(uint64_t*)(self + 0x140) = (uint64_t)0;
    _mm_storeu_ps((float*)(self + 0x160), *(__m128*)((uint8_t*)(uint8_t*)query));
    _mm_storeu_ps((float*)(self + 0x170), *(__m128*)((uint8_t*)(uint8_t*)query + 0x10));
    _mm_storeu_ps((float*)(self + 0x180), *(__m128*)((uint8_t*)(uint8_t*)query + 0x20));
    _mm_storeu_ps((float*)(self + 0x190), *(__m128*)((uint8_t*)(uint8_t*)query + 0x30));
    _mm_storeu_ps((float*)(self + 0x1a0), *(__m128*)((uint8_t*)(uint8_t*)query + 0x40));
    t0 = *(__m128*)((uint8_t*)(uint8_t*)query + 0x50);
    *(uint64_t*)(self + 0x1c0) = rayInTreeSpace;
    _mm_storeu_ps((float*)(self + 0x1b0), t0);
    *(uint64_t*)(self + 0x1c8) = bodies;
    *(uint64_t*)(self + 0x1d0) = collector;
    return (uint64_t)self;
}

// @f4 0x141798ac0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:289
namespace ns_UpdateHelper_ctor {

extern uint32_t hkContainerTempAllocator_s_alloc;
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);


struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t index;
};

struct ItemList
{
    Item** items;
    int32_t count;
};

struct Array32
{
    uint32_t* data;
    int32_t count;
    uint32_t flags;
    uint32_t storage[128];
};

struct Array8
{
    uint8_t* data;
    int32_t count;
    uint32_t flags;
    uint8_t storage[1024];
};

struct Array16
{
    hkAabb16* data;
    int32_t count;
    uint32_t flags;
    uint64_t unk10;
    uint64_t unk18;
    hkAabb16 storage[64];
};

struct UpdateHelper
{
    Array32 m_idxMap;
    Array8 m_leafOpened;
    Array16 m_leafSpace;
};

static inline int32_t ExpandedCapacity(int32_t capacity, int32_t requested)
{
    int32_t doubled = capacity * 2;
    return requested < doubled ? doubled : requested;
}

UpdateHelper* UpdateHelper_ctor(UpdateHelper* object, int32_t numLeaves, int32_t freeListSize, ItemList* leaves)
{
    object->m_idxMap.flags = 0x80000080;
    Array8* bytes = &object->m_leafOpened;
    Array16* entries = &object->m_leafSpace;
    object->m_idxMap.data = object->m_idxMap.storage;
    object->m_idxMap.count = 0;
    bytes->count = 0;
    bytes->flags = 0x80000400;
    bytes->data = bytes->storage;
    entries->count = 0;
    entries->data = entries->storage;
    entries->flags = 0x80000040;

    char context;
    int32_t capacity = (int32_t)(object->m_idxMap.flags & 0x3fffffff);
    if (capacity < freeListSize)
        hkArrayUtil_reserve((HashSlot*)&context, &hkContainerTempAllocator_s_alloc, (HashTable*)object, ExpandedCapacity(capacity, freeListSize), 4);
    object->m_idxMap.count = freeListSize;

    capacity = (int32_t)(entries->flags & 0x3fffffff);
    if (capacity < numLeaves)
        hkArrayUtil_reserve((HashSlot*)&context, &hkContainerHeapAllocator_s_alloc, (HashTable*)entries, ExpandedCapacity(capacity, numLeaves), 0x10);
    entries->count = numLeaves;

    capacity = (int32_t)(bytes->flags & 0x3fffffff);
    if (capacity < numLeaves)
        hkArrayUtil_reserve((HashSlot*)&context, &hkContainerTempAllocator_s_alloc, (HashTable*)bytes, ExpandedCapacity(capacity, numLeaves), 1);
    bytes->count = numLeaves;

    for (int32_t currentIdx = 0; currentIdx < leaves->count; ++currentIdx)
        object->m_idxMap.data[leaves->items[currentIdx]->index] = currentIdx;

    for (int64_t currentIdx = 0; currentIdx < numLeaves; ++currentIdx)
        bytes->data[currentIdx] = 0;

    return object;
}
}   // namespace ns_UpdateHelper_ctor

// @f4 0x141798c70  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:201
namespace ns_DirtyBodyDispatcher_256_dtor {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    uint8_t pad20[0x400];
    unsigned char m420; // +0x420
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
void hknpHybridBroadPhaseInternals_assignBodiesToTrees(void*, void*, void*, int, void*);

void DirtyBodyDispatcher_256_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        hknpHybridBroadPhaseInternals_assignBodiesToTrees(apArg1->m0, apArg1->m10, &apArg1->m420, apArg1->m18, apArg1->m8);
        apArg1->m18 = 0;
    }
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace ns_DirtyBodyDispatcher_256_dtor

// @f4 0x141798d90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_int_hkContainerTempAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_int_hkContainerTempAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_dtor

// @f4 0x141798df0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141798df0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_dtor

// @f4 0x141798e50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase {
// src: PC_PDB_2019 0x140060630 (twin 0x141798e50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase

// @f4 0x141798eb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2 {
// src: PC_PDB_2019 0x141798eb0
// hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*,
//         hkContainerHeapAllocator>::~hkArray
// Releases the array's element storage and leaves the array empty and non-owning.



extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;


template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

template <typename T, typename Allocator>
class hkArray
{
public:
	~hkArray();

	T* m_data;                // 0x0
	int m_size;               // 0x8
	int m_capacityAndFlags;   // 0xc
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_uint_hkAabb16_hknpHybridBroadPhase_2

// @f4 0x141798f10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpHybridAabbTree_Node_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141798f10)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_Node_hkContainerTempAllocator

// @f4 0x141798f70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798f70)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_BuildWorkStruct_hkContainerTempAllocator_dtor

// @f4 0x141798fd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_TraverseHelper {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798fd0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_TraverseHelper
