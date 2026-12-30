// Functions of game/magic/ValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include "shared/EffectSettingData.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTSingletonImplicit.h"
#include "MagicTarget.h"
#include "types/ValueModifierEffect.h"
#include "types/EffectItem.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c8a780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ValueModifierEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ValueModifierEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ValueModifierEffect_lambda_3917b636_operator_call

// @f4 0x140c8a7d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ValueModifierEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ValueModifierEffect_lambda_4b841932_operator_call

// @f4 0x140c8a820  game/magic/ValueModifierEffect.cpp:45
namespace ns_ValueModifierEffect_ctor {
uint64_t ActiveEffect_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char ValueModifierEffect_vftable[];

uint64_t ValueModifierEffect_ctor(uint64_t self, uint64_t apCaster, uint64_t apSpell, uint64_t apEffect)
{
    ActiveEffect_ctor(self, apCaster, apSpell, apEffect);
    *reinterpret_cast<uint32_t*>(self + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ValueModifierEffect_vftable);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(apEffect + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xd8);
    *reinterpret_cast<uint64_t*>(self + 0x98) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apEffect + 0x10);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value7 + 0x70);
    if ((static_cast<uint8_t>((value8 >> 10)) & 1) == 0) {
        return self;
    }
    *reinterpret_cast<uint32_t*>(self + 0x80) = 0x3f800000;
    return self;
}
}   // namespace ns_ValueModifierEffect_ctor

// @f4 0x140c8a890  game/magic/ValueModifierEffect.cpp:59
namespace ns_ValueModifierEffect_ctor_ActorValueInfo {
uint64_t ActiveEffect_ctor();

extern unsigned char ValueModifierEffect_vftable[];

uint64_t ValueModifierEffect_ctor_ActorValueInfo(uint64_t self, uint64_t apCaster, uint64_t apSpell, EffectItem* apEffect, uint64_t arActorValue)
{
    ActiveEffect_ctor();
    *reinterpret_cast<uint32_t*>(self + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ValueModifierEffect_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x98) = arActorValue;
    const uint64_t value5 = reinterpret_cast<uint64_t>(apEffect->pEffectSetting);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x70);
    if ((static_cast<uint8_t>((value6 >> 10)) & 1) == 0) {
        return self;
    }
    *reinterpret_cast<uint32_t*>(self + 0x80) = 0x3f800000;
    return self;
}
}   // namespace ns_ValueModifierEffect_ctor_ActorValueInfo

// @f4 0x140c8a900  game/magic/ValueModifierEffect.cpp:68
namespace ns_ValueModifierEffect_ClearTargetImpl {
// Stand-in for ActiveEffect (src: RTTI); its slot-21 implementation is ActiveEffect_ClearTargetImpl.
class ValueModifierEffect
{
public:
    virtual void Slot00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();                  // 0xB8
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual void ShouldModifyOnStart();
    virtual void ModifyOnStart();
    virtual void ShouldModifyOnUpdate();
    virtual void ModifyOnUpdate();
    virtual bool ShouldModifyOnFinish();                  // 0xF8

    void ActiveEffect_ClearTargetImpl();

    bool IsFlag16() const { return (uiFlags >> 16) & 1; }
    bool IsFlag17() const { return (uiFlags >> 17) & 1; }

    char pad08[0x84 - 0x8];
    uint32_t uiFlags;             // 0x84
};

// src: RTTI (class name)
class AbsorbEffect : public ValueModifierEffect
{
public:
    void ValueModifierEffect_ClearTargetImpl();
};

// Virtual slot 21: once (flag 0x20000), runs slot 23 when slot 31 allows it and flag 0x10000 is set; then the base version.
void AbsorbEffect::ValueModifierEffect_ClearTargetImpl()
{
    if (ShouldModifyOnFinish() && IsFlag16() && !IsFlag17())
    {
        Finish();
        uiFlags |= 0x20000;
    }
    ActiveEffect_ClearTargetImpl();
}
}   // namespace ns_ValueModifierEffect_ClearTargetImpl

// @f4 0x140c8aa70  game/magic/ValueModifierEffect.cpp:98
namespace ns_ValueModifierEffect_CheckTarget {
struct CheckTargetArgs
{
    void* pTarget;
};

struct Actor
{
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool value);
};

extern void* MagicTarget_GetTargetAsActor(void* pointer);

bool ValueModifierEffect_CheckTarget(CheckTargetArgs* arArgs)
{
    void* pointer = arArgs->pTarget;
    if (pointer != 0)
    {
        Actor* target = (Actor*)MagicTarget_GetTargetAsActor(pointer);
        if (target != 0 && !target->IsDead(true))
            return true;
    }
    return false;
}
}   // namespace ns_ValueModifierEffect_CheckTarget

// @f4 0x140c8aab0  game/magic/ValueModifierEffect.cpp:387
namespace ns_ValueModifierEffect_IsCausingHealthDamage {
class ActorValueInfo;

// src: reasoned (field offset only)
class ActorValue {
public:
    char pad[0xd8];
    ActorValueInfo* Health;
};


// src: PC_PDB_2019 0x140c8aab0
class ActiveEffect {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual bool FUN_vslot29();  // src: reasoned

    float GetMagnitude() const;

    char pad[0x90];
};

// src: PC_PDB_2019 0x140c8aab0
class ValueModifierEffect : public ActiveEffect {
public:
    virtual bool IsCausingHealthDamage();

    const ActorValueInfo* pWhichActorValue;
};

bool ValueModifierEffect::IsCausingHealthDamage()
{
    if (!(GetMagnitude() >= 0.0f)) {
        const ActorValueInfo* health = BSTSingletonImplicit<ActorValue>::QInstance().Health;
        if (health == pWhichActorValue && FUN_vslot29())
            return true;
    }
    return false;
}
}   // namespace ns_ValueModifierEffect_IsCausingHealthDamage

// @f4 0x140c8ab10  game/magic/ValueModifierEffect.cpp:398
namespace ns_ValueModifierEffect_IsCausingRadDamage {
// ValueModifierEffect::IsCausingRadDamage (0x140c8ab10)  // src: PDB 1.10.155


class ActorValueInfo;
class ActorValue
{
public:
    uint8_t unk_000[0x1D0];   // +0x000
    ActorValueInfo* activeValue;        // +0x1D0
};

class ActiveEffect
{
public:
    virtual void Unk_00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual void ShouldModifyOnStart();
    virtual void ModifyOnStart();
    virtual bool ShouldModifyOnUpdate();

    float GetMagnitude() const;

    uint8_t unk_000[0x90];    // +0x008
    ActorValue* actorValue;   // +0x098
};

class ValueModifierEffect : public ActiveEffect
{
};

bool ValueModifierEffect_IsCausingRadDamage(ValueModifierEffect* self)
{
    if (self->GetMagnitude() > 0.0f) {
        void* value = BSTSingletonImplicit<ActorValue>::QInstance().activeValue;
        if (value == self->actorValue) {
            if (self->ShouldModifyOnUpdate()) {
                return true;
            }
        }
    }

    return false;
}
}   // namespace ns_ValueModifierEffect_IsCausingRadDamage

// @f4 0x140c8ab70  game/magic/ValueModifierEffect.cpp:109
namespace ns_ValueModifierEffect_OnAdd {
struct ValueModifierEffect;

struct ValueModifierEffect
{
	char pad00[0x80];
	float fMagnitude;
	char pad84[0x14];
	unsigned __int64 pWhichActorValue;
};

unsigned __int64 ActiveEffect_QEffectSetting();
unsigned char EffectSetting_ShouldNegateMagnitude(unsigned __int64, unsigned __int64);
float ActiveEffect_GetMagnitude(ValueModifierEffect*);
void ActiveEffect_OnAdd(ValueModifierEffect*, unsigned __int64);

void ValueModifierEffect_OnAdd(ValueModifierEffect* apThis, unsigned __int64 apOriginalTarget)
{
	unsigned __int64 u982 = apThis->pWhichActorValue;
	unsigned __int64 effectSetting = ActiveEffect_QEffectSetting();
	unsigned char shouldNegateMagnitude = EffectSetting_ShouldNegateMagnitude(effectSetting, u982);
	if ((unsigned char)shouldNegateMagnitude)
	{
	float magnitude = ActiveEffect_GetMagnitude(apThis);
	apThis->fMagnitude = -magnitude;
	}
	ActiveEffect_OnAdd(apThis, apOriginalTarget);
}
}   // namespace ns_ValueModifierEffect_OnAdd

// @f4 0x140c8abe0  game/magic/ValueModifierEffect.cpp:122
namespace ns_ValueModifierEffect_IsZeroDurationException {
struct MagicItem;

// src: reasoned (vtable slots 103 and 105 of the target)
struct TargetVtbl {
    void* slots0[103];                         // src: reasoned
    int (*GetSlot103)(const MagicItem*);  // src: reasoned
    void* slot104;                             // src: reasoned
    int (*GetSlot105)(const MagicItem*);  // src: reasoned
};

struct MagicItem {
    TargetVtbl* vtbl;  // src: reasoned
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect, fields read only)
struct ValueModifierEffect {
    uint8_t pad00[0x48];        // src: reasoned
    MagicItem* pTarget;  // src: reasoned
    uint8_t pad50[0x34];        // src: reasoned
    uint32_t uiFlags;           // src: reasoned
    bool GetFlag8() const { return (uiFlags >> 8) & 1; }  // src: reasoned
    bool ValueModifierEffect_IsZeroDurationException() const;
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect::IsZeroDurationException)
bool ValueModifierEffect::ValueModifierEffect_IsZeroDurationException() const {
    bool result = false;
    if (GetFlag8()) {
        result = true;
    } else if (pTarget->vtbl->GetSlot105(pTarget) == 2) {
        result = true;
    } else {
        switch (pTarget->vtbl->GetSlot103(pTarget)) {
        case 1:
        case 4:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_ValueModifierEffect_IsZeroDurationException

// @f4 0x140c8ac40  game/magic/ValueModifierEffect.cpp:447
namespace ns_ValueModifierEffect_GetAllowMultipleCastingSourceStacking {
class AbsorbEffect;

bool ValueModifierEffect_GetAllowMultipleCastingSourceStacking(const AbsorbEffect*)
{
    return true;
}
}   // namespace ns_ValueModifierEffect_GetAllowMultipleCastingSourceStacking

// @f4 0x140c8ac50  game/magic/ValueModifierEffect.cpp:440
namespace ns_ValueModifierEffect_GetTarget {
struct ValueModifierEffect_GetTarget_Object;
#ifdef __clang__
void* MagicTarget_GetTargetAsActor(ValueModifierEffect_GetTarget_Object* object)
    __asm__("?MagicTarget_GetTargetAsActor@ns_ValueModifierEffect_GetTarget@@YAIPEAUValueModifierEffect_GetTarget_Object@1@@Z");
#else
uint32_t MagicTarget_GetTargetAsActor(ValueModifierEffect_GetTarget_Object* object);
#endif

// Reasoned: MagicTarget_GetTargetAsActor of the object at 0x58, or 0.
struct ValueModifierEffect
{
#ifdef __clang__
    void* ValueModifierEffect_GetTarget() const
    __asm__("?ValueModifierEffect_GetTarget@ValueModifierEffect@ns_ValueModifierEffect_GetTarget@@QEBAIXZ");
#else
    uint32_t ValueModifierEffect_GetTarget() const;
#endif

    uint8_t               unk00[0x58];
    ValueModifierEffect_GetTarget_Object* pTarget; // 0x58
};

#ifdef __clang__
void* ValueModifierEffect::ValueModifierEffect_GetTarget() const
#else
uint32_t ValueModifierEffect::ValueModifierEffect_GetTarget() const
#endif
{
    return pTarget ? MagicTarget_GetTargetAsActor(pTarget) : 0;
}
}   // namespace ns_ValueModifierEffect_GetTarget

// @f4 0x140c8acd0  game/magic/ValueModifierEffect.cpp:152
namespace ns_ValueModifierEffect_ModifyOnStart {
class ActorValueInfo
{
public:
    unsigned int GetFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x170); }
};

class ActorValueOwner
{
public:
    virtual void VirtualSlot00();
    virtual float GetActorValue(ActorValueInfo* actorValue);
};

class Actor
{
public:
    ActorValueOwner* GetActorValueOwner() { return reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(this) + 0x58); }
};


Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);
void MagicTarget_AdjustResistedEffects(MagicTarget* target, ActorValueInfo* actorValue);
struct ActorValueList
{
    ActorValueInfo* GetHealth() const { return *reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0xd8); }
};
ActorValueList* BSTSingletonImplicit_ActorValue_QInstance();

// Only the slot this function calls is named; the earlier slots keep the layout.
class AccumulatingValueModifierEffect
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* actorValue);

    float ActiveEffect_GetMagnitude();
    void ApplyAccumulatedValue();
    bool IsAccumulationDisabled() const { return (flags >> 7) & 1; }

    void* unk08[10];
    MagicTarget* target;            // 58
    void* unk60[4];
    float accumulatedValue;         // 80
    unsigned int flags;             // 84
    void* unk88[2];
    ActorValueInfo* actorValue;     // 98
};

// src: reasoned name (vtable slot 28 of AccumulatingValueModifierEffect, RTTI): clamps the magnitude so the
// actor value does not drop below zero, stores it, then applies it to the target actor.
void AccumulatingValueModifierEffect::ApplyAccumulatedValue()
{
    float magnitude = ActiveEffect_GetMagnitude();
    if (!IsAccumulationDisabled() && target) {
        Actor* actor = MagicTarget_GetTargetAsActor(target);
        if (actor && !(actorValue->GetFlags() & ~2u) &&
            actorValue != BSTSingletonImplicit_ActorValue_QInstance()->GetHealth()) {
            if (!(magnitude > 0.0f)) {
                float result = actor->GetActorValueOwner()->GetActorValue(actorValue) + magnitude;
                if (!(result >= 0.0f)) {
                    magnitude -= result;
                }
            }
        }
    }
    accumulatedValue = magnitude;
    Actor* actor = target ? MagicTarget_GetTargetAsActor(target) : 0;
    ModifyActorValue(actor, ActiveEffect_GetMagnitude(), 0);
    if (target) {
        MagicTarget_AdjustResistedEffects(target, actorValue);
    }
}
}   // namespace ns_ValueModifierEffect_ModifyOnStart

// @f4 0x140c8ade0  game/magic/ValueModifierEffect.cpp:164
namespace ns_ValueModifierEffect_Start {
// Starts the effect: runs the virtual at +0xE0 when the virtual at +0xD8 says so.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); virtual slots by their vtable offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual bool ShouldModifyOnStart();
    virtual void ModifyOnStart();
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void Start();
};

void ValueModifierEffect::Start()
{
    if (ShouldModifyOnStart())
        ModifyOnStart();
}
}   // namespace ns_ValueModifierEffect_Start

// @f4 0x140c8ae70  game/magic/ValueModifierEffect.cpp:181
namespace ns_ValueModifierEffect_ModifyOnUpdate {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" float ActiveEffect_GetMagnitude(void* self);


extern "C" void ValueModifierEffect_ModifyOnUpdate(ValueModifierEffect* self, float afSecondsElapsed)
{
    void* rsi;
    if (self->pTarget != nullptr) {
        rsi = MagicTarget_GetTargetAsActor(self->pTarget);
    } else {
        rsi = nullptr;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = ActiveEffect_GetMagnitude(self) * afSecondsElapsed;
    void (*fn)(void*, void*, float, int) = reinterpret_cast<void (*)(void*, void*, float, int)>(vtbl[0x108 / 8]);
    fn(self, rsi, v, 0);
}
}   // namespace ns_ValueModifierEffect_ModifyOnUpdate

// @f4 0x140c8aee0  game/magic/ValueModifierEffect.cpp:189
namespace ns_ValueModifierEffect_Update {
// Updates the effect: when it modifies on update, it does so for the elapsed seconds; then the effect's skill
// use is counted for them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; virtual slots no allowed source names by their offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual void ShouldModifyOnStart();
    virtual void ModifyOnStart();
    virtual bool ShouldModifyOnUpdate();                // whether the effect modifies its value on update
    virtual void ModifyOnUpdate(float seconds);   // modifies the value on update

    void DoStandardCustomSkillUsage(float seconds);   // counts the effect's skill use
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void Update(float seconds);
};

void ValueModifierEffect::Update(float afSecondsElapsed)
{
    if (ShouldModifyOnUpdate())
        ModifyOnUpdate(afSecondsElapsed);
    DoStandardCustomSkillUsage(afSecondsElapsed);
}
}   // namespace ns_ValueModifierEffect_Update

// @f4 0x140c8af30  game/magic/ValueModifierEffect.cpp:249
namespace ns_ValueModifierEffect_ShouldModifyOnFinish {
// Whether the effect modifies its value when it finishes: bit 1 of its base effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: RTTI (EffectSetting); data after CommonLibF4 TESForms.h
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;   // 070
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* ActiveEffect_QEffectSetting() const;   // the effect's base object

};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool ShouldModifyOnFinish() const;
};

bool ValueModifierEffect::ShouldModifyOnFinish() const
{
    return ActiveEffect_QEffectSetting()->data.IsFlagSet(1);
}
}   // namespace ns_ValueModifierEffect_ShouldModifyOnFinish

// @f4 0x140c8b5e0  game/magic/ValueModifierEffect.cpp:200
namespace ns_ValueModifierEffect_CheckCustomSkillUseConditions {
// src: PC_PDB_2019 0x140c8b5e0 (declaration types; members are read and written at byte offsets)

class Actor;
class ActorValueInfo;

struct ActorVtbl {
    void* unk000[0x7f0 / 8];
    bool (*CanUseSkill)(Actor* self);  // 7F0
};

class Actor {
public:
    ActorVtbl* vtbl;  // 00
    uint8_t unk008[0x2d0 - 0x8];
    uint32_t boolFlags;        // 2D0

    bool GetSkillFlag() const { return (boolFlags >> 18) & 1; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActorValue {
public:
    uint8_t unk000[0xa8];
    ActorValueInfo* avA8;   // A8
    uint8_t unk0b0[0x270 - 0xb0];
    ActorValueInfo* av270;  // 270
    uint8_t unk278[0x8];
    ActorValueInfo* av280;  // 280
};


class ValueModifierEffect {
public:
    virtual ~ValueModifierEffect();

protected:
    virtual bool CheckCustomSkillUseConditions() const;

public:
    uint8_t unk008[0x58 - 0x8];
    MagicTarget* target;          // 58
    uint8_t unk060[0x98 - 0x60];
    ActorValueInfo* actorValue;   // 98
};

bool ValueModifierEffect::CheckCustomSkillUseConditions() const
{
    bool result = true;
    Actor* targetActor = target->GetTargetAsActor();
    if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av270
        || actorValue == BSTSingletonImplicit<ActorValue>::QInstance().avA8) {
        result = targetActor->vtbl->CanUseSkill(targetActor);
    } else if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av280) {
        result = targetActor->GetSkillFlag();
    }
    return result;
}
}   // namespace ns_ValueModifierEffect_CheckCustomSkillUseConditions

// @f4 0x140c8b800  game/ai/AIProcess.h:1380
namespace ns_ValueModifierEffect_lambda_a94235c9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ValueModifierEffect_lambda_a94235c9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ValueModifierEffect_lambda_a94235c9_operator_call

// @f4 0x140c8b830  game/ai/AIProcess.h:1395
namespace ns_ValueModifierEffect_lambda_d148fe26_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ValueModifierEffect_lambda_d148fe26_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ValueModifierEffect_lambda_d148fe26_operator_call

// @f4 0x140c8b860  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ValueModifierEffect_lambda_db67f466_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c8b8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ValueModifierEffect_lambda_5066df53_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ValueModifierEffect_lambda_5066df53_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ValueModifierEffect_lambda_5066df53_operator_call

// @f4 0x140c8b960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ValueModifierEffect_lambda_7887cee1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ValueModifierEffect_lambda_7887cee1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ValueModifierEffect_lambda_7887cee1_operator_call

// @f4 0x140c8b9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_d53f41c6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ValueModifierEffect_lambda_d53f41c6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ValueModifierEffect_lambda_d53f41c6_operator_call

// @f4 0x140c8ba10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_d53f41c6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ValueModifierEffect_lambda_d53f41c6_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ValueModifierEffect_lambda_d53f41c6_helper_func_cdecl

// @f4 0x140c8ba60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_123fb89b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ValueModifierEffect_lambda_123fb89b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ValueModifierEffect_lambda_123fb89b_operator_call

// @f4 0x140c8bab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_123fb89b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ValueModifierEffect_lambda_123fb89b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ValueModifierEffect_lambda_123fb89b_helper_func_cdecl

// @f4 0x140c8bb30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_d6b9f9fc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ValueModifierEffect_lambda_d6b9f9fc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ValueModifierEffect_lambda_d6b9f9fc_operator_call

// @f4 0x140c8bb80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ValueModifierEffect_lambda_d6b9f9fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ValueModifierEffect_lambda_d6b9f9fc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ValueModifierEffect_lambda_d6b9f9fc_helper_func_cdecl

// @f4 0x140c8bc00  game/ai/AIProcess.h:1441
namespace ns_ValueModifierEffect_lambda_d229ee97_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ValueModifierEffect_lambda_d229ee97_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ValueModifierEffect_lambda_d229ee97_operator_call

// @f4 0x140c8bc40  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ValueModifierEffect_lambda_ca9c4543_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140c8bc80  game/ai/AIProcess.h:1441
namespace ns_ValueModifierEffect_lambda_c2cbe7f1_operator_call {
struct SourceByte {
    uint8_t value;              // +0x00
};

struct CompareByte {
    uint64_t unk00;             // +0x00
    uint64_t unk08;             // +0x08
    uint64_t unk10;             // +0x10
    uint16_t unk18;             // +0x18
    uint8_t  code;              // +0x1a
};

struct CallArg;
struct Holder { CallArg* target; };
struct Wrapper { Holder* holder; };
struct Arg1 { SourceByte* byteSource; Wrapper* chain; };
struct Arg2 { CompareByte* cmp; };
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(CallArg*, Arg2*);

int ValueModifierEffect_lambda_c2cbe7f1_operator_call(Arg1* a, Arg2* arEquippedItem) {
    if (arEquippedItem->cmp->code == a->byteSource->value)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(a->chain->holder->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ValueModifierEffect_lambda_c2cbe7f1_operator_call

// @f4 0x140c8bcb0  bsmain/bspointerhandlesmartpointer.h:101
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* BSPointerHandleSmartPointer_operator_assign_ValueModifierEffect(RefObject* rhs);
};

PtrHolder* PtrHolder::BSPointerHandleSmartPointer_operator_assign_ValueModifierEffect(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}

// @f4 0x140c8bd00
namespace ns_ValueModifierEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ValueModifierEffect;

void ActiveEffect_dtor(ValueModifierEffect* object);  // ValueModifierEffect's destructor

// src: RTTI (slot 0 of ValueModifierEffect's vtable, .?AVValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ValueModifierEffect* object, unsigned int flags)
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
}   // namespace ns_ValueModifierEffect_scalar_deleting_dtor

// @f4 0x140c8bd60  shared/ai/ActorValue.h:272
namespace ns_ActorValue_QWATER_BREATHING {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot280() {
    return BSTSingletonImplicit_ActorValue_QInstance()[80];
}
}   // namespace ns_ActorValue_QWATER_BREATHING

// @f4 0x142a99400  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ValueModifierEffect

// @f4 0x142a99430  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a99440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect

// @f4 0x142a99450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect

// @f4 0x142a99460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect

// @f4 0x142a99470  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ValueModifierEffect);
}

// @f4 0x142a99480  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ValueModifierEffect {
extern float DEG_1_ValueModifierEffect;
extern float real_41700000;
extern float DEG_15_ValueModifierEffect;

void init_DEG_15_ValueModifierEffect()
{
	DEG_15_ValueModifierEffect = real_41700000 * DEG_1_ValueModifierEffect;
}
}   // namespace ns_init_DEG_15_ValueModifierEffect

// @f4 0x142a994a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ValueModifierEffect {
extern float DEG_TO_RAD_ValueModifierEffect;
extern float DEG_1_ValueModifierEffect;

void init_DEG_1_ValueModifierEffect()
{
    DEG_1_ValueModifierEffect = DEG_TO_RAD_ValueModifierEffect;
}
}   // namespace ns_init_DEG_1_ValueModifierEffect

// @f4 0x142a994c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ValueModifierEffect, 0);
}

// @f4 0x142a994d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ValueModifierEffect {
extern float fHk2BSScaleSC_ValueModifierEffect;
extern float fBS2HkScaleSC_ValueModifierEffect;

float init_bhkConvert_fBS2HkScaleSC_ValueModifierEffect()
{
    fBS2HkScaleSC_ValueModifierEffect = 1.0f / fHk2BSScaleSC_ValueModifierEffect;
    return 1.0f / fHk2BSScaleSC_ValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ValueModifierEffect

// @f4 0x142a994f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ValueModifierEffect {
extern float DEG_15_ValueModifierEffect;
extern float fMaxAngleToConsiderForwardC_ValueModifierEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ValueModifierEffect()
{
    fMaxAngleToConsiderForwardC_ValueModifierEffect = DEG_15_ValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ValueModifierEffect

// @f4 0x142a99510  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ValueModifierEffect {
extern float DEG_15_ValueModifierEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ValueModifierEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ValueModifierEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ValueModifierEffect = DEG_15_ValueModifierEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ValueModifierEffect

// @f4 0x142a99530  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ValueModifierEffect {
extern float DEG_1_ValueModifierEffect;
extern float fSmallAngleS_ValueModifierEffect;

void init_Movement_Constants_fSmallAngleS_ValueModifierEffect()
{
    fSmallAngleS_ValueModifierEffect = DEG_1_ValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ValueModifierEffect

// @f4 0x142a99550  bspathfinding/MovementDefines.h:208
extern float DEG_1_ValueModifierEffect;
extern float fSmallAngleSpeedS_ValueModifierEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ValueModifierEffect()
{
    fSmallAngleSpeedS_ValueModifierEffect = DEG_1_ValueModifierEffect;
}

// @f4 0x142a99570  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ValueModifierEffect {
extern float fBS2HkScaleSC_ValueModifierEffect;
extern float vBS2HkScaleSC_ValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_1_ValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_2_ValueModifierEffect;

void init_bhkConvert_vBS2HkScaleSC_ValueModifierEffect()
{
	vBS2HkScaleSC_ValueModifierEffect = fBS2HkScaleSC_ValueModifierEffect;
	vBS2HkScaleSC_m128_f32_1_ValueModifierEffect = fBS2HkScaleSC_ValueModifierEffect;
	vBS2HkScaleSC_m128_f32_2_ValueModifierEffect = fBS2HkScaleSC_ValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ValueModifierEffect

// @f4 0x142a995a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ValueModifierEffect {
extern float fHk2BSScaleSC_ValueModifierEffect;
extern float vHk2BSScaleSC_ValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_1_ValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_2_ValueModifierEffect;

void init_bhkConvert_vHk2BSScaleSC_ValueModifierEffect()
{
	vHk2BSScaleSC_ValueModifierEffect = fHk2BSScaleSC_ValueModifierEffect;
	vHk2BSScaleSC_m128_f32_1_ValueModifierEffect = fHk2BSScaleSC_ValueModifierEffect;
	vHk2BSScaleSC_m128_f32_2_ValueModifierEffect = fHk2BSScaleSC_ValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ValueModifierEffect

// @f4 0x142a995d0  game/magic/ValueModifierEffect.cpp:36
// callee and data/function references resolve by their addresses in the symbol names (src: executable addresses).
extern "C" {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* arg0, uintptr_t arg1, void* arg2, uintptr_t arg3, void* arg4);
extern unsigned char valueModifierRegistrar;
void ValueModifierEffect_Instantiate();
void ValueModifierEffect_CheckTarget();
}

// src: reasoned name -- registers a handler table with the runtime.
void RegisterHandlerTable()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(&valueModifierRegistrar, EffectArchetypes::VALUE_MODIFIER, (void*)&ValueModifierEffect_Instantiate, 0, (void*)&ValueModifierEffect_CheckTarget);
}

// @f4 0x142bd6480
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

// @f4 0x142bd64e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ValueModifierEffect

// @f4 0x142bd64f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ValueModifierEffect

// @f4 0x142bd6500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ValueModifierEffect

// @f4 0x142bd6510
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ValueModifierEffect()
{
}
