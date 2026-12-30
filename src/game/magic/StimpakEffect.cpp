// Functions of game/magic/StimpakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "ENUM_FORM_ID.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "types/EffectItem.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c846c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StimpakEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_3917b636_operator_call

// @f4 0x140c84710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StimpakEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool StimpakEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_StimpakEffect_lambda_4b841932_operator_call

// @f4 0x140c84780  game/magic/StimpakEffect.cpp:149
namespace ns_StimpakEffect_lambda_f5375c30_operator_call {
void ValueModifierEffect_ModifyActorValue(void* a, void* b, float value, void* extra);

struct Capture
{
    void* first;       // 0x00
    void** second;     // 0x08
    float* value;       // 0x10
};

int StimpakEffect_lambda_f5375c30_operator_call(Capture* self, void* arInfo)
{
    ValueModifierEffect_ModifyActorValue(self->first, *self->second, *self->value, arInfo);
    return BSContainer::Continue;
}
}   // namespace ns_StimpakEffect_lambda_f5375c30_operator_call

// @f4 0x140c847c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StimpakEffect_lambda_7a3db821_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_7a3db821_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_7a3db821_operator_call

// @f4 0x140c84840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StimpakEffect_lambda_bdd7ab89_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_bdd7ab89_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_bdd7ab89_operator_call

// @f4 0x140c848d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StimpakEffect_lambda_0dfa0d65_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StimpakEffect_lambda_0dfa0d65_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StimpakEffect_lambda_0dfa0d65_operator_call

// @f4 0x140c848f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StimpakEffect_lambda_0dfa0d65_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StimpakEffect_lambda_0dfa0d65_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StimpakEffect_lambda_0dfa0d65_helper_func_cdecl

// @f4 0x140c84940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StimpakEffect_lambda_4b888849_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StimpakEffect_lambda_4b888849_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StimpakEffect_lambda_4b888849_operator_call

// @f4 0x140c84990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StimpakEffect_lambda_4b888849_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StimpakEffect_lambda_4b888849_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_StimpakEffect_lambda_4b888849_helper_func_cdecl

// @f4 0x140c84a10  shared/ai/ActorValue.h:345
namespace ns_StimpakEffect_lambda_f958ac1b_operator_call {
uint64_t ValueModifierEffect_ModifyActorValue(uint64_t, uint64_t, float, uint64_t);

uint32_t StimpakEffect_lambda_f958ac1b_operator_call(uint64_t self, uint64_t apForm)
{
    if (!(apForm == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        if (!(value2 == 10)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(apForm + 0x170);
            if (!(value3 != value2)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(apForm + 0x16c);
                if (!((static_cast<uint8_t>((value4 >> 1)) & 1) != 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
                    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6);
                    const float value10 = *reinterpret_cast<const float*>(value7);
                    const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value8, value9, value10, apForm);
                    return BSContainer::Continue;
                }
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(apForm + 0x16c);
        if (!((static_cast<uint8_t>((value3 >> 1)) & 1) != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
            const float value9 = *reinterpret_cast<const float*>(value6);
            const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value7, value8, value9, apForm);
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_StimpakEffect_lambda_f958ac1b_operator_call

// @f4 0x140c84a70  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_f5375c30 {
// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

template <class T>
struct PointerArray {
    T** data;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<T*> begin() { return ArrayIterator<T*>(!size ? 0 : data); }
    ArrayIterator<T*> end() { return ArrayIterator<T*>(!size ? 0 : data + size); }
};

struct CombatGroup {
    uint8_t unk00[0x16c];
    uint32_t groupFlags;
    int32_t type;

    bool IsInactive() const { return ((groupFlags >> 1) & 1) != 0; }
};

struct GroupSource {
    uint8_t unk00[0x438];
    PointerArray<CombatGroup> groups;
};

struct GroupManager {
    uint8_t unk00[0x998];
    PointerArray<CombatGroup> groups;
};

extern GroupManager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
GroupSource* BSTSingletonImplicit_ActorValue_QInstance();
void ValueModifierEffect_ModifyActorValue(void* target, void* source, float strength, CombatGroup* group);

// The arguments every visited group is updated with.
struct GroupUpdate {
    void* target;
    void** source;
    float* strength;
};

// Updates the groups of the given type (5: the source's own groups; 10: all active groups).
void ActorValue_ForEachActorValue_lambda_f5375c30(GroupUpdate* arFunctor, int32_t aeType) {
    if (aeType == 5) {
        PointerArray<CombatGroup>& groups = BSTSingletonImplicit_ActorValue_QInstance()->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            if (*it) {
                ValueModifierEffect_ModifyActorValue(arFunctor->target, *arFunctor->source, *arFunctor->strength, *it);
            }
        }
    } else {
        PointerArray<CombatGroup>& groups = BSTSingletonSDMBase_pinstanceS_TESDataHandler->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            CombatGroup* group = *it;
            if (group && (aeType == 10 || group->type == aeType) && !group->IsInactive()) {
                ValueModifierEffect_ModifyActorValue(arFunctor->target, *arFunctor->source, *arFunctor->strength, group);
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_f5375c30

// @f4 0x140c84b70  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f958ac1b {
// TESDataHandler::ForEachFormOfType<<lambda_f958ac1b9a50e8ca60b992ac0668e1d6> >
// src: PC_PDB_2019 0x140c84b70
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class ActorValueInfo
{
public:
    char pad[0x16c];
    unsigned int uiFlags;   // +0x16c
    int iType;              // +0x170
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};

class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
protected:
    virtual void ModifyActorValue(Actor* apTarget, float afValue, const ActorValueInfo* apInfo);
    friend struct Lambda;
};

// outer lambda captures [this, &pTarget, &fValue]
struct OuterLambda
{
    ValueModifierEffect* pThis;
    Actor*& rpTarget;
    float& rfValue;
};

// inner lambda captures [&iType, &outer]
struct Lambda
{
    const int& riType;
    const OuterLambda& rOuter;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        ActorValueInfo* pInfo = (ActorValueInfo*)apForm;
        if (pInfo)
        {
            int iType = riType;
            if ((iType == 10 || pInfo->iType == iType) && !pInfo->IsFlag1())
                rOuter.pThis->ValueModifierEffect::ModifyActorValue(rOuter.rpTarget, rOuter.rfValue, pInfo);
        }
        return BSContainer::kContinue;
    }
};

struct FormArray
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray formArrays[200]; // +0x68

    void ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc);
};

void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc)
{
    FormArray& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f958ac1b

// @f4 0x140c84c10  game/magic/StimpakEffect.cpp:80
namespace ns_StimpakEffect_ctor {
struct StimpakEffect;
struct Result1;

struct StimpakEffect
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 pWhichActorValue;
	char pada0[0x18];
	unsigned char EssentialTeammate;
};

struct Result1
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

extern void* StimpakEffect_vftable[];
void DualValueModifierEffect_ctor();
Result1* BSTSingletonImplicit_ActorValue_QInstance();

StimpakEffect* StimpakEffect_ctor(StimpakEffect* apThis)
{
	DualValueModifierEffect_ctor();
	apThis->pVtable = StimpakEffect_vftable;
	apThis->EssentialTeammate = 0;
	Result1* instance = BSTSingletonImplicit_ActorValue_QInstance();
	apThis->pWhichActorValue = instance->ud8;
	return apThis;
}
}   // namespace ns_StimpakEffect_ctor

// @f4 0x140c84c60
namespace ns_StimpakEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class StimpakEffect;

void ActiveEffect_dtor(StimpakEffect* object);  // StimpakEffect's destructor

// src: RTTI (slot 0 of StimpakEffect's vtable, .?AVStimpakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StimpakEffect* object, unsigned int flags)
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
}   // namespace ns_StimpakEffect_scalar_deleting_dtor

// @f4 0x140c84cc0  game/magic/StimpakEffect.cpp:125
// Reasoned: runs the update only while the flag at 0xb8 is clear.
struct StimpakEffect_Finish_Object
{
    void ValueModifierEffect_Finish();
    void StimpakEffect_Finish();

    uint8_t unk00[0xb8];
    bool    disabled; // 0xb8
};

void StimpakEffect_Finish_Object::StimpakEffect_Finish()
{
    if (!disabled)
        ValueModifierEffect_Finish();
}

// @f4 0x140c84cd0  game/magic/StimpakEffect.cpp:48
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotD8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[27];
}

// @f4 0x140c84cf0  game/magic/StimpakEffect.cpp:39
namespace ns_StimpakEffect_Instantiate {
class MagicItem;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Globals
{
    char pad[0xd8];
    void* value;        // 0xd8
};

Globals* BSTSingletonImplicit_ActorValue_QInstance() throw();

class ActiveEffect_DualValueModifierEffect_ctor
{
public:
    ActiveEffect_DualValueModifierEffect_ctor(void* a, void* b, void* c) throw();
    virtual ~ActiveEffect_DualValueModifierEffect_ctor();
    char pad[0x98 - 8];
    void* value;        // 0x98
    char pad2[0x18];
    bool flag;          // 0xb8
    char pad3[7];
};

class StimpakEffect : public ActiveEffect_DualValueModifierEffect_ctor
{
public:
    StimpakEffect(void* a, void* b, void* c) throw() : ActiveEffect_DualValueModifierEffect_ctor(a, b, c)
    {
        flag = false;
        value = BSTSingletonImplicit_ActorValue_QInstance()->value;
    }
    virtual ~StimpakEffect();
};

StimpakEffect* StimpakEffect_Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext memoryContext(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0xc0, 0, false);
    StimpakEffect* effect = memory ? new (memory) StimpakEffect(apCaster, apSpell, apEffect) : 0;
    return effect;
}
}   // namespace ns_StimpakEffect_Instantiate

// @f4 0x140c84dd0  game/magic/StimpakEffect.cpp:68
void DualValueModifierEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StimpakEffect_LoadGame(char* self, char* apLoadGameBuffer)
{
    DualValueModifierEffect_LoadGame();
    char* value2 = *reinterpret_cast<char**>(apLoadGameBuffer);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(apLoadGameBuffer))[1](apLoadGameBuffer);
    if (result3 >= 0x1D) {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0xB8), 1, 1);
    }
}

// @f4 0x140c84e20  game/magic/StimpakEffect.cpp:136
namespace ns_StimpakEffect_ModifyActorValue {
// addr: 0x140c84e20
// src: PC_PDB_2019 0x140c84e20
// src: public symbol name, PC_PDB_2019 0x140c84e20

class ActorValueInfo;

struct ActorValueInfoArray
{
    const ActorValueInfo** data;     // 0x00
    uint32_t capacity;                         // 0x08
    uint32_t pad0c;
    uint32_t size;                             // 0x10

    const ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    const ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

struct SingletonTag
{
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char pad000[0xd8];
    const ActorValueInfo* pHealth;            // 0xd8
    char pad0e0[0x438 - 0xe0];
    ActorValueInfoArray SecondaryValues;      // 0x438
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(); virtual void OnAdd(); virtual void OnRemove(); virtual void GetVisualsTarget();
    virtual void Update(); virtual void EvaluateConditions(); virtual void EvaluateActiveStatus(); virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage(); virtual void SetLocation(); virtual void SaveGame(); virtual void LoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void Compare(); virtual void HandleEvent();
    virtual void SwitchAttachedRoot(); virtual void HandleQueuedStart(); virtual void ShouldDispelOnDeath(); virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl(); virtual void Start(); virtual void Finish(); virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions(); virtual void GetCustomSkillUseMagnitudeMultiplier(); virtual void ShouldModifyOnStart(); virtual void ModifyOnStart();
    virtual void ShouldModifyOnUpdate(); virtual void ModifyOnUpdate(); virtual void ShouldModifyOnFinish(); virtual void ModifyOnFinish();
    virtual void ModifyActorValue();
    virtual void GetAdditionalActorValue();
    virtual float GetSecondaryMagnitude();      // slot 35

    char pad08[0x90];
    const ActorValueInfo* pWhichActorValue;   // 0x98
    char pad0a0[0xb8 - 0xa0];
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);   // slot 33
};

class DualValueModifierEffect : public ValueModifierEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

class StimpakEffect : public DualValueModifierEffect
{
public:
    bool EssentialTeammate;                     // 0xb8
    friend struct ApplySecondary;
    void StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

// Applies the secondary magnitude to one value through the base effect.
struct ApplySecondary
{
    StimpakEffect* pEffect;
    Actor*& rActor;
    float& rMagnitude;
    ApplySecondary(StimpakEffect* e, Actor*& a, float& m) : pEffect(e), rActor(a), rMagnitude(m) {}
    void operator()(const ActorValueInfo* av) const { pEffect->ValueModifierEffect::ModifyActorValue(rActor, rMagnitude, av); }
};

template <class F>
inline void ForEachValue(ActorValueInfoArray& values, F f)
{
    const ActorValueInfo** it = values.begin();
    const ActorValueInfo** last = values.end();
    for (; it != last; ++it)
    {
        if (*it)
            f(*it);
    }
}

// StimpakEffect::ModifyActorValue
void StimpakEffect::StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue)
{
    if (!apActor)
        return;
    if (EssentialTeammate)
        return;
    if (pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth)
    {
        ValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
        float fsecondaryMagnitude = GetSecondaryMagnitude() * afModifier;
        ForEachValue(BSTSingletonImplicit<ActorValue>::QInstance().SecondaryValues, ApplySecondary(this, apActor, fsecondaryMagnitude));
    }
    else
    {
        DualValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
    }
}
}   // namespace ns_StimpakEffect_ModifyActorValue

// @f4 0x140c84f10  game/magic/StimpakEffect.cpp:58
extern "C" void DualValueModifierEffect_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0xb8];
    uint8_t b0b8;
};

struct Vec {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void StimpakEffect_SaveGame(Cls* self, Vec* vec)
{
    DualValueModifierEffect_SaveGame(self);
    uint8_t value = self->b0b8;
    uint32_t newSize = vec->size + 1;
    if (newSize > vec->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(vec, newSize);
    }
    vec->data[vec->size] = value;
    vec->size = newSize;
}

// @f4 0x142a98aa0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect

// @f4 0x142a98ad0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StimpakEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98ae0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect);
}

// @f4 0x142a98af0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect

// @f4 0x142a98b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect

// @f4 0x142a98b10  game/magic/StimpakEffect.cpp:159
namespace ns_init_StimpakEffect_stimpakRegistrar {
extern unsigned char StimpakEffect_stimpakRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StimpakEffect_Instantiate();
void ValueModifierEffect_CheckTarget();

void init_StimpakEffect_stimpakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(StimpakEffect_stimpakRegistrar, EffectArchetypes::STIMPAK, StimpakEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_StimpakEffect_stimpakRegistrar

// @f4 0x142a98b40  bscore/bscoremath.h:47
extern float DEG_1_StimpakEffect;
extern float real_41700000;
extern float DEG_15_StimpakEffect;

void init_DEG_15_StimpakEffect()
{
	DEG_15_StimpakEffect = real_41700000 * DEG_1_StimpakEffect;
}

// @f4 0x142a98b60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_StimpakEffect {
extern float DEG_TO_RAD_StimpakEffect;
extern float DEG_1_StimpakEffect;

void init_DEG_1_StimpakEffect()
{
    DEG_1_StimpakEffect = DEG_TO_RAD_StimpakEffect;
}
}   // namespace ns_init_DEG_1_StimpakEffect

// @f4 0x142a98b80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StimpakEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StimpakEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StimpakEffect, 0);
}

// @f4 0x142a98b90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_StimpakEffect {
extern float fHk2BSScaleSC_StimpakEffect;
extern float fBS2HkScaleSC_StimpakEffect;

float init_bhkConvert_fBS2HkScaleSC_StimpakEffect()
{
    fBS2HkScaleSC_StimpakEffect = 1.0f / fHk2BSScaleSC_StimpakEffect;
    return 1.0f / fHk2BSScaleSC_StimpakEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StimpakEffect

// @f4 0x142a98bb0  bspathfinding/MovementDefines.h:247
extern float DEG_15_StimpakEffect;
extern float fMaxAngleToConsiderForwardC_StimpakEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StimpakEffect()
{
    fMaxAngleToConsiderForwardC_StimpakEffect = DEG_15_StimpakEffect;
}

// @f4 0x142a98bd0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_StimpakEffect {
extern float DEG_1_StimpakEffect;
extern float fSmallAngleS_StimpakEffect;

void init_Movement_Constants_fSmallAngleS_StimpakEffect()
{
    fSmallAngleS_StimpakEffect = DEG_1_StimpakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StimpakEffect

// @f4 0x142a98bf0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect {
extern float DEG_1_StimpakEffect;
extern float fSmallAngleSpeedS_StimpakEffect;

void init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect()
{
    fSmallAngleSpeedS_StimpakEffect = DEG_1_StimpakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect

// @f4 0x142a98c10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_StimpakEffect {
extern float fBS2HkScaleSC_StimpakEffect;
extern float vBS2HkScaleSC_StimpakEffect;
extern float vBS2HkScaleSC_m128_f32_1_StimpakEffect;
extern float vBS2HkScaleSC_m128_f32_2_StimpakEffect;

void init_bhkConvert_vBS2HkScaleSC_StimpakEffect()
{
	vBS2HkScaleSC_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
	vBS2HkScaleSC_m128_f32_1_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
	vBS2HkScaleSC_m128_f32_2_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StimpakEffect

// @f4 0x142a98c40  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_StimpakEffect;
extern float vHk2BSScaleSC_StimpakEffect;
extern float vHk2BSScaleSC_m128_f32_1_StimpakEffect;
extern float vHk2BSScaleSC_m128_f32_2_StimpakEffect;

void init_bhkConvert_vHk2BSScaleSC_StimpakEffect()
{
	vHk2BSScaleSC_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
	vHk2BSScaleSC_m128_f32_1_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
	vHk2BSScaleSC_m128_f32_2_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
}

// @f4 0x142bd61a0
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

// @f4 0x142bd6200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect

// @f4 0x142bd6210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect

// @f4 0x142bd6220
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect()
{
}
