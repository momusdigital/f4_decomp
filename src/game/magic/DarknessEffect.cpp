// Functions of game/magic/DarknessEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c59fc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DarknessEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DarknessEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DarknessEffect_lambda_3917b636_operator_call

// @f4 0x140c5a010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DarknessEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DarknessEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_DarknessEffect_lambda_4b841932_operator_call

// @f4 0x140c5a060  game/magic/DarknessEffect.cpp:37
namespace ns_DarknessEffect_ctor {
// vftable of DarknessEffect.  src: RTTI
extern const void* const DarknessEffect_vftable[];

struct DarknessEffect {
    const void* const* vftable;

    DarknessEffect* DarknessEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(DarknessEffect* effect);

// src: RTTI - DarknessEffect constructor.
DarknessEffect* DarknessEffect::DarknessEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = DarknessEffect_vftable;
    return this;
}
}   // namespace ns_DarknessEffect_ctor

// @f4 0x140c5a090  game/magic/DarknessEffect.cpp:86
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DarknessEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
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
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DarknessEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c5a200  game/magic/DarknessEffect.cpp:64
struct Menu;
struct MenuSource;
struct Movie;
struct MovieTarget;
struct MovieProperty;

struct MovieDispatch {
    void* movieMethods[140];
    MovieTarget* (*getTarget)(Movie*);
};

struct PropertyProvider;

struct PropertyDispatch {
    void* destroy;
    float (*readNumber)(PropertyProvider*, const MovieProperty*);
};

struct PropertyProvider {
    const PropertyDispatch* dispatch;
};

struct Movie {
    const MovieDispatch* dispatch;
    std::aligned_storage<0x50, 8>::type movieState;
    PropertyProvider properties;
};

struct Menu {
    std::aligned_storage<0x58, 8>::type menuState;
    MenuSource* source;
    std::aligned_storage<0x38, 8>::type propertyState;
    const MovieProperty* property;
};

void ValueModifierEffect_Finish(Menu*);
Movie* MagicTarget_GetTargetAsActor(MenuSource*);
void BSShaderManager_RecursiveSetForcedDarkness(MovieTarget*, float);

void DarknessEffect_Finish(Menu* menu)
{
    ValueModifierEffect_Finish(menu);
    if (menu->source) {
        Movie* movie = MagicTarget_GetTargetAsActor(menu->source);
        if (movie && movie->dispatch->getTarget(movie)) {
            const float percent = movie->properties.dispatch->readNumber(&movie->properties, menu->property);
            float opacity = 1.0f - percent * 0.01f;
            if (!(opacity >= 0.0f))
                opacity = 0.0f;
            else if (opacity > 1.0f)
                opacity = 1.0f;
            BSShaderManager_RecursiveSetForcedDarkness(movie->dispatch->getTarget(movie), opacity);
        }
    }
}

// @f4 0x140c5a2c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DarknessEffect_lambda_de44e442_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DarknessEffect_lambda_de44e442_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DarknessEffect_lambda_de44e442_operator_call

// @f4 0x140c5a340  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DarknessEffect_lambda_6f99454c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DarknessEffect_lambda_6f99454c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DarknessEffect_lambda_6f99454c_operator_call

// @f4 0x140c5a3d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DarknessEffect_lambda_59fbdf6a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DarknessEffect_lambda_59fbdf6a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DarknessEffect_lambda_59fbdf6a_operator_call

// @f4 0x140c5a3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DarknessEffect_lambda_59fbdf6a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DarknessEffect_lambda_59fbdf6a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DarknessEffect_lambda_59fbdf6a_helper_func_cdecl

// @f4 0x140c5a440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DarknessEffect_lambda_5cbae24d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DarknessEffect_lambda_5cbae24d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DarknessEffect_lambda_5cbae24d_operator_call

// @f4 0x140c5a490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DarknessEffect_lambda_5cbae24d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DarknessEffect_lambda_5cbae24d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DarknessEffect_lambda_5cbae24d_helper_func_cdecl

// @f4 0x140c5a500
namespace ns_DarknessEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DarknessEffect;

void ActiveEffect_dtor(DarknessEffect* object);  // DarknessEffect's destructor

// src: RTTI (slot 0 of DarknessEffect's vtable, .?AVDarknessEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DarknessEffect* object, unsigned int flags)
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
}   // namespace ns_DarknessEffect_scalar_deleting_dtor

// @f4 0x142a952c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DarknessEffect

// @f4 0x142a952f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DarknessEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect

// @f4 0x142a95310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect

// @f4 0x142a95320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect

// @f4 0x142a95330  bscore/bscoremath.h:47
extern float DEG_1_DarknessEffect;
extern float real_41700000;
extern float DEG_15_DarknessEffect;

void init_DEG_15_DarknessEffect()
{
	DEG_15_DarknessEffect = real_41700000 * DEG_1_DarknessEffect;
}

// @f4 0x142a95350  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DarknessEffect {
extern float DEG_TO_RAD_DarknessEffect;
extern float DEG_1_DarknessEffect;

void init_DEG_1_DarknessEffect()
{
    DEG_1_DarknessEffect = DEG_TO_RAD_DarknessEffect;
}
}   // namespace ns_init_DEG_1_DarknessEffect

// @f4 0x142a95370  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DarknessEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DarknessEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DarknessEffect, 0);
}

// @f4 0x142a95380  game/magic/DarknessEffect.cpp:29
extern unsigned char darknessRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void DarknessEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_darknessRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(darknessRegistrar, EffectArchetypes::DARKNESS, DarknessEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}

// @f4 0x142a953b0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_DarknessEffect;
extern float fBS2HkScaleSC_DarknessEffect;

float init_bhkConvert_fBS2HkScaleSC_DarknessEffect()
{
    fBS2HkScaleSC_DarknessEffect = 1.0f / fHk2BSScaleSC_DarknessEffect;
    return 1.0f / fHk2BSScaleSC_DarknessEffect;
}

// @f4 0x142a953d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect {
extern float DEG_15_DarknessEffect;
extern float fMaxAngleToConsiderForwardC_DarknessEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect()
{
    fMaxAngleToConsiderForwardC_DarknessEffect = DEG_15_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DarknessEffect

// @f4 0x142a953f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DarknessEffect {
extern float DEG_1_DarknessEffect;
extern float fSmallAngleS_DarknessEffect;

void init_Movement_Constants_fSmallAngleS_DarknessEffect()
{
    fSmallAngleS_DarknessEffect = DEG_1_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DarknessEffect

// @f4 0x142a95410  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect {
extern float DEG_1_DarknessEffect;
extern float fSmallAngleSpeedS_DarknessEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect()
{
    fSmallAngleSpeedS_DarknessEffect = DEG_1_DarknessEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DarknessEffect

// @f4 0x142a95430  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_DarknessEffect;
extern float vBS2HkScaleSC_DarknessEffect;
extern float vBS2HkScaleSC_m128_f32_1_DarknessEffect;
extern float vBS2HkScaleSC_m128_f32_2_DarknessEffect;

void init_bhkConvert_vBS2HkScaleSC_DarknessEffect()
{
	vBS2HkScaleSC_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
	vBS2HkScaleSC_m128_f32_1_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
	vBS2HkScaleSC_m128_f32_2_DarknessEffect = fBS2HkScaleSC_DarknessEffect;
}

// @f4 0x142a95460  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DarknessEffect {
extern float fHk2BSScaleSC_DarknessEffect;
extern float vHk2BSScaleSC_DarknessEffect;
extern float vHk2BSScaleSC_m128_f32_1_DarknessEffect;
extern float vHk2BSScaleSC_m128_f32_2_DarknessEffect;

void init_bhkConvert_vHk2BSScaleSC_DarknessEffect()
{
	vHk2BSScaleSC_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
	vHk2BSScaleSC_m128_f32_1_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
	vHk2BSScaleSC_m128_f32_2_DarknessEffect = fHk2BSScaleSC_DarknessEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DarknessEffect

// @f4 0x142bd4d20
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

// @f4 0x142bd4d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DarknessEffect

// @f4 0x142bd4d90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DarknessEffect()
{
}

// @f4 0x142bd4da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DarknessEffect
