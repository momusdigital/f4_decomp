// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <Windows.h>
#include "BSScrapArray.h"
#include <windows.h>
#include <string.h>
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/RefCounted.h"
#include "types/BSPathingRequest.h"
#include "types/BSPathingSolution.h"
#include "types/PathingTaskData.h"

// @f4 0x1424aa230
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_NiPointer {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_NiPointer_NiAVObject_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_NiPointer(void** self, uint32_t flags) {
    self[1424] = nullptr;
    self[0] = BSTMessageQueue_NiPointer_NiAVObject_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_NiPointer

// @f4 0x1424aa290
namespace ns_BSTMessageQueue_NiPointer_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_NiPointer_NiAVObject_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTMessageQueue_NiPointer_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTMessageQueue_NiPointer_NiAVObject_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTMessageQueue_NiPointer_NiAVObject_scalar_deleting_dtor

// @f4 0x1424aa2e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingTaskData {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct Owner;

void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(Owner* owner); // forgets the registration

struct Registration
{
    Registration* BSTScatterTableEntry_scalar_deleting_dtor_PathingTaskData(uint32_t flags);

    uint64_t         unk00;
    Owner* owner; // 0x08
    void*            unk10; // 0x10
};

// Deleting destructor: clears the registration and frees it when bit 0 is set.
Registration* Registration::BSTScatterTableEntry_scalar_deleting_dtor_PathingTaskData(uint32_t flags)
{
    unk10 = NULL;
    BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(owner);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PathingTaskData

// @f4 0x1424aa350
namespace ns_BSTSmartPointer_scalar_deleting_dtor_PathingTaskData {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void PathingTaskData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct PathingTaskData {
    long uiRefCount;
};

struct ManagedPointer {
    PathingTaskData* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_PathingTaskData(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_PathingTaskData(unsigned int flags) {
    PathingTaskData* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            PathingTaskData_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_PathingTaskData

// @f4 0x1424aa3f0
namespace ns_BSRayCastPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSRayCastPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSRayCastPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSRayCastPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSRayCastPath_scalar_deleting_dtor

// @f4 0x1424aa450
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSRayCastPathRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSRayCastPathRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSRayCastPathRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1424aa4b0
namespace ns_PathManagerImpl_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathManagerImpl_dtor(void*, int);

void* PathManagerImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathManagerImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathManagerImpl_scalar_deleting_dtor

// @f4 0x1424aa510
namespace ns_PathManagerMessage_scalar_deleting_dtor {
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);
extern "C" void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* pObject);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return (MemoryManager*)MemoryManager_Instance_cbuffer;
}

// The refcounted pointer held by the object.  src: reasoned name

// The owning object.  src: reasoned name
struct PathManagerMessage
{
    RefCounted* spTaskData;  // 0x00
};

// Releases the member and optionally frees the object.  src: reasoned name
void* PathManagerMessage_scalar_deleting_dtor(PathManagerMessage* pOwner, uint32_t uiFlags)
{
    BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(pOwner->spTaskData);
    if ((uiFlags & 1) != 0)
        GetMemoryManager()->Deallocate(pOwner, false);
    return pOwner;
}
}   // namespace ns_PathManagerMessage_scalar_deleting_dtor

// @f4 0x1424aa570
namespace ns_PathManagerServer_scalar_deleting_dtor {
struct PathManagerServer;

struct PathManagerServer
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* HaveWork; // +0x60
    void* WorkComplete; // +0x68
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PathManagerServer_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* PathManagerServer_scalar_deleting_dtor(PathManagerServer* apArg1, int apArg2)
{
    apArg1->m0 = PathManagerServer_vftable;
    CloseHandle(apArg1->WorkComplete);
    CloseHandle(apArg1->HaveWork);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathManagerServer_scalar_deleting_dtor

// @f4 0x1424aa5f0
namespace ns_PathingTaskData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathingTaskData_dtor(void*, int);

void* PathingTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathingTaskData_scalar_deleting_dtor

// @f4 0x1424aa660  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_Add {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPath* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathPtrArray::Add(BSRayCastPath* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPath*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPath**>(data)[index]) BSRayCastPath*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_Add

// @f4 0x1424aa6c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_Add {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSRayCastPathRequest* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSRayCastPathRequestPtrArray::Add(BSRayCastPathRequest* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSRayCastPathRequest*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSRayCastPathRequest**>(data)[index]) BSRayCastPathRequest*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_Add

// @f4 0x1424aa720  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* vftable;
    void* alloc;
};

struct BSActorPathingMessage {
    uint32_t msgType;
    uint32_t m_o04;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
};

uint32_t BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add(void* rcx, BSActorPathingMessage* aValue) {
    uint32_t cap = *(uint32_t*)rcx & 0x7FFFFFFFu;
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.alloc = rcx;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)rcx + 0x20, &functor, cap, 0x18);
    if (idx != 0xFFFFFFFFu) {
        void* buf = (*(uint32_t*)rcx & 0x80000000u) ? (void*)((char*)rcx + 8) : *(void**)((char*)rcx + 8);
        BSActorPathingMessage* dst = (BSActorPathingMessage*)((char*)buf + (uint64_t)idx * 0x18);
        if (dst) {
            dst->msgType = aValue->msgType;
            dst->spRequest = aValue->spRequest;
            if (aValue->spRequest) {
                _InterlockedIncrement((long*)((char*)aValue->spRequest + 8));
            }
            dst->spSolution = aValue->spSolution;
            if (aValue->spSolution) {
                _InterlockedIncrement((long*)aValue->spSolution);
            }
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Add

// @f4 0x1424aa7c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

struct Functor {
    void* vftable;
    void* m_o08;
};

struct Elem {
    uint8_t m_o00[0x48];
};

struct Array {
    uint8_t m_o00[8];
    Elem* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor* a2, uint32_t a3, uint32_t a4);
extern void BSPathingNode_ctor_2(void* a1, const void* a2);

uint32_t BSTArray_BSPathingNode_BSScrapArrayAllocator_Add(Array* self, const void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_o08 = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x48);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* dst = self->m_o08 + idx;
        if (dst) {
            BSPathingNode_ctor_2(dst, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Add

// @f4 0x1424aa840  bscore/BSTArray.inl:584
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add {
struct Object;
struct PathManagerMessage;
struct Elem2_0;
struct PathingTaskData;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct PathManagerMessage
{
	PathingTaskData* p0;
	unsigned int u8;
};

struct Elem2_0
{
	PathingTaskData* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct PathingTaskData
{
	volatile long u0;
};

unsigned int BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add(Object* apThis, PathManagerMessage* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->p0;
	PathingTaskData* v3 = aValue->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = aValue->u8;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Add

// @f4 0x1424aa8c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_PathingTaskData {

struct RefHolder
{
    PathingTaskData* value;
};

struct Owner
{
    uint8_t unk00[0x38];
    uint32_t count;
};

PathingTaskData** BSTObjectArena_Reserve_PathingTaskData(void* context);

uint32_t BSTObjectArena_Add_PathingTaskData(Owner* owner, RefHolder* arElem)
{
    PathingTaskData** slot = BSTObjectArena_Reserve_PathingTaskData(owner);
    if (slot)
    {
        *slot = arElem->value;
        if (arElem->value)
            _InterlockedIncrement(&arElem->value->uiRefCount);
    }
    return owner->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_PathingTaskData

// @f4 0x1424aa900  bscore/bstlocklessqueue.h:218
struct LockFreeQueue {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = item;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}

// @f4 0x1424aa9d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_AddUninitialized {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPath*));
}
}   // namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424aaa10  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_AddUninitialized {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSRayCastPathRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSRayCastPathRequest*));
}
}   // namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424aaa50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSActorPathingMessage {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSActorPathingMessage();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSActorPathingMessage()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSActorPathingMessage

// @f4 0x1424aaa90  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_AddUninitialized {
struct BSPathingNode;  // BSPathingNode
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingNodeArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(BSPathingNode) */);
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1424aaad0  bscore/BSTArray.inl:731
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_AddUninitialized {
struct PathManagerMessage;  // PathManagerMessage

// BSTArray<PathManagerMessage, BSTArrayHeapAllocator>
struct PathManagerMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathManagerMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(PathManagerMessage) */);
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424aab20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PathingTaskData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PathingTaskData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PathingTaskData

// @f4 0x1424aab70  bspathfinding/BSPathManager.cpp:364
struct Item
{
    long refCount;
    uint8_t unk04[0x1c];
    Item* next;
    uint8_t unk28[0x43];
    uint8_t unk6b;
    uint8_t unk6c;
};

struct State
{
    uint8_t unk00[0x58];
    Item** tail;
    HANDLE event;
    uint8_t unk68[0x08];
    long lock;
    uint8_t enabled;
};

bool PathManagerServer_AttachTask(State* state, Item** item)
{
    bool acquired;
    if (state->enabled)
        acquired = _InterlockedCompareExchange(&state->lock, 1, 0) == 0;
    else
        acquired = false;

    if (acquired)
    {
        _mm_mfence();
        _InterlockedIncrement(&(*item)->refCount);
        (*item)->next = 0;
        (*item)->unk6b = 0;
        *state->tail = *item;
        state->tail = &(*item)->next;
        (*item)->unk6c = 0;
        _mm_mfence();
        _InterlockedExchange(&state->lock, 0);
        SetEvent(state->event);
    }
    else
    {
        (*item)->unk6c = 1;
    }
    return acquired;
}

// @f4 0x1424aac00  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_PathingTaskData(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1424aacb0  bspathfinding/BSPathManager.h:178
struct BSPathManager;

struct BSPathManager
{
	char pad00[0x8];
	unsigned __int64 UpdateTimer_iStartTime;
	unsigned __int64 UpdateTimer_iTargetTime;
    unsigned char CheckUpdateTime();
};

unsigned __int64 BSPrecisionTimer_GetTimer();

unsigned char BSPathManager::CheckUpdateTime()
{
	if (UpdateTimer_iTargetTime)
	{
	unsigned __int64 timer = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = timer - UpdateTimer_iStartTime;
	if ((__int64)(v0) > (__int64)UpdateTimer_iTargetTime)
	{
	return 1;
	}
	}
	return 0;
}

// @f4 0x1424aace0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_Clear {
struct BSRayCastPath;  // BSRayCastPath

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSRayCastPath_BSTArrayHeapAllocator_Clear

// @f4 0x1424aad10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_Clear {
struct BSRayCastPathRequest;  // BSRayCastPathRequest

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSRayCastPathRequestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSRayCastPathRequest_BSTArrayHeapAllocator_Clear

// @f4 0x1424aad40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Clear {
extern "C" void BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(void* obj);

struct Element {
    void* ptr;
    uint64_t unk08;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Clear(Array* self, uint8_t abFreeMemory)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSTSmartPointerIntrusiveRefCount_PathingTaskData_Release(p->ptr);
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_PathManagerMessage_BSTArrayHeapAllocator_Clear

// @f4 0x1424aadb0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_PathingTaskData {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The data of one pathing task.  src: PC_PDB_2019 (class name)
class PathingTaskData : public BSIntrusiveRefCounted {
public:
    // PathingTaskData::~PathingTaskData  // src: PC_PDB_2019 0x1424a53b0
    ~PathingTaskData();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1424aadb0
template <>
void BSTObjectArena<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool abFreeMemory)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (abFreeMemory) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_PathingTaskData

// @f4 0x1424aaf40  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Clear: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Clear();

    uint64_t       table[0x200];  // 0
    Bucket buckets[4];    // 1000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_512_0_Clear

// @f4 0x1424aaf80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_PathingTaskData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingTaskData_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_RemoveHeadPage_PathingTaskData(void*, uint8_t);
extern "C" long _InterlockedDecrement(long volatile*);

struct Queue {
    uint8_t pad0[0x8];
    uint8_t* base;
    uint8_t pad10[0x20];
    long** cur;
    uint32_t count;
};

struct Container {
    uint64_t unk0;
    uint64_t limit;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    long** cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront_PathingTaskData(Container* self, uint8_t abFreeMemory)
{
    long* obj = *self->cur;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(obj) == 0)
        {
            PathingTaskData_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        }
    }
    self->cur = self->cur + 1;
    if ((uint64_t)self->cur >= self->limit + 0x100)
    {
        BSTObjectArena_RemoveHeadPage_PathingTaskData(self, abFreeMemory);
    }
    self->count--;
}
}   // namespace ns_BSTObjectArena_ClearFront_PathingTaskData
