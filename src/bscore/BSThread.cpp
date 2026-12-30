// Functions of bscore/BSThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/BSTArrayIterator.h"

// @f4 0x141b1cfa0  bscore/BSThread.cpp:71
class BSThread;

int BSThread_ThreadProc(const BSThread*)
{
    return 0;
}

// @f4 0x141b1cfb0  bscore/BSThread.cpp:77
namespace ns_BSThread_CallThreadProc {
struct BSThread;

enum OperationPhase
{
    kStarting,
    kFinished
};

struct OperationEvent
{
    BSThread* operation;
    OperationPhase phase;
};

struct OperationEventSource
{
    void BSTEventSource_BSThreadEvent_ThreadEvent_Notify(const OperationEvent& event);
};

struct OperationObserver
{
    void* vtable;
    OperationEventSource events;
};

extern OperationObserver* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

inline void NotifyOperation(BSThread* operation, OperationPhase phase)
{
    OperationObserver* observer = BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
    if (observer)
    {
        OperationEvent event = { operation, phase };
        observer->events.BSTEventSource_BSThreadEvent_ThreadEvent_Notify(event);
    }
}

struct BSThread
{
    virtual ~BSThread();
    virtual uint32_t Execute();

    uint32_t BSThread_CallThreadProc();
};

uint32_t BSThread::BSThread_CallThreadProc()
{
    NotifyOperation(this, kStarting);
    uint32_t result = Execute();
    NotifyOperation(this, kFinished);
    return result;
}
}   // namespace ns_BSThread_CallThreadProc

// @f4 0x141b1d030  bscore/BSThread.cpp:41
namespace ns_BSThreadEvent_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
extern void* BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer;

void* BSThreadEvent_Source_ctor(void** list);

// Thread start and shutdown notifications.  src: modding community (CommonLibF4 BSThreadEvent)
struct BSThreadEvent {
    static void InitSDM();
};

// Sets up the thread event's shared data the first time it is needed.  src: modding community (CommonLibF4 + Address Library)
void BSThreadEvent::InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSThreadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(&BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSThreadEvent_InitSDM

// @f4 0x141b1d060  bscore/BSThread.cpp:46
namespace ns_BSThreadEvent_RegisterSink {
struct Service
{
    char pad00[8];
    char sub[8];                // 0x08
};

extern Service* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

void BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink(void* sub, void* arg);

void BSThreadEvent_RegisterSink(void* apSink)
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent)
        BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSThreadEvent->sub, apSink);
}
}   // namespace ns_BSThreadEvent_RegisterSink

// @f4 0x141b1d080  bscore/BSThread.cpp:54
namespace ns_BSThreadEvent_UnregisterSink {
// src: reasoned; the global at 0x145b5bd38 keeps a list at +8
struct Registry {
    void* unk00;     // 00
    char list[8];    // 08
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

void BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink(void* list, void* item);

// src: reasoned; BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink on the global registry list with the item, when the registry exists. Name unknown.
void BSThreadEvent_UnregisterSink(void* apSink)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
    if (registry) {
        BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink(registry->list, apSink);
    }
}
}   // namespace ns_BSThreadEvent_UnregisterSink

// @f4 0x141b1d0a0  bscore/BSThread.cpp:62
namespace ns_BSThreadEvent_KillSDM {
class Source {
public:
    virtual void Destroy(bool releaseStorage);
};
extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSThreadEvent_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = nullptr;
    }
}
}   // namespace ns_BSThreadEvent_KillSDM

// @f4 0x141b1d100  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSThreadEvent_ThreadEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b1d150  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSThreadEvent_ThreadEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSThreadEvent_ThreadEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSThreadEvent_ThreadEvent

// @f4 0x141b1d1a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSThreadEvent_ThreadEvent_ArrayEqualFunctor {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTEventSink<BSThreadEvent::ThreadEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor {
    bool operator()(const BSTEventSinkBSThreadEvent_ThreadEvent* a, const BSTEventSinkBSThreadEvent_ThreadEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& arArray, BSTEventSinkBSThreadEvent_ThreadEvent*& arValue, BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSThreadEvent_ThreadEvent_ArrayEqualFunctor

// @f4 0x141b1d200  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSThreadEvent_ThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& arArray, BSTEventSinkBSThreadEvent_ThreadEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSThreadEvent_ThreadEvent

// @f4 0x141b1d260  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSThreadEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSThreadEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b1d2a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B1D2A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1D2A0();
};

// Starts unlocked with empty lists.
LockedLists141B1D2A0::LockedLists141B1D2A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_ctor

// @f4 0x141b1d380  bscore/BSThread.cpp:35
namespace ns_BSThreadEvent_Source_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
extern const void* const BSThreadEvent_Source_vftable[];

namespace BSThreadEvent {
namespace {

struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Source {
    Source();

    const void* const* vftable;
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
    uint8_t pad59[7];
};

// src: PC_PDB_2019 0x141b1d380
Source::Source() : notifying(false)
{
    void* storage = reinterpret_cast<uint8_t*>(this) + 0x60;
    BSTSingletonSDMBase_pinstanceS_BSThreadEvent = storage ? reinterpret_cast<uint8_t*>(storage) - 0x60 : nullptr;
    vftable = BSThreadEvent_Source_vftable;
}

}
}
}   // namespace ns_BSThreadEvent_Source_ctor

// @f4 0x141b1d430  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSThreadEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::BSTArray_dtor_BSThreadEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSThreadEvent

// @f4 0x141b1d490
namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSThreadEvent_ThreadEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_dtor

// @f4 0x141b1d5d0
namespace ns_BSThreadEvent_Source_scalar_deleting_dtor {
struct Source;

struct Source
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSThreadEvent_Source_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_BSThreadEvent_ThreadEvent_dtor(void*, int);

void* BSThreadEvent_Source_scalar_deleting_dtor(Source* apArg1, int apArg2)
{
    apArg1->m0 = BSThreadEvent_Source_vftable;
    BSTSingletonSDMBase_pinstanceS_BSThreadEvent = 0;
    BSTEventSource_BSThreadEvent_ThreadEvent_dtor(&apArg1->m8, apArg2);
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
}   // namespace ns_BSThreadEvent_Source_scalar_deleting_dtor

// @f4 0x141b1d640  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSThreadEvent {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSThreadEvent(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_BSThreadEvent(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSThreadEvent

// @f4 0x141b1d6a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSThreadEvent_ThreadEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSThreadEvent_ThreadEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSThreadEvent

// @f4 0x141b1d6e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSThreadEvent

// @f4 0x141b1d740  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDM_InitSDM_BSThreadEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}

// @f4 0x141b1d770  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSThreadEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}

// @f4 0x141b1d7a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSThreadEvent {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class Source {
public:
    virtual ~Source();
};

extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer>
struct BSThreadEvent_Anonymous_namespace_SourceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global->~Source();
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSThreadEvent

// @f4 0x141b1d7d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadEvent {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class Source {
public:
    virtual ~Source();
};

extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous_namespace'::Source>>>
struct BSThreadEvent_Anonymous_namespace_SourceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global->~Source();
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadEvent

// @f4 0x141b1d800  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSThreadEvent_ThreadEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSThreadEvent_ThreadEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSThreadEvent

// @f4 0x141b1d830  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSThreadEvent_ThreadEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSThreadEvent_ThreadEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_Notify

// @f4 0x141b1db80  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink

// @f4 0x141b1dd30  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSThreadEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141b1dd90  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSThreadEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSThreadEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink
