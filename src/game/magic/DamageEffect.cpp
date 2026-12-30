// Functions of game/magic/DamageEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c59750  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DamageEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DamageEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DamageEffect_lambda_3917b636_operator_call

// @f4 0x140c597a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DamageEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DamageEffect_lambda_4b841932_operator_call

// @f4 0x140c59800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DamageEffect_lambda_35c53ae9_operator_call {
struct WorldReference;

struct ReferencePointer
{
    WorldReference* reference;
};

struct ReferenceTable
{
    unsigned char tableState[0x22400];
    uint32_t lock;
};

struct ReferenceManager
{
    unsigned char managerState[0x200];
    ReferenceTable references;
};

struct ReferenceVisitor
{
    uint32_t changeFlags;
};

extern ReferenceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ReferenceTable* table, WorldReference* reference, uint32_t changeFlags);

bool DamageEffect_lambda_35c53ae9_operator_call(const ReferenceVisitor* visitor, const ReferencePointer& aHandle)
{
    WorldReference* reference = aHandle.reference;
    if (reference)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->references, reference, visitor->changeFlags);
    }
    return false;
}
}   // namespace ns_DamageEffect_lambda_35c53ae9_operator_call

// @f4 0x140c59880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DamageEffect_lambda_9cfa07d4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DamageEffect_lambda_9cfa07d4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DamageEffect_lambda_9cfa07d4_operator_call

// @f4 0x140c59900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DamageEffect_lambda_b8a964ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DamageEffect_lambda_b8a964ed_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DamageEffect_lambda_b8a964ed_operator_call

// @f4 0x140c59990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_84fab872_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DamageEffect_lambda_84fab872_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DamageEffect_lambda_84fab872_operator_call

// @f4 0x140c599e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_84fab872_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DamageEffect_lambda_84fab872_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DamageEffect_lambda_84fab872_helper_func_cdecl

// @f4 0x140c59a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_ffd45cbf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DamageEffect_lambda_ffd45cbf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DamageEffect_lambda_ffd45cbf_operator_call

// @f4 0x140c59a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_ffd45cbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DamageEffect_lambda_ffd45cbf_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DamageEffect_lambda_ffd45cbf_helper_func_cdecl

// @f4 0x140c59ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DamageEffect_lambda_07af6b5c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DamageEffect_lambda_07af6b5c_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DamageEffect_lambda_07af6b5c_operator_call

// @f4 0x140c59b00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DamageEffect_lambda_07af6b5c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c59b60  game/magic/DamageEffect.cpp:34
char* BSTSingletonImplicit_ActorValue_QInstance();
void ValueModifierEffect_ctor_ActorValueInfo(char*, char*, char*, char*, char*);
extern char DamageEffect_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DamageEffect_ctor(char* self, char* apCaster, char* apSpell, char* apEffect)
{
    char* result1 = BSTSingletonImplicit_ActorValue_QInstance();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    ValueModifierEffect_ctor_ActorValueInfo(self, apCaster, apSpell, apEffect, value2);
    *reinterpret_cast<char**>(self) = DamageEffect_vftable;
    return self;
}

// @f4 0x140c59be0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DamageEffect;

void ActiveEffect_dtor(DamageEffect* object);  // DamageEffect's destructor

// src: RTTI (slot 0 of DamageEffect's vtable, .?AVDamageEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DamageEffect* object, unsigned int flags)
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

// @f4 0x142a950f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DamageEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DamageEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DamageEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DamageEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DamageEffect

// @f4 0x142a95120  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DamageEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a95130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect

// @f4 0x142a95140  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect

// @f4 0x142a95150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect

// @f4 0x142a95160  bscore/bscoremath.h:47
extern float DEG_1_DamageEffect;
extern float real_41700000;
extern float DEG_15_DamageEffect;

void init_DEG_15_DamageEffect()
{
	DEG_15_DamageEffect = real_41700000 * DEG_1_DamageEffect;
}

// @f4 0x142a95180  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DamageEffect {
extern float DEG_TO_RAD_DamageEffect;
extern float DEG_1_DamageEffect;

void init_DEG_1_DamageEffect()
{
    DEG_1_DamageEffect = DEG_TO_RAD_DamageEffect;
}
}   // namespace ns_init_DEG_1_DamageEffect

// @f4 0x142a951a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DamageEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DamageEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DamageEffect, 0);
}

// @f4 0x142a951b0  game/magic/DamageEffect.cpp:89
extern unsigned char damageRegistrar[];

void DamageEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_damageRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(damageRegistrar, EffectArchetypes::DAMAGE, DamageEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}

// @f4 0x142a951e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DamageEffect {
extern float fHk2BSScaleSC_DamageEffect;
extern float fBS2HkScaleSC_DamageEffect;

float init_bhkConvert_fBS2HkScaleSC_DamageEffect()
{
    fBS2HkScaleSC_DamageEffect = 1.0f / fHk2BSScaleSC_DamageEffect;
    return 1.0f / fHk2BSScaleSC_DamageEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DamageEffect

// @f4 0x142a95200  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DamageEffect {
extern float DEG_15_DamageEffect;
extern float fMaxAngleToConsiderForwardC_DamageEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DamageEffect()
{
    fMaxAngleToConsiderForwardC_DamageEffect = DEG_15_DamageEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DamageEffect

// @f4 0x142a95220  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DamageEffect {
extern float DEG_1_DamageEffect;
extern float fSmallAngleS_DamageEffect;

void init_Movement_Constants_fSmallAngleS_DamageEffect()
{
    fSmallAngleS_DamageEffect = DEG_1_DamageEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DamageEffect

// @f4 0x142a95240  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DamageEffect {
extern float DEG_1_DamageEffect;
extern float fSmallAngleSpeedS_DamageEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DamageEffect()
{
    fSmallAngleSpeedS_DamageEffect = DEG_1_DamageEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DamageEffect

// @f4 0x142a95260  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_DamageEffect;
extern float vBS2HkScaleSC_DamageEffect;
extern float vBS2HkScaleSC_m128_f32_1_DamageEffect;
extern float vBS2HkScaleSC_m128_f32_2_DamageEffect;

void init_bhkConvert_vBS2HkScaleSC_DamageEffect()
{
	vBS2HkScaleSC_DamageEffect = fBS2HkScaleSC_DamageEffect;
	vBS2HkScaleSC_m128_f32_1_DamageEffect = fBS2HkScaleSC_DamageEffect;
	vBS2HkScaleSC_m128_f32_2_DamageEffect = fBS2HkScaleSC_DamageEffect;
}

// @f4 0x142a95290  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DamageEffect {
extern float fHk2BSScaleSC_DamageEffect;
extern float vHk2BSScaleSC_DamageEffect;
extern float vHk2BSScaleSC_m128_f32_1_DamageEffect;
extern float vHk2BSScaleSC_m128_f32_2_DamageEffect;

void init_bhkConvert_vHk2BSScaleSC_DamageEffect()
{
	vHk2BSScaleSC_DamageEffect = fHk2BSScaleSC_DamageEffect;
	vHk2BSScaleSC_m128_f32_1_DamageEffect = fHk2BSScaleSC_DamageEffect;
	vHk2BSScaleSC_m128_f32_2_DamageEffect = fHk2BSScaleSC_DamageEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DamageEffect

// @f4 0x142bd4c90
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

// @f4 0x142bd4cf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DamageEffect

// @f4 0x142bd4d00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DamageEffect

// @f4 0x142bd4d10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DamageEffect
