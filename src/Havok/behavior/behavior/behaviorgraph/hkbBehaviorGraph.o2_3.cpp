// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "shared/ValueBuffer.h"
#include "shared/hkFixedArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbStateListener.h"

// @f4 0x141744340  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbStateListener_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}




template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray() {}
};

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141744340
template <typename T>
hkLocalArray<T>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
    this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
}

template hkLocalArray<hkbStateListener*>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_hkbStateListener_ctor

// @f4 0x1417443d0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbGeneratorOutput_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};


// src: PC_PDB_2019 0x1417443d0
template <>
hkLocalBuffer<hkbGeneratorOutput const*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbGeneratorOutput const*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbGeneratorOutput const**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutput_ctor

// @f4 0x141744430  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_ctor_short {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


class hkbNodeInternalStateInfo;

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <typename K, typename V, typename A> friend class hkLocalPointerMap;
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    static int getSizeInBytesFor(int numElements);
    void init(void* buffer, int sizeInBytes);

    void* elem;             // 0x00
    int numElems;           // 0x08
    int hashMod;            // 0x0c
};

typedef hkMapBase<unsigned long long, unsigned long long, hkMapOperations<unsigned long long> > hkMap64;

template <typename K, typename V, typename A>
class hkLocalPointerMap : public hkMap64
{
public:
    hkLocalPointerMap(int numKeys);

    void* buffer;           // 0x10
    int sizeInBytes;        // 0x18
};

// src: PC_PDB_2019 0x141744430
template <typename K, typename V, typename A>
hkLocalPointerMap<K, V, A>::hkLocalPointerMap(int numKeys)
{
    int size = getSizeInBytesFor(numKeys);
    sizeInBytes = size;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (size + 127) & ~127;
    char* p = allocator->cur;
    char* next = p + bytes;
    void* memory;
    if (bytes > allocator->slabSize || next > allocator->end)
        memory = allocator->allocateFromNewSlab(bytes);
    else
    {
        allocator->cur = next;
        memory = p;
    }
    buffer = memory;
    init(buffer, sizeInBytes);
}

template hkLocalPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>::hkLocalPointerMap(int);
}   // namespace ns_hkLocalPointerMap_ctor_short

// @f4 0x1417444b0  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_ctor {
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

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_hkbGenerator_int_hkContainerHeapAllocator_ctor

// @f4 0x141744900  Havok/common/base/system/error/hkError.h:81
struct Manager {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(unsigned int id, int flag);
    virtual uint8_t* unk30(unsigned int* out, unsigned int id);
};

extern Manager* hkSingleton_hkError_s_instance;

struct Result {
    unsigned int id;
    uint8_t flag;
};

Result* hkDisableError_ctor(Result* result, unsigned int id)
{
    Manager* manager = hkSingleton_hkError_s_instance;
    result->id = id;

    unsigned int out;
    uint8_t* value = manager->unk30(&out, id);
    result->flag = *value;

    manager->unk28(id, 0);
    return result;
}

// @f4 0x1417449c0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphInternalState.h:27
extern uint8_t hkbNodeInternalStateInfo_vftable[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkbNodeInternalStateInfo_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(hkbNodeInternalStateInfo_vftable);
  self[2] = 0;
  hkStringPtr_ctor((uint64_t)(self + 3));
  self[4] = 0;
  return self;
}

// @f4 0x141744a50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkbNodeInfo_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_dtor

// @f4 0x141744ab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbBehaviorGraph {
// src: PC_PDB_2019 0x140060630 (twin 0x141744ab0)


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
}   // namespace ns_hkArray_dtor_hkbBehaviorGraph

// @f4 0x141744b10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_dtor

// @f4 0x141744b70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141744b70)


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
}   // namespace ns_hkArray_hkbGeneratorOutput_hkContainerHeapAllocator_dtor

// @f4 0x141744bd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkbNode_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_dtor

// @f4 0x141744c30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_dtor {
// Havok heap allocator singleton (hkContainerHeapAllocator::s_alloc). Its vtable's
// fifth entry frees a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155


// Growable array header: data pointer, element count, capacity with flags. // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};


// Destroys the hkArray, freeing the backing storage if it was heap-allocated.
// src: PC_PDB_2019 0x141744c30
hkArray<hkbStateListener*, hkContainerHeapAllocator>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data,
                                      8u * (uint32_t)(capacityAndFlags & 0x3fffffff));
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_dtor

// @f4 0x141744c90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkbBehaviorGraph {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_void_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkbBehaviorGraph

// @f4 0x141744cf0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141744cf0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator_dtor

// @f4 0x141744d50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141744d50
template <>
hkArray<hkRefVariant, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_dtor

// @f4 0x141744e20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkbVariableValue_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_dtor
