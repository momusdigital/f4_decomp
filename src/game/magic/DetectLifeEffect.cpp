// Functions of game/magic/DetectLifeEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5a5d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectLifeEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DetectLifeEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DetectLifeEffect_lambda_3917b636_operator_call

// @f4 0x140c5a620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectLifeEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DetectLifeEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DetectLifeEffect_lambda_4b841932_operator_call

// @f4 0x140c5a680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectLifeEffect_lambda_96280a2d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DetectLifeEffect_lambda_96280a2d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DetectLifeEffect_lambda_96280a2d_operator_call

// @f4 0x140c5a700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectLifeEffect_lambda_03b36e3e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DetectLifeEffect_lambda_03b36e3e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DetectLifeEffect_lambda_03b36e3e_operator_call

// @f4 0x140c5a790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectLifeEffect_lambda_2c730d12_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DetectLifeEffect_lambda_2c730d12_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DetectLifeEffect_lambda_2c730d12_operator_call

// @f4 0x140c5a7b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectLifeEffect_lambda_2c730d12_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DetectLifeEffect_lambda_2c730d12_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DetectLifeEffect_lambda_2c730d12_helper_func_cdecl

// @f4 0x140c5a800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectLifeEffect_lambda_6684f2bd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DetectLifeEffect_lambda_6684f2bd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DetectLifeEffect_lambda_6684f2bd_operator_call

// @f4 0x140c5a850  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DetectLifeEffect_lambda_6684f2bd_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c5a8b0  game/magic/DetectLifeEffect.cpp:33
namespace ns_DetectLifeEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DetectLifeEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DetectLifeEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DetectLifeEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = DetectLifeEffect_vftable;
    return this;
}
}   // namespace ns_DetectLifeEffect_ctor

// @f4 0x140c5a8f0
namespace ns_DetectLifeEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DetectLifeEffect;

void ActiveEffect_dtor(DetectLifeEffect* object);  // DetectLifeEffect's destructor

// src: RTTI (slot 0 of DetectLifeEffect's vtable, .?AVDetectLifeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DetectLifeEffect* object, unsigned int flags)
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
}   // namespace ns_DetectLifeEffect_scalar_deleting_dtor

// @f4 0x140c5a950  game/magic/DetectLifeEffect.cpp:72
namespace ns_DetectLifeEffect_CheckCustomSkillUseConditions {
uint64_t MagicTarget_GetTargetAsActor(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t TESObjectREFR_pPlayerRefr;

bool DetectLifeEffect_CheckCustomSkillUseConditions(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint64_t targetAsActor = MagicTarget_GetTargetAsActor(value1, arg2, arg3, arg4);
    const uint64_t value3 = TESObjectREFR_pPlayerRefr;
    return targetAsActor != value3;
}
}   // namespace ns_DetectLifeEffect_CheckCustomSkillUseConditions

// @f4 0x140c5a970  game/magic/DetectLifeEffect.cpp:53
namespace ns_DetectLifeEffect_CheckTarget {
struct CheckTargetArgs;

struct CheckTargetArgs
{
	unsigned __int64 pTarget;
	unsigned __int64 pCaster;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char DetectLifeEffect_CheckTarget(CheckTargetArgs* arArgs)
{
	unsigned __int64 v0 = arArgs->pCaster;
	if (v0)
	{
	if (v0 == TESObjectREFR_pPlayerRefr)
	{
	unsigned __int64 v1 = arArgs->pTarget;
	if (v1)
	{
	unsigned __int64 targetAsActor = MagicTarget_GetTargetAsActor(v1);
	if (targetAsActor)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_DetectLifeEffect_CheckTarget

// @f4 0x140c5a9b0  game/magic/DetectLifeEffect.cpp:42
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DetectLifeEffect_vftable[];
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
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DetectLifeEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c5aa70  game/magic/DetectLifeEffect.cpp:62
void ActiveEffect_DoStandardCustomSkillUsage();

void DetectLifeEffect_Update(void)
{
    ActiveEffect_DoStandardCustomSkillUsage();
    return;
}

// @f4 0x142a95490  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectLifeEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectLifeEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectLifeEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectLifeEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectLifeEffect

// @f4 0x142a954c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DetectLifeEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a954d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect

// @f4 0x142a954e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect

// @f4 0x142a954f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect);
}

// @f4 0x142a95500  game/magic/DetectLifeEffect.cpp:84
namespace ns_init_DetectLifeEffect_Registrar {
extern unsigned char DetectLifeEffect_Registrar[];

void DetectLifeEffect_CheckTarget();
void DetectLifeEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_DetectLifeEffect_Registrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DetectLifeEffect_Registrar, EffectArchetypes::DETECT_LIFE, DetectLifeEffect_Instantiate, 0, DetectLifeEffect_CheckTarget);
}
}   // namespace ns_init_DetectLifeEffect_Registrar

// @f4 0x142a95530  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DetectLifeEffect {
extern float DEG_1_DetectLifeEffect;
extern float real_41700000;
extern float DEG_15_DetectLifeEffect;

void init_DEG_15_DetectLifeEffect()
{
	DEG_15_DetectLifeEffect = real_41700000 * DEG_1_DetectLifeEffect;
}
}   // namespace ns_init_DEG_15_DetectLifeEffect

// @f4 0x142a95550  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DetectLifeEffect {
extern float DEG_TO_RAD_DetectLifeEffect;
extern float DEG_1_DetectLifeEffect;

void init_DEG_1_DetectLifeEffect()
{
    DEG_1_DetectLifeEffect = DEG_TO_RAD_DetectLifeEffect;
}
}   // namespace ns_init_DEG_1_DetectLifeEffect

// @f4 0x142a95570  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DetectLifeEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DetectLifeEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DetectLifeEffect, 0);
}

// @f4 0x142a95580  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DetectLifeEffect {
extern float fHk2BSScaleSC_DetectLifeEffect;
extern float fBS2HkScaleSC_DetectLifeEffect;

float init_bhkConvert_fBS2HkScaleSC_DetectLifeEffect()
{
    fBS2HkScaleSC_DetectLifeEffect = 1.0f / fHk2BSScaleSC_DetectLifeEffect;
    return 1.0f / fHk2BSScaleSC_DetectLifeEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DetectLifeEffect

// @f4 0x142a955a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DetectLifeEffect {
extern float DEG_15_DetectLifeEffect;
extern float fMaxAngleToConsiderForwardC_DetectLifeEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DetectLifeEffect()
{
    fMaxAngleToConsiderForwardC_DetectLifeEffect = DEG_15_DetectLifeEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DetectLifeEffect

// @f4 0x142a955c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DetectLifeEffect {
extern float DEG_1_DetectLifeEffect;
extern float fSmallAngleS_DetectLifeEffect;

void init_Movement_Constants_fSmallAngleS_DetectLifeEffect()
{
    fSmallAngleS_DetectLifeEffect = DEG_1_DetectLifeEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DetectLifeEffect

// @f4 0x142a955e0  bspathfinding/MovementDefines.h:208
extern float DEG_1_DetectLifeEffect;
extern float fSmallAngleSpeedS_DetectLifeEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DetectLifeEffect()
{
    fSmallAngleSpeedS_DetectLifeEffect = DEG_1_DetectLifeEffect;
}

// @f4 0x142a95600  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DetectLifeEffect {
extern float fBS2HkScaleSC_DetectLifeEffect;
extern float vBS2HkScaleSC_DetectLifeEffect;
extern float vBS2HkScaleSC_m128_f32_1_DetectLifeEffect;
extern float vBS2HkScaleSC_m128_f32_2_DetectLifeEffect;

void init_bhkConvert_vBS2HkScaleSC_DetectLifeEffect()
{
	vBS2HkScaleSC_DetectLifeEffect = fBS2HkScaleSC_DetectLifeEffect;
	vBS2HkScaleSC_m128_f32_1_DetectLifeEffect = fBS2HkScaleSC_DetectLifeEffect;
	vBS2HkScaleSC_m128_f32_2_DetectLifeEffect = fBS2HkScaleSC_DetectLifeEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DetectLifeEffect

// @f4 0x142a95630  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DetectLifeEffect {
extern float fHk2BSScaleSC_DetectLifeEffect;
extern float vHk2BSScaleSC_DetectLifeEffect;
extern float vHk2BSScaleSC_m128_f32_1_DetectLifeEffect;
extern float vHk2BSScaleSC_m128_f32_2_DetectLifeEffect;

void init_bhkConvert_vHk2BSScaleSC_DetectLifeEffect()
{
	vHk2BSScaleSC_DetectLifeEffect = fHk2BSScaleSC_DetectLifeEffect;
	vHk2BSScaleSC_m128_f32_1_DetectLifeEffect = fHk2BSScaleSC_DetectLifeEffect;
	vHk2BSScaleSC_m128_f32_2_DetectLifeEffect = fHk2BSScaleSC_DetectLifeEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DetectLifeEffect

// @f4 0x142bd4db0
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

// @f4 0x142bd4e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectLifeEffect

// @f4 0x142bd4e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectLifeEffect

// @f4 0x142bd4e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectLifeEffect
