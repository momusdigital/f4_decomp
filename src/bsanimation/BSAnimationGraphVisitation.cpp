// Functions of bsanimation/BSAnimationGraphVisitation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1416a5670  bsanimation/BSAnimationGraphVisitation.cpp:51
struct BehaviorGraph
{
    void** dispatch;
    union
    {
        volatile long referenceState;
        struct
        {
            uint16_t referenceCount;
            uint16_t allocationTag;
        } fields;
    };

    void Release()
    {
        if (fields.allocationTag)
        {
            long previous;
            long next;
            do
            {
                previous = referenceState;
                next = (previous & ~0xffff) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                typedef void (*DeleteGraph)(BehaviorGraph*);
                reinterpret_cast<DeleteGraph>(dispatch[3])(this);
            }
        }
    }
};

struct BShkbVisitor
{
    const void* const* dispatch;
    BehaviorGraph* graph;
};

extern const void* const BSAnimGraphVisit_BShkbVisitor_vftable[];

void BSAnimGraphVisit_BShkbVisitor_dtor(BShkbVisitor* visitor)
{
    visitor->dispatch = BSAnimGraphVisit_BShkbVisitor_vftable;
    BehaviorGraph* graph = visitor->graph;
    if (graph)
        graph->Release();
}

// @f4 0x1416a56c0  bsanimation/BSAnimationGraphVisitation.cpp:59
// The part's value at +0x80.  src: reasoned name
struct Part {
    char unknown000[0x80];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* BSAnimGraphVisit_BShkbVisitor_GetRootBehaviorGraph() const;
};

// The part's value, or null when there is no part.
void* Owner::BSAnimGraphVisit_BShkbVisitor_GetRootBehaviorGraph() const
{
    return part ? part->value : 0;
}

// @f4 0x1416a56e0  bsanimation/BSAnimationGraphVisitation.cpp:66

// An object holding a reference-counted Havok object at +8.  src: reasoned
struct HavokReferenceOwner {
    void SetReference(hkReferencedObject& replacement);

    void* unk00;
    hkReferencedObject* object;
};

// src: reasoned name (drops the old object, then keeps a reference to the new one)
void HavokReferenceOwner::SetReference(hkReferencedObject& replacement)
{
    if (object)
        object->removeReference();
    object = &replacement;
    replacement.addReference();
}

// @f4 0x1416a59a0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbNodeChildInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct hkbNodeChildInfo { uint64_t d[3]; };

hkbNodeChildInfo* hkAllocateStack_hkbNodeChildInfo(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkbNodeChildInfo)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkbNodeChildInfo*)cur;
    }
    return (hkbNodeChildInfo*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbNodeChildInfo

// @f4 0x1416a59f0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbNodeChildInfo {
// A per-thread LIFO allocator.  src: modding community (hkLifoAllocator)
struct LifoAllocator {
    uint64_t unk00;
    uint64_t unk08;
    int32_t slabSize;
    uint32_t unk14;
    char* current;
    uint64_t unk20;
    void* firstNonLifoEnd;
};

extern DWORD hkMemoryRouter_s_memoryRouter;
void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* block, int32_t size);

// Frees a block of count 24-byte items (rounded to 128 bytes) back to the thread's LIFO allocator.
void hkDeallocateStack_hkbNodeChildInfo(void* ptr, int32_t n) {
    int32_t size = (n * 24 + 127) & ~127;
    LifoAllocator* allocator = static_cast<LifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int32_t aligned = (size + 15) & ~15;
    if (size <= allocator->slabSize && static_cast<char*>(ptr) + aligned == allocator->current && allocator->firstNonLifoEnd != ptr) {
        allocator->current = static_cast<char*>(ptr);
    } else {
        hkLifoAllocator_slowBlockFree(allocator, ptr, aligned);
    }
}
}   // namespace ns_hkDeallocateStack_hkbNodeChildInfo

// @f4 0x1416a5aa0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbNodeChildInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkbNodeChildInfo {
    uint8_t data[0x18];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbNodeChildInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbNodeChildInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbNodeChildInfo_ctor

// @f4 0x1416a5b40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_dtor

// @f4 0x1416a5bb0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkbNodeChildInfo_dtor {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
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
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void LocalHkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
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
}   // namespace ns_hkLocalArray_hkbNodeChildInfo_dtor

// @f4 0x1416a5c90  Havok/common/base/container/array/hkarray.inl:169

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};


// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}

// @f4 0x1416a5cf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_clearAndDeallocate {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkbNodeChildInfo_hkContainerHeapAllocator_clearAndDeallocate
