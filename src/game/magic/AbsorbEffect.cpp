// Functions of game/magic/AbsorbEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/ConstructedObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/ActiveEffect.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c4c780  bsmain/BSModelDB.h:365
namespace ns_AbsorbEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* AbsorbEffect_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_AbsorbEffect_lambda_3763db3e_ctor

// @f4 0x140c4c7a0  bsmain/BSModelDB.h:365
namespace ns_AbsorbEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool AbsorbEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::AbsorbEffect_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_AbsorbEffect_lambda_3763db3e_operator_call

// @f4 0x140c4c7e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AbsorbEffect_lambda_3917b636_ctor {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* AbsorbEffect_lambda_3917b636_ctor(void* self, void* _AeNewPriority, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)_AeNewPriority + 0);
    return self;
}
}   // namespace ns_AbsorbEffect_lambda_3917b636_ctor

// @f4 0x140c4c7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AbsorbEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AbsorbEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AbsorbEffect_lambda_3917b636_operator_call

// @f4 0x140c4c840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AbsorbEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AbsorbEffect_lambda_4b841932_operator_call

// @f4 0x140c4c890  game/magic/AbsorbEffect.cpp:47
// Base constructor of the object.
void ValueModifierEffect_ctor(ConstructedObject* object);

extern const char AbsorbEffect_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* AbsorbEffect_ctor(ConstructedObject* object)
{
    ValueModifierEffect_ctor(object);
    object->vtable = &AbsorbEffect_vftable;
    return object;
}

// @f4 0x140c4c8c0  game/magic/AbsorbEffect.cpp:56
namespace ns_AbsorbEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* AbsorbEffect_vftable[];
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
void* CreateEffect(void* apCaster, void* apSpell, void* apEffect) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, apCaster, apSpell, apEffect);
        obj->vtbl = AbsorbEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_AbsorbEffect_Instantiate

// @f4 0x140c4c980  game/magic/AbsorbEffect.cpp:64
namespace ns_AbsorbEffect_ModifyOnStart {
class AbsorbEffect;
class ValueModifierEffect;
class AbsorbEffect {
protected:
    virtual void ModifyOnStart();
};
class ValueModifierEffect {
    friend class AbsorbEffect;
protected:
    virtual void ModifyOnStart();
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140c4c980
void AbsorbEffect::ModifyOnStart()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v3;
    struct { int64_t v; } w_v4;
    float v5;
    uint32_t home_8;
    int64_t spcaster;

    ((ValueModifierEffect *)(self))->ValueModifierEffect::ModifyOnStart();
    home_8 = *(uint32_t *)(self + 0x38);
    spcaster = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((uint8_t *)&home_8, (uint8_t *)&spcaster);
    v3 = *(int64_t *)self;
    v5 = ((ActiveEffect *)(self))->GetMagnitude();
    w_v4.v = spcaster;
    (*(void (**)(uint8_t *, int64_t, float, uint64_t))(v3 + 0x108))(self,spcaster,-v5,0);
    if (w_v4.v != 0) {
        DecRefCount((uint8_t *)(w_v4.v + 0x20));
    }
    return;
}
}   // namespace ns_AbsorbEffect_ModifyOnStart

// @f4 0x140c4cad0  game/magic/AbsorbEffect.cpp:83
namespace ns_AbsorbEffect_ModifyOnFinish {
class AbsorbEffect;
class Actor;

void ValueModifierEffect_ModifyOnFinish(void* self, void* a, void* b, float c);

void AbsorbEffect_ModifyOnFinish(AbsorbEffect* self, Actor* apCaster, Actor* apTarget, float afMagnitude)
{
    ValueModifierEffect_ModifyOnFinish(self, apCaster, apTarget, afMagnitude);
    ValueModifierEffect_ModifyOnFinish(self, apTarget, apCaster, -afMagnitude);
}
}   // namespace ns_AbsorbEffect_ModifyOnFinish

// @f4 0x140c4cb40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AbsorbEffect_lambda_f6aa70bc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AbsorbEffect_lambda_f6aa70bc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AbsorbEffect_lambda_f6aa70bc_operator_call

// @f4 0x140c4cbc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AbsorbEffect_lambda_db35ed89_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AbsorbEffect_lambda_db35ed89_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AbsorbEffect_lambda_db35ed89_operator_call

// @f4 0x140c4cc40  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AbsorbEffect_lambda_8630411d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c4ccd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_7215c7f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AbsorbEffect_lambda_7215c7f3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AbsorbEffect_lambda_7215c7f3_operator_call

// @f4 0x140c4cd20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_7215c7f3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AbsorbEffect_lambda_7215c7f3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AbsorbEffect_lambda_7215c7f3_helper_func_cdecl

// @f4 0x140c4cda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_0f10c3a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AbsorbEffect_lambda_0f10c3a0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AbsorbEffect_lambda_0f10c3a0_operator_call

// @f4 0x140c4cdc0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool AbsorbEffect_lambda_0f10c3a0_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140c4cdf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_5bf39951_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AbsorbEffect_lambda_5bf39951_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AbsorbEffect_lambda_5bf39951_operator_call

// @f4 0x140c4ce40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AbsorbEffect_lambda_5bf39951_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AbsorbEffect_lambda_5bf39951_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AbsorbEffect_lambda_5bf39951_helper_func_cdecl

// @f4 0x140c4cf00
namespace ns_AbsorbEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AbsorbEffect;

void ActiveEffect_dtor(AbsorbEffect* object);  // AbsorbEffect's destructor

// src: RTTI (slot 0 of AbsorbEffect's vtable, .?AVAbsorbEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AbsorbEffect* object, unsigned int flags)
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
}   // namespace ns_AbsorbEffect_scalar_deleting_dtor

// @f4 0x140c4cf60  game/magic/ActiveEffect.h:276
class AbsorbEffect;

// src: RTTI (slot 16 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_HandleEvent(AbsorbEffect* object)
{
}

// @f4 0x140c4cf70  game/magic/ActiveEffect.h:300
namespace ns_ActiveEffect_HandleQueuedStart {
class AbsorbEffect;

// src: RTTI (slot 18 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_HandleQueuedStart(AbsorbEffect* object)
{
}
}   // namespace ns_ActiveEffect_HandleQueuedStart

// @f4 0x140c4cf80  game/magic/ActiveEffect.h:117
namespace ns_ActiveEffect_OnRemove {
class AbsorbEffect;

// src: RTTI (slot 3 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_OnRemove(AbsorbEffect* object)
{
}
}   // namespace ns_ActiveEffect_OnRemove

// @f4 0x140c4cf90  game/magic/ActiveEffect.h:131
namespace ns_ActiveEffect_QCaster {
// ActiveEffect_QCaster: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct ActiveEffect {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t HitEffectController_pEffect;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t PersistentSound;  // 30
    uint32_t hCaster;  // 38

    Handle ActiveEffect_QCaster();
};

Handle ActiveEffect::ActiveEffect_QCaster()
{
    return Handle(hCaster);
}
}   // namespace ns_ActiveEffect_QCaster

// @f4 0x140c4cfa0  game/magic/ActiveEffect.h:258
namespace ns_ActiveEffect_SetLocation {
class AbsorbEffect;

// src: RTTI (slot 10 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_SetLocation(AbsorbEffect* object)
{
}
}   // namespace ns_ActiveEffect_SetLocation

// @f4 0x140c4cfb0  game/magic/ActiveEffect.h:296
class AbsorbEffect;

// src: RTTI (slot 17 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_SwitchAttachedRoot(AbsorbEffect* object)
{
}

// @f4 0x142a93f80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float real_41700000;
extern float DEG_15_AbsorbEffect;

void init_DEG_15_AbsorbEffect()
{
	DEG_15_AbsorbEffect = real_41700000 * DEG_1_AbsorbEffect;
}
}   // namespace ns_init_DEG_15_AbsorbEffect

// @f4 0x142a93fa0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AbsorbEffect {
extern float DEG_TO_RAD_AbsorbEffect;
extern float DEG_1_AbsorbEffect;

void init_DEG_1_AbsorbEffect()
{
    DEG_1_AbsorbEffect = DEG_TO_RAD_AbsorbEffect;
}
}   // namespace ns_init_DEG_1_AbsorbEffect

// @f4 0x142a93fc0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect {
extern unsigned char EmptyIdentifierSC_AbsorbEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AbsorbEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AbsorbEffect

// @f4 0x142a93fd0  game/magic/AbsorbEffect.cpp:39
// Registrar instance for the ABSORB active effect. // src: PDB 1.10.155
extern unsigned char absorbRegistrar[];

// AbsorbEffect::Instantiate // src: PDB 1.10.155
extern void AbsorbEffect_Instantiate();

// ValueModifierEffect::CheckTarget // src: PDB 1.10.155
extern void ValueModifierEffect_CheckTarget();

typedef void (*EffectCallback)();

// ActiveEffectFactory::AutoAERegistrar::AutoAERegistrar // src: PDB 1.10.155
extern void* ActiveEffectFactory_AutoAERegistrar_ctor(void* registrar, int effectId,
                           EffectCallback instantiate, void* unused,
                           EffectCallback checkTarget);

// Dynamic initializer for the ABSORB effect registrar. // src: PDB 1.10.155
void* init_absorbRegistrar()
{
    return ActiveEffectFactory_AutoAERegistrar_ctor(&absorbRegistrar, EffectArchetypes::ABSORB, AbsorbEffect_Instantiate, nullptr,
                         ValueModifierEffect_CheckTarget);
}

// @f4 0x142a94000  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_AbsorbEffect;
extern float fBS2HkScaleSC_AbsorbEffect;

float init_bhkConvert_fBS2HkScaleSC_AbsorbEffect()
{
    fBS2HkScaleSC_AbsorbEffect = 1.0f / fHk2BSScaleSC_AbsorbEffect;
    return 1.0f / fHk2BSScaleSC_AbsorbEffect;
}

// @f4 0x142a94020  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect {
extern float DEG_15_AbsorbEffect;
extern float fMaxAngleToConsiderForwardC_AbsorbEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect()
{
    fMaxAngleToConsiderForwardC_AbsorbEffect = DEG_15_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AbsorbEffect

// @f4 0x142a94040  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float fSmallAngleS_AbsorbEffect;

void init_Movement_Constants_fSmallAngleS_AbsorbEffect()
{
    fSmallAngleS_AbsorbEffect = DEG_1_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AbsorbEffect

// @f4 0x142a94060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect {
extern float DEG_1_AbsorbEffect;
extern float fSmallAngleSpeedS_AbsorbEffect;

void init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect()
{
    fSmallAngleSpeedS_AbsorbEffect = DEG_1_AbsorbEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AbsorbEffect

// @f4 0x142a94080  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_AbsorbEffect;
extern float vBS2HkScaleSC_AbsorbEffect;
extern float vBS2HkScaleSC_m128_f32_1_AbsorbEffect;
extern float vBS2HkScaleSC_m128_f32_2_AbsorbEffect;

void init_bhkConvert_vBS2HkScaleSC_AbsorbEffect()
{
	vBS2HkScaleSC_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
	vBS2HkScaleSC_m128_f32_1_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
	vBS2HkScaleSC_m128_f32_2_AbsorbEffect = fBS2HkScaleSC_AbsorbEffect;
}

// @f4 0x142a940b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AbsorbEffect {
extern float fHk2BSScaleSC_AbsorbEffect;
extern float vHk2BSScaleSC_AbsorbEffect;
extern float vHk2BSScaleSC_m128_f32_1_AbsorbEffect;
extern float vHk2BSScaleSC_m128_f32_2_AbsorbEffect;

void init_bhkConvert_vHk2BSScaleSC_AbsorbEffect()
{
	vHk2BSScaleSC_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
	vHk2BSScaleSC_m128_f32_1_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
	vHk2BSScaleSC_m128_f32_2_AbsorbEffect = fHk2BSScaleSC_AbsorbEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AbsorbEffect

// @f4 0x142bd4660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AbsorbEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AbsorbEffect
