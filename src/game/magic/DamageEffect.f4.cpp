// Functions of game/magic/DamageEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140c59c40  game/magic/DamageEffect.cpp:40
namespace ns_DamageEffect_AdjustForPerks {
class TBO_InstanceData;
class MagicItem;
class MagicTarget;
class Actor;
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    return _InterlockedDecrement(&refCount);
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};

class DamageTypeForm : public TESForm {
public:
  char pad[0x28 - sizeof(TESForm)];
  MagicItem *spell;
};
class EffectSetting {
public:
  char pad[0x78];
  TESForm *damageType;
  TESForm *QDamageType() const { return damageType; }
};
class MagicCaster {
public:
  virtual void Unk_00();
  virtual void Update();
  virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float,
                                  bool, float, Actor *);
};
class Actor {
public:
  virtual void Unk_00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk_05();
  virtual void Unk_06();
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
  virtual void Unk_32();
  virtual void Unk_33();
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
  virtual void Unk_4C();
  virtual void Unk_4D();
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
  virtual void Unk_70();
  virtual void Unk_71();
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
  virtual MagicCaster *GetMagicCaster(int aSource);
};
class MagicTarget {
public:
  Actor *GetTargetAsActor();
};
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, Actor *arg1, ...);
extern const float real_3f800000;

class ActiveEffect {
public:
  virtual void Unk_00();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  EffectSetting *QEffectSetting() const;
  char pad[0x48 - 8];
  TESForm *spell;
  char pad2[0x80 - 0x50];
  float fMagnitude;
};
class DamageEffect : public ActiveEffect {
public:
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  TESForm *GetDamageType() const {
    return (QEffectSetting() && QEffectSetting()->QDamageType() &&
            QEffectSetting()->QDamageType()->cFormType == 0xC)
               ? QEffectSetting()->QDamageType()
               : 0;
  }
};

// src: PC_PDB_2019 0x140c59c40
void DamageEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  ActiveEffect::AdjustForPerks(apCaster, apTarget);
  TESForm *damageType = GetDamageType();
  if (damageType) {
    Actor *apTargetActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    BGSObjectInstance spellInstance(spell, 0);
    BGSObjectInstance targetInstance(apTargetActor ? (TESForm *)apTargetActor : 0, 0);
    BGSObjectInstance damageTypeInstance(damageType, 0);
    BGSObjectInstance casterInstance((TESForm *)apCaster, 0);
    float fmagnitude = fMagnitude;
    if (apCaster)
      BGSEntryPoint_HandleEntryPoint(0x70, apCaster, &targetInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    if (apTargetActor)
      BGSEntryPoint_HandleEntryPoint(0x71, apTargetActor, &casterInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    fMagnitude = fmagnitude;
    if (apCaster && ((DamageTypeForm *)damageType)->spell)
      apCaster->GetMagicCaster(3)->CastSpellImmediate(
          ((DamageTypeForm *)damageType)->spell, false, (TESObjectREFR *)apTargetActor,
          real_3f800000, false, 0.0f, 0);
  }
}
}   // namespace ns_DamageEffect_AdjustForPerks

// @f4 0x140c59e60  game/magic/DamageEffect.cpp:80
namespace ns_DamageEffect_Instantiate {
class Actor;
class EffectItem;
class MagicItem;
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void MemoryManager_UpdateInitState(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct GameData
{
	uint8_t unk00[0xD8];
	void*   unkD8;  // D8
};

GameData* BSTSingletonImplicit_ActorValue_QInstance();

class __declspec(novtable) ActiveEffectBase
{
public:
	ActiveEffectBase(void* a_caster, void* a_target, void* a_effect, void* a_source) { ValueModifierEffect_ctor_ActorValueInfo(a_caster, a_target, a_effect, a_source); }

	void ValueModifierEffect_ctor_ActorValueInfo(void* a_caster, void* a_target, void* a_effect, void* a_source) throw();  // initialize

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	uint8_t unk08[0xA0];
};

class DamageEffect : public ActiveEffectBase  // src: RTTI
{
public:
	DamageEffect(void* a_caster, void* a_target, void* a_effect, void* a_source) : ActiveEffectBase(a_caster, a_target, a_effect, a_source) {}

	virtual void Unk00();
};

DamageEffect* DamageEffect_Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
	AllocContext context(0x5C);
	DamageEffect* effect = new DamageEffect(apCaster, apSpell, apEffect, BSTSingletonImplicit_ActorValue_QInstance()->unkD8);
	context.Restore();
	return effect;
}
}   // namespace ns_DamageEffect_Instantiate
