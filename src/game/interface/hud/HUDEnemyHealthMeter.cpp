// Functions of game/interface/hud/HUDEnemyHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/Descriptor.h"
#include "shared/EventSinkObject.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "shared/BSTOptional.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "types/HUDEnemyHealthDisplayData.h"
#include "BSFixedString.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a2bbc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDEnemyHealthMeter_lambda_a4ba6ccc_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEnemyHealthMeter_lambda_a4ba6ccc_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEnemyHealthMeter_lambda_a4ba6ccc_operator_call

// @f4 0x140a2bc40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDEnemyHealthMeter_lambda_58cd7102_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEnemyHealthMeter_lambda_58cd7102_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEnemyHealthMeter_lambda_58cd7102_operator_call

// @f4 0x140a2bcd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEnemyHealthMeter_lambda_77e58088_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDEnemyHealthMeter_lambda_77e58088_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDEnemyHealthMeter_lambda_77e58088_operator_call

// @f4 0x140a2bd20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEnemyHealthMeter_lambda_77e58088_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDEnemyHealthMeter_lambda_77e58088_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDEnemyHealthMeter_lambda_77e58088_helper_func_cdecl

// @f4 0x140a2bda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEnemyHealthMeter_lambda_624b43d8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDEnemyHealthMeter_lambda_624b43d8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDEnemyHealthMeter_lambda_624b43d8_operator_call

// @f4 0x140a2bdc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDEnemyHealthMeter_lambda_624b43d8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDEnemyHealthMeter_lambda_624b43d8_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDEnemyHealthMeter_lambda_624b43d8_helper_func_cdecl

// @f4 0x140a2be70  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2bec0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2bf10  bscore/bstarrayalg.h:197
namespace ns_Find_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2bf60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDEnemyHealthDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_HUDEnemyHealthDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2bfb0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2bfe0  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDEnemyHealthDisplayEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent, argument);
    }
}

// @f4 0x140a2c010  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c040  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDEnemyHealthDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_HUDEnemyHealthDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c070  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2c0d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c130  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDEnemyHealthDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2c190  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDEnemyHealthDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_HUDEnemyHealthDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c1f0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
extern Descriptor* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent[];

Singleton* BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(void* source, void* descriptor);
void* BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(void* arEvent)
{
    Singleton* singleton = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unknown010);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = singleton;
    }
    return BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(&singleton->unknown010, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c2b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_HUDEnemyHealthDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_HUDEnemyHealthDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c320  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_ctor

// @f4 0x140a2c390  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_ctor

// @f4 0x140a2c550  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_ctor {
// vtable of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDEnemyHealthDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDEnemyHealthDisplayEvent_vftable) {}
};

// BSTValueEventSink<HUDEnemyHealthDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDEnemyHealthDisplayEvent {
public: // members
    BSTValueEventSink_HUDEnemyHealthDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[24];
    SinkFlag hasValue;
    uint8_t pad21[7];
    SinkFlag pending;
    uint8_t pad29[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDEnemyHealthDisplayEvent_RegisterSink(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDEnemyHealthDisplayEvent::BSTValueEventSink_HUDEnemyHealthDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDEnemyHealthDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = source;
    }
    BSTEventSource_HUDEnemyHealthDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDEnemyHealthDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDEnemyHealthDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_ctor

// @f4 0x140a2c6c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTArray of event sink pointers (heap allocator + element count).
struct BSTEventSinkPtrArray
{
    BSTEventSinkPtrArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

struct EventSourceLock
{
    EventSourceLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : notifying(false)
    {
    }

    EventSourceLock      lock;                // 00
    BSTEventSinkPtrArray sinks;               // 08
    BSTEventSinkPtrArray pendingRegisters;    // 20
    BSTEventSinkPtrArray pendingUnregisters;  // 38
    bool                 notifying;           // 50
};

// Where each singleton keeps its instance pointer.
template <class T>
struct BSTSDMTraits;

// src: modding community
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSDMTraits<T>::Instance() = static_cast<T*>(this); }

    bool pad08;
};

class HUDEnemyHealthDisplayEvent;

// src: RTTI
namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTSingletonSDM<EventSource<Event> >,
                        public BSTEventSink<KillSDMEvent>,
                        public BSTEventSource<Event>
    {
    public:
        EventSource(BSTEventSource<KillSDMEvent>* killSDMSource);
        virtual int ProcessEvent(const KillSDMEvent& event, void* source);
    };
}

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(BSTEventSource<BSTGlobalEvent::KillSDMEvent>* source, BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;

template <>
struct BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> >
{
    static BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>*& Instance() { return BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent; }
};

template <class Event>
BSTGlobalEvent::EventSource<Event>::EventSource(BSTEventSource<KillSDMEvent>* killSDMSource)
{
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(killSDMSource, this);
}

template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::EventSource(BSTEventSource<KillSDMEvent>*);
}   // namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ctor

// @f4 0x140a2c7e0
namespace ns_HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter {

void BSFixedString_ctor_2(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
HUDEnemyHealthDisplayData* HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter(HUDEnemyHealthDisplayData* record, const HUDEnemyHealthDisplayData& other)
{
    BSFixedString_ctor_2(&record->TargetName, &other.TargetName);
    record->EnemyHealth = other.EnemyHealth;
    record->BackgroundHealth = other.BackgroundHealth;
    record->UseHUDWarningColor = other.UseHUDWarningColor;
    record->ShowLegendaryIcon = other.ShowLegendaryIcon;
    record->ShowSkullIcon = other.ShowSkullIcon;
    return record;
}
}   // namespace ns_HUDEnemyHealthDisplayData_ctor_HUDEnemyHealthMeter

// @f4 0x140a2c830  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c870  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_HUDEnemyHealthDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::BSTArray_dtor_BSTEventSink_HUDEnemyHealthDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2c8e0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor

// @f4 0x140a2c980
namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_dtor {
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
    void BSTEventSource_HUDEnemyHealthDisplayEvent_dtor();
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

void ObjectStub::BSTEventSource_HUDEnemyHealthDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_dtor

// @f4 0x140a2ca20  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDEnemyHealthDisplayData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_dtor

// @f4 0x140a2caa0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_dtor {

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

// src: RTTI (HUDEnemyHealthDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDEnemyHealthDisplayEvent {
public:
    char unk[0x18];
};

struct LazyResult;
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDEnemyHealthDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDEnemyHealthDisplayEvent {
    ~KeptValueRelease_HUDEnemyHealthDisplayEvent()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDEnemyHealthDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDEnemyHealthDisplayEvent release = { &value, &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<HUDEnemyHealthDisplayEvent>*>(BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDEnemyHealthDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_HUDEnemyHealthDisplayEvent_dtor(BSTValueEventSink<HUDEnemyHealthDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_dtor

// @f4 0x140a2cb00
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDEnemyHealthDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_HUDEnemyHealthDisplayEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_HUDEnemyHealthDisplayEvent()
{
    BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDEnemyHealthDisplayEvent

// @f4 0x140a2cb30
namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDEnemyHealthDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_dtor()
{
    BSTEventSource_HUDEnemyHealthDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_dtor

// @f4 0x140a2cb60
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDEnemyHealthDisplayEvent {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor_HUDEnemyHealthDisplayEvent(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDEnemyHealthDisplayEvent

// @f4 0x140a2cb90
namespace ns_HUDEnemyHealthMeter_dtor {
// Destructor of a HUD element record (name unknown): its two Scaleform values (+0x418, +0x368, destroyed by
// BSGFxShaderFXTarget_dtor), its value event sink for HUDEnemyHealthDisplayEvent (+0x330: unregisters from the global source
// BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent via BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink and drops its stored event), then the first part (+0, HUDMeterBase_dtor).
// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, BSTValueEventSink<HUDEnemyHealthDisplayEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDEnemyHealthDisplayEvent)
class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;   // 00
    float health;         // 08
    uint32_t unk0c;       // 0c
    bool display;         // 10
};

struct EventSource
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;   // the HUDEnemyHealthDisplayEvent source
void BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};


// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;
        if (source)
            BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart
{
    ~FirstPart() throw() { HUDMeterBase_dtor(); }
    void HUDMeterBase_dtor() throw();

    char unk00[0x330];
};

// src: Scaleform SDK (GFx::Value)
struct ScaleformValue
{
    ~ScaleformValue() throw() { BSGFxShaderFXTarget_dtor(); }
    void BSGFxShaderFXTarget_dtor() throw();

    char unk00[0x30];
};

struct Record
{
    ~Record();

    FirstPart first;                                     // 000
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> healthSink;     // 330
    char unk358[0x368 - 0x358];
    ScaleformValue firstValue;                           // 368
    char unk398[0x418 - 0x398];
    ScaleformValue secondValue;                          // 418
};

Record::~Record()
{
}
}   // namespace ns_HUDEnemyHealthMeter_dtor

// @f4 0x140a2cc20  bscore/BSTOptional.h:200
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_operator_assign {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void BSTOptional_HUDEnemyHealthDisplayData_SetValue(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void BSFixedString_dtor(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* BSTOptional_HUDEnemyHealthDisplayData_operator_assign(AssignedOptional18* optional, const AssignedOptional18* arRHS)
{
    if (arRHS != optional) {
        if (arRHS->present) {
            BSTOptional_HUDEnemyHealthDisplayData_SetValue(optional, arRHS);
        } else if (optional->present) {
            BSFixedString_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_operator_assign

// @f4 0x140a2cc60
namespace ns_HUDEnemyHealthDisplayData_operator_assign {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord44_3B {
    void* name;      // 00  string
    uint32_t first;  // 08
    uint32_t second; // 0C
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_operator_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord44_3B* HUDEnemyHealthDisplayData_operator_assign(NamedRecord44_3B* record, const NamedRecord44_3B* other)
{
    BSFixedString_operator_assign(&record->name, &other->name);
    record->first = other->first;
    record->second = other->second;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace ns_HUDEnemyHealthDisplayData_operator_assign

// @f4 0x140a2cd30
namespace ns_BSTEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDEnemyHealthDisplayEvent;

// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDEnemyHealthDisplayEvent>::BSTEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor

// @f4 0x140a2ce20
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2ce90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDEnemyHealthDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDEnemyHealthDisplayEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDEnemyHealthDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDEnemyHealthDisplayEvent(uint32_t flags)
{
    BSTEventSource_HUDEnemyHealthDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDEnemyHealthDisplayEvent

// @f4 0x140a2cf00
namespace ns_HUDEnemyHealthDisplayData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDEnemyHealthDisplayData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDEnemyHealthDisplayData_scalar_deleting_dtor

// @f4 0x140a2cf60
namespace ns_HUDEnemyHealthMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDEnemyHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDEnemyHealthMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDEnemyHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDEnemyHealthMeter_scalar_deleting_dtor

// @f4 0x140a2cfc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d020  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_HUDEnemyHealthDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_HUDEnemyHealthDisplayEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d080  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d0c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d100  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d130  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d160  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDEnemyHealthDisplayData_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_ClearValue

// @f4 0x140a2d270  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_Create {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* handle;                    // 0x00
};

// A copyable record with a fixed string and a few tags.  src: reasoned name
struct Record {
    BSFixedString name;              // 0x00
    uint32_t a;                      // 0x08
    uint32_t b;                      // 0x0C
    uint8_t c;                       // 0x10
    uint8_t d;                       // 0x11
    uint8_t e;                       // 0x12
    uint8_t pad13[5];                // 0x13
    volatile uint8_t flag;           // 0x18
};

// Copies the record into the given storage and marks it ready.
// src: reasoned name
void BSTOptional_HUDEnemyHealthDisplayData_Create(Record* dest, const Record* arValue)
{
    if (dest) {
        new (&dest->name) BSFixedString(arValue->name);
        dest->a = arValue->a;
        dest->b = arValue->b;
        dest->c = arValue->c;
        dest->d = arValue->d;
        dest->e = arValue->e;
    }

    dest->flag = 1;
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_Create

// @f4 0x140a2d310  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_DestructValue {
struct CachedName
{
    const char* name;
    const void* owner;
    uint64_t state;
    bool valid;

    void BSTOptional_HUDEnemyHealthDisplayData_DestructValue();
};

void BSFixedString_dtor(const char** name);

void CachedName::BSTOptional_HUDEnemyHealthDisplayData_DestructValue()
{
    BSFixedString_dtor(&name);
    valid = false;
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_DestructValue

// @f4 0x140a2d330  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d360  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDEnemyHealthDisplayEvent {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d390  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d3c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDEnemyHealthDisplayEvent {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d3f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d420  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDEnemyHealthDisplayEvent {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d450  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent_Notify

// @f4 0x140a2d770  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_OnEventReceived {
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

// src: reasoned name. An optional event value whose first member is a BSFixedString, flag at +0x18.
struct OptionalStringValue18 {
    char value[0x18];  // 00
    bool present;      // 18
    char pad19[7];     // 19
};

// src: reasoned name. A value-event sink holding such a value, seen as its fields.
struct StringValueSinkFields {
    void* vtable;                 // 00
    OptionalStringValue18 value;  // 08
    bool changed;                 // 28
    char pad29[7];                // 29
    BSSpinLock lock;              // 30
};

void BSTOptional_HUDEnemyHealthDisplayData_SetValue(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void BSFixedString_dtor(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_HUDEnemyHealthDisplayEvent_OnEventReceived(StringValueSinkFields* sink, const OptionalStringValue18* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (arRHS != held) {
        if (arRHS->present) {
            BSTOptional_HUDEnemyHealthDisplayData_SetValue(held, arRHS);
        } else if (held->present) {
            BSFixedString_dtor(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_OnEventReceived

// @f4 0x140a2d800  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_ProcessEvent {
void BSTValueEventSink_HUDEnemyHealthDisplayEvent_OnEventReceived();

int BSTValueEventSink_HUDEnemyHealthDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_HUDEnemyHealthDisplayEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDEnemyHealthDisplayEvent_ProcessEvent

// @f4 0x140a2d810  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDEnemyHealthDisplayEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_HUDEnemyHealthDisplayEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDEnemyHealthDisplayEvent

// @f4 0x140a2d850  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



class HUDEnemyHealthDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDEnemyHealthDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDEnemyHealthDisplayEvent_ProcessEvent

// @f4 0x140a2d9c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_RegisterSink {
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
void BSTEventSource_HUDEnemyHealthDisplayEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_RegisterSink

// @f4 0x140a2db70  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a2dbd0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDEnemyHealthDisplayEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDEnemyHealthDisplayEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDEnemyHealthDisplayEvent

// @f4 0x140a2dc30  bscore/BSTOptional.h:242
namespace ns_BSTOptional_HUDEnemyHealthDisplayData_SetValue {

void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* other);  // BSFixedString's assignment


// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(HUDEnemyHealthDisplayData* self, const HUDEnemyHealthDisplayData* other)
{
    BSFixedString_ctor_2(&self->TargetName, &other->TargetName);
    self->EnemyHealth = other->EnemyHealth;
    self->BackgroundHealth = other->BackgroundHealth;
    self->UseHUDWarningColor = other->UseHUDWarningColor;
    self->ShowLegendaryIcon = other->ShowLegendaryIcon;
    self->ShowSkullIcon = other->ShowSkullIcon;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_48_4c_110_111_112 {
    HUDEnemyHealthDisplayData value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_HUDEnemyHealthDisplayData_SetValue(Optional_SetValue_s0_48_4c_110_111_112* optional, const HUDEnemyHealthDisplayData* arValue)
{
    if (optional->present) {
        BSFixedString_operator_assign(&optional->value.TargetName, &arValue->TargetName);
        optional->value.EnemyHealth = arValue->EnemyHealth;
        optional->value.BackgroundHealth = arValue->BackgroundHealth;
        optional->value.UseHUDWarningColor = arValue->UseHUDWarningColor;
        optional->value.ShowLegendaryIcon = arValue->ShowLegendaryIcon;
        optional->value.ShowSkullIcon = arValue->ShowSkullIcon;
    } else {
        ConstructCopy(&optional->value, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_HUDEnemyHealthDisplayData_SetValue

// @f4 0x140a2dcb0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDEnemyHealthDisplayEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_HUDEnemyHealthDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDEnemyHealthDisplayEvent_UnregisterSink

// @f4 0x142a79ad0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEnemyHealthMeter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEnemyHealthMeter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEnemyHealthMeter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEnemyHealthMeter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEnemyHealthMeter

// @f4 0x142a79b00  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDEnemyHealthMeter()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a79b10  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a79b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter

// @f4 0x142a79b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter

// @f4 0x142a79b80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDEnemyHealthMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDEnemyHealthMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDEnemyHealthMeter, 0);
}

// @f4 0x142bc8870
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc88d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDEnemyHealthMeter()
{
}

// @f4 0x142bc88e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDEnemyHealthMeter
