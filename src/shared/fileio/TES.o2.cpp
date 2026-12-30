// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "Setting.h"
#include "shared/HandleRefObject.h"
#include "types/bhkCharacterController.h"
#include "types/BGSSaveLoadGame.h"

// @f4 0x14010a5f0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x14010a660  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;

void BGSAutoWater_dtor(void* object);

void BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* object = BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
    if (object != NULL)
    {
        BGSAutoWater_dtor(object);
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x14010a690  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
void ModelLoader_dtor(void*);

void BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ModelLoader != 0)
    {
        ModelLoader_dtor(BSTSingletonSDMBase_pinstanceS_ModelLoader);
        BSTSingletonSDMBase_pinstanceS_ModelLoader = 0;
    }
}

// @f4 0x14010a6c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_dtor(void*);

void BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0)
    {
        TESDataHandler_dtor(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x14010a6f0  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
void TESIdleManager_dtor(void*);

void BSTSingletonSDM_TESIdleManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TESIdleManager != 0)
    {
        TESIdleManager_dtor(BSTSingletonSDMBase_pinstanceS_TESIdleManager);
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = 0;
    }
}

// @f4 0x14010a720  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
void TESWaterSystem_dtor(void*);

void BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem != 0)
    {
        TESWaterSystem_dtor(BSTSingletonSDMBase_pinstanceS_TESWaterSystem);
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x14010a750  bscore/bstsingleton.h:128
extern void* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
void BGSAutoWater_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSAutoWater()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAutoWater != 0)
    {
        BGSAutoWater_dtor(BSTSingletonSDMBase_pinstanceS_BGSAutoWater);
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = 0;
    }
}

// @f4 0x14010a780  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ModelLoader {
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
void ModelLoader_dtor(void*);

void BSTSingletonSDMBase_KillSDM_ModelLoader()
{
    if (BSTSingletonSDMBase_pinstanceS_ModelLoader != 0)
    {
        ModelLoader_dtor(BSTSingletonSDMBase_pinstanceS_ModelLoader);
        BSTSingletonSDMBase_pinstanceS_ModelLoader = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ModelLoader

// @f4 0x14010a7b0  bscore/bstsingleton.h:128
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_dtor(void*);

void BSTSingletonSDMBase_KillSDM_TESDataHandler()
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0)
    {
        TESDataHandler_dtor(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0;
    }
}

// @f4 0x14010a7e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TESIdleManager {
extern void* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
void TESIdleManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_TESIdleManager()
{
    if (BSTSingletonSDMBase_pinstanceS_TESIdleManager != 0)
    {
        TESIdleManager_dtor(BSTSingletonSDMBase_pinstanceS_TESIdleManager);
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TESIdleManager

// @f4 0x14010a810  bscore/bstsingleton.h:128
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
void TESWaterSystem_dtor(void*);

void BSTSingletonSDMBase_KillSDM_TESWaterSystem()
{
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem != 0)
    {
        TESWaterSystem_dtor(BSTSingletonSDMBase_pinstanceS_TESWaterSystem);
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = 0;
    }
}

// @f4 0x14010a840  shared/tesforms/gameplay/BGSDefaultObject.h:47
namespace ns_BGSDefaultObject_KillSDM {
extern "C" {
extern BSTArrayHeapAllocator* BGSDefaultObject_pAllObjectsA;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, uint32_t flags);
}

// src: reasoned name
void DestroyGlobalHeapArray()
{
    BSTArrayHeapAllocator* allocator = BGSDefaultObject_pAllObjectsA;
    if (allocator) {
        if (allocator->data) {
            allocator->Deallocate();
            reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
        }

        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(allocator + 1));
        BSTArrayHeapAllocator_dtor(allocator);

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocator, 0);
        BGSDefaultObject_pAllObjectsA = 0;
    }
}
}   // namespace ns_BGSDefaultObject_KillSDM

// @f4 0x14010aa40  shared/tesforms/world/TESObjectCELL.h:1284
extern "C" void* TESObjectCELL_Get3D();

extern "C" void* TESObjectCELL_MarkerNode()
{
    uint8_t* obj = static_cast<uint8_t*>(TESObjectCELL_Get3D());
    if (obj != nullptr && static_cast<uint16_t>(1) < *reinterpret_cast<uint16_t*>(obj + 0x132)) {
        uint8_t* arr = *reinterpret_cast<uint8_t**>(obj + 0x128);
        return *reinterpret_cast<void**>(arr + 8);
    }
    return nullptr;
}

// @f4 0x14010aac0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCellAttachDetachEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace ns_BSTArray_MoveItems_CellAttachDetachEvent

// @f4 0x14010aaf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LoadingStatusChanged

// @f4 0x14010ab20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_MoveItems {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectCELLPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESObjectCELL*));
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_MoveItems

// @f4 0x14010ab50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleTESActorBaseUshortArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
}
}   // namespace ns_BSTArray_MoveItems_TESActorBase

// @f4 0x14010ab80  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData {
struct LockFreeQueue {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad20004;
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
    uint32_t pad20084;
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
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3fff];
            items[head & 0x3fff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3fff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData

// @f4 0x14010ac40  bscore/bstevent.h:207
namespace ns_BSTEventSource_CellAttachDetachEvent_Notify {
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

    void BSTEventSource_CellAttachDetachEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_CellAttachDetachEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_Notify

// @f4 0x14010af40  bscore/bstevent.h:207
namespace ns_BSTEventSource_LoadingStatusChanged_Event_Notify {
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

    void BSTEventSource_LoadingStatusChanged_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LoadingStatusChanged_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_Notify

// @f4 0x14010b240  bsmain/IOManager.h:300
uint64_t IOManager_Pause(uint64_t);

uint8_t IOManager_PauseIfNotInIOManagerThread(uint64_t self)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x1420);
    if (!(callResult1 == value2)) {
        IOManager_Pause(self);
        return 1;
    }
    return 0;
}

// @f4 0x14010b270  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_BSShaderData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint8_t bFlag;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_BSShaderData(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BSShaderData(void* streamer, const BSResource::Entry* entry);
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BSShaderData(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BSShaderData(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_BSShaderData(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x20000];
    StreamRequest aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs aArgs[8192];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14010b270
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;
    BSResource_Streamer_ConsumeToSchedule_BSShaderData(this, &pdead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BSShaderData(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgsResult = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_BSShaderData(pReq);
            }
            BSTIntrusiveRBTree_Remove_BSShaderData(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pdead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pdead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_BSShaderData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_BSShaderData

// @f4 0x14010b3c0  shared/fileio/TES.h:171
// Does nothing (an empty override or callback).
void AddCellGrassTask_PostProcess()
{
}

// @f4 0x14010b3d0  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BGSDistantObjectBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSDistantObjectBlock(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSDistantObjectBlock

// @f4 0x14010b470  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BGSDistantTreeBlock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSDistantTreeBlock(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSDistantTreeBlock

// @f4 0x14010b510  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_BGSTerrainChunk {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSTerrainChunk(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSTerrainChunk

// @f4 0x14010b680  bsmain/Setting.h:1131
extern void* SettingT_INIPrefSettingCollection_pCollection;
void SettingT_INIPrefSettingCollection_InitCollection();

void* SettingT_INIPrefSettingCollection_QCollection()
{
    SettingT_INIPrefSettingCollection_InitCollection();
    return SettingT_INIPrefSettingCollection_pCollection;
}

// @f4 0x14010b740  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CellAttachDetachEventSource {
// src: PC_PDB_2019 0x14010b740

extern uint32_t BSTSingletonImplicit_initBarrier_CellAttachDetachEventSource;
extern uint32_t BSTSingletonImplicit_local_static_guard_CellAttachDetachEventSource;
void atexit_BSTSingletonImplicit_instance_CellAttachDetachEventSource();

namespace CellAttachDetachEventSource {
struct CellAttachDetachEventSourceSingleton {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton;

extern CellAttachDetachEventSourceSingleton BSTSingletonImplicit_instance_CellAttachDetachEventSource_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>
{
public:
    static CellAttachDetachEventSourceSingleton& QInstance();
};

CellAttachDetachEventSourceSingleton& BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_CellAttachDetachEventSource;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_CellAttachDetachEventSource, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = BSTSingletonImplicit_initBarrier_CellAttachDetachEventSource;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_local_static_guard_CellAttachDetachEventSource & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_local_static_guard_CellAttachDetachEventSource | 1;
        BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_allocator1;
        BSTSingletonImplicit_local_static_guard_CellAttachDetachEventSource = flags;
        BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_array3);
        BSTSingletonImplicit_instance_CellAttachDetachEventSource_src.m_bRegistered = 0;
        atexit(atexit_BSTSingletonImplicit_instance_CellAttachDetachEventSource);
    }

    CellAttachDetachEventSourceSingleton& result = BSTSingletonImplicit_instance_CellAttachDetachEventSource_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CellAttachDetachEventSource = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CellAttachDetachEventSource

// @f4 0x14010bd70  bssystemutilities/BSSystemUtility.h:89
namespace ns_BSSystemUtility_QUserDisengaged {
struct BSSystemUtility;

struct BSSystemUtility
{
	char pad00[0xe4];
	unsigned char UserEngaged;
    unsigned char QUserDisengaged();
};

unsigned char BSSystemUtility_GetUserSignedIn();

unsigned char BSSystemUtility::QUserDisengaged()
{
	if (UserEngaged)
	{
	unsigned char userSignedIn = BSSystemUtility_GetUserSignedIn();
	unsigned __int64 v0 = userSignedIn;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BSSystemUtility_QUserDisengaged

// @f4 0x14010bdf0  bscore/bstevent.h:131
namespace ns_BSTEventSource_CellAttachDetachEvent_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_CellAttachDetachEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_RegisterSink

// @f4 0x14010bfa0  bscore/bstevent.h:131
namespace ns_BSTEventSource_LoadingStatusChanged_Event_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_LoadingStatusChanged_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_RegisterSink

// @f4 0x14010c210  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_BGSDistantObjectBlock;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall BGSBtoDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSBtoDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BGSDistantObjectBlock(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x14564];
    Queue aQueues[0x80];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x14010c210
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSBtoDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BGSDistantObjectBlock);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSBtoDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(&aQueues[(auiStep - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB

// @f4 0x14010c390  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB {
// src: reasoned
struct MemoryManager;
// src: reasoned
struct DeferredQueue;
// src: reasoned
struct EntrySubObject {};

// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);

// src: RTTI
struct MemoryManager {
    // src: reasoned
    static MemoryManager* GetSingleton();
};

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer_address;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence_address;

// src: reasoned
MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence_address != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
    }
    return &MemoryManager_Instance_cbuffer_address;
}

// src: RTTI
struct BSTAtomicValue {
    volatile long raw;
};

// src: reasoned
struct CacheEntry {
    uint32_t hash;
    uint32_t entryHeader04;
    uint32_t entryHeader08;
    BSTAtomicValue state;
    uint64_t entryData10;
    uint64_t entryData18;
    EntrySubObject subObj;
};

// src: reasoned
extern "C" bool BGSBtrDB_DBTraits_IsReleasable(CacheEntry* entry, EntrySubObject* subObj);
// src: reasoned
extern "C" void BGSBtrDB_DBTraits_Destroy(EntrySubObject* subObj);
// src: reasoned
extern "C" void BSResource_EntryBase_dtor(CacheEntry* entry);
// src: reasoned
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(DeferredQueue* queue, CacheEntry* entry);
// src: reasoned
extern "C" CacheEntry BSResource_REntryCache_deadbeef_BGSTerrainChunk;

// src: reasoned
struct DeferredQueue {
    uint64_t queueWords[3];
};

// src: reasoned
static long AtomicCompareExchange(BSTAtomicValue* target,
                                  long desiredVal,
                                  long expectedVal) {
    BSTAtomicValue desired = { desiredVal };
    BSTAtomicValue expected = { expectedVal };
    return _InterlockedCompareExchange(&target->raw, desired.raw, expected.raw);
}

// src: reasoned
static long AtomicExchange(BSTAtomicValue* target, long desiredVal) {
    BSTAtomicValue desired = { desiredVal };
    return _InterlockedExchange(&target->raw, desired.raw);
}

// BSResource::EntryDBBase::ReleaseEntry  // src: reasoned
struct HashCache {
    uint8_t headerData[0x80];
    BSTAtomicValue writeLock;
    uint32_t lockAlign;
    CacheEntry** table;
    uint32_t capacity;
    uint32_t tombstoneCount;
    uint32_t entryCount;
    uint8_t middleData[0x13600 - 0x9C];
    DeferredQueue deferredQueues[128];

    // src: reasoned
    void BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(CacheEntry* entry, uint32_t shardHint);
};

// src: reasoned
void HashCache::BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(CacheEntry* apEntry, uint32_t auiStep) {
    if (AtomicCompareExchange(&writeLock, static_cast<long>(0x80000000u), 0) == 0) {
        _mm_mfence();
        int status = 2;
        if (BGSBtrDB_DBTraits_IsReleasable(apEntry, &apEntry->subObj)) {
            if (AtomicCompareExchange(&apEntry->state, 0x70000000, 0x40000000) == 0x40000000) {
                uint32_t mask = capacity - 1;
                uint32_t cap = capacity;
                uint32_t slot = apEntry->hash & mask;
                status = 3;
                CacheEntry** slots = table;
                do {
                    CacheEntry* cur = slots[slot];
                    if (cur == apEntry) {
                        slots[slot] = &BSResource_REntryCache_deadbeef_BGSTerrainChunk;
                        ++tombstoneCount;
                        --entryCount;
                        status = 0;
                        break;
                    }
                    if (!cur) {
                        cap = 1;
                    } else {
                        slot = (slot * 5 + 1) & mask;
                    }
                } while (--cap != 0);
            }
        }
        _mm_mfence();
        AtomicExchange(&writeLock, 0);

        if (status == 0 || status == 3) {
            BGSBtrDB_DBTraits_Destroy(&apEntry->subObj);
            if (apEntry) {
                BSResource_EntryBase_dtor(apEntry);
                MemoryManager_Deallocate(MemoryManager::GetSingleton(), apEntry, false);
            }
            return;
        }
    }

    BSResource_EntryQueue_Push_BGSTerrainChunk(&deferredQueues[(auiStep - 1) & 0x7Fu], apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB

// @f4 0x14010c510  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBttDB {
// Value handed to an interlocked operation; the member is volatile like the game's atomic values.
struct AtomicValue {
    volatile uint32_t value;
    AtomicValue(uint32_t v) : value(v) {}
};

struct AtomicFlags {
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    uint32_t Exchange(uint32_t newValue)
    {
        AtomicValue exchange(newValue);
        return _InterlockedExchange(&value, exchange.value);
    }
};

struct ItemHandle {
    void* object;
};

struct Item {
    uint32_t hash;
    uint32_t unk04;
    uint32_t unk08;
    AtomicFlags state;
    uint64_t unk10;
    uint64_t unk18;
    ItemHandle handle;
};

struct ItemQueue {
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer_address;
extern int MemoryManager_Instance_uiinitFence_address;
extern Item BSResource_REntryCache_deadbeef_BGSDistantTreeBlock;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);
bool BGSBttDB_DBTraits_IsReleasable(Item* item, ItemHandle* handle);
void BGSBttDB_DBTraits_Destroy(ItemHandle* handle);
void BSResource_EntryBase_dtor(Item* item);
void BSResource_EntryQueue_Push_BGSDistantTreeBlock(ItemQueue* queue, Item* item);

struct ItemManager {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    AtomicFlags lock;
    uint32_t unk84;
    Item** entries;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t count;

    // One pending-release queue per frame slot (128 of them, far into the object).
    ItemQueue* GetQueue(uint32_t index)
    {
        return reinterpret_cast<ItemQueue*>(reinterpret_cast<uint8_t*>(this) + 0x22600) + index;
    }

    void BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(Item* item, uint32_t frame);
};

// Releases an item right away when the table lock is free and its state switches from 0x40000000 to 0x70000000:
// the item is removed from the open-addressed table (its slot becomes the tombstone) and freed.
// Otherwise the item goes to the pending queue of the frame slot.
void ItemManager::BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(Item* apEntry, uint32_t auiStep)
{
    if (lock.CompareExchange(0x80000000, 0) == 0) {
        _mm_mfence();
        int result = 2;
        if (BGSBttDB_DBTraits_IsReleasable(apEntry, &apEntry->handle) && apEntry->state.CompareExchange(0x70000000, 0x40000000) == 0x40000000) {
            uint32_t mask = capacity - 1;
            uint32_t index = apEntry->hash & mask;
            uint32_t remaining = capacity;
            result = 3;
            do {
                Item* entry = entries[index];
                if (entry == apEntry) {
                    entries[index] = &BSResource_REntryCache_deadbeef_BGSDistantTreeBlock;
                    ++freeCount;
                    --count;
                    result = 0;
                    break;
                }
                if (entry == 0)
                    remaining = 1;
                else
                    index = (index * 5 + 1) & mask;
            } while (--remaining);
        }
        _mm_mfence();
        lock.Exchange(0);
        if (result == 0 || result == 3) {
            BGSBttDB_DBTraits_Destroy(&apEntry->handle);
            if (apEntry) {
                BSResource_EntryBase_dtor(apEntry);
                if (MemoryManager_Instance_uiinitFence_address != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer_address, apEntry, false);
            }
            return;
        }
    }
    BSResource_EntryQueue_Push_BGSDistantTreeBlock(GetQueue((auiStep - 1) & 0x7f), apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSBttDB

// @f4 0x14010c690  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BSShaderData {
// addr: 0x14010c690
// src: PC_PDB_2019 0x14010c690
// src: public symbol name, PC_PDB_2019 0x14010c690

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BSShaderData(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for materials
struct LocalEntryDB
{
    uint8_t pad00000[0x100700];
    LocalEntryQueue queues[32];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    RHandle(LocalEntryBase* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 31;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BSShaderData(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct LocalCArgs
{
    uint64_t uiData;
    LocalBSFixedString name;
};

// BSResource::StreamerTraits::StreamRequest
struct LocalStreamRequest
{
    uint8_t pad00[0x38];
    LocalEntryBase* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct LocalPtrMultiProdCons
{
    LocalStreamRequest* cells[0x4000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(LocalStreamRequest* apObject) throw();
};

// resource streamer with 8192 request slots
struct Streamer
{
    LocalStreamRequest* pTable[0x4000];
    LocalStreamRequest objects[0x2000];
    LocalPtrMultiProdCons freeList;
    LocalPtrMultiProdCons queue;
    LocalCArgs cargs[0x2000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_BSShaderData(LocalStreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_BSShaderData(LocalStreamRequest* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~LocalCArgs();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BSShaderData

// @f4 0x14010c890  bscore/BSTArray.inl:1040
void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14010c8f0  bscore/BSTArray.inl:1040
void BSTArray_Remove_TESActorBase(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x14010c950  bscore/bstintrusiverbtree.h:204
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* xParent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_LeftRight(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_RightLeft(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}

// @f4 0x14010caf0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll {
extern char MemoryManager_Instance_cbuffer_address;      // the memory manager
extern int MemoryManager_Instance_uiinitFence_address;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void Free(void* p)
{
    if (MemoryManager_Instance_uiinitFence_address != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer_address, p, false);
}

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > ModList;

void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(ModList* apNode);   // ~BSSimpleList

// src: PC_PDB_2019 0x14010caf0 (BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::RemoveAll)
void BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(ModList* apList, void (*apDeallocateFn)(ModList*, void*), void* apArg)
{
    while (apList->m_pkNext) {
        ModList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn) {
            apDeallocateFn(apList->m_pkNext, apArg);
        } else {
            ModList* pNode = apList->m_pkNext;
            if (pNode) {
                BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(pNode);
                Free(pNode);
            }
        }
        apList->m_pkNext = pNext;
    }
    ImageSpaceModifierInstance* p = apList->m_item.m_pObject;
    if (p) {
        apList->m_item.m_pObject = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
}
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll

// @f4 0x14010cbc0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESActorBase {
class TESActorBase;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14010cbc0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> > BSTArray<BSTTuple<TESActorBase*, uint16_t>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESActorBase*, uint16_t> >);
}   // namespace ns_BSTArray_RemoveAt_TESActorBase

// @f4 0x14010cc60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_CellAttachDetachEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_RemoveFast_CellAttachDetachEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkCellAttachDetachEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CellAttachDetachEvent

// @f4 0x14010ccc0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_LoadingStatusChanged(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_RemoveFast_LoadingStatusChanged(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LoadingStatusChanged

// @f4 0x14010cd20  bscore/BSTArray.inl:1146
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_RemoveFast {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectCELLPtrArray::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(TESObjectCELL*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14010cd80  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_TESActorBase_ushort_BSTArrayIterator {
class TESActorBase;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESActorBase*, unsigned short> ActorEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorEntry, BSTArrayHeapAllocator> ActorEntryArray;
typedef BSTArrayIterator<ActorEntry> ActorEntryIterator;

template<>
// src: PC_PDB_2019 0x14010cd80
ActorEntryIterator ActorEntryArray::RemoveFast(ActorEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorEntry));
    --size;
    return ActorEntryIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_TESActorBase_ushort_BSTArrayIterator

// @f4 0x14010ce10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTTuple_TESActorBase_ushort_uint {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESActorBase(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESActorBaseUshortArray::BSTArray_RemoveFast_TESActorBase(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_TESActorBase_ushort_uint

// @f4 0x14010ced0  bsresource/bsresourcestreamer.h:540
namespace ns_BSResource_Streamer_RescheduleEntry_BSShaderData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_BSShaderData(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_BSShaderData(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_BSShaderData(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_BSShaderData(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(void* queue);
void __fastcall BSResource_Streamer_TableInsert_BSShaderData(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_BSShaderData(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0xa0000];
    uint8_t kQueue[0x60400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010ced0
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t aNew) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pdead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_BSShaderData(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > aNew) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_BSShaderData(pReq);
                }
                BSTIntrusiveRBTree_Remove_BSShaderData(pReq);
                pReq->uiKey = (static_cast<uint64_t>(aNew) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_BSShaderData(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(aNew) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_BSShaderData(this, pQReq);
                    BSResource_Streamer_TableInsert_BSShaderData(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pdead;
                pdead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_BSShaderData(this, pdead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_BSShaderData

// @f4 0x14010d0b0  bsresource/bsresourcestreamer.h:540
namespace ns_BSResource_Streamer_RescheduleEntry_NiTexture {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_NiTexture(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_NiTexture(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_NiTexture(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_NiTexture(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(void* queue);
void __fastcall BSResource_Streamer_TableInsert_NiTexture(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_NiTexture(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010d0b0
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t aNew) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pdead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_NiTexture(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > aNew) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_NiTexture(pReq);
                }
                BSTIntrusiveRBTree_Remove_NiTexture(pReq);
                pReq->uiKey = (static_cast<uint64_t>(aNew) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_NiTexture(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(aNew) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_NiTexture(this, pQReq);
                    BSResource_Streamer_TableInsert_NiTexture(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pdead;
                pdead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_NiTexture(this, pdead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_NiTexture

// @f4 0x14010d2d0  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BSShaderData {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSShaderData;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BSShaderData(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x100488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BSShaderData(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BSShaderData(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BSShaderData(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BSShaderData

// @f4 0x14010d530  game/savegame/BGSSaveLoadGame.h:188
// The per-thread flags at .tls offset 0x8bc.  src: reasoned name
extern "C" __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;

// Sets or clears bit 3 and reports the previous state.
// src: reasoned name
bool BGSSaveLoadGame_SetLoadingSaveData(void* self, unsigned char abValue)
{
    unsigned int flags = BGSSaveLoadGame_iThreadSpecificFlags;
    bool wasSet = ((flags >> 3) & 1) != 0;

    if (abValue)
        BGSSaveLoadGame_iThreadSpecificFlags = flags | 8;
    else
        BGSSaveLoadGame_iThreadSpecificFlags = flags & 0xfffffff7;

    return wasSet;
}

// @f4 0x14010d570  bshavok/bhkWorld.h:478
extern float bhkWorld_fMaxPickTime;

void bhkWorld_SetMaxPickTimeNormal(float value)
{
    bhkWorld_fMaxPickTime = value;
}

// @f4 0x14010d580  bshavok/bhkWorld.h:483
extern float bhkWorld_fMaxPickTimeVATS;

void bhkWorld_SetMaxPickTimeVATS(float value)
{
    bhkWorld_fMaxPickTimeVATS = value;
}

// @f4 0x14010d590  bshavok/bhkCharacterController.h:893

extern float bhkCharacterController_fMinHurtfulMass;

void bhkCharacterController::SetMinHurtfulMass(float value)
{
    bhkCharacterController_fMinHurtfulMass = value;
}


// @f4 0x14010d5a0  bshavok/bhkCharacterController.h:878
extern float bhkCharacterController_fMoveLimitMass;

void bhkCharacterController_SetMoveLimitMass(float value)
{
    bhkCharacterController_fMoveLimitMass = value;
}

// @f4 0x14010d5b0  bshavok/bhkCharacterController.inl:46
extern float bhkCharacterController_fMultipleStepSpeedSquared;

void bhkCharacterController_SetMultipleStepSpeed(float value)
{
    bhkCharacterController_fMultipleStepSpeedSquared = value;
}

// @f4 0x14010d5c0  game/interface/menus/MainMenu.h:73
extern "C" char MainMenu_bNewGameSelected;

// src: reasoned - stores a byte into a global
void MainMenu_SetNewGameSelected(char value)
{
    MainMenu_bNewGameSelected = value;
}

// @f4 0x14010d5d0  shared/fileio/TES.h:1131
namespace ns_TES_ParticleObjectCache_SetNext {
struct ParticleObjectCache {
    void* spModel;   // 0x00
    void* pspClones;   // 0x08
    void* pNext;   // 0x10
    void SetNext(void* value);
};

void ParticleObjectCache::SetNext(void* apNext)
{
    pNext = apNext;
}
}   // namespace ns_TES_ParticleObjectCache_SetNext

// @f4 0x14010d5e0  shared/tesforms/world/TESObjectCELL.h:1328
// TESObjectCELL_SetNodeCulled: 27 bytes. Sets or clears one bit of a global bit field.

extern "C" unsigned int TESObjectCELL_iNodeCullFlags;

void TESObjectCELL_SetNodeCulled(unsigned int bit, bool value)
{
    unsigned int mask = 1u << bit;
    if (value)
        TESObjectCELL_iNodeCullFlags |= mask;
    else
        TESObjectCELL_iNodeCullFlags &= ~mask;
}

// @f4 0x14010d600  bscore/bstintrusiverbtree.h:30
namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSShaderData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSShaderData(UnkObject* apParent, void* apChild) {
    apParent->unk18 = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_BSShaderData

// @f4 0x14010d610  bscore/bstintrusiverbtree.h:38
namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSShaderData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSShaderData(UnkObject* apParent, void* apChild) {
    apParent->unk10 = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_BSShaderData

// @f4 0x14010d620  bsresource/bsresourcestreamer.h:137
// An object with a 64-bit word at +0x28 whose lowest bit is kept apart from the rest.
struct TaggedWord
{
	void* unk00;              // 00
	void* unk08;              // 08
	void* unk10;              // 10
	void* unk18;              // 18
	void* unk20;              // 20
	unsigned __int64 m_word;  // 28

	void BSResource_StreamerTraits_RBTNodeAccess_SetParent_BSShaderData(unsigned __int64 a_value);
};

// Keeps bit 0 of the word and merges a_value into it.
void TaggedWord::BSResource_StreamerTraits_RBTNodeAccess_SetParent_BSShaderData(unsigned __int64 a_value)
{
	m_word &= 1;
	m_word |= a_value;
}

// @f4 0x14010d630  bsresource/bsresourcestreamer.h:55
extern "C" void BSResource_StreamerTraits_StreamRequest_SetPriority_BSShaderData(uint64_t* rcx, uint32_t edx)
{
    uint64_t* target = rcx;
    uint32_t low = edx;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}

// @f4 0x14010d650  bsresource/bsresourcestreamer.h:55
namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_NiPointer {
extern "C" void BSResource_StreamerTraits_StreamRequest_SetPriority_NiPointer(uint64_t* rcx, uint32_t aPriority)
{
    uint64_t* target = rcx;
    uint32_t low = aPriority;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_NiPointer

// @f4 0x14010d670  bshavok/bhkWorld.h:432
extern void* bhkWorld_pRecFunctionA[]; // a global table of pointers

// Reasoned: sets entry i of the global table.
void bhkWorld_SetRecFunction(int32_t index, void* value)
{
    bhkWorld_pRecFunctionA[index] = value;
}

// @f4 0x14010d680  bsresource/bsresourcestreamer.h:133
extern "C" void BSResource_StreamerTraits_RBTNodeAccess_SetRed_BSShaderData(void* rcx, uint8_t r8)
{
    uint64_t* target = (uint64_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target &= 0xfffffffffffffffe;
    }
    else
    {
        *target |= 1;
    }
}

// @f4 0x14010d690  bsresource/bsresourcestreamer.h:149
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSShaderData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSShaderData(UnkObject* apReq, void* apChild) {
    apReq->unk18 = apChild;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_BSShaderData

// @f4 0x14010d6a0  bsresource/bsresourcestreamer.h:153
struct SlotTarget {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* value;   // 0x20
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_BSShaderData(SlotTarget* self, void* value)
{
    self->value = value;
}

// @f4 0x14010d6b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESActorBaseUshortArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_TESActorBase

// @f4 0x14010d770  game/savegame/BGSSaveLoadGame.h:179


extern "C" __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

bool BGSSaveLoadGame::SetThreadAllowChanges(bool enable)
{
    uint8_t v = (uint8_t)BGSSaveLoadGame_iThreadSpecificFlags;
    bool wasClear = (v & 1) == 0;
    if (!enable)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1u;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    return wasClear;
}


// @f4 0x14010d7b0  bshavok/bhkNPCollisionObject.h:78
extern void* bhkNPCollisionObjectBase_pTransChangeFunc;

void bhkNPCollisionObjectBase_SetTransChangeCallback(void* rcx)
{
    bhkNPCollisionObjectBase_pTransChangeFunc = rcx;
}

// @f4 0x14010d7c0  bsmain/IOManager.h:108
// mov byte ptr [rip -> BSTaskThread_sDoUpdateSleep], cl. // src: reasoned name

extern "C" { extern unsigned char BSTaskThread_sDoUpdateSleep; }

void BSTaskThread_SetUpdateSleepEnabled(char v)
{
    BSTaskThread_sDoUpdateSleep = v;
}

// @f4 0x14010d7d0  bsmain/BSRangeNode.h:67
extern void* BSRangeNode_pVisibilityChangedCB;

void BSRangeNode_SetVisibilityChangedCB(void* rcx)
{
    BSRangeNode_pVisibilityChangedCB = rcx;
}

// @f4 0x14010d7e0  gamebryo/corelibs/nimain/NiAVObject.h:228
namespace ns_NiAVObject_SetWorldBoundChange {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask40000000(uint64_t* fields, bool abBit) {
    if (abBit) {
        fields[33] |= 0x40000000;
    } else {
        fields[33] &= ~0x40000000;
    }
}
}   // namespace ns_NiAVObject_SetWorldBoundChange

// @f4 0x14010d800  bsmain/BSPortalGraph.h:157
struct Obj {
    char m_pad[0x140];
    int m_value;
};

void BSPortalGraphEntry_SetWorldID(Obj* self, int v) { self->m_value = v; }

// @f4 0x14010d810  bscore/BSPerformanceTimer.h:131
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Start()
{
}

// @f4 0x14010d820  bscore/BSPerformanceTimer.h:132
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Stop()
{
}

// @f4 0x14010d830  bscore/bstlocklessqueue.h:215
// Does nothing (an empty override or callback).
void BSTLocklessQueue_PtrMultiProdCons_Sync_BSShaderData()
{
}

// @f4 0x14010d840  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_BSShaderData {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x4000];

    HashEntry* BSResource_Streamer_TableFind_BSShaderData(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind_BSShaderData(uint64_t apEntry) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x1004a0);
    uint32_t idx = static_cast<uint32_t>((apEntry >> 4) & 0x3fff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x4000; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x100498)) {
            if (entry->key == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3fff;
    }
    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BSShaderData

// @f4 0x14010d8c0  bsresource/bsresourcestreamer.h:191
namespace ns_BSResource_Streamer_TableInsert_BSShaderData {
struct Entry {
    char pad00[0x30];
    Entry** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x4000 entries (probe: index * 5 + 1).
struct EntryTable {
    Entry* slots[0x4000];   // 00000
    char pad20000[0xe0498];
    Entry* removed;        // 100498 (tombstone)
    uint32_t count;                 // 1004A0

    void BSResource_Streamer_TableInsert_BSShaderData(Entry* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable::BSResource_Streamer_TableInsert_BSShaderData(Entry* apReq)
{
    uint32_t index = static_cast<uint32_t>((apReq->key >> 4) & 0x3fff);
    uint32_t found = 0x4000;
    uint32_t tries = 0x4000;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x3fff;
        --tries;
    } while (found == 0x4000);
    Entry** slot = &slots[found];
    apReq->slot = slot;
    *slot = apReq;
    ++count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BSShaderData

// @f4 0x14010d930  bsresource/bsresourcestreamer.h:211
// BSResource_Streamer_TableRemove_BSShaderData: detaches a_item from its pool slot: points the slot at the pool's current free
// list, clears the item's slot link and lowers the pool's in-use count.

struct PoolSlot
{
    void* next;
};

struct PooledItem
{
    unsigned char pad00[0x30];
    PoolSlot* slot;
};

struct ItemPool
{
    void BSResource_Streamer_TableRemove_BSShaderData(PooledItem* a_item);

    unsigned char pad000000[0x100498];
    void* freeList;
    int inUse;
};

void ItemPool::BSResource_Streamer_TableRemove_BSShaderData(PooledItem* a_item)
{
    PoolSlot* slot = a_item->slot;
    slot->next = freeList;
    a_item->slot = 0;
    --inUse;
}

// @f4 0x14010d950  bsmain/Setting.h:179
namespace ns_Setting_UIntR {
struct Setting {
    uint64_t unk00;
    uint8_t uValue_b;
    void* UIntR();
};

void* Setting::UIntR() {
    return &uValue_b;
}
}   // namespace ns_Setting_UIntR

// @f4 0x14010d9d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_CellAttachDetachEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_CellAttachDetachEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_CellAttachDetachEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_UnregisterSink

// @f4 0x14010db70  bscore/bstevent.h:166
namespace ns_BSTEventSource_LoadingStatusChanged_Event_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_LoadingStatusChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_LoadingStatusChanged(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_UnregisterSink

// @f4 0x14010dd10  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_BSShaderData {
struct Object;

struct Object
{
	char pad00[0x100490];
	unsigned __int64 u100490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate_BSShaderData(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BSShaderData(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest_BSShaderData(Object* apThis, unsigned __int64 apReq)
{
	if (apReq == apThis->u100490)
	{
	unsigned __int64 bSShaderData = BSTIntrusiveRBTree_Iterate_BSShaderData(apReq);
	apThis->u100490 = bSShaderData;
	}
	BSTIntrusiveRBTree_Remove_BSShaderData(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BSShaderData

// @f4 0x1429a7be0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES

// @f4 0x1429a7c10  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TES(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a7c20  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TES {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TES

// @f4 0x1429a7c70  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES);
}

// @f4 0x1429a7c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES

// @f4 0x1429a7c90  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES);
}

// @f4 0x1429a7ca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES

// @f4 0x1429a7cb0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES);
}

// @f4 0x1429a7cc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES

// @f4 0x1429a7cd0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES);
}

// @f4 0x1429a7ce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES

// @f4 0x1429a7cf0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES);
}

// @f4 0x1429a7d00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES

// @f4 0x1429a7d10  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES);
}

// @f4 0x1429a7d20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES

// @f4 0x1429a7d30  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES);
}

// @f4 0x1429a7d40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES

// @f4 0x1429a7d50  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES);
}

// @f4 0x1429a7d60  shared/fileio/TES.cpp:299
namespace ns_init_TES_bSelectivePurgeUnusedOnFastTravel {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TES_bSelectivePurgeUnusedOnFastTravel;   // INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TES_bSelectivePurgeUnusedOnFastTravel();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the key of the setting at TES_bSelectivePurgeUnusedOnFastTravel)
void InitINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TES_bSelectivePurgeUnusedOnFastTravel);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TES_bSelectivePurgeUnusedOnFastTravel);
}
}   // namespace ns_init_TES_bSelectivePurgeUnusedOnFastTravel

// @f4 0x1429a7dc0  bscore/bscoremath.h:47
extern float DEG_1_TES;
extern float DEG_15_TES;

// Derives one global setting from another at startup.
void init_DEG_15_TES()
{
    DEG_15_TES = DEG_1_TES * 15.0f;
}

// @f4 0x1429a7de0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TES {
extern float DEG_TO_RAD_TES;
extern float DEG_1_TES;

void init_DEG_1_TES()
{
    DEG_1_TES = DEG_TO_RAD_TES;
}
}   // namespace ns_init_DEG_1_TES

// @f4 0x1429a7e00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TES[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TES()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TES, 0);
}

// @f4 0x1429a7e10  shared/fileio/TES.cpp:8170
namespace ns_init_LoadedQueuedRefArray {
extern unsigned char LoadedQueuedRefArray[];
extern unsigned char LoadedQueuedRefArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadedQueuedRefArray();

void init_LoadedQueuedRefArray()
{
    BSTArrayHeapAllocator_ctor(LoadedQueuedRefArray);
    BSTArrayBase_ctor(LoadedQueuedRefArray_iSize);
    atexit_atonexit(atexit_LoadedQueuedRefArray);
}
}   // namespace ns_init_LoadedQueuedRefArray

// @f4 0x1429a7e40  shared/fileio/TES.cpp:552
extern unsigned char PreloadedExtCellA[];
extern unsigned char PreloadedExtCellA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PreloadedExtCellA();

void init_PreloadedExtCellA()
{
    BSTArrayHeapAllocator_ctor(PreloadedExtCellA);
    BSTArrayBase_ctor(PreloadedExtCellA_iSize);
    atexit_atonexit(atexit_PreloadedExtCellA);
}

// @f4 0x1429a7e70  shared/fileio/TES.cpp:551
namespace ns_init_TransitionCellA {
extern unsigned char TransitionCellA[];
extern unsigned char TransitionCellA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TransitionCellA();

void init_TransitionCellA()
{
    BSTArrayHeapAllocator_ctor(TransitionCellA);
    BSTArrayBase_ctor(TransitionCellA_iSize);
    atexit_atonexit(atexit_TransitionCellA);
}
}   // namespace ns_init_TransitionCellA

// @f4 0x1429a83e0  shared/fileio/TES.cpp:275
namespace ns_init_fAlphReduce {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fAlphReduce;
void DestroyINISetting_fAlphaReduce_Weather();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fAlphaReduce:Weather"
void InitINISetting_fAlphaReduce_Weather()
{
    INISettingCollection::Register(&fAlphReduce, 1.0f);
    atexit_atonexit(DestroyINISetting_fAlphaReduce_Weather);
}
}   // namespace ns_init_fAlphReduce

// @f4 0x1429a8450  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TES;
extern float fBS2HkScaleSC_TES;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TES()
{
    fBS2HkScaleSC_TES = 1.0f / fHk2BSScaleSC_TES;
}

// @f4 0x1429a8860  shared/fileio/TES.cpp:303
namespace ns_init_fGetMaterialPickHeightOffset {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fGetMaterialPickHeightOffset;
void SettingDestructor_fGetMaterialPickHeightOffset();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fGetMaterialPickHeightOffset"
void InitGameSetting_fGetMaterialPickHeightOffset()
{
    GameSettingCollection::Register(&fGetMaterialPickHeightOffset, 64.0f);
    atexit_atonexit(SettingDestructor_fGetMaterialPickHeightOffset);
}
}   // namespace ns_init_fGetMaterialPickHeightOffset

// @f4 0x1429a8b00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TES {
extern float DEG_15_TES;
extern float fMaxAngleToConsiderForwardC_TES;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TES()
{
    fMaxAngleToConsiderForwardC_TES = DEG_15_TES;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TES

// @f4 0x1429a8b20  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_TES;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TES;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TES()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TES = DEG_15_TES;
}

// @f4 0x1429a8d70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TES {
extern float DEG_1_TES;
extern float fSmallAngleS_TES;

void init_Movement_Constants_fSmallAngleS_TES()
{
    fSmallAngleS_TES = DEG_1_TES;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TES

// @f4 0x1429a8d90  bspathfinding/MovementDefines.h:208
extern float DEG_1_TES;
extern float fSmallAngleSpeedS_TES;

void init_Movement_Constants_fSmallAngleSpeedS_TES()
{
    fSmallAngleSpeedS_TES = DEG_1_TES;
}

// @f4 0x1429a8e10  shared/fileio/TES.cpp:250
namespace ns_init_iExteriorBufferSize {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void Add(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern int iExteriorBufferSize_uValue_str;
extern int uGridsToLoad_uValue_str;
extern unsigned char iExteriorBufferSize[];
void SettingT_INISettingCollection_InitCollection();
void atexit_atonexit(void (*)());
void atexit_iExteriorBufferSize();

void init_iExteriorBufferSize()
{
    iExteriorBufferSize_uValue_str = ((uGridsToLoad_uValue_str + 4) * uGridsToLoad_uValue_str) + 2;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(iExteriorBufferSize);
    etMemContextS = value;
    atexit_atonexit(atexit_iExteriorBufferSize);
}
}   // namespace ns_init_iExteriorBufferSize

// @f4 0x1429a9850  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TES {
extern "C" float fBS2HkScaleSC_TES;
extern "C" float vBS2HkScaleSC_TES;
extern "C" float vBS2HkScaleSC_m128_f32_1_TES;
extern "C" float vBS2HkScaleSC_m128_f32_2_TES;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TES()
{
    float v = fBS2HkScaleSC_TES;
    vBS2HkScaleSC_TES = v;
    vBS2HkScaleSC_m128_f32_1_TES = v;
    vBS2HkScaleSC_m128_f32_2_TES = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TES

// @f4 0x1429a9880  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_TES;
extern "C" float vHk2BSScaleSC_TES;
extern "C" float vHk2BSScaleSC_m128_f32_1_TES;
extern "C" float vHk2BSScaleSC_m128_f32_2_TES;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TES()
{
    float v = fHk2BSScaleSC_TES;
    vHk2BSScaleSC_TES = v;
    vHk2BSScaleSC_m128_f32_1_TES = v;
    vHk2BSScaleSC_m128_f32_2_TES = v;
}

// @f4 0x142b554c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES {

// One slot of the handle table: the referenced object and its handle bits.
struct HandleSlot
{
    HandleRefObject* object;
    uint64_t handleBits;  // 0x08
};

// One past the last slot of the 0x200000-entry handle table.
extern HandleSlot BSTSingletonSDMBase_pinstanceS_Pathing[];

// Exit-time teardown of the handle table: releases every slot from the last to the first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES()
{
    int remaining = 0x1fffff;
    HandleSlot* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; remaining >= 0; --remaining)
    {
        --slot;
        HandleRefObject* object = slot->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TES

// @f4 0x142b55520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TES

// @f4 0x142b55530
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_TES()
{
}

// @f4 0x142b55540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_TES

// @f4 0x142b55550
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_TES()
{
}

// @f4 0x142b55560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TES

// @f4 0x142b55570
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TES()
{
}

// @f4 0x142b55580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TES

// @f4 0x142b55590
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TES()
{
}

// @f4 0x142b555a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TES

// @f4 0x142b555b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TES()
{
}

// @f4 0x142b555c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_TES

// @f4 0x142b555d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TES()
{
}

// @f4 0x142b555e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TES

// @f4 0x142b555f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TES()
{
}

// @f4 0x142b55600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TES

// @f4 0x142b55610
namespace ns_atexit_TES_bSelectivePurgeUnusedOnFastTravel {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".
extern SettingT<INISettingCollection> TES_bSelectivePurgeUnusedOnFastTravel;

// Exit-time destructor of the INI setting "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad".  src: STRING "bSelectivePurgeUnusedOnFastTravel:BackgroundLoad" (the setting's key)
void DestroyINISetting_bSelectivePurgeUnusedOnFastTravel_BackgroundLoad()
{
    TES_bSelectivePurgeUnusedOnFastTravel.~SettingT();
}
}   // namespace ns_atexit_TES_bSelectivePurgeUnusedOnFastTravel

// @f4 0x142b55650
namespace ns_atexit_LoadedQueuedRefArray {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray LoadedQueuedRefArray;
void BSTArray_DestructItems_BGSProcedureStayAway(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0930 at exit: its elements, its block, then the base and the allocator.
void atexit_LoadedQueuedRefArray()
{
    if (LoadedQueuedRefArray.allocator.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&LoadedQueuedRefArray.allocator, 0, LoadedQueuedRefArray.base.size);
        LoadedQueuedRefArray.allocator.Deallocate();
        LoadedQueuedRefArray.base.size = 0;
    }
    BSTArrayBase_dtor(&LoadedQueuedRefArray.base);
    BSTArrayHeapAllocator_dtor(&LoadedQueuedRefArray.allocator);
}
}   // namespace ns_atexit_LoadedQueuedRefArray

// @f4 0x142b556b0
namespace ns_atexit_PreloadedExtCellA {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray PreloadedExtCellA;
void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d0908 at exit: its elements, its block, then the base and the allocator.
void atexit_PreloadedExtCellA()
{
    if (PreloadedExtCellA.allocator.data) {
        BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems(&PreloadedExtCellA.allocator, 0, PreloadedExtCellA.base.size);
        PreloadedExtCellA.allocator.Deallocate();
        PreloadedExtCellA.base.size = 0;
    }
    BSTArrayBase_dtor(&PreloadedExtCellA.base);
    BSTArrayHeapAllocator_dtor(&PreloadedExtCellA.allocator);
}
}   // namespace ns_atexit_PreloadedExtCellA

// @f4 0x142b55710
namespace ns_atexit_TransitionCellA {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray TransitionCellA;
void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d08f0 at exit: its elements, its block, then the base and the allocator.
void atexit_TransitionCellA()
{
    if (TransitionCellA.allocator.data) {
        BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems(&TransitionCellA.allocator, 0, TransitionCellA.base.size);
        TransitionCellA.allocator.Deallocate();
        TransitionCellA.base.size = 0;
    }
    BSTArrayBase_dtor(&TransitionCellA.base);
    BSTArrayHeapAllocator_dtor(&TransitionCellA.allocator);
}
}   // namespace ns_atexit_TransitionCellA

// @f4 0x142b55af0
namespace ns_atexit_fAlphReduce {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fAlphaReduce:Weather".
extern SettingT<INISettingCollection> fAlphReduce;

// Exit-time destructor of the INI setting "fAlphaReduce:Weather".  src: STRING "fAlphaReduce:Weather" (the setting's key)
void DestroyINISetting_fAlphaReduce_Weather()
{
    fAlphReduce.~SettingT();
}
}   // namespace ns_atexit_fAlphReduce

// @f4 0x142b55d70
namespace ns_atexit_fGetMaterialPickHeightOffset {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct LoggerStub
{
    virtual void v0();
    virtual void Add();
    virtual void AddSetting(void *setting);
};
extern "C" LoggerStub *SettingT_GameSettingCollection_pCollection;

// src: STRING "fGetMaterialPickHeightOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fGetMaterialPickHeightOffset;

void SettingDestructor_fGetMaterialPickHeightOffset()
{
    fGetMaterialPickHeightOffset = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->AddSetting(&fGetMaterialPickHeightOffset);

    Setting_dtor(&fGetMaterialPickHeightOffset);
}
}   // namespace ns_atexit_fGetMaterialPickHeightOffset

// @f4 0x142b56070
namespace ns_atexit_iExteriorBufferSize {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uExterior Cell Buffer:General".
extern SettingT<INISettingCollection> iExteriorBufferSize;

// Exit-time destructor of the INI setting "uExterior Cell Buffer:General".  src: STRING "uExterior Cell Buffer:General" (the setting's key)
void DestroyINISetting_uExterior_Cell_Buffer_General()
{
    iExteriorBufferSize.~SettingT();
}
}   // namespace ns_atexit_iExteriorBufferSize

// @f4 0x142b56170
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_instance_CellAttachDetachEventSource;
void BSTEventSource_CellAttachDetachEvent_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_CellAttachDetachEventSource() { BSTEventSource_CellAttachDetachEvent_dtor(&BSTSingletonImplicit_instance_CellAttachDetachEventSource); }

// @f4 0x142b566c0
namespace ns_atexit_LoadingStatusChanged_QEventSource_src {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LoadingStatusChanged(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray src_pPendingUnregistersA_pBuffer_TES;
extern ElementArray src_pPendingRegistersA_pBuffer_TES;
extern ElementArray src_pSinksA_pBuffer_TES;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LoadingStatusChanged(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void atexit_LoadingStatusChanged_QEventSource_src() {
    DestroyArray(&src_pPendingUnregistersA_pBuffer_TES);
    DestroyArray(&src_pPendingRegistersA_pBuffer_TES);
    DestroyArray(&src_pSinksA_pBuffer_TES);
}
}   // namespace ns_atexit_LoadingStatusChanged_QEventSource_src
