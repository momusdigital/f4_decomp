// Functions of game/magic/CommandSummonedEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/ConstructedObject.h"
#include "shared/ManagedObject.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c58970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandSummonedEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CommandSummonedEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandSummonedEffect_lambda_3917b636_operator_call

// @f4 0x140c589c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandSummonedEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandSummonedEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CommandSummonedEffect_lambda_4b841932_operator_call

// @f4 0x140c58a10  game/magic/CommandSummonedEffect.cpp:69
namespace ns_CommandSummonedEffect_ctor {
// Base constructor of the object.
void ActiveEffect_ctor(ConstructedObject* object);

extern const char CommandSummonedEffect_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CommandSummonedEffect_ctor(ConstructedObject* object)
{
    ActiveEffect_ctor(object);
    object->vtable = &CommandSummonedEffect_vftable;
    return object;
}
}   // namespace ns_CommandSummonedEffect_ctor

// @f4 0x140c58a40  game/magic/CommandSummonedEffect.cpp:86
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* CommandSummonedEffect_vftable[];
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
        obj->vtbl = CommandSummonedEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c58b00  game/magic/CommandSummonedEffect.cpp:75
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
    void CommandSummonedEffect_Start();
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TransferCommandedActor(void*, void*);

void Object::CommandSummonedEffect_Start()
{
    Object2* __restrict value4;
    {
        void* tmp;
        int tmp2;
        tmp = 0;
        tmp2 = (this->m38);
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &tmp);
        void* result2 = MagicTarget_GetTargetAsActor(this->m58);
        value4 = (Object2*)tmp;
        Actor_TransferCommandedActor(result2, tmp);
    }
    if (value4)
    {
        Object3* sub = (Object3*)&value4->m20;
        if ((((_InterlockedExchangeAdd((long*)&sub->m8, -1)) - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}

// @f4 0x140c58c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandSummonedEffect_lambda_6503be58_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CommandSummonedEffect_lambda_6503be58_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandSummonedEffect_lambda_6503be58_operator_call

// @f4 0x140c58cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CommandSummonedEffect_lambda_f794ebae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CommandSummonedEffect_lambda_f794ebae_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CommandSummonedEffect_lambda_f794ebae_operator_call

// @f4 0x140c58d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandSummonedEffect_lambda_762cba1d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CommandSummonedEffect_lambda_762cba1d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CommandSummonedEffect_lambda_762cba1d_operator_call

// @f4 0x140c58d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandSummonedEffect_lambda_762cba1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CommandSummonedEffect_lambda_762cba1d_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CommandSummonedEffect_lambda_762cba1d_helper_func_cdecl

// @f4 0x140c58dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandSummonedEffect_lambda_8ebe113b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandSummonedEffect_lambda_8ebe113b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CommandSummonedEffect_lambda_8ebe113b_operator_call

// @f4 0x140c58e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CommandSummonedEffect_lambda_8ebe113b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CommandSummonedEffect_lambda_8ebe113b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CommandSummonedEffect_lambda_8ebe113b_helper_func_cdecl

// @f4 0x140c58e90
namespace ns_CommandSummonedEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CommandSummonedEffect;

void ActiveEffect_dtor(CommandSummonedEffect* object);  // CommandSummonedEffect's destructor

// src: RTTI (slot 0 of CommandSummonedEffect's vtable, .?AVCommandSummonedEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CommandSummonedEffect* object, unsigned int flags)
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
}   // namespace ns_CommandSummonedEffect_scalar_deleting_dtor

// @f4 0x142a94cc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect

// @f4 0x142a94cf0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CommandSummonedEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a94d00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect

// @f4 0x142a94d10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect

// @f4 0x142a94d20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect

// @f4 0x142a94d30  bscore/bscoremath.h:47
extern float DEG_1_CommandSummonedEffect;
extern float real_41700000;
extern float DEG_15_CommandSummonedEffect;

void init_DEG_15_CommandSummonedEffect()
{
	DEG_15_CommandSummonedEffect = real_41700000 * DEG_1_CommandSummonedEffect;
}

// @f4 0x142a94d50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CommandSummonedEffect {
extern float DEG_TO_RAD_CommandSummonedEffect;
extern float DEG_1_CommandSummonedEffect;

void init_DEG_1_CommandSummonedEffect()
{
    DEG_1_CommandSummonedEffect = DEG_TO_RAD_CommandSummonedEffect;
}
}   // namespace ns_init_DEG_1_CommandSummonedEffect

// @f4 0x142a94d70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CommandSummonedEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CommandSummonedEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CommandSummonedEffect, 0);
}

// @f4 0x142a94d80  game/magic/CommandSummonedEffect.cpp:61
extern unsigned char commandSummonedRegistrar[];

void CommandSummonedEffect_Instantiate();
void CheckCommandSummonedTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_commandSummonedRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(commandSummonedRegistrar, EffectArchetypes::COMMAND_SUMMONED, CommandSummonedEffect_Instantiate, 0, CheckCommandSummonedTarget);
}

// @f4 0x142a94db0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CommandSummonedEffect {
extern float fHk2BSScaleSC_CommandSummonedEffect;
extern float fBS2HkScaleSC_CommandSummonedEffect;

float init_bhkConvert_fBS2HkScaleSC_CommandSummonedEffect()
{
    fBS2HkScaleSC_CommandSummonedEffect = 1.0f / fHk2BSScaleSC_CommandSummonedEffect;
    return 1.0f / fHk2BSScaleSC_CommandSummonedEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CommandSummonedEffect

// @f4 0x142a94dd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CommandSummonedEffect {
extern float DEG_15_CommandSummonedEffect;
extern float fMaxAngleToConsiderForwardC_CommandSummonedEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CommandSummonedEffect()
{
    fMaxAngleToConsiderForwardC_CommandSummonedEffect = DEG_15_CommandSummonedEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CommandSummonedEffect

// @f4 0x142a94df0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CommandSummonedEffect {
extern float DEG_1_CommandSummonedEffect;
extern float fSmallAngleS_CommandSummonedEffect;

void init_Movement_Constants_fSmallAngleS_CommandSummonedEffect()
{
    fSmallAngleS_CommandSummonedEffect = DEG_1_CommandSummonedEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CommandSummonedEffect

// @f4 0x142a94e10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CommandSummonedEffect {
extern float DEG_1_CommandSummonedEffect;
extern float fSmallAngleSpeedS_CommandSummonedEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CommandSummonedEffect()
{
    fSmallAngleSpeedS_CommandSummonedEffect = DEG_1_CommandSummonedEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CommandSummonedEffect

// @f4 0x142a94e30  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CommandSummonedEffect;
extern float vBS2HkScaleSC_CommandSummonedEffect;
extern float vBS2HkScaleSC_m128_f32_1_CommandSummonedEffect;
extern float vBS2HkScaleSC_m128_f32_2_CommandSummonedEffect;

void init_bhkConvert_vBS2HkScaleSC_CommandSummonedEffect()
{
	vBS2HkScaleSC_CommandSummonedEffect = fBS2HkScaleSC_CommandSummonedEffect;
	vBS2HkScaleSC_m128_f32_1_CommandSummonedEffect = fBS2HkScaleSC_CommandSummonedEffect;
	vBS2HkScaleSC_m128_f32_2_CommandSummonedEffect = fBS2HkScaleSC_CommandSummonedEffect;
}

// @f4 0x142a94e60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CommandSummonedEffect {
extern float fHk2BSScaleSC_CommandSummonedEffect;
extern float vHk2BSScaleSC_CommandSummonedEffect;
extern float vHk2BSScaleSC_m128_f32_1_CommandSummonedEffect;
extern float vHk2BSScaleSC_m128_f32_2_CommandSummonedEffect;

void init_bhkConvert_vHk2BSScaleSC_CommandSummonedEffect()
{
	vHk2BSScaleSC_CommandSummonedEffect = fHk2BSScaleSC_CommandSummonedEffect;
	vHk2BSScaleSC_m128_f32_1_CommandSummonedEffect = fHk2BSScaleSC_CommandSummonedEffect;
	vHk2BSScaleSC_m128_f32_2_CommandSummonedEffect = fHk2BSScaleSC_CommandSummonedEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CommandSummonedEffect

// @f4 0x142bd4b70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect {
// Handle-counted object: reference count in the low ten bits of a flags word.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One table slot: a counted pointer and its handle data.
struct HandleSlot
{
    NiRefObject* object;
    uint64_t handleData;  // 0x08

    ~HandleSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect()
{
    int i = 0x1fffff;
    HandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~HandleSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CommandSummonedEffect

// @f4 0x142bd4bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CommandSummonedEffect

// @f4 0x142bd4be0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CommandSummonedEffect

// @f4 0x142bd4bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CommandSummonedEffect
