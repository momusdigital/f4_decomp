// Functions of game/interface/hud/HUDExperienceMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/Descriptor.h"
#include "shared/EntryManager.h"
#include "shared/EventSinkObject.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a2e2e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExperienceMeter_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDExperienceMeter_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDExperienceMeter_lambda_3917b636_operator_call

// @f4 0x140a2e330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExperienceMeter_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDExperienceMeter_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDExperienceMeter_lambda_4b841932_operator_call

// @f4 0x140a2e510  game/interface/hud/HUDExperienceMeter.cpp:41
namespace ns_HUDExperienceMeter_dtor {
extern "C" void* HUDExperienceMeter_vftable_BSGFxDisplayObject;
extern "C" void* HUDExperienceMeter_vftable_BSTEventSink;
extern "C" void* BSTValueEventSink_ExperienceMeterDisplayEvent_vftable;
extern "C" void* BSTEventSink_ExperienceMeterDisplayEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
extern "C" void BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(void* self, void* sink);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);
extern "C" void HUDComponentBase_dtor(void* self);

struct HUDExperienceMeter {
    uint8_t unk00[0x50];
    uint8_t unk50[0x1a8];
    uint8_t unk1f8[0x60];
    uint8_t unk258[0x60];
    uint8_t unk2b8[0x50];
    uint8_t unk308[0xb0];
    uint8_t unk3b8[0x14];
    uint8_t ExperienceDisplayData_EventDataStruct_OptionalValue_hasValue;
};

extern "C" void HUDExperienceMeter_dtor(HUDExperienceMeter* self)
{
    *reinterpret_cast<void**>(self) = &HUDExperienceMeter_vftable_BSGFxDisplayObject;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x50) = &HUDExperienceMeter_vftable_BSTEventSink;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &BSTValueEventSink_ExperienceMeterDisplayEvent_vftable;
    void* rcx = BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
    if (rcx != nullptr) {
        BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(reinterpret_cast<uint8_t*>(rcx) + 0x10, reinterpret_cast<uint8_t*>(self) + 0x3b8);
    }
    if (self->ExperienceDisplayData_EventDataStruct_OptionalValue_hasValue != 0) {
        self->ExperienceDisplayData_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3b8) = &BSTEventSink_ExperienceMeterDisplayEvent_vftable;
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x308);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x258);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0x1a8);
    BSGFxShaderFXTarget_dtor(reinterpret_cast<uint8_t*>(self) + 0xf8);
    HUDComponentBase_dtor(self);
}
}   // namespace ns_HUDExperienceMeter_dtor

// @f4 0x140a2e8b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExperienceMeter_lambda_013b96c5_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDExperienceMeter_lambda_013b96c5_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDExperienceMeter_lambda_013b96c5_operator_call

// @f4 0x140a2e930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDExperienceMeter_lambda_69f812a3_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDExperienceMeter_lambda_69f812a3_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDExperienceMeter_lambda_69f812a3_operator_call

// @f4 0x140a2e9c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExperienceMeter_lambda_b1e2890b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDExperienceMeter_lambda_b1e2890b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDExperienceMeter_lambda_b1e2890b_operator_call

// @f4 0x140a2e9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExperienceMeter_lambda_b1e2890b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDExperienceMeter_lambda_b1e2890b_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDExperienceMeter_lambda_b1e2890b_helper_func_cdecl

// @f4 0x140a2ea30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExperienceMeter_lambda_f0d0df91_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDExperienceMeter_lambda_f0d0df91_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDExperienceMeter_lambda_f0d0df91_operator_call

// @f4 0x140a2ea80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDExperienceMeter_lambda_f0d0df91_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDExperienceMeter_lambda_f0d0df91_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDExperienceMeter_lambda_f0d0df91_helper_func_cdecl

// @f4 0x140a2eb60  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2ebb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2ec00  bscore/bstarrayalg.h:197
namespace ns_Find_ExperienceMeterDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ExperienceMeterDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ExperienceMeterDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2ec50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ExperienceMeterDisplayEvent {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_BSTEventSink_ExperienceMeterDisplayEvent(void* const& key) const;
};

uint32_t PointerArray::Find_BSTEventSink_ExperienceMeterDisplayEvent(void* const& arValue) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == arValue)
            position = index;
    }
    return position;
}
}   // namespace ns_Find_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2eca0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2ecd0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExperienceMeterDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExperienceMeterDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2ed00  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2ed30  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ExperienceMeterDisplayEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ExperienceMeterDisplayEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ExperienceMeterDisplayEvent

// @f4 0x140a2ed60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2edc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2ee20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ExperienceMeterDisplayEvent_ArrayEqualFunctor {
// Private type for IsInArray_ExperienceMeterDisplayEvent_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_ExperienceMeterDisplayEvent_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_ExperienceMeterDisplayEvent_ArrayEqualFunctor

// @f4 0x140a2ee80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ExperienceMeterDisplayEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_ExperienceMeterDisplayEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2eee0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
extern Descriptor* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent[];

Singleton* BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(void* source, void* descriptor);
void* BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify_BSTValueRequestEvent_ExperienceMeterDisplayEvent(void* arEvent)
{
    Singleton* singleton = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unknown010);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = singleton;
    }
    return BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(&singleton->unknown010, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2efa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ExperienceMeterDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2efc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ExperienceMeterDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ExperienceMeterDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2f010  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ctor {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_ctor

// @f4 0x140a2f080  bscore/bstevent.h:126
namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_ctor {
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
}   // namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_ctor

// @f4 0x140a2f210  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_ctor {
// vtable of BSTValueEventSink<ExperienceMeterDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ExperienceMeterDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_ExperienceMeterDisplayEvent_vftable) {}
};

// BSTValueEventSink<ExperienceMeterDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExperienceMeterDisplayEvent {
public: // members
    BSTValueEventSink_ExperienceMeterDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[12];
    SinkFlag hasValue;
    uint8_t pad15[3];
    SinkFlag pending;
    uint8_t pad19[3];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_ExperienceMeterDisplayEvent_RegisterSink(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent* sink);
void BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExperienceMeterDisplayEvent> (registers with the value event source)
BSTValueEventSink_ExperienceMeterDisplayEvent::BSTValueEventSink_ExperienceMeterDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExperienceMeterDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = source;
    }
    BSTEventSource_ExperienceMeterDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ExperienceMeterDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_ExperienceMeterDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExperienceMeterDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_ctor

// @f4 0x140a2f490  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2f4d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ExperienceMeterDisplayEvent {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ExperienceMeterDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::BSTArray_dtor_BSTEventSink_ExperienceMeterDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2f540
namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor

// @f4 0x140a2f5e0
namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray {
    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner {
public:
    ~ArrayOwner() throw();

    void* unk00;
    HeapArray first;
    HeapArray second;
    HeapArray third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner::~ArrayOwner() throw()
{
}
}   // namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_dtor

// @f4 0x140a2f6f0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_dtor {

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

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent) {
        BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_ExperienceMeterDisplayEvent_dtor(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_dtor

// @f4 0x140a2f740
namespace ns_BSTGlobalEvent_EventSource_dtor_ExperienceMeterDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_ExperienceMeterDisplayEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_ExperienceMeterDisplayEvent()
{
    BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ExperienceMeterDisplayEvent

// @f4 0x140a2f770
namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ExperienceMeterDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_dtor()
{
    BSTEventSource_ExperienceMeterDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_dtor

// @f4 0x140a2f870
namespace ns_BSTEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ExperienceMeterDisplayEvent;

// src: RTTI (BSTEventSink<ExperienceMeterDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ExperienceMeterDisplayEvent>::BSTEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor

// @f4 0x140a2f8c0
namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor {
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

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent) {
        BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ExperienceMeterDisplayEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ExperienceMeterDisplayEvent>* BSTValueEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_scalar_deleting_dtor

// @f4 0x140a2f950
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2f9c0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExperienceMeterDisplayEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_ExperienceMeterDisplayEvent_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExperienceMeterDisplayEvent(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_ExperienceMeterDisplayEvent_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ExperienceMeterDisplayEvent

// @f4 0x140a2fa30
namespace ns_HUDExperienceMeter_scalar_deleting_dtor {
void HUDExperienceMeter_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the pool)
void* PooledObject_DeletingDestructor(void* object, unsigned int flags)
{
    HUDExperienceMeter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_HUDExperienceMeter_scalar_deleting_dtor

// @f4 0x140a2fa90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_ExperienceMeterDisplayEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2faf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_ExperienceMeterDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_ExperienceMeterDisplayEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2fb50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fb90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ExperienceMeterDisplayEvent {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2fbd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fc00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ExperienceMeterDisplayEvent {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2fd60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fd90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ExperienceMeterDisplayEvent {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fdc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fdf0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ExperienceMeterDisplayEvent {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ExperienceMeterDisplayEvent

// @f4 0x140a2fe20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ExperienceMeterDisplayEvent {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ExperienceMeterDisplayEvent

// @f4 0x140a2fe50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ExperienceMeterDisplayEvent {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a2fe80  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExperienceMeterDisplayEvent_Notify

// @f4 0x140a301a0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct OptionalVec
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
    bool hasValue;

    void Assign(const OptionalVec& other) throw()
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                bool had = hasValue;
                x = other.x;
                y = other.y;
                z = other.z;
                if (!had)
                    hasValue = true;
            }
            else if (hasValue)
            {
                hasValue = false;
            }
        }
    }
};

struct Holder
{
    char pad00[8];
    OptionalVec value;    // 0x08
    bool ready;                     // 0x18
    char pad19[3];
    BSSpinLock lock;                // 0x1c

    void BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived(const OptionalVec* src);
};

void Holder::BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived(const OptionalVec* arRHS)
{
    BSAutoLock guard(&lock);
    value.Assign(*arRHS);
    ready = true;
}
}   // namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived

// @f4 0x140a30240  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_ProcessEvent {
void BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived();

int BSTValueEventSink_ExperienceMeterDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_ExperienceMeterDisplayEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ExperienceMeterDisplayEvent_ProcessEvent

// @f4 0x140a30250  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ExperienceMeterDisplayEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_ExperienceMeterDisplayEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExperienceMeterDisplayEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ExperienceMeterDisplayEvent

// @f4 0x140a30290  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



class ExperienceMeterDisplayEvent;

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

extern BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ExperienceMeterDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExperienceMeterDisplayEvent_ProcessEvent

// @f4 0x140a30400  bscore/bstevent.h:131
namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_RegisterSink {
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
void BSTEventSource_ExperienceMeterDisplayEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_RegisterSink

// @f4 0x140a305b0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ExperienceMeterDisplayEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a30610  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ExperienceMeterDisplayEvent {
void BSTArray_RemoveFast_BSTEventSink_ExperienceMeterDisplayEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ExperienceMeterDisplayEvent

// @f4 0x140a306a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ExperienceMeterDisplayEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_ExperienceMeterDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ExperienceMeterDisplayEvent_UnregisterSink

// @f4 0x142a79de0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDExperienceMeter {
extern float DEG_1_HUDExperienceMeter;
extern float real_41700000;
extern float DEG_15_HUDExperienceMeter;

void init_DEG_15_HUDExperienceMeter()
{
	DEG_15_HUDExperienceMeter = real_41700000 * DEG_1_HUDExperienceMeter;
}
}   // namespace ns_init_DEG_15_HUDExperienceMeter

// @f4 0x142a79e00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDExperienceMeter {
extern float DEG_TO_RAD_HUDExperienceMeter;
extern float DEG_1_HUDExperienceMeter;

void init_DEG_1_HUDExperienceMeter()
{
    DEG_1_HUDExperienceMeter = DEG_TO_RAD_HUDExperienceMeter;
}
}   // namespace ns_init_DEG_1_HUDExperienceMeter

// @f4 0x142a79e20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDExperienceMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDExperienceMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDExperienceMeter, 0);
}

// @f4 0x142a79e90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDExperienceMeter {
extern float fHk2BSScaleSC_HUDExperienceMeter;
extern float fBS2HkScaleSC_HUDExperienceMeter;

float init_bhkConvert_fBS2HkScaleSC_HUDExperienceMeter()
{
    fBS2HkScaleSC_HUDExperienceMeter = 1.0f / fHk2BSScaleSC_HUDExperienceMeter;
    return 1.0f / fHk2BSScaleSC_HUDExperienceMeter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDExperienceMeter

// @f4 0x142a79eb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDExperienceMeter {
extern float DEG_15_HUDExperienceMeter;
extern float fMaxAngleToConsiderForwardC_HUDExperienceMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDExperienceMeter()
{
    fMaxAngleToConsiderForwardC_HUDExperienceMeter = DEG_15_HUDExperienceMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDExperienceMeter

// @f4 0x142a79ed0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDExperienceMeter {
extern float DEG_1_HUDExperienceMeter;
extern float fSmallAngleS_HUDExperienceMeter;

void init_Movement_Constants_fSmallAngleS_HUDExperienceMeter()
{
    fSmallAngleS_HUDExperienceMeter = DEG_1_HUDExperienceMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDExperienceMeter

// @f4 0x142a79ef0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDExperienceMeter {
extern float DEG_1_HUDExperienceMeter;
extern float fSmallAngleSpeedS_HUDExperienceMeter;

void init_Movement_Constants_fSmallAngleSpeedS_HUDExperienceMeter()
{
    fSmallAngleSpeedS_HUDExperienceMeter = DEG_1_HUDExperienceMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDExperienceMeter

// @f4 0x142a79f10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDExperienceMeter {
extern float fBS2HkScaleSC_HUDExperienceMeter;
extern float vBS2HkScaleSC_HUDExperienceMeter;
extern float vBS2HkScaleSC_m128_f32_1_HUDExperienceMeter;
extern float vBS2HkScaleSC_m128_f32_2_HUDExperienceMeter;

void init_bhkConvert_vBS2HkScaleSC_HUDExperienceMeter()
{
	vBS2HkScaleSC_HUDExperienceMeter = fBS2HkScaleSC_HUDExperienceMeter;
	vBS2HkScaleSC_m128_f32_1_HUDExperienceMeter = fBS2HkScaleSC_HUDExperienceMeter;
	vBS2HkScaleSC_m128_f32_2_HUDExperienceMeter = fBS2HkScaleSC_HUDExperienceMeter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDExperienceMeter

// @f4 0x142a79f40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDExperienceMeter {
extern float fHk2BSScaleSC_HUDExperienceMeter;
extern float vHk2BSScaleSC_HUDExperienceMeter;
extern float vHk2BSScaleSC_m128_f32_1_HUDExperienceMeter;
extern float vHk2BSScaleSC_m128_f32_2_HUDExperienceMeter;

void init_bhkConvert_vHk2BSScaleSC_HUDExperienceMeter()
{
	vHk2BSScaleSC_HUDExperienceMeter = fHk2BSScaleSC_HUDExperienceMeter;
	vHk2BSScaleSC_m128_f32_1_HUDExperienceMeter = fHk2BSScaleSC_HUDExperienceMeter;
	vHk2BSScaleSC_m128_f32_2_HUDExperienceMeter = fHk2BSScaleSC_HUDExperienceMeter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDExperienceMeter

// @f4 0x142bc89f0
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDExperienceMeter()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
