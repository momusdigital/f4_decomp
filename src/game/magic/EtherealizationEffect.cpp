// Functions of game/magic/EtherealizationEffect in the original source (src: PDB 1.10.155).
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
#include "Actor.h"
#include "MagicTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5d430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EtherealizationEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool EtherealizationEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_EtherealizationEffect_lambda_3917b636_operator_call

// @f4 0x140c5d480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EtherealizationEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool EtherealizationEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_EtherealizationEffect_lambda_4b841932_operator_call

// @f4 0x140c5d500  game/magic/EtherealizationEffect.cpp:71
namespace ns_EtherealizationEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* EtherealizationEffect_vftable[];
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
        obj->vtbl = EtherealizationEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_EtherealizationEffect_Instantiate

// @f4 0x140c5d5c0  game/magic/EtherealizationEffect.cpp:52
class EtherealizationEffect;

// src: RTTI (slot 5 of EtherealizationEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void EtherealizationEffect_Update(EtherealizationEffect* object)
{
}

// @f4 0x140c5d5d0  game/magic/EtherealizationEffect.cpp:42
namespace ns_EtherealizationEffect_Start {
// Starts the effect: when the target is an actor, makes it a ghost.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (EtherealizationEffect)
class EtherealizationEffect : public ActiveEffect
{
public:
    void Start();
};

void EtherealizationEffect::Start()
{
    if (target)
    {
        Actor* actor = target->GetTargetAsActor();
        if (actor)
            actor->SetGhost(true);
    }
}
}   // namespace ns_EtherealizationEffect_Start

// @f4 0x140c5d600  game/magic/EtherealizationEffect.cpp:59
namespace ns_EtherealizationEffect_Finish {
// Finishes the effect: when the target is an actor, makes it no longer a ghost.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (EtherealizationEffect)
class EtherealizationEffect : public ActiveEffect
{
public:
    void Finish();
};

void EtherealizationEffect::Finish()
{
    if (target)
    {
        Actor* actor = target->GetTargetAsActor();
        if (actor)
            actor->SetGhost(false);
    }
}
}   // namespace ns_EtherealizationEffect_Finish

// @f4 0x140c5d640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EtherealizationEffect_lambda_c742d3e0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool EtherealizationEffect_lambda_c742d3e0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_EtherealizationEffect_lambda_c742d3e0_operator_call

// @f4 0x140c5d6c0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool EtherealizationEffect_lambda_6efc9884_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c5d750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EtherealizationEffect_lambda_41f6bbc3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EtherealizationEffect_lambda_41f6bbc3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EtherealizationEffect_lambda_41f6bbc3_operator_call

// @f4 0x140c5d770  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool EtherealizationEffect_lambda_41f6bbc3_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140c5d7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EtherealizationEffect_lambda_0bac9f57_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool EtherealizationEffect_lambda_0bac9f57_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_EtherealizationEffect_lambda_0bac9f57_operator_call

// @f4 0x140c5d810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EtherealizationEffect_lambda_0bac9f57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EtherealizationEffect_lambda_0bac9f57_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_EtherealizationEffect_lambda_0bac9f57_helper_func_cdecl

// @f4 0x140c5d880
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class EtherealizationEffect;

void ActiveEffect_dtor(EtherealizationEffect* object);  // EtherealizationEffect's destructor

// src: RTTI (slot 0 of EtherealizationEffect's vtable, .?AVEtherealizationEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EtherealizationEffect* object, unsigned int flags)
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

// @f4 0x142a95da0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EtherealizationEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EtherealizationEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EtherealizationEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EtherealizationEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EtherealizationEffect

// @f4 0x142a95dd0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_EtherealizationEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect

// @f4 0x142a95df0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EtherealizationEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EtherealizationEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EtherealizationEffect);
}

// @f4 0x142a95e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect

// @f4 0x142a95e10  bscore/bscoremath.h:47
extern float DEG_1_EtherealizationEffect;
extern float real_41700000;
extern float DEG_15_EtherealizationEffect;

void init_DEG_15_EtherealizationEffect()
{
	DEG_15_EtherealizationEffect = real_41700000 * DEG_1_EtherealizationEffect;
}

// @f4 0x142a95e30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_EtherealizationEffect {
extern float DEG_TO_RAD_EtherealizationEffect;
extern float DEG_1_EtherealizationEffect;

void init_DEG_1_EtherealizationEffect()
{
    DEG_1_EtherealizationEffect = DEG_TO_RAD_EtherealizationEffect;
}
}   // namespace ns_init_DEG_1_EtherealizationEffect

// @f4 0x142a95e50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_EtherealizationEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_EtherealizationEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_EtherealizationEffect, 0);
}

// @f4 0x142a95e60  game/magic/EtherealizationEffect.cpp:28
extern unsigned char ehterealizeRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void EtherealizationEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_ehterealizeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(ehterealizeRegistrar, EffectArchetypes::ETHEREALIZE, EtherealizationEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}

// @f4 0x142a95e90  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_EtherealizationEffect;
extern float fBS2HkScaleSC_EtherealizationEffect;

float init_bhkConvert_fBS2HkScaleSC_EtherealizationEffect()
{
    fBS2HkScaleSC_EtherealizationEffect = 1.0f / fHk2BSScaleSC_EtherealizationEffect;
    return 1.0f / fHk2BSScaleSC_EtherealizationEffect;
}

// @f4 0x142a95eb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EtherealizationEffect {
extern float DEG_15_EtherealizationEffect;
extern float fMaxAngleToConsiderForwardC_EtherealizationEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_EtherealizationEffect()
{
    fMaxAngleToConsiderForwardC_EtherealizationEffect = DEG_15_EtherealizationEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EtherealizationEffect

// @f4 0x142a95ed0  bspathfinding/MovementDefines.h:205
extern float DEG_1_EtherealizationEffect;
extern float fSmallAngleS_EtherealizationEffect;

void init_Movement_Constants_fSmallAngleS_EtherealizationEffect()
{
    fSmallAngleS_EtherealizationEffect = DEG_1_EtherealizationEffect;
}

// @f4 0x142a95ef0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EtherealizationEffect {
extern float DEG_1_EtherealizationEffect;
extern float fSmallAngleSpeedS_EtherealizationEffect;

void init_Movement_Constants_fSmallAngleSpeedS_EtherealizationEffect()
{
    fSmallAngleSpeedS_EtherealizationEffect = DEG_1_EtherealizationEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EtherealizationEffect

// @f4 0x142a95f10  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_EtherealizationEffect;
extern float vBS2HkScaleSC_EtherealizationEffect;
extern float vBS2HkScaleSC_m128_f32_1_EtherealizationEffect;
extern float vBS2HkScaleSC_m128_f32_2_EtherealizationEffect;

void init_bhkConvert_vBS2HkScaleSC_EtherealizationEffect()
{
	vBS2HkScaleSC_EtherealizationEffect = fBS2HkScaleSC_EtherealizationEffect;
	vBS2HkScaleSC_m128_f32_1_EtherealizationEffect = fBS2HkScaleSC_EtherealizationEffect;
	vBS2HkScaleSC_m128_f32_2_EtherealizationEffect = fBS2HkScaleSC_EtherealizationEffect;
}

// @f4 0x142a95f40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_EtherealizationEffect {
extern float fHk2BSScaleSC_EtherealizationEffect;
extern float vHk2BSScaleSC_EtherealizationEffect;
extern float vHk2BSScaleSC_m128_f32_1_EtherealizationEffect;
extern float vHk2BSScaleSC_m128_f32_2_EtherealizationEffect;

void init_bhkConvert_vHk2BSScaleSC_EtherealizationEffect()
{
	vHk2BSScaleSC_EtherealizationEffect = fHk2BSScaleSC_EtherealizationEffect;
	vHk2BSScaleSC_m128_f32_1_EtherealizationEffect = fHk2BSScaleSC_EtherealizationEffect;
	vHk2BSScaleSC_m128_f32_2_EtherealizationEffect = fHk2BSScaleSC_EtherealizationEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_EtherealizationEffect

// @f4 0x142bd5080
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

// @f4 0x142bd50e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EtherealizationEffect

// @f4 0x142bd50f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EtherealizationEffect()
{
}

// @f4 0x142bd5100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EtherealizationEffect
