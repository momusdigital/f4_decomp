// Functions of game/interface/hud/HUDFatigueWarning in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <atomic>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/RegisteredObject.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a34b80  game/interface/hud/HUDFatigueWarning.cpp:45
namespace ns_HUDFatigueWarning_UpdateDisplayObject {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);
extern "C" void HUDComponentBase_EnableWidgetDisplayMS(void* self, uint32_t time);
extern "C" uint32_t uFatigueWarningDisplayDurationMS_uValue_str;

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the lock for the length of the enclosing scope.  src: reasoned name
struct ScopedLock {
    explicit ScopedLock(BSSpinLock* lock) : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw() { if (m_pLock) Unlock(m_pLock); }
    BSSpinLock* m_pLock;
};

// The three state bytes: the value, the enable flag and the pending change.
// src: reasoned name
struct FlagSet {
    uint8_t m_bValue;    // 0x00
    uint8_t m_bEnabled;  // 0x01
    uint8_t m_bPending;  // 0x02
    uint8_t m_pad;       // 0x03
};

// The animation state block the flags and the lock live in.  src: reasoned name
struct HUDFatigueWarning {
    uint8_t m_pad000[0x260];
    FlagSet ShowFatigueWarning_EventDataStruct;        // 0x260
    BSSpinLock m_lock;      // 0x264
};

// Applies the pending state change under the lock and restarts the timer.
// src: reasoned name
void HUDFatigueWarning_UpdateDisplayObject(HUDFatigueWarning* self)
{
    uint8_t saved[3];
    {
        ScopedLock guard(&self->m_lock);
        // The flag block is also written and read as plain bytes.
        uint8_t* flags = (uint8_t*)&self->ShowFatigueWarning_EventDataStruct;
        if (self->ShowFatigueWarning_EventDataStruct.m_bEnabled)
            saved[0] = self->ShowFatigueWarning_EventDataStruct.m_bValue;
        saved[2] = flags[2];
        flags[2] = 0;
        if (self->ShowFatigueWarning_EventDataStruct.m_bEnabled)
            self->ShowFatigueWarning_EventDataStruct.m_bEnabled = 0;
    }

    if (saved[2] != 0 && saved[0] != 0)
        HUDComponentBase_EnableWidgetDisplayMS(self, uFatigueWarningDisplayDurationMS_uValue_str);

    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace ns_HUDFatigueWarning_UpdateDisplayObject

// @f4 0x140a34c30  game/interface/hud/HUDFatigueWarning.cpp:62
namespace ns_HUDFatigueWarning_CanBeVisible {
// Holds a spin lock for the lifetime of a scope.
struct BSAutoLock {
    BSAutoLock(BSSpinLock& arLock) : pLock(&arLock) { arLock.Lock(); }
    ~BSAutoLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

    BSSpinLock* pLock;
};

class HUDComponentBase {
public:
    virtual bool CanBeVisible() const;

    bool Impl_IsVisible();
};

class HUDFatigueWarning : public HUDComponentBase {
private:
    virtual bool CanBeVisible() const;
    __forceinline bool IsWarningShown() const {
        BSAutoLock lock(kLock);
        bool bShown = false;
        if (bWarningActive) {
            bShown = eWarningState == 1;
        }
        return bShown;
    }

    uint8_t ucPad08[0x270];
    uint8_t eWarningState;      // +0x278
    bool bWarningActive;        // +0x279
    mutable BSSpinLock kLock;   // +0x27c
};

// src: PC_PDB_2019 0x140a34c30
bool HUDFatigueWarning::CanBeVisible() const {
    return const_cast<HUDFatigueWarning*>(this)->Impl_IsVisible() && !IsWarningShown();
}
}   // namespace ns_HUDFatigueWarning_CanBeVisible

// @f4 0x140a34cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFatigueWarning_lambda_d7100306_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFatigueWarning_lambda_d7100306_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFatigueWarning_lambda_d7100306_operator_call

// @f4 0x140a34d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFatigueWarning_lambda_b72ab3b8_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFatigueWarning_lambda_b72ab3b8_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFatigueWarning_lambda_b72ab3b8_operator_call

// @f4 0x140a34de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFatigueWarning_lambda_fd22ce1c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFatigueWarning_lambda_fd22ce1c_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDFatigueWarning_lambda_fd22ce1c_operator_call

// @f4 0x140a34e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFatigueWarning_lambda_fd22ce1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFatigueWarning_lambda_fd22ce1c_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDFatigueWarning_lambda_fd22ce1c_helper_func_cdecl

// @f4 0x140a34eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFatigueWarning_lambda_410b7ab8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDFatigueWarning_lambda_410b7ab8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFatigueWarning_lambda_410b7ab8_operator_call

// @f4 0x140a34ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFatigueWarning_lambda_410b7ab8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDFatigueWarning_lambda_410b7ab8_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFatigueWarning_lambda_410b7ab8_helper_func_cdecl

// @f4 0x140a34f80  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor

// @f4 0x140a34fd0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35020  bscore/bstarrayalg.h:197
namespace ns_Find_DisplayFatigueWarningEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DisplayFatigueWarningEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DisplayFatigueWarningEvent_ArrayEqualFunctor

// @f4 0x140a35070  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DisplayFatigueWarningEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_DisplayFatigueWarningEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a350c0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a350f0  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_DisplayFatigueWarningEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent, argument);
    }
}

// @f4 0x140a35120  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35150  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_DisplayFatigueWarningEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_DisplayFatigueWarningEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_DisplayFatigueWarningEvent

// @f4 0x140a35180  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_DisplayFatigueWarningEvent_ArrayEqualFunctor

// @f4 0x140a351e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35240  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DisplayFatigueWarningEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_DisplayFatigueWarningEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_DisplayFatigueWarningEvent_ArrayEqualFunctor

// @f4 0x140a352a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DisplayFatigueWarningEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_DisplayFatigueWarningEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a35300  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_DisplayFatigueWarningEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a353c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_DisplayFatigueWarningEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_DisplayFatigueWarningEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a353e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_DisplayFatigueWarningEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_DisplayFatigueWarningEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a35430  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_ctor {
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
struct LockedLists140A35430 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A35430();
};

// Starts unlocked with empty lists.
LockedLists140A35430::LockedLists140A35430() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_ctor

// @f4 0x140a354a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_DisplayFatigueWarningEvent_ctor {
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
struct LockedLists140A354A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A354A0();
};

// Starts unlocked with empty lists.
LockedLists140A354A0::LockedLists140A354A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DisplayFatigueWarningEvent_ctor

// @f4 0x140a355f0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_ctor {
// Value event DisplayFatigueWarningEvent.  src: RTTI
class DisplayFatigueWarningEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(void* buffer, void* manager);
void BSTEventSource_DisplayFatigueWarningEvent_RegisterSink(void* source, BSTEventSink<DisplayFatigueWarningEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(void* source, BSTValueRequestEvent<DisplayFatigueWarningEvent>* event);

template <>
BSTValueEventSink<DisplayFatigueWarningEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DisplayFatigueWarningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = holder;
    }
    BSTEventSource_DisplayFatigueWarningEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<DisplayFatigueWarningEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_DisplayFatigueWarningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DisplayFatigueWarningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_ctor

// @f4 0x140a35840  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35880  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_DisplayFatigueWarningEvent {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_DisplayFatigueWarningEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::BSTArray_dtor_BSTEventSink_DisplayFatigueWarningEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a358f0
namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor {
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* storage);

struct Array
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    void Release()
    {
        if (storage.data)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArraySet
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array tertiary;

    void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor();
};

void ArraySet::BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor()
{
    tertiary.Release();
    secondary.Release();
    primary.Release();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor

// @f4 0x140a35990
namespace ns_BSTEventSource_DisplayFatigueWarningEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_DisplayFatigueWarningEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_DisplayFatigueWarningEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_DisplayFatigueWarningEvent_dtor

// @f4 0x140a35a90  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_dtor {
// BSTValueEventSink<DisplayFatigueWarningEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_DisplayFatigueWarningEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<DisplayFatigueWarningEvent> and of its base BSTEventSink<DisplayFatigueWarningEvent> (src: RTTI)
extern const void* const BSTValueEventSink_DisplayFatigueWarningEvent_vftable[];
extern const void* const BSTEventSink_DisplayFatigueWarningEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
// BSTEventSource<DisplayFatigueWarningEvent>::UnregisterSink
void BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<DisplayFatigueWarningEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_DisplayFatigueWarningEvent(BSTValueEventSink_DisplayFatigueWarningEvent* sink)
{
    sink->vtable = BSTValueEventSink_DisplayFatigueWarningEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent) {
        BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_DisplayFatigueWarningEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_dtor

// @f4 0x140a35ae0
namespace ns_BSTGlobalEvent_EventSource_dtor_DisplayFatigueWarningEvent {
void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;

void BSTGlobalEvent_EventSource_dtor_DisplayFatigueWarningEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_DisplayFatigueWarningEvent

// @f4 0x140a35b10
namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_dtor {
void BSTEventSource_DisplayFatigueWarningEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;

void BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_DisplayFatigueWarningEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_dtor

// @f4 0x140a35ca0
namespace ns_BSTEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class DisplayFatigueWarningEvent;

// src: RTTI (BSTEventSink<DisplayFatigueWarningEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<DisplayFatigueWarningEvent>::BSTEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor

// @f4 0x140a35cf0
namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<DisplayFatigueWarningEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;  // the event's value source

void BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent) {
        BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<DisplayFatigueWarningEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<DisplayFatigueWarningEvent>* BSTValueEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor(BSTValueEventSink<DisplayFatigueWarningEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_scalar_deleting_dtor

// @f4 0x140a35d80
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35df0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_DisplayFatigueWarningEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_DisplayFatigueWarningEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    BSTEventSource_DisplayFatigueWarningEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_DisplayFatigueWarningEvent

// @f4 0x140a35e60
namespace ns_HUDFatigueWarning_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDFatigueWarning_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDFatigueWarning_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDFatigueWarning_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDFatigueWarning_scalar_deleting_dtor

// @f4 0x140a35ec0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_DisplayFatigueWarningEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_DisplayFatigueWarningEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35f20  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_DisplayFatigueWarningEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_DisplayFatigueWarningEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a35f80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a35fc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_DisplayFatigueWarningEvent {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a36000  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a36030  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_DisplayFatigueWarningEvent {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a36060  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_CopyEventData {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_CopyEventData

// @f4 0x140a36140  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a36170  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_DisplayFatigueWarningEvent {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_DisplayFatigueWarningEvent

// @f4 0x140a361a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a361d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_DisplayFatigueWarningEvent {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_DisplayFatigueWarningEvent

// @f4 0x140a36200  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_DisplayFatigueWarningEvent {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_DisplayFatigueWarningEvent

// @f4 0x140a36230  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_DisplayFatigueWarningEvent {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a36260  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_DisplayFatigueWarningEvent_Notify

// @f4 0x140a36560  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<DisplayFatigueWarningEvent>, called from its ProcessEvent at 0x140a36600). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_DisplayFatigueWarningEvent_OnEventReceived(ValueEventSinkFields<DisplayFatigueWarningEvent>* sink, const OptionalEventValue<DisplayFatigueWarningEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_DisplayFatigueWarningEvent_OnEventReceived

// @f4 0x140a36600  bscore/BSTValueEvent.h:210
void BSTValueEventSink_DisplayFatigueWarningEvent_OnEventReceived();

int BSTValueEventSink_DisplayFatigueWarningEvent_ProcessEvent()
{
    BSTValueEventSink_DisplayFatigueWarningEvent_OnEventReceived();
    return 0;
}

// @f4 0x140a36610  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_DisplayFatigueWarningEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_DisplayFatigueWarningEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DisplayFatigueWarningEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_DisplayFatigueWarningEvent

// @f4 0x140a36650  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ProcessEvent {
struct GlobalEvents
{
    virtual ~GlobalEvents();
};

struct EventSource;
struct FatigueWarningEvent;

extern GlobalEvents* BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent;

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(EventSource* source, GlobalEvents* sink);

uint32_t BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ProcessEvent(GlobalEvents* sink, const FatigueWarningEvent*, EventSource* apEventSource)
{
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, sink);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent->~GlobalEvents();
        BSTSingletonSDMBase_pinstanceS_EventSource_DisplayFatigueWarningEvent = 0;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_DisplayFatigueWarningEvent_ProcessEvent

// @f4 0x140a36750  bscore/bstevent.h:131
namespace ns_BSTEventSource_DisplayFatigueWarningEvent_RegisterSink {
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
void BSTEventSource_DisplayFatigueWarningEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DisplayFatigueWarningEvent_RegisterSink

// @f4 0x140a36900  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_DisplayFatigueWarningEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a36960  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_DisplayFatigueWarningEvent {
void BSTArray_RemoveFast_BSTEventSink_DisplayFatigueWarningEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_DisplayFatigueWarningEvent

// @f4 0x140a369c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_DisplayFatigueWarningEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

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

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_BSTEventSink_DisplayFatigueWarningEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DisplayFatigueWarningEvent_UnregisterSink

// @f4 0x142a7a320  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning

// @f4 0x142a7a350  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDFatigueWarning()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a7a360  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a7a3b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning

// @f4 0x142a7a3c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning

// @f4 0x142a7a3d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDFatigueWarning[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDFatigueWarning()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDFatigueWarning, 0);
}

// @f4 0x142bc8c50
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFatigueWarning

// @f4 0x142bc8cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFatigueWarning

// @f4 0x142bc8cc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFatigueWarning
