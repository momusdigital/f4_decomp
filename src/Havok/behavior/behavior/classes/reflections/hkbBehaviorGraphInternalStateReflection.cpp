// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/hkRefObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/AllocatorVtable.h"

// @f4 0x141ddfd80  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:72
namespace ns_finishLoadedObjecthkbBehaviorGraphInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBehaviorGraphInternalState_vftable;

void finishLoadedObjecthkbBehaviorGraphInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorGraphInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraphInternalState

// @f4 0x141ddfda0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:78
namespace ns_cleanupLoadedObjecthkbBehaviorGraphInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBehaviorGraphInternalState;

struct hkbBehaviorGraphInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraphInternalState(hkbBehaviorGraphInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraphInternalState

// @f4 0x141ddfdb0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:82
extern unsigned char hkbBehaviorGraphInternalState_vftable[];

void* getVtablehkbBehaviorGraphInternalState()
{
    return hkbBehaviorGraphInternalState_vftable;
}

// @f4 0x141ddfdf0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:150
namespace ns_cleanupLoadedObjecthkbNodeInternalStateInfo {
struct hkbNodeInternalStateInfo;

struct hkbNodeInternalStateInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbNodeInternalStateInfo(hkbNodeInternalStateInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNodeInternalStateInfo

// @f4 0x141ddfe00  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:154
namespace ns_getVtablehkbNodeInternalStateInfo {
// src: PC_PDB_2019 0x141ddfe00


class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNodeInternalStateInfo
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbNodeInternalStateInfo()
{
    hkbNodeInternalStateInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbNodeInternalStateInfo

// @f4 0x141ddfe30  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbNodeInternalStateInfo {
// hkArrayUtil_destruct_hkRefPtr_hkbNodeInternalStateInfo: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbNodeInternalStateInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbNodeInternalStateInfo<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbNodeInternalStateInfo

// @f4 0x141ddff20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbNodeInternalStateInfo_hkContainerHeapAllocator_dtor {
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

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ddff20
template <>
hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbNodeInternalStateInfo_hkContainerHeapAllocator_dtor

// @f4 0x141de0150  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphInternalState.h:55
namespace ns_hkbBehaviorGraphInternalState_operator_delete {
// src: PC_PDB_2019 0x141de0150

// The delete path hands the block back to the Havok heap allocator. The shared headers do not
// declare the allocator interface or the thread-local memory router, so only what this function
// reads is declared here.

// The block header of a reference-counted object: the reference count occupies the low half of
// the count word, the upper half records the allocation size (0xFFFF means the size from the
// delete expression applies).
struct hkObjectHeader
{
    void* m_vtable;                     // 0x00
    unsigned __int16 m_referenceCount;  // 0x08
    unsigned __int16 m_allocatedSize;   // 0x0a
};


struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];  // 0x00: stack and temporary allocators of the thread
    hkMemoryAllocator* m_heap;       // 0x58: allocator the router frees to
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbBehaviorGraphInternalState
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbBehaviorGraphInternalState::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkObjectHeader* header = static_cast<const hkObjectHeader*>(p);
    unsigned __int64 size = nbytes;
    if (header->m_allocatedSize != 0xffff)
        size = header->m_allocatedSize;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace ns_hkbBehaviorGraphInternalState_operator_delete

// @f4 0x141de01a0
namespace ns_hkRefPtr_hkbNodeInternalStateInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141de01a0

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbNodeInternalStateInfo_scalar_deleting_dtor

// @f4 0x141de0210
namespace ns_hkbBehaviorGraphInternalState_scalar_deleting_dtor {
extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void hkbBehaviorGraphInternalState_dtor(void* self);  // hkbBehaviorGraphInternalState::~hkbBehaviorGraphInternalState


struct Allocator
{
    AllocatorVtable* vtable;
};

// hkbBehaviorGraphInternalState, hkReferencedObject base at offset 0 (size 40).
struct hkbBehaviorGraphInternalState
{
    void* vftable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

// hkbBehaviorGraphInternalState::`scalar deleting destructor'  // src: PC_PDB_2019 0x141de0210
hkbBehaviorGraphInternalState* hkbBehaviorGraphInternalState_scalar_deleting_dtor(hkbBehaviorGraphInternalState* self, int flags)
{
    hkbBehaviorGraphInternalState_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned short memSize = self->m_memSizeAndFlags;
        unsigned int size = 40;
        if (memSize != 0xFFFF)
            size = memSize;
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraphInternalState_scalar_deleting_dtor

// @f4 0x141de0270  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};


struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de0270
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_clearAndDeallocate

// @f4 0x141de0340  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141de0340
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_clear

// @f4 0x141de03f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbNodeInternalStateInfo {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};



template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void clearAndDeallocate();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbNodeInternalStateInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141de03f0
template <>
void hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbNodeInternalStateInfo

// @f4 0x142af9bf0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:62
namespace ns_init_hkbBehaviorGraphInternalStateClass {
extern unsigned char hkbBehaviorGraphInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorGraphInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBehaviorGraphInternalStateClass()
{
    hkClass_ctor(hkbBehaviorGraphInternalStateClass, "hkbBehaviorGraphInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbBehaviorGraphInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBehaviorGraphInternalStateClass

// @f4 0x142af9c60  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:104
namespace ns_init_hkbBehaviorGraphInternalStateTypeInfo {
// Static initializer of the Havok type info for hkbBehaviorGraphInternalState: name, scoped name, the load/cleanup
// hooks, the class vtable and the object size.

struct hkTypeInfo
{
	const char* typeName;              // 00
	const char* scopedName;            // 08
	void (*finishLoadedObject)();      // 10
	void (*cleanupLoadedObject)();     // 18
	const void* vtable;                // 20
	uint64_t size;                     // 28
};

extern hkTypeInfo hkbBehaviorGraphInternalStateTypeInfo;

const void* getVtablehkbBehaviorGraphInternalState();  // returns the class vtable
void finishLoadedObjecthkbBehaviorGraphInternalState();         // finish loaded object
void cleanupLoadedObjecthkbBehaviorGraphInternalState();         // cleanup loaded object

void init_hkbBehaviorGraphInternalStateTypeInfo()
{
	const void* vtable = getVtablehkbBehaviorGraphInternalState();
	hkbBehaviorGraphInternalStateTypeInfo.typeName = "hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo.scopedName = "!hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbBehaviorGraphInternalState;
	hkbBehaviorGraphInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbBehaviorGraphInternalState;
	hkbBehaviorGraphInternalStateTypeInfo.vtable = vtable;
	hkbBehaviorGraphInternalStateTypeInfo.size = 0x28;
}
}   // namespace ns_init_hkbBehaviorGraphInternalStateTypeInfo

// @f4 0x142af9cc0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:134
extern unsigned char hkbNodeInternalStateInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbNodeInternalStateInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbNodeInternalStateInfoClass()
{
    hkClass_ctor(hkbNodeInternalStateInfoClass, "hkbNodeInternalStateInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbNodeInternalStateInfoClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142af9d30  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:176
namespace ns_init_hkbNodeInternalStateInfoTypeInfo {
extern const char* hkbNodeInternalStateInfoTypeInfo;
extern const char* hkbNodeInternalStateInfoTypeInfo_m_scopedName;
extern void* hkbNodeInternalStateInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNodeInternalStateInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNodeInternalStateInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbNodeInternalStateInfoTypeInfo_m_size;
void* getVtablehkbNodeInternalStateInfo();
void finishLoadedObjecthkbNodeInternalStateInfo(void* apObject);
void cleanupLoadedObjecthkbNodeInternalStateInfo(void* apObject);

void init_hkbNodeInternalStateInfoTypeInfo()
{
	void* pType = getVtablehkbNodeInternalStateInfo();
	hkbNodeInternalStateInfoTypeInfo = "hkbNodeInternalStateInfo";
	hkbNodeInternalStateInfoTypeInfo_m_scopedName = "!hkbNodeInternalStateInfo";
	hkbNodeInternalStateInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNodeInternalStateInfo;
	hkbNodeInternalStateInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNodeInternalStateInfo;
	hkbNodeInternalStateInfoTypeInfo_m_vtable = pType;
	hkbNodeInternalStateInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbNodeInternalStateInfoTypeInfo
