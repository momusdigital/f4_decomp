// Functions of game/magic/LockEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "MagicTarget.h"
#include "ENUM_FORM_ID.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c62790  game/magic/LockEffect.cpp:49
namespace ns_LockEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const LockEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* LockEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::LockEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = LockEffect_vftable;
    return this;
}
}   // namespace ns_LockEffect_ctor

// @f4 0x140c627c0  game/magic/LockEffect.cpp:84
namespace ns_LockEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* LockEffect_vftable[];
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
        obj->vtbl = LockEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_LockEffect_Instantiate

// @f4 0x140c62880  game/magic/LockEffect.cpp:55
struct Lock{char level;unsigned char field01;unsigned short field02;unsigned field04;void* field08;unsigned char flags;void REFR_LOCK_SetLocked(bool);};struct Parent{Lock* TESObjectREFR_GetLock();Lock* TESObjectREFR_AddLock();void TESObjectREFR_AddLockChange();};struct Target{virtual void v0();virtual void v1();virtual Parent* GetParent();virtual bool IsActor();};struct Effect{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Target* target;void ActiveEffect_Dispel(bool);float ActiveEffect_GetMagnitude();void LockEffect_Start();};void Effect::LockEffect_Start(){Parent* parent=target->GetParent();if(!parent || target->IsActor())return;Lock* lock=parent->TESObjectREFR_GetLock();if(lock && (!(lock->flags&2)||(lock->flags&1))){ActiveEffect_Dispel(false);return;}lock=parent->TESObjectREFR_AddLock();lock->level=(char)ActiveEffect_GetMagnitude();lock->field08=0;lock->flags=2;lock->REFR_LOCK_SetLocked(true);parent->TESObjectREFR_AddLockChange();}

// @f4 0x140c62930  game/magic/LockEffect.cpp:35
namespace ns_CheckLockEffectTarget {

struct CheckTargetArgs
{
    MagicTarget* pTarget;   // 0x00
    char pad008[0x28];
};

extern "C" bool TESObjectREFR_IsReferenceFormType(int a1);

// src: PC_PDB_2019 0x140c62930
bool CheckLockEffectTarget(CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget->GetTargetStatsObject() != NULL && !arArgs.pTarget->MagicTargetIsActor())
    {
        if (TESObjectREFR_IsReferenceFormType(DOOR_ID) || TESObjectREFR_IsReferenceFormType(CONT_ID))
            return true;
    }
    return false;
}
}   // namespace ns_CheckLockEffectTarget

// @f4 0x140c629a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LockEffect_lambda_74a8fd3a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool LockEffect_lambda_74a8fd3a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LockEffect_lambda_74a8fd3a_operator_call

// @f4 0x140c62a20  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool LockEffect_lambda_b467c4de_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c62ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockEffect_lambda_ff45460a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LockEffect_lambda_ff45460a_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LockEffect_lambda_ff45460a_operator_call

// @f4 0x140c62b00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockEffect_lambda_ff45460a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LockEffect_lambda_ff45460a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LockEffect_lambda_ff45460a_helper_func_cdecl

// @f4 0x140c62b80  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LockEffect_lambda_5dabd6a3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c62ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockEffect_lambda_5dabd6a3_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LockEffect_lambda_5dabd6a3_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LockEffect_lambda_5dabd6a3_helper_func_cdecl

// @f4 0x140c62c00
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class LockEffect;

void ActiveEffect_dtor(LockEffect* object);  // LockEffect's destructor

// src: RTTI (slot 0 of LockEffect's vtable, .?AVLockEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LockEffect* object, unsigned int flags)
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

// @f4 0x142a96900  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect

// @f4 0x142a96930  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LockEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect

// @f4 0x142a96950  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockEffect);
}

// @f4 0x142a96960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect

// @f4 0x142a96970  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_LockEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LockEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LockEffect, 0);
}

// @f4 0x142a96980  game/magic/LockEffect.cpp:41
namespace ns_init_lockRegistrar {
extern unsigned char lockRegistrar[];

void LockEffect_Instantiate();
void CheckLockEffectTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lockRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(lockRegistrar, EffectArchetypes::LOCK, LockEffect_Instantiate, 0, CheckLockEffectTarget);
}
}   // namespace ns_init_lockRegistrar

// @f4 0x142bd53e0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockEffect()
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

// @f4 0x142bd5440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockEffect

// @f4 0x142bd5450
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockEffect()
{
}

// @f4 0x142bd5460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockEffect
