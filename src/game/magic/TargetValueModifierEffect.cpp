// Functions of game/magic/TargetValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include "Setting.h"
#include <atomic>
#include "shared/Collector.h"
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "types/CombatController.h"
#include "types/FrenzyEffect.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c87da0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TargetValueModifierEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140c87dc0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TargetValueModifierEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TargetValueModifierEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140c87e00  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TargetValueModifierEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140c87e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TargetValueModifierEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_3917b636_operator_call

// @f4 0x140c87e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TargetValueModifierEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_TargetValueModifierEffect_lambda_4b841932_operator_call

// @f4 0x140c87eb0  game/magic/TargetValueModifierEffect.cpp:123
namespace ns_TargetValueModifierEffect_Instantiate {
extern void *AllocateDefaultAlignedBytes(size_t);
extern __declspec(thread) unsigned etMemContextS;
struct Context {
  unsigned previous;
  Context(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  void restore() { etMemContextS = previous; }
};
struct MagicItem;
enum Archetype {
  Demoralize = 7,
  TurnUndead = 24,
  Rally = 38,
  Calm = 6,
  Frenzy = 8,
  Banish = 42
};
struct EffectSetting {
  char formAndData[0xd0];
  Archetype archetype;
};
struct EffectItem {
  float magnitude;
  unsigned area, duration;
  EffectSetting *setting;
};
struct DispatchTable;
extern const DispatchTable DemoralizeEffect_vftable;
extern const DispatchTable TurnUndeadEffect_vftable;
extern const DispatchTable RallyEffect_vftable;
extern const DispatchTable CalmEffect_vftable;
extern const DispatchTable FrenzyEffect_vftable;
extern const DispatchTable BanishEffect_vftable;
class ActorValueInfo;
struct ValueModifierEffect {
  const DispatchTable *dispatch;
  unsigned char activeEffectState[0x90];
  ActorValueInfo* actorValue;
  float value;
  static void *operator new(size_t size) {
    return AllocateDefaultAlignedBytes(size);
  }
  ValueModifierEffect(MagicTarget *target, MagicItem *spell, EffectItem *item) {
    ValueModifierEffect_ctor(target, spell, item);
  }
  void ValueModifierEffect_ctor(MagicTarget *, MagicItem *, EffectItem *) throw();
};
struct DemoralizeEffect : ValueModifierEffect {
  DemoralizeEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DemoralizeEffect_vftable;
  }
};
struct TurnUndeadEffect : ValueModifierEffect {
  TurnUndeadEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &TurnUndeadEffect_vftable;
  }
};
struct RallyEffect : ValueModifierEffect {
  RallyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &RallyEffect_vftable;
  }
};
struct CalmEffect : ValueModifierEffect {
  CalmEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &CalmEffect_vftable;
  }
};
struct FrenzyEffect : ValueModifierEffect {
  FrenzyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &FrenzyEffect_vftable;
  }
};
struct BanishEffect : ValueModifierEffect {
  BanishEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &BanishEffect_vftable;
  }
};

ValueModifierEffect *TargetValueModifierEffect_Instantiate(MagicTarget *apCaster, MagicItem *apSpell,
                                   EffectItem *apEffect) {
  Context context(0x5c);
  ValueModifierEffect *result = 0;
  if (apEffect) {
    switch (apEffect->setting->archetype) {
    case Demoralize:
      result = new DemoralizeEffect(apCaster, apSpell, apEffect);
      break;
    case TurnUndead:
      result = new TurnUndeadEffect(apCaster, apSpell, apEffect);
      break;
    case Rally:
      result = new RallyEffect(apCaster, apSpell, apEffect);
      break;
    case Calm:
      result = new CalmEffect(apCaster, apSpell, apEffect);
      break;
    case Frenzy:
      result = new FrenzyEffect(apCaster, apSpell, apEffect);
      break;
    case Banish:
      result = new BanishEffect(apCaster, apSpell, apEffect);
      break;
    }
  }
  context.restore();
  return result;
}
}   // namespace ns_TargetValueModifierEffect_Instantiate

// @f4 0x140c880d0  game/magic/TargetValueModifierEffect.cpp:56
namespace ns_TargetValueModifierEffect_CheckTarget {
struct CheckTargetArgs;
struct Result0;

struct CheckTargetArgs
{
	unsigned __int64 pTarget;
};

struct Result0
{
	char pad00[0x130];
	unsigned int u130;
};

Result0* MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char ValueModifierEffect_CheckTarget(CheckTargetArgs*);
unsigned short Actor_GetLevel(Result0*);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, CheckTargetArgs*);

unsigned char TargetValueModifierEffect_CheckTarget(CheckTargetArgs* arArgs)
{
	unsigned __int64 v0 = arArgs->pTarget;
	if (v0)
	{
	Result0* targetAsActor = MagicTarget_GetTargetAsActor(v0);
	if (targetAsActor)
	{
	unsigned char checkTarget = ValueModifierEffect_CheckTarget(arArgs);
	if ((unsigned char)checkTarget)
	{
	if ((targetAsActor->u130 & 0x1e0000) != 0x20000)
	{
	unsigned short level = Actor_GetLevel(targetAsActor);
	unsigned char checkTargetLevelMagnitude = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)level, arArgs);
	if ((unsigned char)checkTargetLevelMagnitude)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TargetValueModifierEffect_CheckTarget

// @f4 0x140c88150  game/magic/TargetValueModifierEffect.cpp:269


bool TargetValueModifierEffect::GetAllowMultipleCastingSourceStacking() const
{
    return false;
}


// @f4 0x140c88160  game/magic/TargetValueModifierEffect.cpp:69
namespace ns_TargetValueModifierEffect_Start {
class ActorValueInfo
{
public:
    bool IsFlag2() const { return (flags >> 2) & 1; }

    char pad00[0x16c];
    uint32_t flags;                 // 0x16c
};

class ActorValueOwner
{
public:
    virtual void V0();
    virtual float GetValue(const ActorValueInfo* apInfo);   // 0x08
};

class Actor
{
public:
    char pad00[0x58];
    ActorValueOwner avOwner;        // 0x58
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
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
    virtual void ClearTargetImpl();
    virtual void Start();           // slot 22 (+0xb0)
    virtual void Finish(); virtual void CanFinish(); virtual void CheckCustomSkillUseConditions(); virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual bool ShouldModifyOnStart();             // 0xd8
    virtual void ModifyOnStart();             // 0xe0
    virtual void ShouldModifyOnUpdate(); virtual void ModifyOnUpdate(); virtual void ShouldModifyOnFinish(); virtual void ModifyOnFinish();
    virtual void ModifyActorValue();
    virtual float GetTargetValue();            // 0x110

    char pad08[0x50];
    MagicTarget* pTarget;           // 0x58
    char pad60[0x7c - 0x60];
    float fDuration;                      // 0x7c
    float fMagnitude;                      // 0x80
    char pad84[0x98 - 0x84];
};

class ValueModifierEffect : public ActiveEffect
{
public:
    const ActorValueInfo* pWhichActorValue;     // 0x98
    float fLastAVDelta;                         // 0xa0
};

class TargetValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void Start();
};

// src: PC_PDB_2019 0x140c88160
void TargetValueModifierEffect::Start()
{
    Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    const ActorValueInfo* pAV = pWhichActorValue;
    float fDelta = GetTargetValue() - pActor->avOwner.GetValue(pAV);
    if (ShouldModifyOnStart())
    {
        fMagnitude = fDelta;
        ModifyOnStart();
    }
    else if (!pWhichActorValue->IsFlag2())
    {
        fMagnitude = fDelta / fDuration;
    }
}
}   // namespace ns_TargetValueModifierEffect_Start

// @f4 0x140c88220  game/magic/TargetValueModifierEffect.cpp:272
extern float real_40800000;

float RallyEffect_GetTargetValue()
{
    return real_40800000;
}

// @f4 0x140c88230  game/magic/TargetValueModifierEffect.cpp:277
// No result yet, so the value starts at zero.
float DemoralizeEffect_GetTargetValue()
{
    return 0.0f;
}

// @f4 0x140c88240  game/magic/TargetValueModifierEffect.cpp:100
namespace ns_TurnUndeadEffect_CheckTarget {
// The object whose state is checked.  src: reasoned name
struct CheckedThing
{
    void* object;  // +0x00
};

extern "C" bool TargetValueModifierEffect_CheckTarget(CheckedThing* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* apObject);
extern "C" bool Actor_IsUndead(void* apObject);

// True when the thing passes its own check and the object it holds passes both
// of its checks.  src: reasoned name
bool CheckedThing_Check(CheckedThing* arArgs)
{
    bool result = TargetValueModifierEffect_CheckTarget(arArgs);
    if (result)
    {
        void* object = MagicTarget_GetTargetAsActor(arArgs->object);
        if (object && Actor_IsUndead(object))
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace ns_TurnUndeadEffect_CheckTarget

// @f4 0x140c88290  game/magic/TargetValueModifierEffect.cpp:247
namespace ns_BanishEffect_Start {
class BanishEffect;
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void* Actor_CheckSummonedActor(void* self, uint8_t flag);
extern "C" void TargetValueModifierEffect_Start(void* self);

extern "C" void BanishEffect_Start(BanishEffect* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x58);
    void* result;
    if (obj != nullptr) {
        result = MagicTarget_GetTargetAsActor(obj);
    } else {
        result = nullptr;
    }
    void* found = Actor_CheckSummonedActor(result, 1);
    if (found != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x80) = 0;
        return;
    }
    TargetValueModifierEffect_Start(self);
}
}   // namespace ns_BanishEffect_Start

// @f4 0x140c882e0  game/magic/TargetValueModifierEffect.cpp:282
extern float real_bf800000;

float CalmEffect_GetTargetValue()
{
    return real_bf800000;
}

// @f4 0x140c882f0  game/magic/TargetValueModifierEffect.cpp:154
namespace ns_CalmEffect_Start {
class CombatManagerLike;

// src: reasoned layout from this function: the object AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2 gives (a kind byte at +0x24; 0x16 is the kind)
struct TESPackage {
    uint8_t unk00[0x24];
    uint8_t PackData_cPackType;   // 24
};

// src: RTTI (.?AVActor@@); fields from this function; slot 256 is called when +0x328 is set
class Actor {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v076();
    virtual void v077();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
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
    virtual void v161();
    virtual void v162();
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
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();

    uint8_t unk008[0x2f8];
    AIProcess* pCurrentProcess;   // 300
    uint8_t unk308[0x20];
    CombatController* pCombatController;   // 328
};

// src: RTTI (.?AVCalmEffect@@, an ActiveEffect); fields from this function
struct CalmEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;   // 58
};

extern CombatManagerLike* BSTSingletonSDMBase_pinstanceS_CombatManager;                                 // the manager told about the actor
Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);                     // the target's actor
void CombatManager_StopCombatWithActor(CombatManagerLike* manager, Actor* actor);  // tells the manager about the actor
bool Actor_IsFleeing(Actor* actor);                              // a state test
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void* value);                                 // the actor's current package
void Actor_EndInterruptPackage(Actor* actor, uint32_t value);              // an actor update
void TargetValueModifierEffect_Start(CalmEffect* effect);                              // the base effect's step

// src: RTTI (slot 22 of CalmEffect's vtable); the function's name is not known. For a target actor with +0x328 set,
// calls its slot 256 and tells BSTSingletonSDMBase_pinstanceS_CombatManager; otherwise, with +0x300 set, the state test passing and a kind-0x16
// package, updates the actor with 0. Then runs the base step.
void CalmEffect_Start(CalmEffect* effect)
{
    if (effect->pTarget) {
        Actor* actor = MagicTarget_GetTargetAsActor(effect->pTarget);
        if (actor) {
            if (actor->pCombatController) {
                actor->StopCombat();
                CombatManager_StopCombatWithActor(BSTSingletonSDMBase_pinstanceS_CombatManager, actor);
            } else if (actor->pCurrentProcess && Actor_IsFleeing(actor)) {
                TESPackage* package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(actor->pCurrentProcess);
                if (package && package->PackData_cPackType == 0x16) {
                    Actor_EndInterruptPackage(actor, 0);
                }
            }
        }
    }
    TargetValueModifierEffect_Start(effect);
}
}   // namespace ns_CalmEffect_Start

// @f4 0x140c883a0  game/magic/TargetValueModifierEffect.cpp:287
extern float real_40400000;

float FrenzyEffect_GetTargetValue()
{
    return real_40400000;
}

// @f4 0x140c883b0  game/magic/TargetValueModifierEffect.cpp:184
namespace ns_FrenzyEffect_Start {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void TargetValueModifierEffect_Start(void* self);


extern "C" void FrenzyEffect_Start(FrenzyEffect* self)
{
    void* p = self->pTarget;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x328) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*)>(vtbl[0x100])(r);
        }
    }
    TargetValueModifierEffect_Start(self);
}
}   // namespace ns_FrenzyEffect_Start

// @f4 0x140c88400  game/magic/TargetValueModifierEffect.cpp:223
namespace ns_FrenzyEffect_Finish {
class MagicTarget;
class TESObjectREFR;
class Actor;
class CombatManager;
class ProcessLists;

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int Bits1, int Bits2>
class BSUntypedPointerHandle {};


template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};


class TESForm {
public:
    virtual void VFunc0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void VFunc5();
    virtual void VFunc6();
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
    virtual void VFunc50();
    virtual void VFunc51();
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
    virtual void VFunc76();
    virtual void VFunc77();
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
    virtual void VFunc112();
    virtual void VFunc113();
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
    virtual void VFunc139();
    virtual void VFunc140();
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
    virtual void VFunc161();
    virtual void VFunc162();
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
    virtual void VFunc179();
    virtual void VFunc180();
    virtual void VFunc181();
    virtual void VFunc182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xE0];
};

class CombatController;
class Actor : public TESObjectREFR {
public:
    void RemoveFleeTarget(TESObjectREFR* apTarget);

    uint8_t pad110[0x218];
    CombatController* currentProcess;
};

class CombatManager {
public:
    void StopCombatWithActor(Actor* apActor);
};

class ProcessLists {
public:
    uint8_t pad00[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint8_t pad08[0x50];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Finish();
};

class TargetValueModifierEffect : public ValueModifierEffect {
};

class FrenzyEffect : public TargetValueModifierEffect {
protected:
    virtual void Finish();
};

// src: PC_PDB_2019 0x140c88400
void FrenzyEffect::Finish() {
    if (target) {
        Actor* pkActor = target->GetTargetAsActor();
        if (pkActor && pkActor->currentProcess) {
            pkActor->StopCombat();
            BSTSingletonSDMBase_pinstanceS_CombatManager->StopCombatWithActor(pkActor);

            pkActor->IncRefCount();
            ProcessLists* pkProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            for (uint32_t i = 0; i < pkProcessLists->highActorHandles.size; ++i) {
                NiPointer<Actor> spOther;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pkProcessLists->highActorHandles[i], spOther);
                Actor* pkOther = spOther.m_pObject;
                if (pkOther) {
                    if (pkOther != pkActor) {
                        pkOther->RemoveFleeTarget(pkActor);
                    }
                    pkOther->DecRefCount();
                }
            }
            pkActor->DecRefCount();
        }
    }
    ValueModifierEffect::Finish();
}
}   // namespace ns_FrenzyEffect_Finish

// @f4 0x140c88540  game/ai/AIProcess.h:1380
namespace ns_TargetValueModifierEffect_lambda_22b7a708_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TargetValueModifierEffect_lambda_22b7a708_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TargetValueModifierEffect_lambda_22b7a708_operator_call

// @f4 0x140c88570  game/ai/AIProcess.h:1395
namespace ns_TargetValueModifierEffect_lambda_2c975393_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TargetValueModifierEffect_lambda_2c975393_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TargetValueModifierEffect_lambda_2c975393_operator_call

// @f4 0x140c885a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TargetValueModifierEffect_lambda_ca48269a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_ca48269a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_ca48269a_operator_call

// @f4 0x140c88620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TargetValueModifierEffect_lambda_ec8f72de_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_ec8f72de_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_ec8f72de_operator_call

// @f4 0x140c886a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TargetValueModifierEffect_lambda_241f5de3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_241f5de3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_241f5de3_operator_call

// @f4 0x140c88730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_0b06d84e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_0b06d84e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TargetValueModifierEffect_lambda_0b06d84e_operator_call

// @f4 0x140c88780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl

// @f4 0x140c88800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TargetValueModifierEffect_lambda_5a3a93a3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_operator_call

// @f4 0x140c88820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl

// @f4 0x140c88870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_dbb60543_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TargetValueModifierEffect_lambda_dbb60543_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_TargetValueModifierEffect_lambda_dbb60543_operator_call

// @f4 0x140c888c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl

// @f4 0x140c88940  game/ai/AIProcess.h:1441
namespace ns_TargetValueModifierEffect_lambda_97e3bcfe_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TargetValueModifierEffect_lambda_97e3bcfe_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TargetValueModifierEffect_lambda_97e3bcfe_operator_call

// @f4 0x140c88980  game/ai/AIProcess.h:1453
namespace ns_TargetValueModifierEffect_lambda_db47aaa1_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TargetValueModifierEffect_lambda_db47aaa1_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TargetValueModifierEffect_lambda_db47aaa1_operator_call

// @f4 0x140c889c0  game/ai/AIProcess.h:1441
namespace ns_TargetValueModifierEffect_lambda_c7fe4241_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TargetValueModifierEffect_lambda_c7fe4241_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_TargetValueModifierEffect_lambda_c7fe4241_operator_call

// @f4 0x140c88a80  game/magic/TargetValueModifierEffect.h:122
namespace ns_BanishEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BanishEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BanishEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BanishEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = BanishEffect_vftable;
    return this;
}
}   // namespace ns_BanishEffect_ctor

// @f4 0x140c88ab0  game/magic/TargetValueModifierEffect.h:137
namespace ns_CalmEffect_ctor {
extern const char CalmEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* CalmEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = CalmEffect_vftable;
    return self;
}
}   // namespace ns_CalmEffect_ctor

// @f4 0x140c88ae0  game/magic/TargetValueModifierEffect.h:96
namespace ns_DemoralizeEffect_ctor {
extern const char DemoralizeEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* DemoralizeEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = DemoralizeEffect_vftable;
    return self;
}
}   // namespace ns_DemoralizeEffect_ctor

// @f4 0x140c88b30  game/magic/TargetValueModifierEffect.h:155
namespace ns_FrenzyEffect_ctor {
extern const char FrenzyEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* FrenzyEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = FrenzyEffect_vftable;
    return self;
}
}   // namespace ns_FrenzyEffect_ctor

// @f4 0x140c88b60  game/magic/TargetValueModifierEffect.h:81
namespace ns_RallyEffect_ctor {
extern const char RallyEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* RallyEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = RallyEffect_vftable;
    return self;
}
}   // namespace ns_RallyEffect_ctor

// @f4 0x140c88b90  game/magic/TargetValueModifierEffect.h:59
namespace ns_TargetValueModifierEffect_ctor {
extern const char TargetValueModifierEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* TargetValueModifierEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = TargetValueModifierEffect_vftable;
    return self;
}
}   // namespace ns_TargetValueModifierEffect_ctor

// @f4 0x140c88bc0  game/magic/TargetValueModifierEffect.h:109
namespace ns_TurnUndeadEffect_ctor {
extern const char TurnUndeadEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* TurnUndeadEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = TurnUndeadEffect_vftable;
    return self;
}
}   // namespace ns_TurnUndeadEffect_ctor

// @f4 0x140c88c90  game/magic/TargetValueModifierEffect.cpp:206
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* Actor_RemoveFleeTarget(void*, void*);

bool FinishFrenzyFunctor_operator_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object2* value4 = (Object2*)tmp;
        if (tmp != apArg1->m0)
        {
            void* value2 = tmp;
            Actor_RemoveFleeTarget(tmp, apArg1->m0);
            value4 = (Object2*)value2;
        }
        Object3* sub = (Object3*)&value4->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
        value8 = value4;
    }
    return true;
}

// @f4 0x140c88d00
namespace ns_BanishEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BanishEffect;

void ActiveEffect_dtor(BanishEffect* object);  // BanishEffect's destructor

// src: RTTI (slot 0 of BanishEffect's vtable, .?AVBanishEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BanishEffect* object, unsigned int flags)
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
}   // namespace ns_BanishEffect_scalar_deleting_dtor

// @f4 0x140c88d60
namespace ns_CalmEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CalmEffect;

void ActiveEffect_dtor(CalmEffect* object);  // CalmEffect's destructor

// src: RTTI (slot 0 of CalmEffect's vtable, .?AVCalmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CalmEffect* object, unsigned int flags)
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
}   // namespace ns_CalmEffect_scalar_deleting_dtor

// @f4 0x140c88dc0
namespace ns_DemoralizeEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DemoralizeEffect;

void ActiveEffect_dtor(DemoralizeEffect* object);  // DemoralizeEffect's destructor

// src: RTTI (slot 0 of DemoralizeEffect's vtable, .?AVDemoralizeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DemoralizeEffect* object, unsigned int flags)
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
}   // namespace ns_DemoralizeEffect_scalar_deleting_dtor

// @f4 0x140c88e20
namespace ns_FrenzyEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FrenzyEffect;

void ActiveEffect_dtor(FrenzyEffect* object);  // FrenzyEffect's destructor

// src: RTTI (slot 0 of FrenzyEffect's vtable, .?AVFrenzyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FrenzyEffect* object, unsigned int flags)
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
}   // namespace ns_FrenzyEffect_scalar_deleting_dtor

// @f4 0x140c88e80
namespace ns_RallyEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class RallyEffect;

void ActiveEffect_dtor(RallyEffect* object);  // RallyEffect's destructor

// src: RTTI (slot 0 of RallyEffect's vtable, .?AVRallyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RallyEffect* object, unsigned int flags)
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
}   // namespace ns_RallyEffect_scalar_deleting_dtor

// @f4 0x140c88ee0
namespace ns_TargetValueModifierEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TargetValueModifierEffect;

void ActiveEffect_dtor(TargetValueModifierEffect* object);  // TargetValueModifierEffect's destructor

// src: RTTI (slot 0 of TargetValueModifierEffect's vtable, .?AVTargetValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TargetValueModifierEffect* object, unsigned int flags)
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
}   // namespace ns_TargetValueModifierEffect_scalar_deleting_dtor

// @f4 0x140c88f40
namespace ns_TurnUndeadEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TurnUndeadEffect;

void ActiveEffect_dtor(TurnUndeadEffect* object);  // TurnUndeadEffect's destructor

// src: RTTI (slot 0 of TurnUndeadEffect's vtable, .?AVTurnUndeadEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TurnUndeadEffect* object, unsigned int flags)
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
}   // namespace ns_TurnUndeadEffect_scalar_deleting_dtor

// @f4 0x142a98f10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect

// @f4 0x142a98f40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TargetValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98f50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect

// @f4 0x142a98f60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect);
}

// @f4 0x142a98f70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect

// @f4 0x142a98f80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect

// @f4 0x142a98f90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float real_41700000;
extern float DEG_15_TargetValueModifierEffect;

void init_DEG_15_TargetValueModifierEffect()
{
	DEG_15_TargetValueModifierEffect = real_41700000 * DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_DEG_15_TargetValueModifierEffect

// @f4 0x142a98fb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TargetValueModifierEffect {
extern float DEG_TO_RAD_TargetValueModifierEffect;
extern float DEG_1_TargetValueModifierEffect;

void init_DEG_1_TargetValueModifierEffect()
{
    DEG_1_TargetValueModifierEffect = DEG_TO_RAD_TargetValueModifierEffect;
}
}   // namespace ns_init_DEG_1_TargetValueModifierEffect

// @f4 0x142a98fd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TargetValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TargetValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TargetValueModifierEffect, 0);
}

// @f4 0x142a98fe0  game/magic/TargetValueModifierEffect.cpp:45
namespace ns_init_banishRegistrar {
extern unsigned char banishRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_banishRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(banishRegistrar, EffectArchetypes::BANISH, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_banishRegistrar

// @f4 0x142a99010  game/magic/TargetValueModifierEffect.cpp:43
typedef void (*EffectFn)();

extern "C" {
    void* ActiveEffectFactory_AutoAERegistrar_ctor(void* registrar, int effectId, EffectFn instantiate, void* unused, EffectFn checkTarget);
    void TargetValueModifierEffect_Instantiate();
    void TargetValueModifierEffect_CheckTarget();
}
extern unsigned char calmRegistrar[];

// Dynamic initializer for the calm active-effect registrar. // src: PDB 1.10.155
void* init_calmRegistrar()
{
    return ActiveEffectFactory_AutoAERegistrar_ctor(calmRegistrar, EffectArchetypes::CALM, TargetValueModifierEffect_Instantiate, nullptr, TargetValueModifierEffect_CheckTarget);
}

// @f4 0x142a99040  game/magic/TargetValueModifierEffect.cpp:40
namespace ns_init_demoralizeRegistrar {
extern unsigned char demoralizeRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_demoralizeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(demoralizeRegistrar, EffectArchetypes::DEMORALIZE, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_demoralizeRegistrar

// @f4 0x142a99070  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TargetValueModifierEffect;
extern float fBS2HkScaleSC_TargetValueModifierEffect;

float init_bhkConvert_fBS2HkScaleSC_TargetValueModifierEffect()
{
    fBS2HkScaleSC_TargetValueModifierEffect = 1.0f / fHk2BSScaleSC_TargetValueModifierEffect;
    return 1.0f / fHk2BSScaleSC_TargetValueModifierEffect;
}

// @f4 0x142a99090  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect {
extern float DEG_15_TargetValueModifierEffect;
extern float fMaxAngleToConsiderForwardC_TargetValueModifierEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect()
{
    fMaxAngleToConsiderForwardC_TargetValueModifierEffect = DEG_15_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect

// @f4 0x142a990b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect {
extern float DEG_15_TargetValueModifierEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect = DEG_15_TargetValueModifierEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect

// @f4 0x142a990d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float fSmallAngleS_TargetValueModifierEffect;

void init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect()
{
    fSmallAngleS_TargetValueModifierEffect = DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect

// @f4 0x142a990f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float fSmallAngleSpeedS_TargetValueModifierEffect;

void init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect()
{
    fSmallAngleSpeedS_TargetValueModifierEffect = DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect

// @f4 0x142a99110  game/magic/TargetValueModifierEffect.cpp:44
namespace ns_init_frenzyRegistrar {
extern unsigned char frenzyRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_frenzyRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(frenzyRegistrar, EffectArchetypes::FRENZY, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_frenzyRegistrar

// @f4 0x142a99140  game/magic/TargetValueModifierEffect.cpp:42
namespace ns_init_rallyRegistrar {
extern unsigned char rallyRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_rallyRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(rallyRegistrar, EffectArchetypes::RALLY, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_rallyRegistrar

// @f4 0x142a99170  game/magic/TargetValueModifierEffect.cpp:41
namespace ns_init_turnUndeadRegistrar {
extern unsigned char turnUndeadRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TurnUndeadEffect_CheckTarget();

void init_turnUndeadRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(turnUndeadRegistrar, EffectArchetypes::TURN_UNDEAD, TargetValueModifierEffect_Instantiate, 0, TurnUndeadEffect_CheckTarget);
}
}   // namespace ns_init_turnUndeadRegistrar

// @f4 0x142a991a0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_TargetValueModifierEffect;
extern float vBS2HkScaleSC_TargetValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_1_TargetValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_2_TargetValueModifierEffect;

void init_bhkConvert_vBS2HkScaleSC_TargetValueModifierEffect()
{
	vBS2HkScaleSC_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
	vBS2HkScaleSC_m128_f32_1_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
	vBS2HkScaleSC_m128_f32_2_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
}

// @f4 0x142a991d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect {
extern float fHk2BSScaleSC_TargetValueModifierEffect;
extern float vHk2BSScaleSC_TargetValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_1_TargetValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_2_TargetValueModifierEffect;

void init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect()
{
	vHk2BSScaleSC_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
	vHk2BSScaleSC_m128_f32_1_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
	vHk2BSScaleSC_m128_f32_2_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect

// @f4 0x142bd6330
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

// @f4 0x142bd6390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect

// @f4 0x142bd63a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect

// @f4 0x142bd63b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect

// @f4 0x142bd63c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect
