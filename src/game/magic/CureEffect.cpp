// Functions of game/magic/CureEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "MagicTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c58f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CureEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CureEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CureEffect_lambda_3917b636_operator_call

// @f4 0x140c58fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CureEffect_lambda_4b841932_operator_call {
struct FormTrackingRecord {
    void* dispatch;
    uint32_t unknown08;
    volatile uint32_t flags;
};

class FormTrackingRegistry;
class TrackedFormSet;

extern FormTrackingRegistry* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(TrackedFormSet* set, FormTrackingRecord* record);

// src: reasoned name from filtering two form flag categories before adding the record.
bool TrackSelectedFormCategories(void*, FormTrackingRecord* const& aHandle)
{
    FormTrackingRecord* record = aHandle;
    FormTrackingRegistry* registry = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t category = record->flags & 0x70000000u;
    if (((category - 0x10000000u) & 0xefffffffu) == 0) {
        TrackedFormSet* tracked = reinterpret_cast<TrackedFormSet*>(
            reinterpret_cast<unsigned char*>(registry) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(tracked, record);
        (void)record->flags;
    }
    return true;
}
}   // namespace ns_CureEffect_lambda_4b841932_operator_call

// @f4 0x140c59000  game/magic/CureEffect.cpp:40
namespace ns_CureEffect_ctor_MagicSystem {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* CureEffect_vftable[];
void ActiveEffect_ctor();

Object* CureEffect_ctor_MagicSystem(Object* apThis, void*, void*, void*, unsigned int aeSpellType)
{
	ActiveEffect_ctor();
	apThis->pVtable = CureEffect_vftable;
	apThis->u9c = 0xffffffff;
	apThis->u98 = (unsigned int)aeSpellType;
	return apThis;
}
}   // namespace ns_CureEffect_ctor_MagicSystem

// @f4 0x140c59040  game/magic/CureEffect.cpp:51
namespace ns_CureEffect_ctor_EffectArchetypes {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* CureEffect_vftable[];
void ActiveEffect_ctor();

Object* CureEffect_ctor_EffectArchetypes(Object* apThis, void*, void*, void*, unsigned int aeArchetype)
{
	ActiveEffect_ctor();
	apThis->pVtable = CureEffect_vftable;
	apThis->u98 = 0;
	apThis->u9c = (unsigned int)aeArchetype;
	return apThis;
}
}   // namespace ns_CureEffect_ctor_EffectArchetypes

// @f4 0x140c59240  game/magic/CureEffect.cpp:100
namespace ns_CureEffect_InstantiateCureAddiction {
class Actor;
class EffectItem;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class MagicItem;
class ActiveEffectBase_ActiveEffect_ctor {
public:
    ActiveEffectBase_ActiveEffect_ctor(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class CureEffect : public ActiveEffectBase_ActiveEffect_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    CureEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_ActiveEffect_ctor(caster, target, effect), flags98(10), flags9c(0xffffffff) {}
    virtual ~CureEffect() {}
    uint32_t flags98;
    uint32_t flags9c;
};

CureEffect* CureEffect_InstantiateCureAddiction(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ContextSave context(0x5c);
    CureEffect* result = new CureEffect(apCaster, apSpell, apEffect);
    context.Restore();
    return result;
}
}   // namespace ns_CureEffect_InstantiateCureAddiction

// @f4 0x140c59400  game/magic/CureEffect.cpp:60
// Starts a cure: dispels from the target by the value at +0x98 when the value at +0x9C is -1, otherwise by the value at +0x9C.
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

// src: RTTI (CureEffect)
class CureEffect : public ActiveEffect
{
public:
    void Start();

    unsigned char unknown060[0x38];
    int32_t eSpellType;   // 098
    int32_t eArchetypeID;   // 09C
};

void CureEffect::Start()
{
    if (eArchetypeID == -1)
        target->Dispel(eSpellType);
    else
        target->Dispel(eArchetypeID, false);
}

// @f4 0x140c59430  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CureEffect_lambda_062d597c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c59440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CureEffect_lambda_062d597c_operator_call {
struct Manager;
struct Object;
struct ObjectQueue;

extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(ObjectQueue* queue, Object* object, uint32_t flags);

// Hands a non-null object to the manager's queue at +0x200 together with
// the entry's flags; always returns false.
bool CureEffect_lambda_062d597c_operator_call(const uint32_t* flags, Object* const* aHandle)
{
    Object* current = *aHandle;
    if (current)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200), current, *flags);
    return false;
}
}   // namespace ns_CureEffect_lambda_062d597c_operator_call

// @f4 0x140c594c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CureEffect_lambda_cf7d85b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CureEffect_lambda_cf7d85b7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CureEffect_lambda_cf7d85b7_operator_call

// @f4 0x140c59550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CureEffect_lambda_ef5a3b1c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CureEffect_lambda_ef5a3b1c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CureEffect_lambda_ef5a3b1c_operator_call

// @f4 0x140c59570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CureEffect_lambda_ef5a3b1c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CureEffect_lambda_ef5a3b1c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CureEffect_lambda_ef5a3b1c_helper_func_cdecl

// @f4 0x140c595c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CureEffect_lambda_bcc02ac3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CureEffect_lambda_bcc02ac3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CureEffect_lambda_bcc02ac3_operator_call

// @f4 0x140c59610  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CureEffect_lambda_bcc02ac3_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140c59680
namespace ns_CureEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CureEffect;

void ActiveEffect_dtor(CureEffect* object);  // CureEffect's destructor

// src: RTTI (slot 0 of CureEffect's vtable, .?AVCureEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CureEffect* object, unsigned int flags)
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
}   // namespace ns_CureEffect_scalar_deleting_dtor

// @f4 0x142a94e90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CureEffect

// @f4 0x142a94ec0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CureEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a94ed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect

// @f4 0x142a94ee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect

// @f4 0x142a94ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect

// @f4 0x142a94f00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CureEffect {
extern float DEG_1_CureEffect;
extern float real_41700000;
extern float DEG_15_CureEffect;

void init_DEG_15_CureEffect()
{
	DEG_15_CureEffect = real_41700000 * DEG_1_CureEffect;
}
}   // namespace ns_init_DEG_15_CureEffect

// @f4 0x142a94f20  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CureEffect;
extern float DEG_1_CureEffect;

void init_DEG_1_CureEffect()
{
    DEG_1_CureEffect = DEG_TO_RAD_CureEffect;
}

// @f4 0x142a94f40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CureEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CureEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CureEffect, 0);
}

// @f4 0x142a94f50  game/magic/CureEffect.cpp:30
namespace ns_init_cureAddictionRegistrar {
extern unsigned char cureAddictionRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureAddiction();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureAddictionRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureAddictionRegistrar, EffectArchetypes::CURE_ADDICTION, CureEffect_InstantiateCureAddiction, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureAddictionRegistrar

// @f4 0x142a94f80  game/magic/CureEffect.cpp:28
namespace ns_init_cureDiseaseRegistrar {
extern unsigned char cureDiseaseRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureDisease();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureDiseaseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureDiseaseRegistrar, EffectArchetypes::CURE_DISEASE, CureEffect_InstantiateCureDisease, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureDiseaseRegistrar

// @f4 0x142a94fb0  game/magic/CureEffect.cpp:29
namespace ns_init_cureParalysisRegistrar {
extern unsigned char cureParalysisRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCureParalysis();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_cureParalysisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cureParalysisRegistrar, EffectArchetypes::CURE_PARALYSIS, CureEffect_InstantiateCureParalysis, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_cureParalysisRegistrar

// @f4 0x142a94fe0  game/magic/CureEffect.cpp:31
namespace ns_init_curePoisonRegistrar {
extern unsigned char curePoisonRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void CureEffect_InstantiateCurePoison();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_curePoisonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(curePoisonRegistrar, EffectArchetypes::CURE_POISON, CureEffect_InstantiateCurePoison, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_curePoisonRegistrar

// @f4 0x142a95010  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CureEffect {
extern float fHk2BSScaleSC_CureEffect;
extern float fBS2HkScaleSC_CureEffect;

float init_bhkConvert_fBS2HkScaleSC_CureEffect()
{
    fBS2HkScaleSC_CureEffect = 1.0f / fHk2BSScaleSC_CureEffect;
    return 1.0f / fHk2BSScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CureEffect

// @f4 0x142a95030  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect {
extern float DEG_15_CureEffect;
extern float fMaxAngleToConsiderForwardC_CureEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect()
{
    fMaxAngleToConsiderForwardC_CureEffect = DEG_15_CureEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CureEffect

// @f4 0x142a95050  bspathfinding/MovementDefines.h:205
extern float DEG_1_CureEffect;
extern float fSmallAngleS_CureEffect;

void init_Movement_Constants_fSmallAngleS_CureEffect()
{
    fSmallAngleS_CureEffect = DEG_1_CureEffect;
}

// @f4 0x142a95070  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CureEffect {
extern float DEG_1_CureEffect;
extern float fSmallAngleSpeedS_CureEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CureEffect()
{
    fSmallAngleSpeedS_CureEffect = DEG_1_CureEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CureEffect

// @f4 0x142a95090  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CureEffect {
extern float fBS2HkScaleSC_CureEffect;
extern float vBS2HkScaleSC_CureEffect;
extern float vBS2HkScaleSC_m128_f32_1_CureEffect;
extern float vBS2HkScaleSC_m128_f32_2_CureEffect;

void init_bhkConvert_vBS2HkScaleSC_CureEffect()
{
	vBS2HkScaleSC_CureEffect = fBS2HkScaleSC_CureEffect;
	vBS2HkScaleSC_m128_f32_1_CureEffect = fBS2HkScaleSC_CureEffect;
	vBS2HkScaleSC_m128_f32_2_CureEffect = fBS2HkScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CureEffect

// @f4 0x142a950c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CureEffect {
extern float fHk2BSScaleSC_CureEffect;
extern float vHk2BSScaleSC_CureEffect;
extern float vHk2BSScaleSC_m128_f32_1_CureEffect;
extern float vHk2BSScaleSC_m128_f32_2_CureEffect;

void init_bhkConvert_vHk2BSScaleSC_CureEffect()
{
	vHk2BSScaleSC_CureEffect = fHk2BSScaleSC_CureEffect;
	vHk2BSScaleSC_m128_f32_1_CureEffect = fHk2BSScaleSC_CureEffect;
	vHk2BSScaleSC_m128_f32_2_CureEffect = fHk2BSScaleSC_CureEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CureEffect

// @f4 0x142bd4c00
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

// @f4 0x142bd4c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CureEffect

// @f4 0x142bd4c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CureEffect

// @f4 0x142bd4c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CureEffect
