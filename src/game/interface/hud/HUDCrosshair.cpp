// Functions of game/interface/hud/HUDCrosshair in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/EventSinkObject.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/HUDRolloverIsCrime.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a23970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCrosshair_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCrosshair_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCrosshair_lambda_3917b636_operator_call

// @f4 0x140a239c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCrosshair_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCrosshair_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCrosshair_lambda_4b841932_operator_call

// @f4 0x140a23c80  game/interface/hud/HUDCrosshair.cpp:136
namespace ns_HUDCrosshair_UpdateDisplayObject {
class BSFixedStringCS {
public:
    ~BSFixedStringCS() throw();
    const char* pData;
};

struct HUDCrosshair {
    char base[0x600];
    BSFixedStringCS name;
    char reserved[0x24];
    bool state;
};

extern bool bCrosshairEnabled_uValue_str;

extern void HUDComponentBase_SetWidgetDisplayEnabled(HUDCrosshair*, bool) throw();
extern void BSFixedStringCS_ctor_2(BSFixedStringCS*, const BSFixedStringCS*) throw();
extern void HUDCrosshair_UpdateCrosshairColor(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateCrosshairAlpha(HUDCrosshair*) throw();
extern void HUDComponentBase_UpdateDisplayObject(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateReticleState(HUDCrosshair*) throw();
extern void HUDCrosshair_UpdateSpreadReticleRadius(HUDCrosshair*) throw();

void HUDCrosshair_UpdateDisplayObject(HUDCrosshair* crosshair)
{
    if (crosshair->state != bCrosshairEnabled_uValue_str) {
        crosshair->state = bCrosshairEnabled_uValue_str;
        HUDComponentBase_SetWidgetDisplayEnabled(crosshair, bCrosshairEnabled_uValue_str);
    }

    BSFixedStringCS name;
    BSFixedStringCS_ctor_2(&name, &crosshair->name);
    HUDCrosshair_UpdateCrosshairColor(crosshair);
    HUDCrosshair_UpdateCrosshairAlpha(crosshair);
    HUDComponentBase_UpdateDisplayObject(crosshair);
    HUDCrosshair_UpdateReticleState(crosshair);
    HUDCrosshair_UpdateSpreadReticleRadius(crosshair);
}
}   // namespace ns_HUDCrosshair_UpdateDisplayObject

// @f4 0x140a24330  game/interface/hud/HUDCrosshair.cpp:40
namespace ns_nsFlashCrosshair_QCSrequestedState {
extern int S20_HUDCrosshair;
extern unsigned char requestedStateStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr();

void* nsFlashCrosshair_QCSrequestedState()
{
    if ((S20_HUDCrosshair & 1) == 0)
    {
        S20_HUDCrosshair = S20_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(requestedStateStr, "requestedState");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr);
    }
    return requestedStateStr;
}
}   // namespace ns_nsFlashCrosshair_QCSrequestedState

// @f4 0x140a24390  game/interface/hud/HUDCrosshair.cpp:41
namespace ns_nsFlashCrosshair_QCSNone {
extern int S21_HUDCrosshair;
extern unsigned char NoneStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSNone_NoneStr();

void* nsFlashCrosshair_QCSNone()
{
    if ((S21_HUDCrosshair & 1) == 0)
    {
        S21_HUDCrosshair = S21_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(NoneStr, "None");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSNone_NoneStr);
    }
    return NoneStr;
}
}   // namespace ns_nsFlashCrosshair_QCSNone

// @f4 0x140a243f0  game/interface/hud/HUDCrosshair.cpp:42
namespace ns_nsFlashCrosshair_QCSStandard {
extern int S22_HUDCrosshair;
extern unsigned char StandardStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSStandard_StandardStr();

void* nsFlashCrosshair_QCSStandard()
{
    if ((S22_HUDCrosshair & 1) == 0)
    {
        S22_HUDCrosshair = S22_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(StandardStr, "Standard");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSStandard_StandardStr);
    }
    return StandardStr;
}
}   // namespace ns_nsFlashCrosshair_QCSStandard

// @f4 0x140a24450  game/interface/hud/HUDCrosshair.cpp:43
namespace ns_nsFlashCrosshair_QCSActivate {
extern int S23_HUDCrosshair;
extern unsigned char ActivateStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSActivate_ActivateStr();

void* nsFlashCrosshair_QCSActivate()
{
    if ((S23_HUDCrosshair & 1) == 0)
    {
        S23_HUDCrosshair = S23_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(ActivateStr, "Activate");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSActivate_ActivateStr);
    }
    return ActivateStr;
}
}   // namespace ns_nsFlashCrosshair_QCSActivate

// @f4 0x140a244b0  game/interface/hud/HUDCrosshair.cpp:44
namespace ns_nsFlashCrosshair_QCSCommand {
extern int S24_HUDCrosshair;
extern unsigned char CommandStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSCommand_CommandStr();

void* nsFlashCrosshair_QCSCommand()
{
    if ((S24_HUDCrosshair & 1) == 0)
    {
        S24_HUDCrosshair = S24_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(CommandStr, "Command");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSCommand_CommandStr);
    }
    return CommandStr;
}
}   // namespace ns_nsFlashCrosshair_QCSCommand

// @f4 0x140a24510  game/interface/hud/HUDCrosshair.cpp:45
extern int S25_HUDCrosshair;
extern unsigned char DotStr[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_nsFlashCrosshair_QCSDot_DotStr();

void* nsFlashCrosshair_QCSDot()
{
    if ((S25_HUDCrosshair & 1) == 0)
    {
        S25_HUDCrosshair = S25_HUDCrosshair | 1;
        BSFixedStringCS_ctor_char(DotStr, "Dot");
        atexit_atonexit(atexit_nsFlashCrosshair_QCSDot_DotStr);
    }
    return DotStr;
}

// @f4 0x140a24580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCrosshair_lambda_bc6ba475_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCrosshair_lambda_bc6ba475_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCrosshair_lambda_bc6ba475_operator_call

// @f4 0x140a24600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCrosshair_lambda_28bd3819_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCrosshair_lambda_28bd3819_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCrosshair_lambda_28bd3819_operator_call

// @f4 0x140a24690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCrosshair_lambda_9e333730_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCrosshair_lambda_9e333730_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCrosshair_lambda_9e333730_operator_call

// @f4 0x140a246e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCrosshair_lambda_9e333730_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCrosshair_lambda_9e333730_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCrosshair_lambda_9e333730_helper_func_cdecl

// @f4 0x140a24760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCrosshair_lambda_2e04eea0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDCrosshair_lambda_2e04eea0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCrosshair_lambda_2e04eea0_operator_call

// @f4 0x140a24780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCrosshair_lambda_2e04eea0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDCrosshair_lambda_2e04eea0_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCrosshair_lambda_2e04eea0_helper_func_cdecl

// @f4 0x140a247b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_HUDCrosshair_FXCrosshairBase {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_HUDCrosshair_FXCrosshairBase(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_HUDCrosshair_FXCrosshairBase

// @f4 0x140a24810  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_FXCrosshairTicks {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_FXCrosshairTicks(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_FXCrosshairTicks

// @f4 0x140a24950  bscore/bstarrayalg.h:197
namespace ns_Find_HUDRolloverIsCrime_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_HUDRolloverIsCrime_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDRolloverIsCrime_ArrayEqualFunctor

// @f4 0x140a249a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_HUDRolloverIsCrime(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDRolloverIsCrime

// @f4 0x140a249f0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor

// @f4 0x140a24a40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a24a90  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverIsCrime {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverIsCrime(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverIsCrime

// @f4 0x140a24ac0  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDRolloverIsCrime(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime, argument);
    }
}

// @f4 0x140a24af0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverIsCrime {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverIsCrime(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverIsCrime

// @f4 0x140a24b20  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverIsCrime {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverIsCrime(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a24b50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDRolloverIsCrime_ArrayEqualFunctor {
struct EventSink;

struct EventSinkArray
{
    EventSink** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool IsInArray_HUDRolloverIsCrime_ArrayEqualFunctor(EventSink* const& sink) const;
};

bool EventSinkArray::IsInArray_HUDRolloverIsCrime_ArrayEqualFunctor(EventSink* const& arValue) const
{
    const uint32_t size = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (size)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
            {
                break;
            }
            if (*reinterpret_cast<EventSink* const*>(
                    reinterpret_cast<const char*>(entries) + byteOffset) == arValue)
            {
                found = index;
            }
            ++index;
            byteOffset += sizeof(EventSink*);
        } while (index < size);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_HUDRolloverIsCrime_ArrayEqualFunctor

// @f4 0x140a24bb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_HUDRolloverIsCrime(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDRolloverIsCrime

// @f4 0x140a24c10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDRolloverIsCrime_ArrayEqualFunctor

// @f4 0x140a24c70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a24cd0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverIsCrime {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime[];
Manager* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverIsCrime(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = manager;
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a24d20  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_HUDRolloverIsCrime {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime[];
Manager* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(void* storage, void* source);
void BSTEventSource_HUDRolloverIsCrime_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_HUDRolloverIsCrime(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = manager;
    }
    BSTEventSource_HUDRolloverIsCrime_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_HUDRolloverIsCrime

// @f4 0x140a24d90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_ctor

// @f4 0x140a24db0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDRolloverIsCrime {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDRolloverIsCrime(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDRolloverIsCrime

// @f4 0x140a24e00  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDRolloverIsCrime_ctor {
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
}   // namespace ns_BSTEventSource_HUDRolloverIsCrime_ctor

// @f4 0x140a24e70  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor

// @f4 0x140a24fc0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_ctor {
// vtable of BSTValueEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const BSTValueEventSink_HUDRolloverIsCrime_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDRolloverIsCrime_vftable) {}
};

// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverIsCrime {
public: // members
    BSTValueEventSink_HUDRolloverIsCrime();

    SinkVtableSlot vtable;
    uint8_t value[1];
    SinkFlag hasValue;
    SinkFlag pending;
    uint8_t pad0b[1];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDRolloverIsCrime_RegisterSink(void* source, BSTValueEventSink_HUDRolloverIsCrime* sink);
void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(void* source, BSTValueEventSink_HUDRolloverIsCrime** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverIsCrime> (registers with the value event source)
BSTValueEventSink_HUDRolloverIsCrime::BSTValueEventSink_HUDRolloverIsCrime()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = source;
    }
    BSTEventSource_HUDRolloverIsCrime_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDRolloverIsCrime* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverIsCrime, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_ctor

// @f4 0x140a255b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverIsCrimePtrArray::BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_dtor

// @f4 0x140a255f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDRolloverIsCrime {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDRolloverIsCrime();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::BSTArray_dtor_HUDRolloverIsCrime()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDRolloverIsCrime

// @f4 0x140a25660
namespace ns_BSTEventSource_HUDRolloverIsCrime_dtor {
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
    void BSTEventSource_HUDRolloverIsCrime_dtor();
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

void ObjectStub::BSTEventSource_HUDRolloverIsCrime_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDRolloverIsCrime_dtor

// @f4 0x140a25700
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor

// @f4 0x140a25800  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_dtor {
// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HUDRolloverIsCrime {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HUDRolloverIsCrime> and of its base BSTEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const BSTValueEventSink_HUDRolloverIsCrime_vftable[];
extern const void* const BSTEventSink_HUDRolloverIsCrime_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
// BSTEventSource<HUDRolloverIsCrime>::UnregisterSink
void BSTEventSource_HUDRolloverIsCrime_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HUDRolloverIsCrime> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HUDRolloverIsCrime(BSTValueEventSink_HUDRolloverIsCrime* sink)
{
    sink->vtable = BSTValueEventSink_HUDRolloverIsCrime_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime) {
        BSTEventSource_HUDRolloverIsCrime_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_HUDRolloverIsCrime_vftable;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_dtor

// @f4 0x140a25850
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_dtor {
// The dispatch-table pointer of the KillSDMEvent event sink.
extern void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
// The global handler pointer cleared during construction.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;

// The member initializer; lives in another unit.
void BSTEventSource_HUDRolloverIsCrime_dtor(void* member);

// An event sink with a dispatch-table slot, a base pointer, and a member object.
struct TheType {
    void* field00;           // +0x00 (the dispatch-table pointer slot)
    void* field08;           // +0x08
    void* field10;           // +0x10

    void BSTGlobalEvent_EventSource_HUDRolloverIsCrime_dtor();
};

// Constructs the event sink: initializes the member at +0x10, sets the dispatch table,
// and clears the global handler pointer. Returns the sink.
void TheType::BSTGlobalEvent_EventSource_HUDRolloverIsCrime_dtor() {
    BSTEventSource_HUDRolloverIsCrime_dtor(&field10);
    field00 = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_dtor

// @f4 0x140a25880
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor()
{
    BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor

// @f4 0x140a25930
namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_dtor {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct FXCrosshairTicks {
    char unk0[0xb0];  // 0
    char partb0[8];    // b0
    char unkb8[0xa8];  // b8
    char part160[8];    // 160
    char unk168[0xa8];  // 168
    char part210[8];    // 210
    char unk218[0xa8];  // 218
    char part2c0[8];    // 2c0
};

void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(FXCrosshairTicks* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_dtor(FXCrosshairTicks* object)
{
    BSGFxShaderFXTarget_dtor(object->part2c0);
    BSGFxShaderFXTarget_dtor(object->part210);
    BSGFxShaderFXTarget_dtor(object->part160);
    BSGFxShaderFXTarget_dtor(object->partb0);
    BSGFxShaderFXTarget_dtor(object);
}
}   // namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_dtor

// @f4 0x140a25b00
namespace ns_BSTEventSink_HUDRolloverIsCrime_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}



// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sink for crime-rollover HUD events.
class CrimeRolloverSink : public BSTEventSink<HUDRolloverIsCrime>
{
public:
    virtual int ProcessEvent(const HUDRolloverIsCrime& event, BSTEventSource<HUDRolloverIsCrime>* source);

    CrimeRolloverSink* BSTEventSink_HUDRolloverIsCrime_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the sink and frees it when asked to.
CrimeRolloverSink* CrimeRolloverSink::BSTEventSink_HUDRolloverIsCrime_scalar_deleting_dtor(uint32_t flags)
{
    this->CrimeRolloverSink::~CrimeRolloverSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTEventSink_HUDRolloverIsCrime_scalar_deleting_dtor

// @f4 0x140a25b50
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_scalar_deleting_dtor {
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

extern BSTValueEventSourceSingleton<HUDRolloverIsCrime>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;  // the event's value source

void BSTEventSource_HUDRolloverIsCrime_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime) {
        BSTEventSource_HUDRolloverIsCrime_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HUDRolloverIsCrime>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HUDRolloverIsCrime>* BSTValueEventSink_HUDRolloverIsCrime_scalar_deleting_dtor(BSTValueEventSink<HUDRolloverIsCrime>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_scalar_deleting_dtor

// @f4 0x140a25be0
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_HUDRolloverIsCrime_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_scalar_deleting_dtor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_HUDRolloverIsCrime_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_scalar_deleting_dtor

// @f4 0x140a25c50
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDRolloverIsCrime {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDRolloverIsCrime(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDRolloverIsCrime

// @f4 0x140a25cc0
namespace ns_HUDCrosshair_FXCrosshairBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDCrosshair_FXCrosshairBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCrosshair_FXCrosshairBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDCrosshair_FXCrosshairBase_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDCrosshair_FXCrosshairBase_scalar_deleting_dtor

// @f4 0x140a25d20
namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};


struct BSGFxShaderFXTarget
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct FXCrosshairTicks
{
	char pad00[0xb0];
	Memberb0 Tick_Up_mc;
	BSGFxShaderFXTarget Tick_Down_mc;
	BSGFxShaderFXTarget Tick_Left_mc;
	Member2c0 Tick_Right_mc;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

FXCrosshairTicks* HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_scalar_deleting_dtor(FXCrosshairTicks* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->Tick_Right_mc);
	BSGFxShaderFXTarget_dtor(&apThis->Tick_Left_mc);
	BSGFxShaderFXTarget_dtor(&apThis->Tick_Down_mc);
	BSGFxShaderFXTarget_dtor(&apThis->Tick_Up_mc);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_HUDCrosshair_FXCrosshairBase_FXCrosshairTicks_scalar_deleting_dtor

// @f4 0x140a25db0
namespace ns_HUDCrosshair_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDCrosshair_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCrosshair_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDCrosshair_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDCrosshair_scalar_deleting_dtor

// @f4 0x140a25e10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_Add

// @f4 0x140a25e70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDRolloverIsCrime {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDRolloverIsCrime(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_HUDRolloverIsCrime

// @f4 0x140a25ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_HUDRolloverIsCrime(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDRolloverIsCrime

// @f4 0x140a25f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_HUDRolloverIsCrime(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a25f50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverIsCrimePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_Clear

// @f4 0x140a25f80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDRolloverIsCrime {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDRolloverIsCrime

// @f4 0x140a25fb0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_CopyEventData {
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
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_CopyEventData

// @f4 0x140a26050  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_CopyEventData_HUDCrosshair {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerCrosshairModeEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCrosshairModeEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace ns_BSTValueEventSink_PlayerCrosshairModeEvent_CopyEventData_HUDCrosshair

// @f4 0x140a26120  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDRolloverIsCrime {
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceHUDRolloverIsCrime* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global->~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDRolloverIsCrime

// @f4 0x140a26150  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDRolloverIsCrime {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a26180  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDRolloverIsCrime {
// BSTGlobalEvent::EventSource<HUDRolloverIsCrime>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceHUDRolloverIsCrime* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>>>>
struct BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverIsCrimeSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global->~BSTGlobalEvent_EventSourceHUDRolloverIsCrime();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDRolloverIsCrime

// @f4 0x140a261b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDRolloverIsCrime {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrimeSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverIsCrime();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDRolloverIsCrime

// @f4 0x140a261e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverIsCrime_BSTArrayHeapAllocator_MoveItems

// @f4 0x140a26210  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDRolloverIsCrime {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_HUDRolloverIsCrime(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_HUDRolloverIsCrime

// @f4 0x140a26240  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_Notify

// @f4 0x140a26540  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_OnEventReceived {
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

// src: reasoned name (BSTValueEventSink<HUDRolloverIsCrime>, called from its ProcessEvent at 0x140a265e0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_HUDRolloverIsCrime_OnEventReceived(ValueEventSinkFields<HUDRolloverIsCrime>* sink, const OptionalEventValue<HUDRolloverIsCrime>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_OnEventReceived

// @f4 0x140a265e0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDRolloverIsCrime_ProcessEvent {
void BSTValueEventSink_HUDRolloverIsCrime_OnEventReceived();

int BSTValueEventSink_HUDRolloverIsCrime_ProcessEvent()
{
    BSTValueEventSink_HUDRolloverIsCrime_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverIsCrime_ProcessEvent

// @f4 0x140a265f0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ProcessEvent {
// Object owned through a global pointer; slot 0 destroys it.
class OwnedObject
{
public:
    virtual void Destroy(bool freeMemory);
};

extern OwnedObject* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;

struct EventSourceData;

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(EventSourceData* data, void* source);

// Global event source (BSTGlobalEvent::EventSource<HUDRolloverIsCrime>).  src: RTTI (vtable owner)
class GlobalEventSource
{
public:
    virtual void Slot00();
    virtual uint32_t BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ProcessEvent(void* unused, EventSourceData* data);
};

// Hands itself to the data handler, then destroys the global instance; always returns 0.
uint32_t GlobalEventSource::BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ProcessEvent(void* arEvent, EventSourceData* apEventSource)
{
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = 0;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ProcessEvent

// @f4 0x140a26630  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDRolloverIsCrime {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};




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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverIsCrime = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDRolloverIsCrime

// @f4 0x140a26740  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDRolloverIsCrime_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_HUDRolloverIsCrime_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_HUDRolloverIsCrime_RegisterSink

// @f4 0x140a268f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDRolloverIsCrime {
void BSTArray_RemoveFast_BSTEventSink_HUDRolloverIsCrime(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDRolloverIsCrime

// @f4 0x140a26950  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverIsCrime(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a269b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDRolloverIsCrime_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDRolloverIsCrime(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_HUDRolloverIsCrime(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDRolloverIsCrime_UnregisterSink

// @f4 0x142a79620  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCrosshair {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCrosshair();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCrosshair() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCrosshair);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCrosshair

// @f4 0x142a79650  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDCrosshair()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a79660  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a796b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair

// @f4 0x142a796c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair

// @f4 0x142a796d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair

// @f4 0x142a796e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDCrosshair {
extern float DEG_1_HUDCrosshair;
extern float real_41700000;
extern float DEG_15_HUDCrosshair;

void init_DEG_15_HUDCrosshair()
{
	DEG_15_HUDCrosshair = real_41700000 * DEG_1_HUDCrosshair;
}
}   // namespace ns_init_DEG_15_HUDCrosshair

// @f4 0x142a79700  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDCrosshair;
extern float DEG_1_HUDCrosshair;

void init_DEG_1_HUDCrosshair()
{
    DEG_1_HUDCrosshair = DEG_TO_RAD_HUDCrosshair;
}

// @f4 0x142a79720  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDCrosshair[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDCrosshair()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDCrosshair, 0);
}

// @f4 0x142a79730  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCrosshair {
extern float fHk2BSScaleSC_HUDCrosshair;
extern float fBS2HkScaleSC_HUDCrosshair;

float init_bhkConvert_fBS2HkScaleSC_HUDCrosshair()
{
    fBS2HkScaleSC_HUDCrosshair = 1.0f / fHk2BSScaleSC_HUDCrosshair;
    return 1.0f / fHk2BSScaleSC_HUDCrosshair;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCrosshair

// @f4 0x142a797c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCrosshair {
extern float DEG_15_HUDCrosshair;
extern float fMaxAngleToConsiderForwardC_HUDCrosshair;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCrosshair()
{
    fMaxAngleToConsiderForwardC_HUDCrosshair = DEG_15_HUDCrosshair;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCrosshair

// @f4 0x142a797e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDCrosshair {
extern float DEG_1_HUDCrosshair;
extern float fSmallAngleS_HUDCrosshair;

void init_Movement_Constants_fSmallAngleS_HUDCrosshair()
{
    fSmallAngleS_HUDCrosshair = DEG_1_HUDCrosshair;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDCrosshair

// @f4 0x142a79800  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCrosshair {
extern float DEG_1_HUDCrosshair;
extern float fSmallAngleSpeedS_HUDCrosshair;

void init_Movement_Constants_fSmallAngleSpeedS_HUDCrosshair()
{
    fSmallAngleSpeedS_HUDCrosshair = DEG_1_HUDCrosshair;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCrosshair

// @f4 0x142a79820  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCrosshair {
extern float fBS2HkScaleSC_HUDCrosshair;
extern float vBS2HkScaleSC_HUDCrosshair;
extern float vBS2HkScaleSC_m128_f32_1_HUDCrosshair;
extern float vBS2HkScaleSC_m128_f32_2_HUDCrosshair;

void init_bhkConvert_vBS2HkScaleSC_HUDCrosshair()
{
	vBS2HkScaleSC_HUDCrosshair = fBS2HkScaleSC_HUDCrosshair;
	vBS2HkScaleSC_m128_f32_1_HUDCrosshair = fBS2HkScaleSC_HUDCrosshair;
	vBS2HkScaleSC_m128_f32_2_HUDCrosshair = fBS2HkScaleSC_HUDCrosshair;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCrosshair

// @f4 0x142a79850  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCrosshair {
extern float fHk2BSScaleSC_HUDCrosshair;
extern float vHk2BSScaleSC_HUDCrosshair;
extern float vHk2BSScaleSC_m128_f32_1_HUDCrosshair;
extern float vHk2BSScaleSC_m128_f32_2_HUDCrosshair;

void init_bhkConvert_vHk2BSScaleSC_HUDCrosshair()
{
	vHk2BSScaleSC_HUDCrosshair = fHk2BSScaleSC_HUDCrosshair;
	vHk2BSScaleSC_m128_f32_1_HUDCrosshair = fHk2BSScaleSC_HUDCrosshair;
	vHk2BSScaleSC_m128_f32_2_HUDCrosshair = fHk2BSScaleSC_HUDCrosshair;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCrosshair

// @f4 0x142bc8670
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

// @f4 0x142bc86d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCrosshair

// @f4 0x142bc86e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCrosshair

// @f4 0x142bc86f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCrosshair

// @f4 0x142bc8700
namespace ns_atexit_nsFlashCrosshair_QCSActivate_ActivateStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivateStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSActivate_ActivateStr() { BSFixedStringCS_dtor(&ActivateStr); }
}   // namespace ns_atexit_nsFlashCrosshair_QCSActivate_ActivateStr

// @f4 0x142bc8710
namespace ns_atexit_nsFlashCrosshair_QCSCommand_CommandStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSCommand_CommandStr() { BSFixedStringCS_dtor(&CommandStr); }
}   // namespace ns_atexit_nsFlashCrosshair_QCSCommand_CommandStr

// @f4 0x142bc8720
namespace ns_atexit_nsFlashCrosshair_QCSDot_DotStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DotStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSDot_DotStr() { BSFixedStringCS_dtor(&DotStr); }
}   // namespace ns_atexit_nsFlashCrosshair_QCSDot_DotStr

// @f4 0x142bc8730
namespace ns_atexit_nsFlashCrosshair_QCSNone_NoneStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoneStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSNone_NoneStr() { BSFixedStringCS_dtor(&NoneStr); }
}   // namespace ns_atexit_nsFlashCrosshair_QCSNone_NoneStr

// @f4 0x142bc8740
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StandardStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSStandard_StandardStr() { BSFixedStringCS_dtor(&StandardStr); }

// @f4 0x142bc8790
namespace ns_atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char requestedStateStr;
void BSFixedStringCS_dtor(void *object);

void atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr() { BSFixedStringCS_dtor(&requestedStateStr); }
}   // namespace ns_atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr
