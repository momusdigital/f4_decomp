// Functions of game/magic/InvisibilityEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ValueModifierEffect.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c5fe30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_InvisibilityEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool InvisibilityEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_InvisibilityEffect_lambda_3917b636_operator_call

// @f4 0x140c5fe80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_InvisibilityEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool InvisibilityEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_InvisibilityEffect_lambda_4b841932_operator_call

// @f4 0x140c5fed0  game/magic/InvisibilityEffect.cpp:40
namespace ns_InvisibilityEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const InvisibilityEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* InvisibilityEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::InvisibilityEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = InvisibilityEffect_vftable;
    return this;
}
}   // namespace ns_InvisibilityEffect_ctor

// @f4 0x140c5ff00  game/magic/InvisibilityEffect.cpp:112
namespace ns_InvisibilityEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* InvisibilityEffect_vftable[];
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
        obj->vtbl = InvisibilityEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_InvisibilityEffect_Instantiate

// @f4 0x140c5ffc0  game/magic/InvisibilityEffect.cpp:122
namespace ns_InvisibilityEffect_FinishLoadGame {



namespace MagicSystem
{
    // src: PC_PDB_2019 0x14007b900
    float GetInvisibilityMaxRefraction();
    // src: PC_PDB_2019 0x14007b910
    float GetInvisibilityMinRefraction();
}

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget* apTarget);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float afDelta);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3& arLocation);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};


class InvisibilityEffect : public ValueModifierEffect
{
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Actor virtual slots not yet declared in Actor.h: SetAlpha (slot 252, +0x7e0) and SetRefraction (slot 232, +0x740).
typedef void (*ActorSetAlphaFn)(Actor*, float);
typedef void (*ActorSetRefractionFn)(Actor*, bool, float);

// Q14: separate min/max inline helpers with !(afValue >= afMin) so the lower clamp keeps `comiss xmm7, xmm6; jae` under both /O2 and /O2 /fp:fast
static inline float ClampUpperFloat(float afValue, float afMax)
{
    return afValue > afMax ? afMax : afValue;
}

static inline float ClampLowerFloat(float afValue, float afMin)
{
    return !(afValue >= afMin) ? afMin : afValue;
}

// src: PC_PDB_2019 0x140c5ffc0
void InvisibilityEffect::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    (*(ActorSetAlphaFn**)pActor)[252](pActor, 1.0f);

    ActorValueInfo* pInvisibility = ActorValue::QInstance().pINVISIBILITY;
    float fInvisibility = pActor->GetActorValue(*pInvisibility) * 0.01f;

    float fRefraction = 0.0f;
    // Q14: clamp inside the condition so the compiler threads the 1.0f branch past the > 0.0f test and places the upper check after the tail jump
    if ((fInvisibility = ClampUpperFloat(ClampLowerFloat(fInvisibility, 0.0f), 1.0f)) > 0.0f)
    {
        float fMaxRefraction = MagicSystem::GetInvisibilityMaxRefraction();
        float fMinRefraction = MagicSystem::GetInvisibilityMinRefraction();
        fRefraction = (fMaxRefraction - fMinRefraction) * (1.0f - fInvisibility) + fMinRefraction;
    }

    (*(ActorSetRefractionFn**)pActor)[232](pActor, true, fRefraction);
}
}   // namespace ns_InvisibilityEffect_FinishLoadGame

// @f4 0x140c600b0  game/magic/InvisibilityEffect.cpp:143
// The effect context getter.  src: traced callee
extern "C" void* BGSLoadFormData_GetActor(void* p);

// The effect reset.  src: traced callee
extern "C" void ActiveEffect_Revert(void* self, void* a2);

// The context's virtual table; slot 232 is the apply.  src: reasoned name
struct VTable {
    void* m_pad000[0xe8];
    void (*m_pMethod232)(void* self, bool a2, float a3);   // +0x740
};

// The context.  src: reasoned name
struct Result {
    VTable* m_pVTable;   // +0x00
};

// Resets the effect and applies the context.  src: reasoned name
void InvisibilityEffect_Revert(void* self, void* apLoadGameBuffer)
{
    Result* r = (Result*)BGSLoadFormData_GetActor((char*)apLoadGameBuffer + 0x28);
    ActiveEffect_Revert(self, apLoadGameBuffer);
    r->m_pVTable->m_pMethod232(r, true, 0.0f);
}

// @f4 0x140c60110  game/magic/InvisibilityEffect.cpp:71
void ValueModifierEffect_Update();

void InvisibilityEffect_Update(void)
{
    ValueModifierEffect_Update();
    return;
}

// @f4 0x140c60120  game/magic/InvisibilityEffect.cpp:46
namespace ns_InvisibilityEffect_Start {
class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0x108];
    const ActorValueInfo* invisibility;  // src: STRING "Invisibility"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class Actor {
public:
    void SetAlpha(float alpha)
    {
        typedef void (*SetAlphaFn)(Actor*, float);
        reinterpret_cast<SetAlphaFn>(vtable[0x7e0 / sizeof(void*)])(this, alpha);
    }

    void SetRefraction(bool enabled, float amount)
    {
        typedef void (*SetRefractionFn)(Actor*, bool, float);
        reinterpret_cast<SetRefractionFn>(vtable[0x740 / sizeof(void*)])(this, enabled, amount);
    }

    const ActorValueOwner& GetActorValueOwner() const { return actorValues; }

private:
    const void* const* vtable;
    char beforeActorValues[0x58 - sizeof(void*)];
    ActorValueOwner actorValues;
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect {
protected:
    virtual void Start();

    char beforeTarget[0x58 - sizeof(void*)];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Start();
};

class InvisibilityEffect : public ValueModifierEffect {
protected:
    virtual void Start();
};

namespace MagicSystem {
float GetInvisibilityMaxRefraction();
float GetInvisibilityMinRefraction();
}

// src: PC_PDB_2019 0x140c60120
void InvisibilityEffect::Start()
{
    Actor* actor = target ? target->GetTargetAsActor() : 0;
    ValueModifierEffect::Start();
    if (actor) {
        actor->SetAlpha(1.0f);
        const ActorValueInfo& invisibilityValue = *ActorValue::QInstance().invisibility;
        const float value = actor->GetActorValueOwner().GetActorValue(invisibilityValue) * 0.01f;
        float invisibility = 0.0f;
        if (value >= 0.0f) {
            invisibility = value;
            if (invisibility > 1.0f)
                invisibility = 1.0f;
        }
        const float maximum = MagicSystem::GetInvisibilityMaxRefraction();
        const float minimum = MagicSystem::GetInvisibilityMinRefraction();
        actor->SetRefraction(true, minimum + (maximum - minimum) * (1.0f - invisibility));
    }
}
}   // namespace ns_InvisibilityEffect_Start

// @f4 0x140c60330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_InvisibilityEffect_lambda_c8101d81_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool InvisibilityEffect_lambda_c8101d81_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_InvisibilityEffect_lambda_c8101d81_operator_call

// @f4 0x140c603b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool InvisibilityEffect_lambda_e3971847_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c60440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_InvisibilityEffect_lambda_778ffc26_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool InvisibilityEffect_lambda_778ffc26_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_InvisibilityEffect_lambda_778ffc26_operator_call

// @f4 0x140c60460  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool InvisibilityEffect_lambda_778ffc26_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140c604b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_InvisibilityEffect_lambda_f072ad22_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool InvisibilityEffect_lambda_f072ad22_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_InvisibilityEffect_lambda_f072ad22_operator_call

// @f4 0x140c60500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_InvisibilityEffect_lambda_f072ad22_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool InvisibilityEffect_lambda_f072ad22_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_InvisibilityEffect_lambda_f072ad22_helper_func_cdecl

// @f4 0x140c60570
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class InvisibilityEffect;

void ActiveEffect_dtor(InvisibilityEffect* object);  // InvisibilityEffect's destructor

// src: RTTI (slot 0 of InvisibilityEffect's vtable, .?AVInvisibilityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InvisibilityEffect* object, unsigned int flags)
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

// @f4 0x142a96310  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InvisibilityEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InvisibilityEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InvisibilityEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InvisibilityEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InvisibilityEffect

// @f4 0x142a96340  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_InvisibilityEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect

// @f4 0x142a96360  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect);
}

// @f4 0x142a96370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect

// @f4 0x142a96380  bscore/bscoremath.h:47
extern float DEG_1_InvisibilityEffect;
extern float real_41700000;
extern float DEG_15_InvisibilityEffect;

void init_DEG_15_InvisibilityEffect()
{
	DEG_15_InvisibilityEffect = real_41700000 * DEG_1_InvisibilityEffect;
}

// @f4 0x142a963a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_InvisibilityEffect {
extern float DEG_TO_RAD_InvisibilityEffect;
extern float DEG_1_InvisibilityEffect;

void init_DEG_1_InvisibilityEffect()
{
    DEG_1_InvisibilityEffect = DEG_TO_RAD_InvisibilityEffect;
}
}   // namespace ns_init_DEG_1_InvisibilityEffect

// @f4 0x142a963c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_InvisibilityEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_InvisibilityEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_InvisibilityEffect, 0);
}

// @f4 0x142a963d0  game/magic/InvisibilityEffect.cpp:32
namespace ns_init_chameleonRegistrar {
extern unsigned char chameleonRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_chameleonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(chameleonRegistrar, EffectArchetypes::CHAMELEON, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace ns_init_chameleonRegistrar

// @f4 0x142a96400  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_InvisibilityEffect;
extern float fBS2HkScaleSC_InvisibilityEffect;

float init_bhkConvert_fBS2HkScaleSC_InvisibilityEffect()
{
    fBS2HkScaleSC_InvisibilityEffect = 1.0f / fHk2BSScaleSC_InvisibilityEffect;
    return 1.0f / fHk2BSScaleSC_InvisibilityEffect;
}

// @f4 0x142a96420  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_InvisibilityEffect {
extern float DEG_15_InvisibilityEffect;
extern float fMaxAngleToConsiderForwardC_InvisibilityEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_InvisibilityEffect()
{
    fMaxAngleToConsiderForwardC_InvisibilityEffect = DEG_15_InvisibilityEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_InvisibilityEffect

// @f4 0x142a96440  bspathfinding/MovementDefines.h:205
extern float DEG_1_InvisibilityEffect;
extern float fSmallAngleS_InvisibilityEffect;

void init_Movement_Constants_fSmallAngleS_InvisibilityEffect()
{
    fSmallAngleS_InvisibilityEffect = DEG_1_InvisibilityEffect;
}

// @f4 0x142a96460  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_InvisibilityEffect {
extern float DEG_1_InvisibilityEffect;
extern float fSmallAngleSpeedS_InvisibilityEffect;

void init_Movement_Constants_fSmallAngleSpeedS_InvisibilityEffect()
{
    fSmallAngleSpeedS_InvisibilityEffect = DEG_1_InvisibilityEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_InvisibilityEffect

// @f4 0x142a96480  game/magic/InvisibilityEffect.cpp:31
extern unsigned char invisibilityRegistrar[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_invisibilityRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(invisibilityRegistrar, EffectArchetypes::INVISIBILITY, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}

// @f4 0x142a964b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_InvisibilityEffect {
extern float fBS2HkScaleSC_InvisibilityEffect;
extern float vBS2HkScaleSC_InvisibilityEffect;
extern float vBS2HkScaleSC_m128_f32_1_InvisibilityEffect;
extern float vBS2HkScaleSC_m128_f32_2_InvisibilityEffect;

void init_bhkConvert_vBS2HkScaleSC_InvisibilityEffect()
{
	vBS2HkScaleSC_InvisibilityEffect = fBS2HkScaleSC_InvisibilityEffect;
	vBS2HkScaleSC_m128_f32_1_InvisibilityEffect = fBS2HkScaleSC_InvisibilityEffect;
	vBS2HkScaleSC_m128_f32_2_InvisibilityEffect = fBS2HkScaleSC_InvisibilityEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_InvisibilityEffect

// @f4 0x142a964e0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_InvisibilityEffect;
extern float vHk2BSScaleSC_InvisibilityEffect;
extern float vHk2BSScaleSC_m128_f32_1_InvisibilityEffect;
extern float vHk2BSScaleSC_m128_f32_2_InvisibilityEffect;

void init_bhkConvert_vHk2BSScaleSC_InvisibilityEffect()
{
	vHk2BSScaleSC_InvisibilityEffect = fHk2BSScaleSC_InvisibilityEffect;
	vHk2BSScaleSC_m128_f32_1_InvisibilityEffect = fHk2BSScaleSC_InvisibilityEffect;
	vHk2BSScaleSC_m128_f32_2_InvisibilityEffect = fHk2BSScaleSC_InvisibilityEffect;
}

// @f4 0x142bd5230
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

// @f4 0x142bd5290
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_InvisibilityEffect()
{
}

// @f4 0x142bd52a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_InvisibilityEffect

// @f4 0x142bd52b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_InvisibilityEffect()
{
}
