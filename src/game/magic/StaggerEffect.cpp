// Functions of game/magic/StaggerEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include "shared/DispatchObject.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c840e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StaggerEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StaggerEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StaggerEffect_lambda_3917b636_operator_call

// @f4 0x140c84130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StaggerEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StaggerEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StaggerEffect_lambda_4b841932_operator_call

// @f4 0x140c84180  game/magic/StaggerEffect.cpp:42
namespace ns_StaggerEffect_ctor {
extern const char StaggerEffect_vftable[];
void ActiveEffect_ctor(DispatchObject* self);

DispatchObject* StaggerEffect_ctor(DispatchObject* self)
{
    ActiveEffect_ctor(self);
    self->dispatch = StaggerEffect_vftable;
    return self;
}
}   // namespace ns_StaggerEffect_ctor

// @f4 0x140c841b0  game/magic/StaggerEffect.cpp:74
namespace ns_StaggerEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* StaggerEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* apCaster, void* apSpell, void* apEffect) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, apCaster, apSpell, apEffect);
        obj->vtbl = StaggerEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_StaggerEffect_Instantiate

// @f4 0x140c84270  game/magic/StaggerEffect.cpp:49
namespace ns_StaggerEffect_CheckTarget {
// StaggerEffect_CheckTarget: tests a holder's object for a blocking state.

struct Vtbl
{
    uint8_t pad[0x600];
    bool (__fastcall *fn)(void *self, int arg);
};

struct Inner
{
    Vtbl *table;
    uint8_t pad[0x130 - 8];
    uint32_t flags;
};

struct CheckTargetArgs
{
    Inner *pTarget;
};

extern Inner *MagicTarget_GetTargetAsActor(Inner *a);

bool StaggerEffect_CheckTarget(CheckTargetArgs *arArgs)
{
    Inner *a = arArgs->pTarget;
    Inner *b = a ? MagicTarget_GetTargetAsActor(a) : nullptr;
    return b && !b->table->fn(b, 0) && (b->flags & 0x1e0000) != 0x20000;
}
}   // namespace ns_StaggerEffect_CheckTarget

// @f4 0x140c843c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StaggerEffect_lambda_600bb910_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StaggerEffect_lambda_600bb910_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StaggerEffect_lambda_600bb910_operator_call

// @f4 0x140c84440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StaggerEffect_lambda_44c8e0a3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StaggerEffect_lambda_44c8e0a3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StaggerEffect_lambda_44c8e0a3_operator_call

// @f4 0x140c844d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StaggerEffect_lambda_29587043_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StaggerEffect_lambda_29587043_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StaggerEffect_lambda_29587043_operator_call

// @f4 0x140c84520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StaggerEffect_lambda_29587043_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StaggerEffect_lambda_29587043_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_StaggerEffect_lambda_29587043_helper_func_cdecl

// @f4 0x140c845a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StaggerEffect_lambda_07621fd4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StaggerEffect_lambda_07621fd4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StaggerEffect_lambda_07621fd4_operator_call

// @f4 0x140c845c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StaggerEffect_lambda_07621fd4_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StaggerEffect_lambda_07621fd4_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StaggerEffect_lambda_07621fd4_helper_func_cdecl

// @f4 0x140c845f0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class StaggerEffect;

void ActiveEffect_dtor(StaggerEffect* object);  // StaggerEffect's destructor

// src: RTTI (slot 0 of StaggerEffect's vtable, .?AVStaggerEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StaggerEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x142a988d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect

// @f4 0x142a98900  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StaggerEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect

// @f4 0x142a98920  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect);
}

// @f4 0x142a98930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect

// @f4 0x142a98940  bscore/bscoremath.h:47
namespace ns_init_DEG_15_StaggerEffect {
extern float DEG_1_StaggerEffect;
extern float real_41700000;
extern float DEG_15_StaggerEffect;

void init_DEG_15_StaggerEffect()
{
	DEG_15_StaggerEffect = real_41700000 * DEG_1_StaggerEffect;
}
}   // namespace ns_init_DEG_15_StaggerEffect

// @f4 0x142a98960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_StaggerEffect {
extern float DEG_TO_RAD_StaggerEffect;
extern float DEG_1_StaggerEffect;

void init_DEG_1_StaggerEffect()
{
    DEG_1_StaggerEffect = DEG_TO_RAD_StaggerEffect;
}
}   // namespace ns_init_DEG_1_StaggerEffect

// @f4 0x142a98980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StaggerEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StaggerEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StaggerEffect, 0);
}

// @f4 0x142a98990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_StaggerEffect {
extern float fHk2BSScaleSC_StaggerEffect;
extern float fBS2HkScaleSC_StaggerEffect;

float init_bhkConvert_fBS2HkScaleSC_StaggerEffect()
{
    fBS2HkScaleSC_StaggerEffect = 1.0f / fHk2BSScaleSC_StaggerEffect;
    return 1.0f / fHk2BSScaleSC_StaggerEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StaggerEffect

// @f4 0x142a989b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StaggerEffect {
extern float DEG_15_StaggerEffect;
extern float fMaxAngleToConsiderForwardC_StaggerEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StaggerEffect()
{
    fMaxAngleToConsiderForwardC_StaggerEffect = DEG_15_StaggerEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StaggerEffect

// @f4 0x142a989d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_StaggerEffect {
extern float DEG_1_StaggerEffect;
extern float fSmallAngleS_StaggerEffect;

void init_Movement_Constants_fSmallAngleS_StaggerEffect()
{
    fSmallAngleS_StaggerEffect = DEG_1_StaggerEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StaggerEffect

// @f4 0x142a989f0  bspathfinding/MovementDefines.h:208
extern float DEG_1_StaggerEffect;
extern float fSmallAngleSpeedS_StaggerEffect;

void init_Movement_Constants_fSmallAngleSpeedS_StaggerEffect()
{
    fSmallAngleSpeedS_StaggerEffect = DEG_1_StaggerEffect;
}

// @f4 0x142a98a10  game/magic/StaggerEffect.cpp:34
namespace ns_init_staggerRegistrar {
extern unsigned char staggerRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StaggerEffect_Instantiate();
void StaggerEffect_CheckTarget();

void init_staggerRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(staggerRegistrar, EffectArchetypes::STAGGER, StaggerEffect_Instantiate, 0, StaggerEffect_CheckTarget);
}
}   // namespace ns_init_staggerRegistrar

// @f4 0x142a98a40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_StaggerEffect {
extern float fBS2HkScaleSC_StaggerEffect;
extern float vBS2HkScaleSC_StaggerEffect;
extern float vBS2HkScaleSC_m128_f32_1_StaggerEffect;
extern float vBS2HkScaleSC_m128_f32_2_StaggerEffect;

void init_bhkConvert_vBS2HkScaleSC_StaggerEffect()
{
	vBS2HkScaleSC_StaggerEffect = fBS2HkScaleSC_StaggerEffect;
	vBS2HkScaleSC_m128_f32_1_StaggerEffect = fBS2HkScaleSC_StaggerEffect;
	vBS2HkScaleSC_m128_f32_2_StaggerEffect = fBS2HkScaleSC_StaggerEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StaggerEffect

// @f4 0x142a98a70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_StaggerEffect {
extern float fHk2BSScaleSC_StaggerEffect;
extern float vHk2BSScaleSC_StaggerEffect;
extern float vHk2BSScaleSC_m128_f32_1_StaggerEffect;
extern float vHk2BSScaleSC_m128_f32_2_StaggerEffect;

void init_bhkConvert_vHk2BSScaleSC_StaggerEffect()
{
	vHk2BSScaleSC_StaggerEffect = fHk2BSScaleSC_StaggerEffect;
	vHk2BSScaleSC_m128_f32_1_StaggerEffect = fHk2BSScaleSC_StaggerEffect;
	vHk2BSScaleSC_m128_f32_2_StaggerEffect = fHk2BSScaleSC_StaggerEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StaggerEffect

// @f4 0x142bd6110
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StaggerEffect()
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

// @f4 0x142bd6170
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StaggerEffect

// @f4 0x142bd6180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StaggerEffect

// @f4 0x142bd6190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StaggerEffect
