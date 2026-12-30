// Functions of game/magic/OpenEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "ENUM_FORM_ID.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c78850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_OpenEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool OpenEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_OpenEffect_lambda_3917b636_operator_call

// @f4 0x140c788a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool OpenEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_OpenEffect_lambda_4b841932_operator_call

// @f4 0x140c788f0  game/magic/OpenEffect.cpp:52
namespace ns_OpenEffect_ctor {
extern const char OpenEffect_vftable[];
void ActiveEffect_ctor(DispatchObject* self);

DispatchObject* OpenEffect_ctor(DispatchObject* self)
{
    ActiveEffect_ctor(self);
    self->dispatch = OpenEffect_vftable;
    return self;
}
}   // namespace ns_OpenEffect_ctor

// @f4 0x140c78920  game/magic/OpenEffect.cpp:80
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* OpenEffect_vftable[];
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
        obj->vtbl = OpenEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c789e0  game/magic/OpenEffect.cpp:58
class OpenEffectReference;

// src: reasoned layout from this function: the effect's magic target (slot 2 its reference, slot 3 a state test)
class OpenEffectTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual OpenEffectReference* v02();
    virtual bool v03();
};

// src: RTTI (.?AVOpenEffect@@, an ActiveEffect); fields from this function
struct OpenEffectView {
    uint8_t unk00[0x58];
    OpenEffectTarget* target;   // 58
};

void* TESObjectREFR_GetLock(OpenEffectReference* reference);       // the reference's lock data
float ActiveEffect_GetMagnitude(OpenEffectView* effect);               // the effect's magnitude
int32_t REFR_LOCK_NumericValueToEnum(int32_t level);                      // the lock level's rank
int32_t TESObjectREFR_GetLockLevel(OpenEffectReference* reference);     // the reference's lock level
void TESObjectREFR_UnLock(OpenEffectReference* reference);        // unlocks the reference

// src: RTTI (slot 22 of OpenEffect's vtable); the function's name is not known. Unlocks the target reference when it
// is locked and the effect's magnitude ranks at least as high as the lock.
void OpenEffect_Start(OpenEffectView* effect)
{
    OpenEffectReference* reference = effect->target->v02();
    if (reference && !effect->target->v03()) {
        void* lock = TESObjectREFR_GetLock(reference);
        int32_t strength = REFR_LOCK_NumericValueToEnum(static_cast<int32_t>(ActiveEffect_GetMagnitude(effect)));
        int32_t level = REFR_LOCK_NumericValueToEnum(TESObjectREFR_GetLockLevel(reference));
        if (lock && strength >= level) {
            TESObjectREFR_UnLock(reference);
        }
    }
}

// @f4 0x140c78a70  game/magic/OpenEffect.cpp:38
namespace ns_CheckOpenEffectTarget {
// The service object the owner holds; only the two virtual slots this check
// uses are named.  src: reasoned name (virtual interface)
struct MagicTarget
{
    virtual void Reserved0();
    virtual void AddTarget();
    virtual MagicTarget* GetActive();   // vtable +0x10
    virtual bool IsBlocked();       // vtable +0x18
};

struct Owner
{
    MagicTarget* service;   // 0x00
};

// The input query behind the two button codes.  src: reasoned name
extern "C" bool TESObjectREFR_IsReferenceFormType(int code);

// Whether the owner's service is present and active, is not blocked, and one
// of the two input buttons is held.  src: reasoned name
extern "C" bool CheckOpenEffectTarget(Owner* arArgs)
{
    return arArgs->service
        && arArgs->service->GetActive()
        && !arArgs->service->IsBlocked()
        && (TESObjectREFR_IsReferenceFormType(DOOR_ID) || TESObjectREFR_IsReferenceFormType(CONT_ID));
}
}   // namespace ns_CheckOpenEffectTarget

// @f4 0x140c78ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_OpenEffect_lambda_e33b64fc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool OpenEffect_lambda_e33b64fc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_OpenEffect_lambda_e33b64fc_operator_call

// @f4 0x140c78b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_OpenEffect_lambda_10173022_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool OpenEffect_lambda_10173022_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_OpenEffect_lambda_10173022_operator_call

// @f4 0x140c78be0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_OpenEffect_lambda_4f2f5497_operator_call {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void BSResource_Streamer_RescheduleEntry_NiNode(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// Visitor that passes each visited object to the manager's registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool OpenEffect_lambda_4f2f5497_operator_call(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::OpenEffect_lambda_4f2f5497_operator_call(TargetObject** aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->registry, *aHandle, id);
    return false;
}
}   // namespace ns_OpenEffect_lambda_4f2f5497_operator_call

// @f4 0x140c78c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_9ba729e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool OpenEffect_lambda_9ba729e1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_OpenEffect_lambda_9ba729e1_operator_call

// @f4 0x140c78cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_9ba729e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool OpenEffect_lambda_9ba729e1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_OpenEffect_lambda_9ba729e1_helper_func_cdecl

// @f4 0x140c78d40  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool OpenEffect_lambda_502f8341_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c78d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_502f8341_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool OpenEffect_lambda_502f8341_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_OpenEffect_lambda_502f8341_helper_func_cdecl

// @f4 0x140c78d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_7e0e31dc_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool OpenEffect_lambda_7e0e31dc_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_OpenEffect_lambda_7e0e31dc_operator_call

// @f4 0x140c78de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_OpenEffect_lambda_7e0e31dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool OpenEffect_lambda_7e0e31dc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_OpenEffect_lambda_7e0e31dc_helper_func_cdecl

// @f4 0x140c78e70
namespace ns_OpenEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class OpenEffect;

void ActiveEffect_dtor(OpenEffect* object);  // OpenEffect's destructor

// src: RTTI (slot 0 of OpenEffect's vtable, .?AVOpenEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(OpenEffect* object, unsigned int flags)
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
}   // namespace ns_OpenEffect_scalar_deleting_dtor

// @f4 0x142a97600  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_OpenEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_OpenEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_OpenEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_OpenEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_OpenEffect

// @f4 0x142a97630  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_OpenEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a97640  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect

// @f4 0x142a97650  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect

// @f4 0x142a97660  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect);
}

// @f4 0x142a97670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect

// @f4 0x142a97680  bscore/bscoremath.h:47
namespace ns_init_DEG_15_OpenEffect {
extern float DEG_1_OpenEffect;
extern float real_41700000;
extern float DEG_15_OpenEffect;

void init_DEG_15_OpenEffect()
{
	DEG_15_OpenEffect = real_41700000 * DEG_1_OpenEffect;
}
}   // namespace ns_init_DEG_15_OpenEffect

// @f4 0x142a976a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_OpenEffect {
extern float DEG_TO_RAD_OpenEffect;
extern float DEG_1_OpenEffect;

void init_DEG_1_OpenEffect()
{
    DEG_1_OpenEffect = DEG_TO_RAD_OpenEffect;
}
}   // namespace ns_init_DEG_1_OpenEffect

// @f4 0x142a976c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_OpenEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_OpenEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_OpenEffect, 0);
}

// @f4 0x142a976d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_OpenEffect {
extern float fHk2BSScaleSC_OpenEffect;
extern float fBS2HkScaleSC_OpenEffect;

float init_bhkConvert_fBS2HkScaleSC_OpenEffect()
{
    fBS2HkScaleSC_OpenEffect = 1.0f / fHk2BSScaleSC_OpenEffect;
    return 1.0f / fHk2BSScaleSC_OpenEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_OpenEffect

// @f4 0x142a976f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_OpenEffect {
extern float DEG_15_OpenEffect;
extern float fMaxAngleToConsiderForwardC_OpenEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_OpenEffect()
{
    fMaxAngleToConsiderForwardC_OpenEffect = DEG_15_OpenEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_OpenEffect

// @f4 0x142a97710  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_OpenEffect {
extern float DEG_1_OpenEffect;
extern float fSmallAngleS_OpenEffect;

void init_Movement_Constants_fSmallAngleS_OpenEffect()
{
    fSmallAngleS_OpenEffect = DEG_1_OpenEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_OpenEffect

// @f4 0x142a97730  bspathfinding/MovementDefines.h:208
extern float DEG_1_OpenEffect;
extern float fSmallAngleSpeedS_OpenEffect;

void init_Movement_Constants_fSmallAngleSpeedS_OpenEffect()
{
    fSmallAngleSpeedS_OpenEffect = DEG_1_OpenEffect;
}

// @f4 0x142a97750  game/magic/OpenEffect.cpp:44
namespace ns_init_openRegistrar {
extern unsigned char openRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void OpenEffect_Instantiate();
void CheckOpenEffectTarget();

void init_openRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(openRegistrar, EffectArchetypes::OPEN, OpenEffect_Instantiate, 0, CheckOpenEffectTarget);
}
}   // namespace ns_init_openRegistrar

// @f4 0x142a97780  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_OpenEffect {
extern float fBS2HkScaleSC_OpenEffect;
extern float vBS2HkScaleSC_OpenEffect;
extern float vBS2HkScaleSC_m128_f32_1_OpenEffect;
extern float vBS2HkScaleSC_m128_f32_2_OpenEffect;

void init_bhkConvert_vBS2HkScaleSC_OpenEffect()
{
	vBS2HkScaleSC_OpenEffect = fBS2HkScaleSC_OpenEffect;
	vBS2HkScaleSC_m128_f32_1_OpenEffect = fBS2HkScaleSC_OpenEffect;
	vBS2HkScaleSC_m128_f32_2_OpenEffect = fBS2HkScaleSC_OpenEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_OpenEffect

// @f4 0x142a977b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_OpenEffect {
extern float fHk2BSScaleSC_OpenEffect;
extern float vHk2BSScaleSC_OpenEffect;
extern float vHk2BSScaleSC_m128_f32_1_OpenEffect;
extern float vHk2BSScaleSC_m128_f32_2_OpenEffect;

void init_bhkConvert_vHk2BSScaleSC_OpenEffect()
{
	vHk2BSScaleSC_OpenEffect = fHk2BSScaleSC_OpenEffect;
	vHk2BSScaleSC_m128_f32_1_OpenEffect = fHk2BSScaleSC_OpenEffect;
	vHk2BSScaleSC_m128_f32_2_OpenEffect = fHk2BSScaleSC_OpenEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_OpenEffect

// @f4 0x142bd5a70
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

// @f4 0x142bd5ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_OpenEffect

// @f4 0x142bd5ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_OpenEffect

// @f4 0x142bd5af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_OpenEffect

// @f4 0x142bd5b00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_OpenEffect()
{
}
