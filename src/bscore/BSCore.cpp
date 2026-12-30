// Functions of bscore/BSCore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSTGlobalEvent.h"

// @f4 0x141b1afc0  bscore/bscore.cpp:19
extern unsigned char bCoreInitialized;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSCore_InitSDM()
{
    if (bCoreInitialized == 0)
    {
        bCoreInitialized = 1;
        if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
        {
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
        }
    }
}

// @f4 0x141b1b000  bscore/bscore.cpp:31
namespace ns_BSCore_KillSDM {
class BSTGlobalEvent {
public:
    virtual void Slot00(unsigned int flags);
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern bool bCoreInitialized;

// src: reasoned; destroys the global heap (slot 0 with 0) and clears it, once it was created. Name unknown.
void BSCore_KillSDM()
{
    if (bCoreInitialized) {
        if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) {
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->Slot00(0);
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = 0;
        }
        bCoreInitialized = false;
    }
}
}   // namespace ns_BSCore_KillSDM

// @f4 0x141b1b040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTGlobalEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSTGlobalEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSTGlobalEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTGlobalEvent

// @f4 0x141b1b080  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_ctor {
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
struct LockedLists141B1B080 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B080();
};

// Starts unlocked with empty lists.
LockedLists141B1B080::LockedLists141B1B080() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_ctor

// @f4 0x141b1b160
namespace ns_BSTGlobalEvent_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

class BSTGlobalEvent;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct KillSDMEventSource {
    KillSDMEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray pSinksA;
    BSTArray pPendingRegistersA;
    BSTArray pPendingUnregistersA;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer> {
public:
    BSTGlobalEvent();

    virtual ~BSTGlobalEvent();
    KillSDMEventSource sources;
};

// src: modding community (Buffout 4 PDB)
BSTGlobalEvent::BSTGlobalEvent()
{
}
}   // namespace ns_BSTGlobalEvent_ctor

// @f4 0x141b1b1f0
namespace ns_BSTGlobalEvent_KillSDMEventSource_ctor {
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
struct LockedLists141B1B1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B1F0();
};

// Starts unlocked with empty lists.
LockedLists141B1B1F0::LockedLists141B1B1F0() : flag(false)
{
}
}   // namespace ns_BSTGlobalEvent_KillSDMEventSource_ctor

// @f4 0x141b1b260  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTGlobalEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_dtor_BSTGlobalEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTGlobalEvent

// @f4 0x141b1b2c0
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor {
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
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor

// @f4 0x141b1b390  bscore/BSTGlobalEvent.h:48
namespace ns_BSTGlobalEvent_dtor {
extern void* BSTGlobalEvent_vftable[]; // ??_7BSTGlobalEvent@@6B@
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer; // the singleton

// A flag passed by address.
struct Flag
{
    bool value;
};

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(void* sinks, Flag* flag);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(void* sinks);

// src: RTTI
struct BSTGlobalEvent
{
    void BSTGlobalEvent_dtor(); // destructor

    void**  vtable; // 0x00
    void*   unk08;
    uint8_t sinks[8]; // 0x10
};

void BSTGlobalEvent::BSTGlobalEvent_dtor()
{
    vtable = BSTGlobalEvent_vftable;
    Flag flag = Flag();
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(sinks, &flag);
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(sinks);
    BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = NULL;
}
}   // namespace ns_BSTGlobalEvent_dtor

// @f4 0x141b1b410
namespace ns_BSTGlobalEvent_scalar_deleting_dtor {
extern const void* const BSTGlobalEvent_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct KillSDMEvent
{
    uint8_t state;
};

struct KillSDMEventSource
{
    uint64_t mLock;
};

struct BSTGlobalEvent
{
    const void* const* vtable;
    uint64_t unk08;
    KillSDMEventSource EventSourceSDMKiller;
};

extern "C" void BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(KillSDMEventSource* source, const KillSDMEvent* event);
extern "C" void BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(KillSDMEventSource* source);
extern "C" void MemoryManager_UpdateInitState(char* heap, int* state);
extern "C" void MemoryManager_Deallocate(char* heap, void* object, bool aligned);

// src: PC_PDB_2019 0x141b1b410
BSTGlobalEvent* BSTGlobalEvent_scalar_deleting_dtor(BSTGlobalEvent* event, uint32_t flags)
{
    event->vtable = BSTGlobalEvent_vftable;

    KillSDMEvent killEvent = KillSDMEvent();
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(&event->EventSourceSDMKiller, &killEvent);
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(&event->EventSourceSDMKiller);

    BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, event, false);
    }

    return event;
}
}   // namespace ns_BSTGlobalEvent_scalar_deleting_dtor

// @f4 0x141b1b4a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTGlobalEvent

// @f4 0x141b1b4f0  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
    }
}

// @f4 0x141b1b520  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
    }
}

// @f4 0x141b1b550  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global->~BSTGlobalEvent();
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b1b580  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer {

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>
struct BSTGlobalEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global->~BSTGlobalEvent();
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer

// @f4 0x141b1b5b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify {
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

    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify
