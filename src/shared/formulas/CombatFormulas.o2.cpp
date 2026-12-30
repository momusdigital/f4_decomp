// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "Setting.h"
#include <emmintrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/Point3.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "BSTSingletonImplicit.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/AttackData.h"
#include "types/BGSAttackData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "IMovementState.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/TESPackage.h"
#include "types/TESRace.h"
#include "types/TeleportPath.h"
#include "types/BGSTransform.h"
#include "types/DestructibleObjectData.h"
#include "enums/BSContainer.h"
#include "types/BGSEntryPoint.h"

// @f4 0x14065ef90  shared/formulas/CombatFormulas.cpp:1176
namespace ns_CombatFormulas_GetDamageSkillMultiplier {


extern float fDamageSkillMin_uValue_str;
extern float fDamageSkillMax_uValue_str;
extern float fDamagePCSkillMin_uValue_str;
extern float fDamagePCSkillMax_uValue_str;

float CombatFormulas_GetDamageSkillMultiplier(ActorValueOwner* apActor, float afSkillValue)
{
    if (apActor != 0)
    {
        if (apActor->GetIsPlayerOwner() != 0)
        {
            return ((fDamagePCSkillMax_uValue_str - fDamagePCSkillMin_uValue_str) * (afSkillValue * 0.01f)) + fDamagePCSkillMin_uValue_str;
        }
    }
    return ((fDamageSkillMax_uValue_str - fDamageSkillMin_uValue_str) * (afSkillValue * 0.01f)) + fDamageSkillMin_uValue_str;
}
}   // namespace ns_CombatFormulas_GetDamageSkillMultiplier

// @f4 0x14065f010  shared/formulas/CombatFormulas.cpp:1194
void CombatFormulas_CalcWeaponDamage_TESAmmo(void* a, void* b, void* c, float d, float e);

// Reasoned: CombatFormulas_CalcWeaponDamage_TESAmmo without the third argument.
void CombatFormulas_CalcWeaponDamage(void* a, void* b, float d, float e)
{
    CombatFormulas_CalcWeaponDamage_TESAmmo(a, b, NULL, d, e);
}

// @f4 0x14065f030  shared/formulas/CombatFormulas.cpp:1206
namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo {
class TESAmmo;
class ActorValueInfo {
public:
  char definition[0x170];
  int eAVType;
};
class ActorValue {
public:
  char attributes[0x150];
  ActorValueInfo *pMELEE_DAMAGE;
  char damageValues[0xf0];
  ActorValueInfo *pSTRENGTH;
  char specialValues[0x10];
  ActorValueInfo *pUNARMED_DAMAGE;
};
class ActorValueOwner;
struct ActorValueOps {
  void (*destroy)(ActorValueOwner *);
  float (*getValue)(const ActorValueOwner *, const ActorValueInfo &);
  void (*otherValueOperations[8])();
  bool (*isPlayer)(const ActorValueOwner *);
};
class ActorValueOwner {
public:
  ActorValueOps *ops;
  float get(const ActorValueInfo *value) const {
    return ops->getValue(this, *value);
  }
};
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
  const ActorValueOwner *valueOwner() const {
    if (formType == 45)
      return reinterpret_cast<const ActorValueOwner *>(
          reinterpret_cast<const char *>(this) + 0x130);
    return reinterpret_cast<const ActorValueOwner *>(
        reinterpret_cast<const char *>(this) + 0x58);
  }
};
class TESObjectWEAP {
public:
  struct InstanceData {
    char attackData[0x120];
    ActorValueInfo *pSkill;
    char weaponProperties[0xf];
    signed char eType;
  };
};
extern float GamePlayFormulas_CalculateItemHealthDamageBonus(float);
extern float CombatFormulas_GetDamageSkillMultiplier(const ActorValueOwner *, float);
extern float TESObjectWEAP_CalculateAttackDamage(const TESObjectWEAP::InstanceData &,
                           const TESAmmo *);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern float ActorValueOwner_GetClampedActorValue(const ActorValueOwner *, const ActorValueInfo &);
extern float fDamageWeaponMult_uValue_str, fDamageStrengthMult_uValue_str, fDamageStrengthBase_uValue_str;
class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *,
                                const TESObjectWEAP::InstanceData *,
                                const TESAmmo *, float, float);
};
// src: PC_PDB_2019 0x14065f030
float CombatFormulas::CalcWeaponDamage(
    const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon,
    const TESAmmo *apAmmo, float afCondition, float afDamageMultiplier) {
  const ActorValueInfo *skill = apWeapon ? apWeapon->pSkill : 0;
  const ActorValueOwner *actor = apActorForm ? apActorForm->valueOwner() : 0;
  float bonus = 0, meleeMult = 1, conditionBonus = 0;
  if (apWeapon) {
    switch (apWeapon->eType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      if (actor)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    case -1:
    case 0:
      if (actor)
        bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 7:
      conditionBonus = GamePlayFormulas_CalculateItemHealthDamageBonus(afCondition);
      break;
    case 9:
      if (actor && !apAmmo)
        meleeMult += actor->get(BSTSingletonImplicit_ActorValue_QInstance().pMELEE_DAMAGE);
      break;
    }
  } else if (actor && !apAmmo) {
    bonus = actor->get(BSTSingletonImplicit_ActorValue_QInstance().pUNARMED_DAMAGE);
  }
  float skillValue = actor && skill && skill->eAVType == 2
                         ? ActorValueOwner_GetClampedActorValue(actor, *skill)
                         : 100.0f;
  float skillMult = actor && skill && skill->eAVType == 2
                        ? CombatFormulas_GetDamageSkillMultiplier(actor, skillValue)
                        : 1.0f;
  float multiplier = skillMult * afDamageMultiplier * meleeMult;
  float damage = 0;
  if (apWeapon) {
    float baseMultiplier = fDamageWeaponMult_uValue_str;
    damage = TESObjectWEAP_CalculateAttackDamage(*apWeapon, apAmmo) * baseMultiplier;
  }
  if (actor && actor->ops->isPlayer(actor) && apWeapon &&
      apWeapon->eType == 0) {
    float strengthMult = fDamageStrengthMult_uValue_str;
    const ActorValueInfo *value = BSTSingletonImplicit_ActorValue_QInstance().pSTRENGTH;
    float strengthBase = fDamageStrengthBase_uValue_str;
    damage *= actor->get(value) * strengthMult + strengthBase;
  }
  return (damage + conditionBonus + bonus) * multiplier;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamage_TESAmmo

// @f4 0x14065f2f0  shared/formulas/CombatFormulas.cpp:1327
namespace ns_CombatFormulas_CalcWeaponDamagePerSecond {
extern "C" float HitData_PredictBaseDamage(void* self, void* arg);
extern "C" float CombatFormulas_CalcWeaponAttacksPerSecond(void* self, void* arg);

extern "C" float CombatFormulas_CalcWeaponDamagePerSecond(void* apActorForm, void* apTargetForm, void* arWeapon)
{
    float scale = HitData_PredictBaseDamage(apActorForm, apTargetForm);
    float value = CombatFormulas_CalcWeaponAttacksPerSecond(apActorForm, arWeapon);
    return value * scale;
}
}   // namespace ns_CombatFormulas_CalcWeaponDamagePerSecond

// @f4 0x14065f6d0  shared/formulas/CombatFormulas.cpp:1396
namespace ns_CombatFormulas_CalcWeaponAccuracy {
struct BGSAimModel {
  unsigned char form[0x20];
  float minCone, maxCone;
  float coneIncreasePerShot, coneDecreasePerSecond;
  unsigned coneDecreaseDelay;
  float sneakMultiplier, recoilSpring, recoilSights;
  float maxRecoil, minRecoil, hipMultiplier;
  unsigned shotsForRunaway;
  float recoilArc, recoilRotation, ironSightsMultiplier, stability;
};

struct Data {
  unsigned char handling[0x88];
  BGSAimModel *aimModel;
  unsigned char properties[0xa6];
  unsigned char cAccuracyBonus;
  signed char eType;
};
struct TESObjectWEAP {
  unsigned char form[0x198];
  Data data;
};
struct WeaponInstance {
  TESObjectWEAP *weapon;
  Data *instance;
  BGSAimModel *aimModel() const {
    return instance ? instance->aimModel : weapon->data.aimModel;
  }
  unsigned char bonus() const {
    return instance ? instance->cAccuracyBonus : weapon->data.cAccuracyBonus;
  }
};
extern void BGSEntryPoint_HandleEntryPoint(unsigned, Actor *, const WeaponInstance *, float &);
extern float TESObjectWEAP_GetShotsPerSecond(TESObjectWEAP *, Data *);
extern float TESObjectWEAP_GetIronSightFOV(TESObjectWEAP *, Data *);
extern float fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str;
extern float fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str, fWeaponAccuracyConeOfFireWeight_uValue_str, fWeaponAccuracyRecoilWeight_uValue_str,
    fWeaponAccuracyFOVWeight_uValue_str;
extern float fVATSMeleeChanceToHit_uValue_str;
inline float normalizedAccuracy(float value, float minimum, float maximum) {
  float fraction = (value - minimum) / (maximum - minimum);
  if (fraction > 0.0f) {
    if (fraction >= 1.0f)
      return 1.0f;
  } else {
    fraction = 0.0f;
  }
  return fraction;
}

// src: weapon accuracy game settings and the public aim model layout
float ComputeWeaponAccuracy(const WeaponInstance *weapon, Actor *apActor) {
  float score = 0.0f;
  BGSAimModel *aim = weapon->aimModel();
  if (aim) {
    float modifier = 1.0f;
    if (apActor)
      BGSEntryPoint_HandleEntryPoint(0x86, apActor, weapon, modifier);
    float cone =
        (aim->minCone + aim->maxCone) * aim->ironSightsMultiplier * modifier;
    float coneScore =
        1.0f - normalizedAccuracy(cone, fWeaponAccuracyConeOfFireNormalizationMin_uValue_str, fWeaponAccuracyConeOfFireNormalizationMax_uValue_str);
    float recoilMultiplier = TESObjectWEAP_GetShotsPerSecond(weapon->weapon, weapon->instance);
    float shots = float(aim->shotsForRunaway);
    float recoil = (aim->maxRecoil + aim->minRecoil) * recoilMultiplier /
                   (shots > 0.0f ? shots : 1.0f);
    float recoilScore =
        1.0f - normalizedAccuracy(recoil, fWeaponAccuracyRecoilNormalizationMin_uValue_str, fWeaponAccuracyRecoilNormalizationMax_uValue_str);
    float viewScore =
        normalizedAccuracy(TESObjectWEAP_GetIronSightFOV(weapon->weapon, weapon->instance),
                           fWeaponAccuracyFOVNormalizationMin_uValue_str, fWeaponAccuracyFOVNormalizationMax_uValue_str);
    score = fWeaponAccuracyConeOfFireWeight_uValue_str * coneScore + fWeaponAccuracyRecoilWeight_uValue_str * recoilScore +
            fWeaponAccuracyFOVWeight_uValue_str * viewScore;
    score += weapon->bonus() * 0.01f;
  } else {
    int type = weapon->weapon->data.eType;
    if (static_cast<unsigned>(type + 1) <= 7)
      score = fVATSMeleeChanceToHit_uValue_str;
  }
  return score;
}
}   // namespace ns_CombatFormulas_CalcWeaponAccuracy

// @f4 0x14065f920  shared/formulas/CombatFormulas.cpp:1440
namespace ns_CombatFormulas_CalcCombatWeaponDPS {
class TESAmmo;
// Per-weapon noise data: multipliers at +0x2C, +0x34 and +0x3C.
struct TESCombatStyle {
    char unk00[0x2C];        // 00
    float GeneralData_fMeleeScoreMult;            // 2C
    char unk30[0x04];        // 30
    float GeneralData_fRangedScoreMult;          // 34
    char unk38[0x04];        // 38
    float GeneralData_fUnarmedScoreMult;             // 3C
};

// The weapon as this code reads it: slot 104 (vtable offset 0x340) gives its noise data, +0x1B8 its mods.
class TESNPC {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk094();
    virtual void Unk095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetHasPLSpecTex();
    virtual TESCombatStyle* GetNoiseData();  // 104

    char unk008[0x1B0];      // 008
    void* pFormRace;              // 1B8
};

// The base object a type-0x41 item gives through slot 51 (its weapon at +0xE0).
struct N_F920Base {
    char unk000[0xE0];       // 000
    TESNPC* weapon;    // 0E0
};

// The item: its type at +0x1A; slot 51 (vtable offset 0x198) gives its base.
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk50();
    virtual N_F920Base* GetBase();  // 51

    char unk08[0x12];        // 08
    uint8_t cFormType;        // 1A
};

// The actor making the noise: flags at +0x2A8 (bit 6: silent, bit 13: loud) and its stance at +0x2CF.
struct N_F920Actor {
    char unk000[0x2A8];      // 000
    uint32_t flags;          // 2A8
    char unk2AC[0x23];       // 2AC
    int8_t stance;           // 2CF
};

// What the noise is computed for.
struct N_F920Context {
    N_F920Actor* actor;      // 00
};

extern float fDamageUnarmedPenalty_uValue_str;  // the silenced multiplier
extern float fCombatBoundWeaponDPSBonus_uValue_str;  // the loud bonus

float HitData_PredictBaseDamage(TESForm* item);                           // the item's base noise
float CombatFormulas_CalcWeaponAttacksPerSecond(TESForm* item, N_F920Context* context);   // the context's noise factor
TESCombatStyle* Actor_GetCombatStyle(TESForm* item);                     // a type-0x41 item's noise data
bool TESRace_QCanUseMeleeWeapons(void* mods);                                  // whether the mods silence the weapon

inline bool N_F920Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (the noise an item makes; the real name is not known yet).
// 0 for a silent actor; otherwise the item's noise times the context factor, silenced by the weapon's mods unless the
// actor has a stance, scaled by the noise data for the stance and raised for a loud actor.
float CombatFormulas_CalcCombatWeaponDPS(TESForm* apActorForm, TESForm* apTargetForm, N_F920Context* arWeapon, const TESAmmo* apAmmo, TESCombatStyle* apCombatStyle)
{
    if (arWeapon->actor && N_F920Bit(arWeapon->actor->flags, 6)) {
        return 0.0f;
    }
    const float base = HitData_PredictBaseDamage(apActorForm);
    float noise = CombatFormulas_CalcWeaponAttacksPerSecond(apActorForm, arWeapon) * base;
    TESNPC* weapon;
    if (apActorForm->cFormType == 0x2D) {
        weapon = reinterpret_cast<TESNPC*>(apActorForm);
    } else if (apActorForm->cFormType == 0x41) {
        weapon = apActorForm->GetBase()->weapon;
    } else {
        weapon = NULL;
    }
    if (!apCombatStyle) {
        if (apActorForm->cFormType == 0x41) {
            apCombatStyle = Actor_GetCombatStyle(apActorForm);
        } else if (weapon) {
            apCombatStyle = weapon->GetNoiseData();
        } else {
            goto done;
        }
    }
    if (weapon && !(arWeapon->actor && arWeapon->actor->stance) && weapon->pFormRace && TESRace_QCanUseMeleeWeapons(weapon->pFormRace)) {
        noise *= fDamageUnarmedPenalty_uValue_str;
    }
    if (apCombatStyle) {
        const int32_t stance = arWeapon->actor ? arWeapon->actor->stance : 0;
        if (stance) {
            if (static_cast<uint32_t>(stance - 7) <= 3) {
                noise *= apCombatStyle->GeneralData_fRangedScoreMult;
            } else {
                noise *= apCombatStyle->GeneralData_fMeleeScoreMult;
            }
        } else {
            noise *= apCombatStyle->GeneralData_fUnarmedScoreMult;
        }
    }
done:
    if (arWeapon->actor && N_F920Bit(arWeapon->actor->flags, 13)) {
        noise += fCombatBoundWeaponDPSBonus_uValue_str;
    }
    return noise;
}
}   // namespace ns_CombatFormulas_CalcCombatWeaponDPS

// @f4 0x14065fef0  shared/formulas/CombatFormulas.cpp:1745
namespace ns_CombatFormulas_CalcArmorSkillFactor {


extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float fArmorRatingPCMax_uValue_str;
extern float fArmorRatingPCBase_uValue_str;

float CombatFormulas_CalcArmorSkillFactor(ActorValueOwner* apActor, float afArmorSkill)
{
    if (apActor != 0)
    {
        if (apActor->GetIsPlayerOwner() != 0)
        {
            return ((fArmorRatingPCMax_uValue_str - fArmorRatingPCBase_uValue_str) * (afArmorSkill * 0.01f)) + fArmorRatingPCBase_uValue_str;
        }
    }
    return ((fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * (afArmorSkill * 0.01f)) + fArmorRatingBase_uValue_str;
}
}   // namespace ns_CombatFormulas_CalcArmorSkillFactor

// @f4 0x14065ff70  shared/formulas/CombatFormulas.cpp:1773
namespace ns_CombatFormulas_CalcBlock {
extern float fArmorRatingMax_uValue_str;
extern float fArmorRatingBase_uValue_str;
extern float real_3c23d70a;
extern float fShieldScalingFactor_uValue_str;
extern float fShieldBaseFactor_uValue_str;
extern float fBlockWeaponScaling_uValue_str;
extern float fBlockWeaponBase_uValue_str;
extern float fBlockPowerAttackMult_uValue_str;

float CombatFormulas_CalcBlock(float afRating, float afBlockSkill, float afShieldPerks, bool abUsingWeapon, bool abUsingHands, bool abIncomingPowerAttack)
{
    float value = (fArmorRatingMax_uValue_str - fArmorRatingBase_uValue_str) * afBlockSkill * real_3c23d70a + fArmorRatingBase_uValue_str;

    if (!abUsingHands && !abUsingWeapon) {
        value = (value + afShieldPerks) * afRating * fShieldScalingFactor_uValue_str + fShieldBaseFactor_uValue_str;
    }
    else {
        value = value * afRating * fBlockWeaponScaling_uValue_str + fBlockWeaponBase_uValue_str;
    }

    if (abIncomingPowerAttack)
        value = value * fBlockPowerAttackMult_uValue_str;

    return value;
}
}   // namespace ns_CombatFormulas_CalcBlock

// @f4 0x14065fff0  shared/formulas/CombatFormulas.cpp:1801
extern "C" float fCombatDistance_uValue_str;

float CombatFormulas_CalcWeaponReach(float scalar)
{
    float factor = fCombatDistance_uValue_str;
    return scalar * factor;
}

// @f4 0x1406601f0  shared/formulas/CombatFormulas.cpp:1837
uint64_t CombatFormulas_CalcStagger(uint32_t, uint64_t, uint32_t, uint64_t);

extern float fCombatExplosionStaggerPowerThreshold_uValue_str;

uint64_t CombatFormulas_CalcExplosionStagger(uint64_t apTarget, uint64_t apExplosion, float afPower, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apExplosion + 0x140);
    if (!(value1 == 0)) {
        const float value2 = fCombatExplosionStaggerPowerThreshold_uValue_str;
        if (!(!(afPower > value2))) {
            return CombatFormulas_CalcStagger(0, apTarget, value1, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140660220  shared/formulas/CombatFormulas.cpp:1850
namespace ns_CombatFormulas_CalcStagger {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESActorBase {
public:
    uint8_t unk00[0x1ac];
    int iLevel;
};

class Actor {
public:
    virtual void vfunc0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc5();
    virtual void vfunc6();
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
    virtual void vfunc50();
    virtual void vfunc51();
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
    virtual void vfunc76();
    virtual void vfunc77();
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
    virtual void vfunc112();
    virtual void vfunc113();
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
    virtual void vfunc139();
    virtual void vfunc140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESActorBase* GetActorBase() throw();
};


class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModStaggerTarget = 0x21,
        kModStaggerAttacker = 0x22
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum STAGGER_MAGNITUDE {
    kStaggerNone = 0,
    kStaggerLarge = 4
};

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

static inline Actor* ActorFromOwner(ActorValueOwner* apOwner)
{
    return apOwner ? (Actor*)((char*)apOwner - 0x58) : 0;
}

// src: PC_PDB_2019 0x140660220
STAGGER_MAGNITUDE CombatFormulas::CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude)
{
    Actor* attacker = ActorFromOwner(apAttacker);
    Actor* target = ActorFromOwner(apTarget);
    int attackerLevel = attacker ? attacker->GetActorBase()->iLevel : 1;
    aiStaggerMagnitude += attackerLevel;
    int targetLevel = target ? target->GetActorBase()->iLevel : 1;
    float ftempMagnitude = (float)(aiStaggerMagnitude - targetLevel);
    BGSObjectInstance attackerInstance((TESForm*)attacker, 0);
    BGSObjectInstance targetInstance((TESForm*)target, 0);
    if (attackerInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerAttacker, (Actor*)attackerInstance.pObject, &targetInstance, &ftempMagnitude);
    if (targetInstance.pObject)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModStaggerTarget, (Actor*)targetInstance.pObject, &attackerInstance, &ftempMagnitude);
    int result = (int)ftempMagnitude;
    if (result > 4)
        result = 4;
    else if (result < 0)
        result = 0;
    return (STAGGER_MAGNITUDE)result;
}
}   // namespace ns_CombatFormulas_CalcStagger

// @f4 0x140660370  shared/formulas/CombatFormulas.cpp:2264
namespace ns_CombatFormulas_CalcAttackActionPointsDrain {
extern const float real_3f800000;
extern float fActionPointsBashBase_uValue_str;
extern float fActionPointsPowerBashBase_uValue_str;
extern float fActionPointsAttackWeaponBase_uValue_str;
extern float fActionPointsAttackWeaponMult_uValue_str;
extern float fPowerAttackActionPointsPenalty_uValue_str;

class SpellItem;

// src: PDB 1.10.155
class TBO_InstanceData
{
public:
	virtual void Release(int a_delete);
	long iRefCount;  // 08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
	TESForm* pObject;                                  // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 08
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};




extern "C" float TESWeightForm_GetFormWeight(TESForm* apObject, TBO_InstanceData* apInstanceData);
extern "C" const BGSObjectInstanceT<TESObjectWEAP>* Actor_GetUnarmedWeapon(Actor* apActor, BGSObjectInstanceT<TESObjectWEAP>* apResult);
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* apInstance, const BGSObjectInstanceT<TESObjectWEAP>* apWeapon);
extern "C" void BGSEntryPoint_HandleEntryPoint(int aiEntryPoint, Actor* apActor, const BGSObjectInstance* apInstance, float* apValue);

static inline void ReleaseInstanceData(TBO_InstanceData* apInstanceData)
{
	if (apInstanceData != nullptr && _InterlockedDecrement(&apInstanceData->iRefCount) == 0)
		apInstanceData->Release(1);
}

struct CombatFormulas
{
	// src: PC_PDB_2019 0x140660370
	static float CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatFormulas::CalcAttackActionPointsDrain(ActorValueOwner* apActor, BGSAttackData* apAttackData, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	float fresult = 0.0f;

	// ActorValueOwner is a base subobject at offset 0x58 inside Actor
	Actor* pActor = apActor != nullptr ? reinterpret_cast<Actor*>(reinterpret_cast<char*>(apActor) - 0x58) : nullptr;

	if (((unsigned char)(apAttackData->Data.uiFlags >> 1) & 1) != 0)
	{
		if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
			fresult = fActionPointsPowerBashBase_uValue_str;
		else
			fresult = fActionPointsBashBase_uValue_str;
	}
	else if (((unsigned char)(apAttackData->Data.uiFlags >> 2) & 1) != 0)
	{
		BGSObjectInstanceT<TESObjectWEAP> weaponInstance;
		BGSObjectInstance unarmedInstance;

		float fFormWeight = TESWeightForm_GetFormWeight(arWeapon.pObject, arWeapon.spInstanceData.pPtr);
		fFormWeight = fFormWeight > 0.0f ? fFormWeight : real_3f800000;
		fresult = (fActionPointsAttackWeaponMult_uValue_str * fFormWeight + fActionPointsAttackWeaponBase_uValue_str) * fPowerAttackActionPointsPenalty_uValue_str;

		const BGSObjectInstanceT<TESObjectWEAP>* pUnarmedWeapon = Actor_GetUnarmedWeapon(pActor, &weaponInstance);
		BGSObjectInstance_ctor(&unarmedInstance, pUnarmedWeapon);
		ReleaseInstanceData(weaponInstance.spInstanceData.pPtr);

		const BGSObjectInstance* pInstance = &unarmedInstance;
		if (arWeapon.pObject != nullptr)
			pInstance = &arWeapon;

		BGSEntryPoint_HandleEntryPoint(27, pActor, pInstance, &fresult);

		ReleaseInstanceData(unarmedInstance.spInstanceData.pPtr);
	}

	return fresult * apAttackData->Data.fActionPointsMult;
}
}   // namespace ns_CombatFormulas_CalcAttackActionPointsDrain

// @f4 0x1406604c0  shared/formulas/CombatFormulas.cpp:2296
extern "C" float fActionPointsBlockStaggerMult_uValue_str;
extern "C" float fActionPointsBlockDmgMult_uValue_str;
extern "C" float fActionPointsBlockBase_uValue_str;

struct CombatFormulas_CalcBlockActionPointsDrain_Struct {
    uint8_t unk00[0x94];
    float unk94;
    uint8_t unk98[0x08];
    float unka0;
    uint8_t unka4[0x08];
    int32_t unkac;
};

extern "C" float CombatFormulas_CalcBlockActionPointsDrain(CombatFormulas_CalcBlockActionPointsDrain_Struct* self)
{
    float a = self->unka0 * self->unk94;
    float b = (float)self->unkac * fActionPointsBlockStaggerMult_uValue_str + fActionPointsBlockBase_uValue_str;
    return a * fActionPointsBlockDmgMult_uValue_str + b;
}

// @f4 0x140660500  shared/formulas/CombatFormulas.cpp:1882
namespace ns_CombatFormulas_CheckKnockdown {
extern float real_42c80000;
extern float fKnockdownBaseHealthThreshold_uValue_str;
extern float fKnockdownCurrentHealthThreshold_uValue_str;
extern float fKnockdownDamageMult_uValue_str;
extern float fKnockdownAgilMult_uValue_str;
extern float fKnockdownChance_uValue_str;
extern float real_42480000;
extern float fKnockdownDamageBase_uValue_str;
extern float fKnockdownAgilBase_uValue_str;
extern float real_447a0000;

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
};

Value* BSTSingletonImplicit_ActorValue_QInstance();

struct ActorValueOwner {
    virtual void unk00();
    virtual float GetActorValue(uint64_t id);
    virtual void GetPermanentActorValue();
    virtual float GetBaseActorValue(uint64_t id);
};

uint32_t BSRandom_UnsignedInt_uint(uint32_t max);

bool CombatFormulas_CheckKnockdown(ActorValueOwner* apActor, int aiDamage)
{
    bool result = false;
    uint64_t id = BSTSingletonImplicit_ActorValue_QInstance()->unkd8;
    float value = apActor->GetActorValue(id);
    if (value > 0.0f && (value - static_cast<float>(aiDamage)) > 0.0f) {
        id = BSTSingletonImplicit_ActorValue_QInstance()->unkd8;
        float max = apActor->GetBaseActorValue(id);
        if (static_cast<float>(aiDamage) / max * real_42c80000 > fKnockdownBaseHealthThreshold_uValue_str) {
            result = true;
        } else if (static_cast<float>(aiDamage) / value * real_42c80000 > fKnockdownCurrentHealthThreshold_uValue_str) {
            float chance = (static_cast<float>(aiDamage) * fKnockdownDamageMult_uValue_str + fKnockdownDamageBase_uValue_str) /
                           (real_42480000 * fKnockdownAgilMult_uValue_str + fKnockdownAgilBase_uValue_str);
            if (chance >= fKnockdownChance_uValue_str)
                (&chance)[0] = fKnockdownChance_uValue_str;
            unsigned int roll = BSRandom_UnsignedInt_uint(0xFFFFFFFFu) % 1000;
            chance *= real_447a0000;
            if (static_cast<int>(roll) < static_cast<int>(chance))
                result = true;
        }
    }
    return result;
}
}   // namespace ns_CombatFormulas_CheckKnockdown

// @f4 0x140660660  shared/formulas/CombatFormulas.cpp:1945
namespace ns_CombatFormulas_GetKnockbackSpeed {
extern float fKnockbackAgilMult_uValue_str;
extern const float real_42480000;
extern float fKnockbackAgilBase_uValue_str;
extern float fKnockbackDamageMult_uValue_str;
extern float fKnockbackDamageBase_uValue_str;
// src: reasoned — evaluates an integer-scaled value with shared affine factors.
float EvaluateScaledIntegerValue(void *context, int32_t aiDamage) {
  (void)context;
  float factor = real_42480000 * fKnockbackAgilMult_uValue_str + fKnockbackAgilBase_uValue_str;
  float result = static_cast<float>(aiDamage) * fKnockbackDamageMult_uValue_str + fKnockbackDamageBase_uValue_str;
  return result * factor;
}
}   // namespace ns_CombatFormulas_GetKnockbackSpeed

// @f4 0x1406606d0  shared/formulas/CombatFormulas.cpp:1975
namespace ns_CombatFormulas_GetArrowGravity {
extern "C" float fArrowGravityMult_uValue_str;
extern "C" float fArrowGravityBase_uValue_str;
extern "C" float real_3f800000;
extern "C" float fArrowWeakGravity_uValue_str;

extern "C" float CombatFormulas_GetArrowGravity(float afArrowPower, float afMarksmanSkill)
{
    float t = (fArrowGravityBase_uValue_str - fArrowGravityMult_uValue_str * afMarksmanSkill) * afArrowPower + (real_3f800000 - afArrowPower) * fArrowWeakGravity_uValue_str;
    return t >= 0.0f ? t : 0.0f;
}
}   // namespace ns_CombatFormulas_GetArrowGravity

// @f4 0x140660720  shared/formulas/CombatFormulas.cpp:1994
namespace ns_CombatFormulas_CalcArrowPower {
extern float fArrowBowMinTime_uValue_str;
extern float real_3f800000;
extern float fArrowMinPower_uValue_str;
extern float fBowDrawTime_uValue_str;

float CombatFormulas_CalcArrowPower(float afButtonHeldSecs, float afWeaponSpeedMult, float fallbackRange)
{
    float low = fArrowBowMinTime_uValue_str;
    float delta = afButtonHeldSecs - low;
    float result = real_3f800000;

    if (!(0.0f < delta))
        return fArrowMinPower_uValue_str;

    if (!(0.0f < afWeaponSpeedMult))
        afWeaponSpeedMult = result;

    float span = (fBowDrawTime_uValue_str - low) / afWeaponSpeedMult;

    if (!(span <= delta))
    {
        result = (result - fArrowMinPower_uValue_str) * (delta / span) + fArrowMinPower_uValue_str;
    }

    return result;
}
}   // namespace ns_CombatFormulas_CalcArrowPower

// @f4 0x140660790  shared/formulas/CombatFormulas.cpp:2033
namespace ns_CombatFormulas_GetArrowPowerSpeedMult {
extern float fArrowMinPower_uValue_str;
extern float real_3f800000;
extern float fArrowMinVelocity_uValue_str;

float CombatFormulas_GetArrowPowerSpeedMult(float afProjectilePower)
{
    return (afProjectilePower - fArrowMinPower_uValue_str) / (real_3f800000 - fArrowMinPower_uValue_str) * (real_3f800000 - fArrowMinVelocity_uValue_str) + fArrowMinVelocity_uValue_str;
}
}   // namespace ns_CombatFormulas_GetArrowPowerSpeedMult

// @f4 0x1406607d0  shared/formulas/CombatFormulas.cpp:2039
namespace ns_CombatFormulas_GetArrowWeaponSpeedMult {
extern uint32_t S5_CombatFormulas;
extern float fconst;
extern float fArrowBowFastMult_uValue_str;
extern float fArrowBowSlowMult_uValue_str;
extern float real_3f800000;
extern float fArrowMinBowVelocity_uValue_str;

float CombatFormulas_GetArrowWeaponSpeedMult(float afWeaponSpeed)
{
    float upper = fArrowBowFastMult_uValue_str;
    float lower = fArrowBowSlowMult_uValue_str;
    float one = real_3f800000;
    float clamped = afWeaponSpeed;
    float scale;

    if ((S5_CombatFormulas & 1) == 0)
    {
        scale = (one - fArrowMinBowVelocity_uValue_str) / (upper - lower);
        S5_CombatFormulas |= 1;
        fconst = scale;
    }
    else
    {
        scale = fconst;
    }

    if (clamped >= upper)
        clamped = upper;
    if (clamped > lower)
        ;
    else
        clamped = lower;

    return one + (lower - clamped) * scale;
}
}   // namespace ns_CombatFormulas_GetArrowWeaponSpeedMult

// @f4 0x1406608f0  shared/formulas/CombatFormulas.cpp:2066
namespace ns_CombatFormulas_GetInitialTargetValue {
// addr: 0x1406608f0
// src: reasoned from disassembly, names from PC_PDB_2019 0x1406608f0
extern "C" float powf(float, float);
extern "C" float fCombatDistanceMin_uValue_str;
extern "C" float fCombatVulnerabilityMod_uValue_str;
extern "C" float fCombatRelativeDamageMod_uValue_str;
extern "C" float real_3c23d70a;
extern "C" float real_3f800000;
extern "C" float fCombatDamageScale_uValue_str;
float CombatFormulas_GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance) {
    float fHealthLost = (afTargetBaseHealth - afTargetCurrentHealth) * fCombatVulnerabilityMod_uValue_str;
    float fDamageRatio = (afTargetModfiedDamage / afActorBaseHealth) * fCombatRelativeDamageMod_uValue_str;
    float fDist = afDistance - fCombatDistanceMin_uValue_str;
    float fScaled = (fDist > 0.0f ? fDist : 0.0f) * real_3c23d70a;
    return powf(real_3f800000 / (fScaled + real_3f800000), fCombatDamageScale_uValue_str) * (fDamageRatio + fHealthLost);
}
}   // namespace ns_CombatFormulas_GetInitialTargetValue

// @f4 0x140660980  shared/formulas/CombatFormulas.cpp:2084
namespace ns_CombatFormulas_GetCriticalChance {
extern void *BSTSingletonImplicit_ActorValue_QInstance();
// src: reasoned — evaluates an optional object's interface with a shared
// context.
float EvaluateOptionalObjectInterface(void *apActor) {
  if (apActor) {
    void *manager = BSTSingletonImplicit_ActorValue_QInstance();
    void *context =
        *reinterpret_cast<void **>(static_cast<uint8_t *>(manager) + 0xA0);
    void *component = static_cast<uint8_t *>(apActor) + 0x58;
    typedef float (*Evaluate)(void *, void *);
    Evaluate *methods = *static_cast<Evaluate **>(component);
    return methods[1](component, context);
  }
  return 0.0f;
}
}   // namespace ns_CombatFormulas_GetCriticalChance

// @f4 0x140660af0  shared/formulas/CombatFormulas.cpp:1091
namespace ns_CombatFormulas_CalcExplosionPower {
// The unit value.  src: reasoned name
extern "C" float real_3f800000;

// Blends a value between two bounds and returns the falloff weight.
// src: reasoned name
float CombatFormulas_CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance)
{
    if (afExplosionInnerRadius >= afDistance)
        return real_3f800000;

    if (afExplosionOuterRadius >= afDistance) {
        float t = (afDistance - afExplosionInnerRadius) / (afExplosionOuterRadius - afExplosionInnerRadius);
        return real_3f800000 - t * t;
    }

    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalcExplosionPower

// @f4 0x140660ba0  shared/formulas/CombatFormulas.cpp:1146
extern float fCombatGrenadeBounceTimeMin_uValue_str;
extern float fCombatGrenadeBounceTimeMax_uValue_str;

float CombatFormulas_GetGrenadeBounceTime()
{
    return ((fCombatGrenadeBounceTimeMax_uValue_str - fCombatGrenadeBounceTimeMin_uValue_str) * 0.5f) + fCombatGrenadeBounceTimeMin_uValue_str;
}

// @f4 0x140660bd0  shared/formulas/CombatFormulas.cpp:1078
// Does nothing (an empty override or callback).
void CombatFormulas_GetBaseChanceToHitFromSize()
{
}

// @f4 0x140660c80  shared/formulas/CombatFormulas.cpp:1157
extern float fBloodSplatterCountRandomMargin_uValue_str;
extern float fBloodSplatterCountBase_uValue_str;
extern float fBloodSplatterCountDamageMult_uValue_str;
extern float fBloodSplatterCountDamageBase_uValue_str;

float BSRandom_Float(float lo, float hi);

int CombatFormulas_GetScreenSplatterCount(float level)
{
    float range = fBloodSplatterCountRandomMargin_uValue_str;
    float offset = fBloodSplatterCountBase_uValue_str;
    float base = fBloodSplatterCountDamageMult_uValue_str * level + fBloodSplatterCountDamageBase_uValue_str;
    float rnd = BSRandom_Float(-range, range);
    int value = (int)((base + offset) + rnd);
    return value < 0 ? 0 : value;
}

// @f4 0x140661300  shared/formulas/CombatFormulas.cpp:2414
namespace ns_CombatFormulas_CalculateActorAccuracyMult {
struct ValueHolder {
    char pad[0x78];
    float value;
};

struct CombatState {
    char pad[0x21];
    uint8_t flag;
};

struct CombatController {
    char pad[0x48];
    CombatState* flag;
};

struct Actor {
    char pad[0x328];
    CombatController* sub;
};

extern float fCombatAccuracyGroupMultMin_uValue_str;
extern float fCombatAccuracyGroupMultMax_uValue_str;
extern float fCombatAccuracyBlindFireMult_uValue_str;
extern float fCombatAccuracyTargetLostMult_uValue_str;

extern ValueHolder* Actor_GetCombatStyle();
extern float CombatAIFormulas_CalcGroupOffensiveMult(Actor* owner);
extern float CombatAIFormulas_Interpolate(float a, float b, float c);
extern bool Actor_IsBlindFiring(Actor* owner);

float CombatFormulas_CalculateActorAccuracyMult(Actor* arActor) {
    float result = Actor_GetCombatStyle()->value;
    result *= CombatAIFormulas_Interpolate(CombatAIFormulas_CalcGroupOffensiveMult(arActor), fCombatAccuracyGroupMultMin_uValue_str, fCombatAccuracyGroupMultMax_uValue_str);
    if (Actor_IsBlindFiring(arActor))
        result *= fCombatAccuracyBlindFireMult_uValue_str;
    CombatController* sub = arActor->sub;
    if (sub && sub->flag->flag != 0)
        result *= fCombatAccuracyTargetLostMult_uValue_str;
    return result;
}
}   // namespace ns_CombatFormulas_CalculateActorAccuracyMult

// @f4 0x140661380  shared/formulas/CombatFormulas.cpp:2438
namespace ns_CombatFormulas_CalculateActorAimStability {
extern SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty;

class ActorValueInfo;
class BGSBodyPartData;


// The table of the game's actor value forms; this function reads the one at +0x20.
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown00;
    ActorValueInfo* pUnknown08;
    ActorValueInfo* pUnknown10;
    ActorValueInfo* pUnknown18;
    ActorValueInfo* pUnknown20;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// Everything of Actor before its ActorValueOwner base (+0x58).
class ActorBase58 {
public:
    virtual ~ActorBase58();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public ActorBase58, public ActorValueOwner {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// <lambda_057807cb1de61585380160c06cc4c0cd>: counts the actor's crippled arm parts. Its third capture is not read by
// the ForEachPart instance this function calls.
struct CrippledArmCounter {
    uint32_t& ruiCrippledArms;
    const Actor& rActor;
    uint16_t& rusUnused;
};

class BGSBodyPartData {
public:
    // BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >
    void BGSBodyPartData_ForEachPart_lambda_057807cb(const CrippledArmCounter& arFunctor);
};

class CombatFormulas {
public:
    static float CalculateActorAimStability(const Actor& arActor);
};

// src: PC_PDB_2019 0x140661380
float CombatFormulas::CalculateActorAimStability(const Actor& arActor) {
    const ActorValueInfo& rStabilityInfo = *ActorValue::QInstance().pUnknown20;
    float fBaseStability = arActor.GetBaseActorValue(rStabilityInfo);
    uint32_t uiCrippledArms = 0;
    uint16_t usUnused;
    BGSBodyPartData* pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
        CrippledArmCounter counter = { uiCrippledArms, arActor, usUnused };
        pBodyPartData->BGSBodyPartData_ForEachPart_lambda_057807cb(counter);
    }
    float fStability = static_cast<float>(uiCrippledArms) * fAimStabilityCrippledArmPenalty.uValue.f + fBaseStability;
    if (fStability > 1.0f) {
        return 1.0f;
    }
    if (fStability >= 0.0f) {
        return fStability;
    }
    return 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateActorAimStability

// @f4 0x140661430  shared/formulas/CombatFormulas.cpp:2449
namespace ns_CombatFormulas_CalculateAimModelWobble {
class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
};

class TESFileArray;


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}




class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
};



class ActorState : public IMovementState {
public:
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }

    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class MovementControllerNPC;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    TESForm* pUnknown2F0;
    BGSLocation* pUnknown2F8;
    AIProcess* pCurrentProcess;    // +0x300
    ActorMover* pUnknown308;
    BGSKeyword* pUnknown310;
    MovementControllerNPC* pUnknown318;
    TESPackage* pUnknown320;
    CombatController* pUnknown328;
    TESFaction* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    BGSDialogueBranch* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    CastPowerItem* pUnknown408;
    TESForm* pUnknown410;
    TESRace* pUnknown418;
    Perks* pUnknown420;
    BipedAnim* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class PlayerCharacter : public Actor {
public:
    UnknownBlock100 Unknown490[9];
    void* pUnknownD90;
    TeleportPath* pUnknownD98;
    TESObjectWEAP* pUnknownDA0;
    void* pUnknownDA8;
    void* pUnknownDB0;
    void* pUnknownDB8;
    void* pUnknownDC0;
    void* pUnknownDC8;
    void* pUnknownDD0;
    void* pUnknownDD8;
    void* pUnknownDE0;
    void* pUnknownDE8;
    void* pUnknownDF0;
    void* pUnknownDF8;
    unsigned char ucUnknownE00;
    unsigned char ucFlagsE01;
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* TESObjectREFR_pPlayerRefr;

// PlayerCharacter pointer in uninitialized data (set at runtime).
extern PlayerCharacter* pPlayer_2;

// Multiplier applied to the stability factor in the case below (initialized data; 1.0 in the file).
extern float fAimStabilityCrouchedScopeMult_uValue_str;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// Capture chain of the per-item callback. AIProcess_ForEachEquippedItem_lambda_54d8df1c (AIProcess::ForEachEquippedItem<lambda>) visits the
// equipped items whose form type matches (0x2b here) and, through this chain, lowers *pStability to a per-item
// float (item entry +0x20, then +0x20, then +0x3c) when that is smaller.
struct WeaponStabilityCallback {
    float* pStability;
};

struct EquippedWeaponCallback {
    WeaponStabilityCallback* pCallback;
};

struct EquippedItemCallback {
    EquippedWeaponCallback* pCallback;
};

void AIProcess_ForEachEquippedItem_lambda_54d8df1c(AIProcess* apProcess, unsigned char aeFormType, EquippedItemCallback& arCallback);

class CombatFormulas {
public:
    static float CalculateAimModelWobble(Actor& arActor);
};

// src: PC_PDB_2019 0x140661430
float CombatFormulas::CalculateAimModelWobble(Actor& arActor)
{
    ActorValue& rActorValue = ActorValue::QInstance();
    float factorStability = arActor.GetActorValue(*rActorValue.pUnknown020);
    if (&arActor == TESObjectREFR_pPlayerRefr && arActor.GetFlags2Bits11() - 1 <= 3 && (pPlayer_2->ucFlagsE01 & 4)) {
        factorStability *= fAimStabilityCrouchedScopeMult_uValue_str;
    }

    float fweaponStability = 1.0f;
    if (arActor.pCurrentProcess) {
        WeaponStabilityCallback kStability = {&fweaponStability};
        EquippedWeaponCallback kWeapon = {&kStability};
        EquippedItemCallback kItem = {&kWeapon};
        AIProcess_ForEachEquippedItem_lambda_54d8df1c(arActor.pCurrentProcess, 0x2b, kItem);
    }
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x66), &arActor, &factorStability);

    float fWobble = 1.0f - fweaponStability * factorStability;
    if (fWobble > 1.0f) {
        return 1.0f;
    }
    return fWobble >= 0.0f ? fWobble : 0.0f;
}
}   // namespace ns_CombatFormulas_CalculateAimModelWobble

// @f4 0x140661530  shared/formulas/CombatFormulas.cpp:2468
namespace ns_CombatFormulas_CalculateAimCrippleWobble {
// addr: 0x140661530
// src: reasoned; PC_PDB_2019 0x140661530 (CombatFormulas::CalculateAimCrippleWobble, param arActor, local weapon)

struct BGSBodyPartData;

// weapon flag word
struct WeaponFlags {
    uint32_t uiLow : 21;
    uint32_t bFlag21 : 1;
};

// BSIntrusiveRefCounted with a virtual deleting destructor
struct TBO_InstanceData {
    virtual void DeleteThis(unsigned int aFlags);
    long uiRefCount;
};

// TESObjectWEAP::InstanceData
struct WeaponInstanceData : TBO_InstanceData {
    char pad10[0x100];
    WeaponFlags flags;
};

// TESObjectWEAP
struct LocalTESObjectWEAP {
    char pad00[0x2a8];
    WeaponFlags flags;
};

// BGSObjectInstanceT<TESObjectWEAP>
struct LocalBGSObjectInstanceT {
    LocalTESObjectWEAP* pObject;
    WeaponInstanceData* spInstanceData;

    ~LocalBGSObjectInstanceT() throw() {
        WeaponInstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0) {
                data->DeleteThis(1);
            }
        }
    }
};

// BGSEquipIndex
struct LocalBGSEquipIndex {
    uint32_t uiIndex;
};

// Actor
struct Actor {
    char pad00[0x134];
    uint32_t uiStateFlags;

    // GetBodyPartData
    BGSBodyPartData* Actor_GetBodyPartData() const;
    // GetCurrentWeapon
    LocalBGSObjectInstanceT Actor_GetCurrentWeapon(LocalBGSEquipIndex aIndex) const;
};

struct EmptyFunctor {
};

// captured lambda state
struct Closure {
    uint32_t* pCount;
    Actor* pActor;
    EmptyFunctor* pFunctor;
};

void BGSBodyPartData_ForEachPart_lambda_057807cb(BGSBodyPartData* apData, Closure& arClosure);

extern float fAimCrippleWobbleMultipleLimbs_uValue_str;
extern float fAimCrippleWobbleSingleLimb_uValue_str;
extern float fAimCrippleWobbleScopeMult_uValue_str;
extern float fAimCrippleWobbleIronSightMult_uValue_str;
extern float fAimCrippleWobbleHipMult_uValue_str;
extern LocalBGSEquipIndex BGSEquipIndex_DEFAULT;

float CombatFormulas_CalculateAimCrippleWobble(Actor& arActor) {
    uint32_t count = 0;
    BGSBodyPartData* data = arActor.Actor_GetBodyPartData();
    if (data) {
        EmptyFunctor functor;
        Closure closure;
        closure.pCount = &count;
        closure.pActor = &arActor;
        closure.pFunctor = &functor;
        BGSBodyPartData_ForEachPart_lambda_057807cb(data, closure);
    }
    float wobble;
    if (count > 1) {
        wobble = fAimCrippleWobbleMultipleLimbs_uValue_str;
    } else if (count != 0) {
        wobble = fAimCrippleWobbleSingleLimb_uValue_str;
    } else {
        wobble = 0.0f;
    }
    LocalBGSObjectInstanceT weapon = arActor.Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    uint32_t state = (arActor.uiStateFlags >> 14) & 0xf;
    if (((state - 6) & 0xfffffffd) == 0) {
        bool flagSet = false;
        if (weapon.pObject) {
            if (weapon.spInstanceData) {
                flagSet = weapon.spInstanceData->flags.bFlag21;
            } else {
                flagSet = weapon.pObject->flags.bFlag21;
            }
        }
        if (flagSet) {
            wobble *= fAimCrippleWobbleScopeMult_uValue_str;
        } else {
            wobble *= fAimCrippleWobbleIronSightMult_uValue_str;
        }
    } else {
        wobble *= fAimCrippleWobbleHipMult_uValue_str;
    }
    return wobble;
}
}   // namespace ns_CombatFormulas_CalculateAimCrippleWobble

// @f4 0x140661640  shared/formulas/CombatFormulas.cpp:2523
namespace ns_CombatFormulas_GetNumCrippledForCondition {
struct Slot {
    char pad[0x100];
    void* link;
};

struct Mgr {
    char pad[0x58];
    Slot* slots[26];
};

Mgr* Actor_GetBodyPartData();
bool Actor_IsCrippled(void* self, void* link);

int CombatFormulas_GetNumCrippledForCondition(void* arActor, void* arActorValue) {
    int count = 0;
    Mgr* mgr = Actor_GetBodyPartData();
    if (mgr) {
        for (int i = 0; i < 26; ++i) {
            Slot* s = mgr->slots[i];
            if (s && s->link && s->link == arActorValue) {
                if (Actor_IsCrippled(arActor, s->link))
                    ++count;
            }
        }
    }
    return count;
}
}   // namespace ns_CombatFormulas_GetNumCrippledForCondition

// @f4 0x1406616d0  shared/formulas/CombatFormulas.cpp:2543
namespace ns_CombatFormulas_IsConditionCrippled {
// src: PC_PDB_2019 0x1406616d0

class ActorValueInfo;

class BGSBodyPart {
public:
    uint8_t unk000[0x100];
    const ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
    uint8_t unk00[0x58];
    BGSBodyPart* PartDataA[26];
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    virtual void V00();
    BGSBodyPartData* GetBodyPartData() const;

    uint8_t unk08[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class CombatFormulas {
public:
    static bool IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue);
};

// True when a body part tracked by this condition value has the value at or below zero.
bool CombatFormulas::IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue)
{
    bool bCrippled = false;
    BGSBodyPartData* pData = arActor.GetBodyPartData();
    if (pData) {
        bool bContinue = true;
        for (uint32_t i = 0; i < 26 && bContinue; ++i) {
            BGSBodyPart* pPart = pData->PartDataA[i];
            if (pPart) {
                const ActorValueInfo* pValue = pPart->pActorValue;
                if (pValue && pValue == &arActorValue) {
                    if (!(arActor.ValueOwner.GetActorValue(*pValue) > 0.0f))
                        bCrippled = true;
                }
                bContinue = !bCrippled;
            }
        }
    }
    return bCrippled;
}
}   // namespace ns_CombatFormulas_IsConditionCrippled

// @f4 0x140661790  shared/formulas/CombatFormulas.cpp:2533
namespace ns_CombatFormulas_GetNumCrippledAttackConditions {
struct Functor
{
    int* result;
    void* self;
    bool* found;
};

void* Actor_GetBodyPartData();
void BGSBodyPartData_ForEachPart_lambda_057807cb(void* obj, Functor* f);

int CombatFormulas_GetNumCrippledAttackConditions(void* arActor)
{
    bool getNumAttackCrippled;
    int result = 0;
    void* obj = Actor_GetBodyPartData();
    if (obj) {
        Functor f = { &result, arActor, &getNumAttackCrippled };
        BGSBodyPartData_ForEachPart_lambda_057807cb(obj, &f);
    }
    return result;
}
}   // namespace ns_CombatFormulas_GetNumCrippledAttackConditions

// @f4 0x140661a00  shared/formulas/CombatFormulas.cpp:2604
namespace ns_CombatFormulas_CalcWeaponRanges {
class Actor;
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c, float* d);
extern "C" float real_3f800000;

struct Cls {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void CombatFormulas_CalcWeaponRanges(Actor* apActor, Cls* b, float* arfMinRange, float* arfMaxRange)
{
    *arfMaxRange = 0.0f;
    *arfMinRange = 0.0f;
    if (b->unk00 == nullptr) {
        return;
    }
    float scale = real_3f800000;
    if (apActor != nullptr) {
        BGSEntryPoint_HandleEntryPoint(0x8d, apActor, b, &scale);
    }
    uint8_t* p = b->unk08;
    float v0;
    if (p != nullptr) {
        v0 = *reinterpret_cast<float*>(p + 0xd0);
    } else {
        v0 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x268);
    }
    *arfMinRange = v0 * scale;
    float v1;
    if (p != nullptr) {
        v1 = *reinterpret_cast<float*>(p + 0xd4);
    } else {
        v1 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x26c);
    }
    *arfMaxRange = v1 * scale;
}
}   // namespace ns_CombatFormulas_CalcWeaponRanges

// @f4 0x140661be0  shared/formulas/CombatFormulas.cpp:2655
struct ObjectReference;
extern const float real_3f800000;
extern float fScopeSteadyAPDrainPerSec_uValue_str;

bool BGSEntryPoint_HandleEntryPoint(int32_t condition, ObjectReference* subject, float* result, ...);

float CombatFormulas_CalcScopeSteadyActionPointDrain(ObjectReference* subject, float magnitude)
{
    float multiplier = real_3f800000;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_SCOPE_HOLD_BREATH_AP_DRAIN_MULT, subject, &multiplier);
    return -(fScopeSteadyAPDrainPerSec_uValue_str * multiplier * magnitude);
}

// @f4 0x140661c40  shared/formulas/CombatFormulas.cpp:2670
namespace ns_CombatFormulas_GetWeaponDisplayDamage {
class TESForm;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct TESFormVtbl {
  void *slots[0x57];
  TBO_InstanceData *(*GetBaseInstanceData)(const TESForm *);
};
class TESForm {
public:
  TESFormVtbl *vtbl;
  TBO_InstanceData *GetBaseInstanceData() const {
    return vtbl->GetBaseInstanceData(this);
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  float GetValue(const ActorValueInfo &info) const { return GetActorValue(info); }
};
class TESObjectREFR : public TESForm {
public:
  char refrData[0x58 - 8];
  ActorValueOwner actorValues;
  float GetActorValue(const ActorValueInfo &info) const {
    return actorValues.GetActorValue(info);
  }
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;
inline PlayerCharacter *GetPlayer() { return pPlayer_2; }

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char values[0x48];
  ActorValueInfo *pDamageValue;
};

class TESAmmo;
class BGSExplosion {
public:
  char formData[0x120];
  float fDamage;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned int uiFlags;
  char projectileData[0xe8 - 0xc4];
  BGSExplosion *pExplosionType;
  bool IsExplosion() const { return (uiFlags >> 1) & 1; }
  BGSExplosion *GetExplosion() const {
    if (IsExplosion() && pExplosionType)
      return pExplosionType;
    return 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : public TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo,
                               const InstanceData *apData) const throw();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && _InterlockedDecrement(&data->refCount) == 0)
      delete data;
  }
  TBO_InstanceData *GetInstanceData() const {
    if (pInstanceData)
      return pInstanceData;
    return pObject ? pObject->GetBaseInstanceData() : 0;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { MOD_WEAPON_DAMAGE = 0x23, MOD_EXPLOSION_DAMAGE = 0x63 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner,
                               ...) throw();
};

extern const float real_3f800000;

class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *apActorForm,
                                const TESObjectWEAP::InstanceData *apWeapon,
                                const TESAmmo *apAmmo, float afCondition,
                                float afDamageMultiplier) throw();
  static float
  GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                         const TESAmmo *apAmmo, float aCondition);
};

static inline float ModExplosionDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDamage) {
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_EXPLOSION_DAMAGE, pPlayer_2, &arWeapon, &afDamage);
  return afDamage;
}
// src: PC_PDB_2019 0x140661c40
float CombatFormulas::GetWeaponDisplayDamage(
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
    float aCondition) {
  float fretVal = 0.0f;
  float explosionDmg = 0.0f;
  fretVal = CalcWeaponDamage(
      pPlayer_2,
      static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.GetInstanceData()),
      apAmmo, aCondition, real_3f800000);
  if (arWeapon.pObject) {
    BGSObjectInstance playerInstance(pPlayer_2, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_WEAPON_DAMAGE,
                                    pPlayer_2, &arWeapon, 0, &fretVal);
  }
  fretVal *= GetPlayer()->actorValues.GetValue(*ActorValue::QInstance().pDamageValue);
  BGSProjectile *projectile = arWeapon.pObject ? static_cast<TESObjectWEAP *>(arWeapon.pObject)->GetProjectile(apAmmo, static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.pInstanceData)) : 0;
  BGSExplosion *explosion = projectile ? projectile->GetExplosion() : 0;
  if (explosion)
    explosionDmg = explosion->fDamage;
  fretVal += ModExplosionDamage(arWeapon, explosionDmg);
  return fretVal;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayDamage

// @f4 0x140661dd0  shared/formulas/CombatFormulas.cpp:2710
namespace ns_CombatFormulas_GetWeaponDisplayRange {
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESFileArray;
class EnchantmentItem;
class TESObjectWEAP {
public:
    class InstanceData {
    public:
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        void* pUnknown28;
        void* pUnknown30;
        void* pUnknown38;
        void* pUnknown40;
        void* pUnknown48;
        void* pUnknown50;
        void* pUnknown58;
        void* pUnknown60;
        void* pUnknown68;
        void* pUnknown70;
        void* pUnknown78;
        void* pUnknown80;
        void* pUnknown88;
        void* pUnknown90;
        void* pUnknown98;
        void* pUnknownA0;
        void* pUnknownA8;
        void* pUnknownB0;
        void* pUnknownB8;
        void* pUnknownC0;
        void* pUnknownC8;
        float fMinRange;
        float fMaxRange;
    };

    static float GetMinRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMinRange : arWeapon.GetObject()->weaponData.fMinRange;
    }
    static float GetMaxRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMaxRange : arWeapon.GetObject()->weaponData.fMaxRange;
    }

    void* pUnknown000;
    TESFileArray* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    BGSTransform* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    BGSMaterialSwap* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    EnchantmentItem* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    DestructibleObjectData* pUnknown0E8;
    void* pUnknown0F0;
    BGSEquipSlot* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    BGSSoundDescriptorForm* pUnknown128;
    BGSSoundDescriptorForm* pUnknown130;
    void* pUnknown138;
    BGSImpactDataSet* pUnknown140;
    BGSMaterialType* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    BGSInstanceNamingRules* pUnknown190;
    InstanceData weaponData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatFormulas {
public:
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// Actor pointer in uninitialized data (set at runtime), passed as HandleEntryPoint's Actor argument.
extern Actor* pPlayer_2;
extern SettingT<GameSettingCollection> fDispRangeMinRangeMult;
extern SettingT<GameSettingCollection> fDispRangeMaxRangeMult;

// src: PC_PDB_2019 0x140661dd0
float CombatFormulas::GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    float fMinRange;
    float fMaxRange;
    fMinRange = fMaxRange = 0.0f;
    if (arWeapon.pObject) {
        float fRangeMult = 1.0f;
        if (pPlayer_2) {
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x8D), pPlayer_2, &arWeapon, &fRangeMult);
        }
        fMinRange = TESObjectWEAP::GetMinRange(arWeapon) * fRangeMult;
        fMaxRange = TESObjectWEAP::GetMaxRange(arWeapon) * fRangeMult;
    }
    return fDispRangeMaxRangeMult.uValue.f * fMaxRange + fDispRangeMinRangeMult.uValue.f * fMinRange;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRange

// @f4 0x140661e80  shared/formulas/CombatFormulas.cpp:2727
namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire {
extern "C" float fDispRoFMult_uValue_str;

extern "C" float TESObjectWEAP_GetShotsPerSecond();

float CombatFormulas_GetWeaponDisplayRateOfFire(float arWeapon)
{
    float val = TESObjectWEAP_GetShotsPerSecond();
    float factor = fDispRoFMult_uValue_str;
    return val * factor;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayRateOfFire

// @f4 0x140661eb0  shared/formulas/CombatFormulas.cpp:2737
namespace ns_CombatFormulas_GetWeaponDisplayAccuracy {
extern "C" float CombatFormulas_CalcWeaponAccuracy(void* self);

// The tag word of the shared value object.  src: reasoned name
extern "C" const uint64_t IgnoreWeapAccBonusInUI_pForm;

// Per-unit conversion factors: -0.01 and 100.  src: reasoned name
extern "C" const float real_bc23d70a;
extern "C" const float real_42c80000;

// The embedded object the node exposes at +0x08.  src: reasoned name
struct BGSKeywordForm
{
    virtual void v0();
    virtual bool Check(uint64_t uiTag, void* pOwner);   // slot +0x08
};

// The node returned by the holder's query.  src: reasoned name
struct Node
{
    uint64_t  m_uiUnknown00;
    BGSKeywordForm m_inner;      // +0x08
};

// The holder stored at owner+0x08.  src: reasoned name
struct InstanceData
{
    virtual void v0();
    virtual Node* Query();   // slot +0x08
    uint8_t m_auGap08[0x136 - 8];
    uint8_t cAccuracyBonus;    // +0x136
};

// The owner's alternate source of the index.  src: reasoned name
struct Fallback
{
    uint8_t m_auGap00[0x2ce];
    uint8_t m_ucIndex2ce;    // +0x2ce
};

// The object this conversion runs on.  src: reasoned name
struct Unit
{
    Fallback* m_pFallback;   // +0x00
    InstanceData*   m_pHolder;     // +0x08
};

// Returns the unit's condition offset scaled to a percentage.  src: reasoned name
float CombatFormulas_GetWeaponDisplayAccuracy(Unit* arWeapon)
{
    float fValue = CombatFormulas_CalcWeaponAccuracy(arWeapon);

    if (arWeapon->m_pHolder != 0)
    {
        Node* pNode = arWeapon->m_pHolder->Query();
        if (pNode != 0 && pNode->m_inner.Check(IgnoreWeapAccBonusInUI_pForm, arWeapon->m_pHolder))
        {
            uint8_t ucIndex;
            if (arWeapon->m_pHolder != 0)
                ucIndex = arWeapon->m_pHolder->cAccuracyBonus;
            else
                ucIndex = arWeapon->m_pFallback->m_ucIndex2ce;

            fValue += (float)ucIndex * real_bc23d70a;
        }
    }

    float& refValue = fValue;
    refValue *= real_42c80000;
    return fValue;
}
}   // namespace ns_CombatFormulas_GetWeaponDisplayAccuracy

// @f4 0x140661f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_3917b636_operator_call

// @f4 0x140661fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool CombatFormulas_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_4b841932_operator_call

// @f4 0x140662020  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int CombatFormulas_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140662080  bsmain/Setting.h:728
namespace ns_CombatFormulas_lambda_8070c6ed_operator_call {
// CombatFormulas_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::CombatFormulas_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_8070c6ed_operator_call

// @f4 0x1406620d0  game/ai/AIProcess.h:1380
namespace ns_CombatFormulas_lambda_b9c944ed_operator_call {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add; adds one item and returns its index.  // src: PDB 1.10.155
extern "C" int BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, const void* item);

// CombatFormulas_lambda_b9c944ed_operator_call  // src: PDB 1.10.155 (<lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator())
__int64 CombatFormulas_lambda_b9c944ed_operator_call(void** arEquippedItem, const void* item) {
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arEquippedItem, item);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_b9c944ed_operator_call

// @f4 0x140662100  game/ai/AIProcess.h:1395
namespace ns_CombatFormulas_lambda_30d350e1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatFormulas_lambda_30d350e1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_30d350e1_operator_call

// @f4 0x140662210  shared/formulas/CombatFormulas.cpp:1611
namespace ns_GetResistanceFactors {
struct ActorValueInfo {
    enum { Resistance = 4 };
    unsigned char formAndValueData[0x16c];
    unsigned flagBits : 24;
    unsigned percentage : 1;
    unsigned upperFlags : 7;
    unsigned valueType;
};

struct ActorValueRegistry {
    enum Builtin {
        Physical = 21, Poison = 49, Fire = 92, Electrical = 93, Frost = 94,
        RadiationIngestion = 96, RadiationExposure = 97, Energy = 99
    };
    ActorValueInfo* values[132];
};
ActorValueRegistry* BSTSingletonImplicit_ActorValue_QInstance();

struct ResistanceSettings {
    float damageFactor, damageBase;
    float armorFactor, armorBase, reductionExponent;
    float minReduction, maxReduction;
};

// Physical resistance settings.
extern float fPhysicalDamageFactor_uValue_str, fPhysicalDamageBase_uValue_str, fPhysicalArmorFactor_uValue_str, fPhysicalArmorBase_uValue_str, fPhysicalArmorDmgReductionExp_uValue_str, fPhysicalMaxDamageReduction_uValue_str, fPhysicalMinDamageReduction_uValue_str;

// Fire resistance settings.
extern float fFireDamageFactor_uValue_str, fFireDamageBase_uValue_str, fFireArmorFactor_uValue_str, fFireArmorBase_uValue_str, fFireArmorDmgReductionExp_uValue_str, fFireMaxDamageReduction_uValue_str, fFireMinDamageReduction_uValue_str;

// Frost resistance settings.
extern float fFrostDamageFactor_uValue_str, fFrostDamageBase_uValue_str, fFrostArmorFactor_uValue_str, fFrostArmorBase_uValue_str, fFrostArmorDmgReductionExp_uValue_str, fFrostMaxDamageReduction_uValue_str, fFrostMinDamageReduction_uValue_str;

// Energy resistance settings.
extern float fEnergyDamageFactor_uValue_str, fEnergyDamageBase_uValue_str, fEnergyArmorFactor_uValue_str, fEnergyArmorBase_uValue_str, fEnergyArmorDmgReductionExp_uValue_str, fEnergyMaxDamageReduction_uValue_str, fEnergyMinDamageReduction_uValue_str;

// Electrical resistance settings.
extern float fShockDamageFactor_uValue_str, fShockDamageBase_uValue_str, fShockArmorFactor_uValue_str, fShockArmorBase_uValue_str, fShockArmorDmgReductionExp_uValue_str, fShockMaxDamageReduction_uValue_str, fShockMinDamageReduction_uValue_str;

// Radiation resistance settings.
extern float fRadsDamageFactor_uValue_str, fRadsDamageBase_uValue_str, fRadsArmorFactor_uValue_str, fRadsArmorBase_uValue_str, fRadsArmorDmgReductionExp_uValue_str, fRadsMaxDamageReduction_uValue_str, fRadsMinDamageReduction_uValue_str;

// Poison resistance settings.
extern float fPoisonDamageFactor_uValue_str, fPoisonDamageBase_uValue_str, fPoisonArmorFactor_uValue_str, fPoisonArmorBase_uValue_str, fPoisonArmorDmgReductionExp_uValue_str, fPoisonMaxDamageReduction_uValue_str, fPoisonMinDamageReduction_uValue_str;

bool GetResistanceFactors(const ActorValueInfo* arResistance, ResistanceSettings* arFactors)
{
    bool found = false;
    if (!arResistance->percentage && arResistance->valueType == ActorValueInfo::Resistance) {
        found = true;
        if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Physical]) {
            arFactors->damageFactor = fPhysicalDamageFactor_uValue_str;
            arFactors->damageBase = fPhysicalDamageBase_uValue_str;
            arFactors->armorFactor = fPhysicalArmorFactor_uValue_str;
            arFactors->armorBase = fPhysicalArmorBase_uValue_str;
            arFactors->reductionExponent = fPhysicalArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fPhysicalMinDamageReduction_uValue_str;
            arFactors->maxReduction = fPhysicalMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Fire]) {
            arFactors->damageFactor = fFireDamageFactor_uValue_str;
            arFactors->damageBase = fFireDamageBase_uValue_str;
            arFactors->armorFactor = fFireArmorFactor_uValue_str;
            arFactors->armorBase = fFireArmorBase_uValue_str;
            arFactors->reductionExponent = fFireArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fFireMinDamageReduction_uValue_str;
            arFactors->maxReduction = fFireMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Frost]) {
            arFactors->damageFactor = fFrostDamageFactor_uValue_str;
            arFactors->damageBase = fFrostDamageBase_uValue_str;
            arFactors->armorFactor = fFrostArmorFactor_uValue_str;
            arFactors->armorBase = fFrostArmorBase_uValue_str;
            arFactors->reductionExponent = fFrostArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fFrostMinDamageReduction_uValue_str;
            arFactors->maxReduction = fFrostMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Energy]) {
            arFactors->damageFactor = fEnergyDamageFactor_uValue_str;
            arFactors->damageBase = fEnergyDamageBase_uValue_str;
            arFactors->armorFactor = fEnergyArmorFactor_uValue_str;
            arFactors->armorBase = fEnergyArmorBase_uValue_str;
            arFactors->reductionExponent = fEnergyArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fEnergyMinDamageReduction_uValue_str;
            arFactors->maxReduction = fEnergyMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Electrical]) {
            arFactors->damageFactor = fShockDamageFactor_uValue_str;
            arFactors->damageBase = fShockDamageBase_uValue_str;
            arFactors->armorFactor = fShockArmorFactor_uValue_str;
            arFactors->armorBase = fShockArmorBase_uValue_str;
            arFactors->reductionExponent = fShockArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fShockMinDamageReduction_uValue_str;
            arFactors->maxReduction = fShockMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationIngestion] ||
                   arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::RadiationExposure]) {
            arFactors->damageFactor = fRadsDamageFactor_uValue_str;
            arFactors->damageBase = fRadsDamageBase_uValue_str;
            arFactors->armorFactor = fRadsArmorFactor_uValue_str;
            arFactors->armorBase = fRadsArmorBase_uValue_str;
            arFactors->reductionExponent = fRadsArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fRadsMinDamageReduction_uValue_str;
            arFactors->maxReduction = fRadsMaxDamageReduction_uValue_str;
        } else if (arResistance == BSTSingletonImplicit_ActorValue_QInstance()->values[ActorValueRegistry::Poison]) {
            arFactors->damageFactor = fPoisonDamageFactor_uValue_str;
            arFactors->damageBase = fPoisonDamageBase_uValue_str;
            arFactors->armorFactor = fPoisonArmorFactor_uValue_str;
            arFactors->armorBase = fPoisonArmorBase_uValue_str;
            arFactors->reductionExponent = fPoisonArmorDmgReductionExp_uValue_str;
            arFactors->minReduction = fPoisonMinDamageReduction_uValue_str;
            arFactors->maxReduction = fPoisonMaxDamageReduction_uValue_str;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace ns_GetResistanceFactors

// @f4 0x140662680  shared/formulas/CombatFormulas.cpp:2383
namespace ns_CombatFormulas_lambda_c6672402_operator_call {
// The float combiner.  src: traced callee
extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* p0, float value, void* p20);

// The argument object.  src: reasoned name
struct ArgObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad01b[5];
    void* m_pField20;     // +0x20
};

// The accumulator object.  src: reasoned name
struct Accumulator {
    void* m_pField0;   // +0x00
    float* m_pField8;  // +0x08
};

// Combines the float into the accumulator.  src: reasoned name
uint32_t CombatFormulas_lambda_c6672402_operator_call(Accumulator* self, ArgObject* apDamageTypeForm, float afDamageValue)
{
    if (apDamageTypeForm && apDamageTypeForm->m_ucKind1a == 0xc) {
        float result = afDamageValue;
        if (apDamageTypeForm->m_pField20)
            result = CombatFormulas_lambda_a0c20160_operator_call(self->m_pField0, afDamageValue, apDamageTypeForm->m_pField20);

        float* pOut = self->m_pField8;
        *pOut += result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_c6672402_operator_call

// @f4 0x140662740  shared/formulas/CombatFormulas.cpp:2534
namespace ns_CombatFormulas_lambda_3309ef2b_operator_call {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_operator_call(uint64_t self,int64_t apInfo)

{

  int64_t instance;

  instance = BSTSingletonImplicit_ActorValue_QInstance();

  if (*(int64_t *)(instance + 0x1f8) != apInfo) {

    instance = BSTSingletonImplicit_ActorValue_QInstance();

    if (*(int64_t *)(instance + 0x118) != apInfo) {

      instance = BSTSingletonImplicit_ActorValue_QInstance();

      if (*(int64_t *)(instance + 0x328) != apInfo) {

        instance = BSTSingletonImplicit_ActorValue_QInstance();

        if (*(int64_t *)(instance + 0x330) != apInfo) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_operator_call

// @f4 0x1406627a0  shared/formulas/CombatFormulas.cpp:2534
namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

uint8_t CombatFormulas_lambda_3309ef2b_helper_func_cdecl(int64_t apInfo)

{

  int64_t instance;

  instance = BSTSingletonImplicit_ActorValue_QInstance();

  if (*(int64_t *)(instance + 0x1f8) != apInfo) {

    instance = BSTSingletonImplicit_ActorValue_QInstance();

    if (*(int64_t *)(instance + 0x118) != apInfo) {

      instance = BSTSingletonImplicit_ActorValue_QInstance();

      if (*(int64_t *)(instance + 0x328) != apInfo) {

        instance = BSTSingletonImplicit_ActorValue_QInstance();

        if (*(int64_t *)(instance + 0x330) != apInfo) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace ns_CombatFormulas_lambda_3309ef2b_helper_func_cdecl

// @f4 0x140662830  shared/formulas/CombatFormulas.cpp:2551
namespace ns_CombatFormulas_lambda_ccbd8470_operator_call {
typedef float (*MemberCallback_27)(uint64_t, uint64_t);

uint64_t CombatFormulas_lambda_ccbd8470_operator_call(uint64_t self, uint64_t arBodyPart)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arBodyPart + 0x100);
    if (!(value61 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(value61 != value211)) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value271 + 0x58);
            const float callResult391 = (*reinterpret_cast<const MemberCallback_27*>(value311 + 0x8))((value271 + 0x58), value61);
            if (!(callResult391 > _mm_cvtss_f32(_mm_setzero_ps()))) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self);
                *reinterpret_cast<uint8_t*>(value501) = 1;
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value611 = *reinterpret_cast<const uint8_t*>(value561);
    return static_cast<uint8_t>(value611 == static_cast<uint8_t>(0));
}
}   // namespace ns_CombatFormulas_lambda_ccbd8470_operator_call

// @f4 0x140662890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_d02714e6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_d02714e6_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_d02714e6_operator_call

// @f4 0x140662910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatFormulas_lambda_055bd46b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool CombatFormulas_lambda_055bd46b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_CombatFormulas_lambda_055bd46b_operator_call

// @f4 0x1406629a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_2238e371_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatFormulas_lambda_2238e371_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_operator_call

// @f4 0x1406629c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatFormulas_lambda_2238e371_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatFormulas_lambda_2238e371_helper_func_cdecl

// @f4 0x140662a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_9505c0fb_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool CombatFormulas_lambda_9505c0fb_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_9505c0fb_operator_call

// @f4 0x140662a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatFormulas_lambda_9505c0fb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatFormulas_lambda_9505c0fb_helper_func_cdecl

// @f4 0x140662b00  game/ai/AIProcess.h:1441
namespace ns_CombatFormulas_lambda_82c4be2d_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_82c4be2d_operator_call

// @f4 0x140662b40  game/ai/AIProcess.h:1453
namespace ns_CombatFormulas_lambda_c6a13caa_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatFormulas_lambda_c6a13caa_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_c6a13caa_operator_call

// @f4 0x140662bd0  shared/formulas/CombatFormulas.cpp:2504
namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call {
// The object the counter lives on.  src: reasoned name
struct CountHolder
{
    int* m_pCounter;   // +0x00
    void* m_pField8;   // +0x08
    void* m_pField10;  // +0x10
};

// The candidate that is checked.  src: reasoned name
struct CountCandidate
{
    char pad0[0x100];
    void* m_pField100;  // +0x100
};

bool Actor_IsCrippled(void* aField8, void* aCandidate);

// Counts the candidate when it is the current one.  src: reasoned name
bool CombatFormulas_lambda_8b8b7bb9_operator_call(CountHolder* self, CountCandidate* arBodyPart)
{
    void* candidate = arBodyPart->m_pField100;
    if (candidate)
    {
        if (candidate == *(void**)self->m_pField10)
        {
            if (Actor_IsCrippled(self->m_pField8, candidate))
                ++*self->m_pCounter;
        }
    }
    return true;
}
}   // namespace ns_CombatFormulas_lambda_8b8b7bb9_operator_call

// @f4 0x140662c30  shared/formulas/CombatFormulas.cpp:2504
namespace ns_CombatFormulas_lambda_057807cb_operator_call {
uint64_t BSTSingletonImplicit_ActorValue_QInstance();
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

uint8_t CombatFormulas_lambda_057807cb_operator_call(uint64_t *self,int64_t arBodyPart)

{
  int64_t value1;
  char crippled;
  int64_t value3;

  value1 = *(int64_t *)(arBodyPart + 0x100);
  if (value1 != 0) {
    value3 = BSTSingletonImplicit_ActorValue_QInstance();
    if ((((*(int64_t *)(value3 + 0x1f8) != value1) &&
         (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x118) != value1)) &&
        (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x328) != value1)) &&
       (value3 = BSTSingletonImplicit_ActorValue_QInstance(), *(int64_t *)(value3 + 0x330) != value1)) {
      return static_cast<uint8_t>(1);
    }
    crippled = (char)(Actor_IsCrippled((uint64_t)(self[1]),(uint64_t)(value1)));
    if (crippled != '\0') {
      *(int *)*self = *(int *)*self + 1;
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace ns_CombatFormulas_lambda_057807cb_operator_call

// @f4 0x140662cd0  game/ai/AIProcess.h:1441
namespace ns_CombatFormulas_lambda_1f64d414_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatFormulas_lambda_1f64d414_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CombatFormulas_lambda_1f64d414_operator_call

// @f4 0x140662e80  game/ai/AIProcess.h:1457
namespace ns_AIProcess_ForEachAimModel_lambda_db94416c {
void AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_54d8df1c with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_db94416c(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_54d8df1c(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_db94416c

// @f4 0x140662fa0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_54d8df1c(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_94251721(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_54d8df1c(process, 0x2b, &slot);
}

// @f4 0x140662fc0  shared/formcomponents/TESForm.h:1585
namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402 {
struct Form
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    void* ptr;
};

struct ElementPair
{
    Form* object;
    uint32_t valueBits;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Context
{
    void* unk00;
    float* total;
};

extern "C" float CombatFormulas_lambda_a0c20160_operator_call(void* target, float value, void* data);

void BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402(Context* arFunc, PairArray* array)
{
    if (!array)
        return;

    ElementPair* end = 0;
    ElementPair* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }

    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        uint32_t valueBits = pair->valueBits;
        Form* form = pair->object;
        if (form && form->formType == 0xc)
        {
            void* ptr = form->ptr;
            float value;
            if (ptr)
                value = CombatFormulas_lambda_a0c20160_operator_call(arFunc->unk00, *(float*)&valueBits, ptr);
            else
                value = *(float*)&valueBits;
            *arFunc->total = value + *arFunc->total;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_c6672402

// @f4 0x140663060  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb {
// An entry in the owner's tracked-reference table.  The interesting handle is kept at +0x100.
class ActorValueInfo;
struct BGSBodyPart {
    char beforeHandle[0x100];
    ActorValueInfo* Data_pActorValue; // +0x100
};

// The owner of the tracked-reference table.
struct BGSBodyPartData {
    char beforeRefs[0x58];
    BGSBodyPart* refs[26]; // +0x58
};

// The shared reference registry queried by BSTSingletonImplicit_ActorValue_QInstance.
struct RefRegistry {
    char beforeNear[0x118];
    void* nearRef;      // +0x118
    char beforePrimary[0xd8];
    void* primaryRef;   // +0x1f8
    char beforeExtra[0x128];
    void* extraRef;     // +0x328
    void* extraRef2;    // +0x330
};

// State supplied by the caller: a counter to bump and a probe reference.
struct CountState {
    int* count;   // +0x0
    void* probe;  // +0x8
};

extern RefRegistry* BSTSingletonImplicit_ActorValue_QInstance();
extern bool Actor_IsCrippled(void* probe, void* handle);

// BGSBodyPartData_ForEachPart_lambda_057807cb
void BGSBodyPartData_ForEachPart_lambda_057807cb(BGSBodyPartData* owner, CountState* arFunctor)
{
    for (int i = 0; i < 26; ++i) {
        BGSBodyPart* ref = owner->refs[i];
        if (!ref)
            continue;
        void* handle = ref->Data_pActorValue;
        if (!handle)
            continue;
        if (BSTSingletonImplicit_ActorValue_QInstance()->primaryRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->nearRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->extraRef == handle ||
            BSTSingletonImplicit_ActorValue_QInstance()->extraRef2 == handle) {
            if (Actor_IsCrippled(arFunctor->probe, handle))
                ++*arFunctor->count;
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_057807cb

// @f4 0x140663110  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470 {
typedef float (*Callback)(__int64, __int64);
unsigned char BGSBodyPartData_ForEachPart_lambda_ccbd8470(__int64 obj, __int64 arFunctor)
{
    unsigned char result;
    unsigned int index;
    __int64 cursor;
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    result = 1;
    index = 0;
    cursor = obj + 88;
    again:
    if (result != 0) {
        ptr = *(__int64*)cursor;
        if (ptr != 0) {
            value = *(__int64*)(ptr + 0x100);
            if (value != 0) {
                if (value == *(__int64*)(arFunctor + 0x10)) {
                    ptr2 = *(__int64*)(arFunctor + 8);
                    if (!(((Callback)*(__int64*)((char*)*(__int64*)(ptr2 + 0x58) + 8))(ptr2 + 88, value) > (float)0)) {
                        *(unsigned char*)*(__int64*)arFunctor = 1;
                    }
                }
            }
            result = *(unsigned char*)*(__int64*)arFunctor == 0;
        }
        ++index;
        cursor += 8;
        if (index < 26) goto again;
    }
    return result;
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_ccbd8470

// @f4 0x1406631a0  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9 {
// Forward declarations
struct BGSBodyPart; // src: PDB 1.10.155
struct ActorValueInfo; // src: PDB 1.10.155

struct BGSBodyPartData // src: PDB 1.10.155
{
    char pad[0x58];
    BGSBodyPart *pPartArray[26];
};

struct BGSBodyPart // src: reasoned
{
    char pad[0x100];
    const ActorValueInfo *pActorValue;
};

// Lambda captured by value for GetCount (offsets from disassembly) // src: reasoned
struct Lambda_8b8b7bb
{
    unsigned int *uiCount;          // +0
    Actor *arActor;                 // +8
    const ActorValueInfo **arActorValue; // +0x10 (pointer to pointer, per disassembly)
};

// Actor::IsCrippled // src: PDB 1.10.155
char __fastcall Actor_IsCrippled(Actor *actor, const ActorValueInfo *pActorValue);

// BGSBodyPartData::ForEachPart<<lambda_8b8b7bb...>> // src: PDB 1.10.155
void __fastcall BGSBodyPartData_ForEachPart_lambda_8b8b7bb9(BGSBodyPartData *thisPtr, const Lambda_8b8b7bb *arFunctor)
{
    BGSBodyPart **pPartArray = thisPtr->pPartArray;
    for (__int64 i = 26; i != 0; --i)
    {
        if (*pPartArray != nullptr)
        {
            const ActorValueInfo *pActorValue = (*pPartArray)->pActorValue;
            if (pActorValue != nullptr
                && pActorValue == *arFunctor->arActorValue
                && Actor_IsCrippled(arFunctor->arActor, pActorValue))
            {
                ++*arFunctor->uiCount;
            }
        }
        ++pPartArray;
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_8b8b7bb9

// @f4 0x140663210  shared/formulas/CombatFormulas.cpp:2498
namespace ns_GetCount_lambda_3309ef2b {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t BGSBodyPartData_ForEachPart_lambda_057807cb(uint64_t, uint64_t);

uint32_t GetCount_lambda_3309ef2b(uint64_t arFunc, uint64_t arActor)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 numCrippled;
    uint32_t uicount;
    uicount = 0;
    const uint64_t callResult1 = Actor_GetBodyPartData(arActor);
    if (callResult1 == 0) {
        const uint32_t value3 = uicount;
        return value3;
    }
    numCrippled.value2 = arActor;
    numCrippled.value1 = reinterpret_cast<uintptr_t>(&uicount);
    numCrippled.value3 = arFunc;
    BGSBodyPartData_ForEachPart_lambda_057807cb(callResult1, reinterpret_cast<uintptr_t>(&numCrippled));
    const uint32_t value7 = uicount;
    return value7;
}
}   // namespace ns_GetCount_lambda_3309ef2b

// @f4 0x140663270  shared/formulas/CombatFormulas.cpp:2498
namespace ns_GetCount_lambda_5e3d6897 {
uint64_t Actor_GetBodyPartData(uint64_t);
uint64_t Actor_IsCrippled(uint64_t, uint64_t);

int GetCount_lambda_5e3d6897(int64_t *arFunc,uint64_t arActor)
{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t value4;
  int value5;

  value5 = 0;
  value1 = Actor_GetBodyPartData((uint64_t)(arActor));
  if (value1 != 0) {
    value4 = 0x1a;
    value3 = (int64_t *)(value1 + 0x58);
    do {
      if ((((*value3 != 0) && (value1 = *(int64_t *)(*value3 + 0x100), value1 != 0)) &&
          (value1 == *arFunc)) && (value2 = Actor_IsCrippled((uint64_t)(arActor), (uint64_t)(value1)), (char)value2 != 0)) {
        value5 = value5 + 1;
      }
      value3 = value3 + 1;
      value4 = value4 + -1;
    } while (value4 != 0);
  }
  return value5;
}
}   // namespace ns_GetCount_lambda_5e3d6897

// @f4 0x140663400  shared/tesforms/objects/TESObjectWEAP.h:545
namespace ns_TESObjectWEAP_GetFireTime {
// The default value.  src: reasoned name
extern "C" float TESObjectWEAP_fDefaultFireSeconds;

// The value holder.  src: reasoned name
struct RangedData
{
    char pad000[8];
    float fFireSeconds;   // 0x08
};

// The optional source.  src: reasoned name
struct InstanceData
{
    char pad000[0x98];
    RangedData* pRangedData;   // 0x98
    char pad0a0[0x28];
    float fSpeed;     // 0xc8
};

// The owner.  src: reasoned name
struct TESObjectWEAP
{
    char pad000[0x230];
    RangedData* WeaponData_pRangedData;   // 0x230
    char pad238[0x28];
    float WeaponData_fSpeed;     // 0x260
    float GetFireTime(InstanceData* apData);
};

// Picks the value and divides it by the matching scale.
// src: reasoned name
float TESObjectWEAP::GetFireTime(InstanceData* apData)
{
    float v = TESObjectWEAP_fDefaultFireSeconds;

    if (apData != NULL && apData->pRangedData != NULL)
        v = apData->pRangedData->fFireSeconds;
    else if (WeaponData_pRangedData != NULL)
        v = WeaponData_pRangedData->fFireSeconds;

    float d = (apData != NULL) ? apData->fSpeed : WeaponData_fSpeed;
    return v / d;
}
}   // namespace ns_TESObjectWEAP_GetFireTime

// @f4 0x140663450  shared/tesforms/objects/TESObjectWEAP.h:515
namespace ns_TESObjectWEAP_GetFullPowerSeconds {
struct TESObjectWEAP {
    uint8_t unk00[0x290];
    float WeaponData_fFullPowerSeconds;
};

struct InstanceData {
    uint8_t unk00[0xf8];
    float fFullPowerSeconds;
};

extern "C" float TESObjectWEAP_GetFullPowerSeconds(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr) {
        return apData->fFullPowerSeconds;
    }
    return self->WeaponData_fFullPowerSeconds;
}
}   // namespace ns_TESObjectWEAP_GetFullPowerSeconds

// @f4 0x140663470  shared/tesforms/character/BGSBodyPart.h:159
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x116.
uint8_t BGSBodyPart_GetHealthPercent(void* object)
{
    return *(static_cast<char*>(object) + 0x116);
}

// @f4 0x140663480  shared/tesforms/objects/TESObjectWEAP.h:731
struct TargetStruct
{
    uint64_t unk00[0x2b0 / 8];
    uint32_t unk2b0;
};

struct SourceStruct
{
    uint64_t unk00[0x118 / 8];
    uint32_t unk118;
};

extern "C" int32_t TESObjectWEAP_GetHitBehavior(TargetStruct* self, SourceStruct* source)
{
    if (source != nullptr)
    {
        return (int32_t)source->unk118;
    }

    return (int32_t)self->unk2b0;
}

// @f4 0x1406634a0  shared/tesforms/objects/TESObjectWEAP.h:691
namespace ns_TESObjectWEAP_GetMaxRange {
// src: reasoned name. Returns the effective value held by the optional source
// record, falling back to this object's own value when no source is supplied.
struct ValueSource {
    char pad[0xd4];
    float value;
};

struct ValueHolder {
    char pad[0x26c];
    float value;

    float GetEffectiveValue(const ValueSource* source) const;
};

float ValueHolder::GetEffectiveValue(const ValueSource* apData) const {
    return apData ? apData->value : this->value;
}
}   // namespace ns_TESObjectWEAP_GetMaxRange

// @f4 0x1406634c0  shared/tesforms/objects/TESObjectWEAP.h:686
namespace ns_TESObjectWEAP_GetMinRange {
struct TESObjectWEAP {
    uint8_t unk00[0x268];
    float WeaponData_fMinRange;
};

struct InstanceData {
    uint8_t unk00[0xd0];
    float fMinRange;
};

extern "C" float TESObjectWEAP_GetMinRange(const TESObjectWEAP* self, InstanceData* apData)
{
    if (apData != nullptr) {
        return apData->fMinRange;
    }
    return self->WeaponData_fMinRange;
}
}   // namespace ns_TESObjectWEAP_GetMinRange

// @f4 0x1406634e0  shared/tesforms/objects/BGSObjectInstance.h:71
class BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();    virtual void* GetValue(); // 0x2b8
};

// Reasoned: the cached value (0x08), else the source's value, else none.
struct BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object
{
    void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const;

    BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Source* source; // 0x00
    void*                 cached; // 0x08
};

void* BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData_Object::BGSObjectInstanceT_TESObjectWEAP_GetObjectInstanceData() const
{
    if (cached)
        return cached;
    if (source)
        return source->GetValue();
    return NULL;
}

// @f4 0x140663500  shared/tesforms/character/BGSBodyPart.h:160
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x117.
uint8_t BGSBodyPart_GetToHitChance(void* object)
{
    return *(static_cast<char*>(object) + 0x117);
}

// @f4 0x140663510  game/ai/ActorState.h:121
bool ActorState_IsCrouching(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    return (((value1 >> 11) & 7) - 1) <= 3;
}

// @f4 0x140663530  shared/tesforms/objects/TESObjectWEAP.h:848
struct UnknownData
{
    uint8_t unknown000[0xf8];
    float unknown0f8;
    uint8_t unknown0fc[0x194];
    float unknown290;
    uint8_t unknown294[0x3b];
    uint8_t unknown2cf;
};

bool TESObjectWEAP_IsVariablePowerWeapon(UnknownData* object, UnknownData* other)
{
    return object->unknown2cf == 7 ||
           (other != nullptr ? other->unknown0f8 : object->unknown290) > 0.0f;
}

// @f4 0x140663560  gamebryo/corelibs/nimain/win32/NiMath.inl:142
// Returns the larger of the two values.
int NiMax(int a, int b) {
    return a > b ? a : b;
}

// @f4 0x140663570  shared/ai/ActorValue.h:195
namespace ns_ActorValue_QAIM_STABILITY {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct UnkSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

UnkSingleton* BSTSingletonImplicit_ActorValue_QInstance();

// Returns the pointer stored at offset 0x20 of the process-wide singleton.
void* ActorValue_QAIM_STABILITY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->unk20;
}
}   // namespace ns_ActorValue_QAIM_STABILITY

// @f4 0x140663590  shared/ai/ActorValue.h:293
namespace ns_ActorValue_QATTACK_CONDITION_ALT1 {
// ActorValue_QATTACK_CONDITION_ALT1: the pointer at +0x328 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    void*    value;  // 328
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT1()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT1

// @f4 0x1406635b0  shared/ai/ActorValue.h:294
namespace ns_ActorValue_QATTACK_CONDITION_ALT2 {
// ActorValue_QATTACK_CONDITION_ALT2: the pointer at +0x330 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    void*    value;  // 330
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QATTACK_CONDITION_ALT2()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QATTACK_CONDITION_ALT2

// @f4 0x1406635d0  shared/ai/ActorValue.h:200
namespace ns_ActorValue_QATTACK_DAMAGE_MULT {
struct Ret {
    char m_pad_0x0[0x48];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QATTACK_DAMAGE_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x48); }
}   // namespace ns_ActorValue_QATTACK_DAMAGE_MULT

// @f4 0x140663610  shared/ai/ActorValue.h:202
namespace ns_ActorValue_QBLOCK {
struct Ret {
    char m_pad_0x0[0x58];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOCK() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x58); }
}   // namespace ns_ActorValue_QBLOCK

// @f4 0x140663630  shared/ai/ActorValue.h:211
namespace ns_ActorValue_QCRITICAL_CHANCE {
// ActorValue_QCRITICAL_CHANCE: the pointer at +0xA0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    void*    value;  // A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCRITICAL_CHANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QCRITICAL_CHANCE

// @f4 0x140663690  shared/ai/ActorValue.h:285
namespace ns_ActorValue_QELECTRICAL_RESISTANCE {
struct ActorValue;

struct ActorValueCatalog {
    enum { ValueIndex = 0x5d };
    ActorValue* entries[ValueIndex + 1];
};

ActorValueCatalog* BSTSingletonImplicit_ActorValue_QInstance();

ActorValue* ActorValue_QELECTRICAL_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->entries[ActorValueCatalog::ValueIndex];
}
}   // namespace ns_ActorValue_QELECTRICAL_RESISTANCE

// @f4 0x1406636b0  shared/ai/ActorValue.h:291
namespace ns_ActorValue_QENERGY_RESISTANCE {
// ActorValue_QENERGY_RESISTANCE: the pointer at +0x318 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    void*    value;  // 318
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENERGY_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QENERGY_RESISTANCE

// @f4 0x1406636e0  shared/ai/ActorValue.h:284
namespace ns_ActorValue_QFIRE_RESISTANCE {
// ActorValue_QFIRE_RESISTANCE: the pointer at +0x2E0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    void*    value;  // 2E0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFIRE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QFIRE_RESISTANCE

// @f4 0x140663700  shared/ai/ActorValue.h:286
namespace ns_ActorValue_QFROST_RESISTANCE {
// ActorValue_QFROST_RESISTANCE: the pointer at +0x2F0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    void*    value;  // 2F0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QFROST_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QFROST_RESISTANCE

// @f4 0x140663720  shared/ai/ActorValue.h:226
namespace ns_ActorValue_QLEFT_ATTACK_CONDITION {
// ActorValue_QLEFT_ATTACK_CONDITION: the pointer at +0x118 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    void*    value;  // 118
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLEFT_ATTACK_CONDITION

// @f4 0x140663740  shared/ai/ActorValue.h:229
namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT {
// ActorValue_QLEFT_WEAPON_SPEED_MULT: the pointer at +0x130 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    void*    value;  // 130
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLEFT_WEAPON_SPEED_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLEFT_WEAPON_SPEED_MULT

// @f4 0x140663770  shared/ai/ActorValue.h:233
namespace ns_ActorValue_QMELEE_DAMAGE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QMELEE_DAMAGE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->unk150;
}
}   // namespace ns_ActorValue_QMELEE_DAMAGE

// @f4 0x1406637b0  shared/ai/ActorValue.h:237
namespace ns_ActorValue_QPERCEPTION {
// ActorValue_QPERCEPTION: the pointer at +0x170 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void*    value;  // 170
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPERCEPTION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPERCEPTION

// @f4 0x1406637d0  shared/ai/ActorValue.h:240
namespace ns_ActorValue_QPOISON_RESISTANCE {
// ActorValue_QPOISON_RESISTANCE: the pointer at +0x188 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    void*    value;  // 188
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPOISON_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPOISON_RESISTANCE

// @f4 0x140663800  shared/ai/ActorValue.h:289
namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE {
// ActorValue_QRAD_EXPOSURE_RESISTANCE: the pointer at +0x308 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    void*    value;  // 308
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRAD_EXPOSURE_RESISTANCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRAD_EXPOSURE_RESISTANCE

// @f4 0x140663820  shared/ai/ActorValue.h:288
namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk300;
};

extern "C" UnkStruct* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" uint64_t ActorValue_QRAD_INGESTION_RESISTANCE()
{
    UnkStruct* ptr = BSTSingletonImplicit_ActorValue_QInstance();
    return ptr->unk300;
}
}   // namespace ns_ActorValue_QRAD_INGESTION_RESISTANCE

// @f4 0x140663840  shared/ai/ActorValue.h:255
namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION {
// ActorValue_QRIGHT_ATTACK_CONDITION: the pointer at +0x1F8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    void*    value;  // 1F8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRIGHT_ATTACK_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRIGHT_ATTACK_CONDITION

// @f4 0x1406638b0  game/ai/combat/CombatState.h:100
struct CombatState
{
    unsigned char unknown[0x21];
    unsigned char bTargetLost;
    unsigned char QTargetLost() const;
};

unsigned char CombatState::QTargetLost() const
{
    return bTargetLost;
}

// @f4 0x1406638d0  shared/ai/ActorValue.h:268
namespace ns_ActorValue_QUNARMED_DAMAGE {
void *BSTSingletonImplicit_ActorValue_QInstance();

void *ActorValue_QUNARMED_DAMAGE() {
  char *result = static_cast<char *>(BSTSingletonImplicit_ActorValue_QInstance());
  return *reinterpret_cast<void **>(result + 0x260);
}
}   // namespace ns_ActorValue_QUNARMED_DAMAGE

// @f4 0x142a14910  shared/formulas/CombatFormulas.cpp:989
namespace ns_init_ActionAttackMissed {
extern unsigned char ActionAttackMissed[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionAttackMissed();

void init_ActionAttackMissed()
{
    BGSDefaultObject_ctor(ActionAttackMissed, "ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");
    atexit_atonexit(atexit_ActionAttackMissed);
}
}   // namespace ns_init_ActionAttackMissed

// @f4 0x142a14950  shared/formulas/CombatFormulas.cpp:986
namespace ns_init_ActionLegsCritical {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionLegsCritical;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void atexit_ActionLegsCritical();
int atexit_atonexit(void (*cleanup)());

int init_ActionLegsCritical()
{
    BGSDefaultObject_ctor(&ActionLegsCritical, "ActionLegsCritical_DO", 6,
                   "Action performed when an actor's legs hit critical condition");
    return atexit_atonexit(atexit_ActionLegsCritical);
}
}   // namespace ns_init_ActionLegsCritical

// @f4 0x142a14990  shared/formulas/CombatFormulas.cpp:987
namespace ns_init_ActionLegsHeal {
extern unsigned char ActionLegsHeal[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionLegsHeal();

void init_ActionLegsHeal()
{
    BGSDefaultObject_ctor(ActionLegsHeal, "ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
    atexit_atonexit(atexit_ActionLegsHeal);
}
}   // namespace ns_init_ActionLegsHeal

// @f4 0x142a149d0  shared/formulas/CombatFormulas.cpp:994
namespace ns_init_ActorAllowSubsegmentDamage_DO {
extern unsigned char ActorAllowSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorAllowSubsegmentDamage_DO();

void init_ActorAllowSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorAllowSubsegmentDamage_DO, "ActorAllowSubsegmentDamage_DO", 4, "Actors with this keyword will take subsegment damage even if they are the player's teammate.");
    atexit_atonexit(atexit_ActorAllowSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorAllowSubsegmentDamage_DO

// @f4 0x142a14a10  shared/formulas/CombatFormulas.cpp:993
namespace ns_init_ActorPreventSubsegmentDamage_DO {
extern unsigned char ActorPreventSubsegmentDamage_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorPreventSubsegmentDamage_DO();

void init_ActorPreventSubsegmentDamage_DO()
{
    BGSDefaultObject_ctor(ActorPreventSubsegmentDamage_DO, "ActorPreventSubsegmentDamage_DO", 4, "Actors with this keyword will not take subsegment damage.");
    atexit_atonexit(atexit_ActorPreventSubsegmentDamage_DO);
}
}   // namespace ns_init_ActorPreventSubsegmentDamage_DO

// @f4 0x142a14a50  shared/formulas/CombatFormulas.cpp:981
namespace ns_init_AttackInjuredAlt1 {
struct StringSetting;
extern StringSetting AttackInjuredAlt1;
extern const char str_Keyword_applied_to_indicate_actor_s_Alt1;

void BGSDefaultObject_ctor(StringSetting* setting, const char* key, uint8_t type, const char* defaultValue);
void atexit_AttackInjuredAlt1();
int atexit_atonexit(void (*cleanup)());

int init_AttackInjuredAlt1()
{
    BGSDefaultObject_ctor(&AttackInjuredAlt1, "AttackInjuredAlt1", 4, &str_Keyword_applied_to_indicate_actor_s_Alt1);
    return atexit_atonexit(atexit_AttackInjuredAlt1);
}
}   // namespace ns_init_AttackInjuredAlt1

// @f4 0x142a14a90  shared/formulas/CombatFormulas.cpp:982
namespace ns_init_AttackInjuredAlt2 {
extern unsigned char AttackInjuredAlt2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredAlt2();

void init_AttackInjuredAlt2()
{
    BGSDefaultObject_ctor(AttackInjuredAlt2, "AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredAlt2);
}
}   // namespace ns_init_AttackInjuredAlt2

// @f4 0x142a14ad0  shared/formulas/CombatFormulas.cpp:980
namespace ns_init_AttackInjuredLeft {
extern unsigned char AttackInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredLeft();

void init_AttackInjuredLeft()
{
    BGSDefaultObject_ctor(AttackInjuredLeft, "AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredLeft);
}
}   // namespace ns_init_AttackInjuredLeft

// @f4 0x142a14b10  shared/formulas/CombatFormulas.cpp:979
extern unsigned char AttackInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AttackInjuredRight();

void init_AttackInjuredRight()
{
    BGSDefaultObject_ctor(AttackInjuredRight, "AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
    atexit_atonexit(atexit_AttackInjuredRight);
}

// @f4 0x142a14b50  shared/formulas/CombatFormulas.cpp:1011
namespace ns_init_CombatGunButtImageSpaceModifier_DO {
extern unsigned char CombatGunButtImageSpaceModifier_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatGunButtImageSpaceModifier_DO();

void init_CombatGunButtImageSpaceModifier_DO()
{
    BGSDefaultObject_ctor(CombatGunButtImageSpaceModifier_DO, "CombatGunButtImageSpaceModifier_DO", 0x5d, "Imagespace modifier applied when a gun butt attack is used.");
    atexit_atonexit(atexit_CombatGunButtImageSpaceModifier_DO);
}
}   // namespace ns_init_CombatGunButtImageSpaceModifier_DO

// @f4 0x142a14b90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float real_41700000;
extern float DEG_15_CombatFormulas;

void init_DEG_15_CombatFormulas()
{
	DEG_15_CombatFormulas = real_41700000 * DEG_1_CombatFormulas;
}
}   // namespace ns_init_DEG_15_CombatFormulas

// @f4 0x142a14bb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatFormulas {
extern float DEG_TO_RAD_CombatFormulas;
extern float DEG_1_CombatFormulas;

void init_DEG_1_CombatFormulas()
{
    DEG_1_CombatFormulas = DEG_TO_RAD_CombatFormulas;
}
}   // namespace ns_init_DEG_1_CombatFormulas

// @f4 0x142a14bd0  shared/formulas/CombatFormulas.cpp:991
namespace ns_init_DeathclawAOEAttackExplosion {
extern unsigned char DeathclawAOEAttackExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DeathclawAOEAttackExplosion();

void init_DeathclawAOEAttackExplosion()
{
    BGSDefaultObject_ctor(DeathclawAOEAttackExplosion, "DeathclawAOEAttackExplosion_DO", 0x5a, "Explosion effect used by the deathclaw's area-of-effect attack");
    atexit_atonexit(atexit_DeathclawAOEAttackExplosion);
}
}   // namespace ns_init_DeathclawAOEAttackExplosion

// @f4 0x142a14c10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatFormulas, 0);
}

// @f4 0x142a14c20  shared/formulas/CombatFormulas.cpp:233
namespace ns_init_FailSafeCameraPath_DO {
extern unsigned char FailSafeCameraPath_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FailSafeCameraPath_DO();

void init_FailSafeCameraPath_DO()
{
    BGSDefaultObject_ctor(FailSafeCameraPath_DO, "FailSafeCameraPath_DO", 0x64, "Dialogue CameraPath to use if all else fails");
    atexit_atonexit(atexit_FailSafeCameraPath_DO);
}
}   // namespace ns_init_FailSafeCameraPath_DO

// @f4 0x142a14c60  shared/formulas/CombatFormulas.cpp:1001
namespace ns_init_FatManExplosionsFormList_DO {
extern unsigned char FatManExplosionsFormList_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FatManExplosionsFormList_DO();

void init_FatManExplosionsFormList_DO()
{
    BGSDefaultObject_ctor(FatManExplosionsFormList_DO, "FatManExplosionsFormList_DO", 0x5e, "The list of explosions which can spawn from a fatman shell.");
    atexit_atonexit(atexit_FatManExplosionsFormList_DO);
}
}   // namespace ns_init_FatManExplosionsFormList_DO

// @f4 0x142a14ca0  shared/formulas/CombatFormulas.cpp:999
namespace ns_init_IgnoreExplosionKnockdownAV_DO {
extern unsigned char IgnoreExplosionKnockdownAV_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IgnoreExplosionKnockdownAV_DO();

void init_IgnoreExplosionKnockdownAV_DO()
{
    BGSDefaultObject_ctor(IgnoreExplosionKnockdownAV_DO, "IgnoreExplosionKnockdownAV_DO", 0x62, "if not zero for an actor, the actor will never be knocked down by explosions");
    atexit_atonexit(atexit_IgnoreExplosionKnockdownAV_DO);
}
}   // namespace ns_init_IgnoreExplosionKnockdownAV_DO

// @f4 0x142a14ce0  shared/formulas/CombatFormulas.cpp:1009
namespace ns_init_IgnoreWeapAccBonusInUI {
// Initialises the global default object named "IgnoreWeapAccBonusInUI" and
// registers its destructor.  src: string in the executable

extern char IgnoreWeapAccBonusInUI;              // storage of the global default object
extern const char str_If_a_weapon_has_this_keyword_its_accurac[];      // description text of that object
extern void atexit_IgnoreWeapAccBonusInUI();            // destructor thunk for the global

void* BGSDefaultObject_ctor(void* storage, const char* name, unsigned char formType, const char* description);
int atexit_atonexit(void (*function)());

void init_IgnoreWeapAccBonusInUI()
{
    BGSDefaultObject_ctor(&IgnoreWeapAccBonusInUI, "IgnoreWeapAccBonusInUI", 4, str_If_a_weapon_has_this_keyword_its_accurac);
    atexit_atonexit(atexit_IgnoreWeapAccBonusInUI);
}
}   // namespace ns_init_IgnoreWeapAccBonusInUI

// @f4 0x142a14d20  shared/formulas/CombatFormulas.cpp:995
namespace ns_init_KeywordCanBeThrownDO_SC {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordCanBeThrownDO_SC;
extern const char str_Keyword_used_to_denote_movable_statics_t[];

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_KeywordCanBeThrownDO_SC();

// Dynamic initializer: registers the "KeywordCanBeThrown_DO" keyword slot and its release at exit.
void init_KeywordCanBeThrownDO_SC()
{
    BGSDefaultObject_ctor(&KeywordCanBeThrownDO_SC, "KeywordCanBeThrown_DO", 4, str_Keyword_used_to_denote_movable_statics_t);
    atexit_atonexit(atexit_KeywordCanBeThrownDO_SC);
}
}   // namespace ns_init_KeywordCanBeThrownDO_SC

// @f4 0x142a14d60  shared/formulas/CombatFormulas.cpp:1004
namespace ns_init_KeywordCanUnarmedBlock_DO {
extern unsigned char KeywordCanUnarmedBlock_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCanUnarmedBlock_DO();

void init_KeywordCanUnarmedBlock_DO()
{
    BGSDefaultObject_ctor(KeywordCanUnarmedBlock_DO, "KeywordCanUnarmedBlock_DO", 4, "Keyword to indicate an unarmed weapon can be used for blocking");
    atexit_atonexit(atexit_KeywordCanUnarmedBlock_DO);
}
}   // namespace ns_init_KeywordCanUnarmedBlock_DO

// @f4 0x142a14da0  shared/formulas/CombatFormulas.cpp:1007
namespace ns_init_KeywordCannotUsePowerArmor_DO {
extern unsigned char KeywordCannotUsePowerArmor_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCannotUsePowerArmor_DO();

void init_KeywordCannotUsePowerArmor_DO()
{
    BGSDefaultObject_ctor(KeywordCannotUsePowerArmor_DO, "KeywordCannotUsePowerArmor_DO", 4, "Keyword for preventing an actor from being able to use power armor");
    atexit_atonexit(atexit_KeywordCannotUsePowerArmor_DO);
}
}   // namespace ns_init_KeywordCannotUsePowerArmor_DO

// @f4 0x142a14de0  shared/formulas/CombatFormulas.cpp:1003
namespace ns_init_KeywordDisableTunneling_DO {
extern unsigned char KeywordDisableTunneling_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordDisableTunneling_DO();

void init_KeywordDisableTunneling_DO()
{
    BGSDefaultObject_ctor(KeywordDisableTunneling_DO, "KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");
    atexit_atonexit(atexit_KeywordDisableTunneling_DO);
}
}   // namespace ns_init_KeywordDisableTunneling_DO

// @f4 0x142a14e20  shared/formulas/CombatFormulas.cpp:1005
namespace ns_init_KeywordTeammateDontUseAmmo_DO {
extern unsigned char KeywordTeammateDontUseAmmo_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordTeammateDontUseAmmo_DO();

void init_KeywordTeammateDontUseAmmo_DO()
{
    BGSDefaultObject_ctor(KeywordTeammateDontUseAmmo_DO, "KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");
    atexit_atonexit(atexit_KeywordTeammateDontUseAmmo_DO);
}
}   // namespace ns_init_KeywordTeammateDontUseAmmo_DO

// @f4 0x142a14e60  shared/formulas/CombatFormulas.cpp:984
namespace ns_init_MobilityInjuredLeft {
extern unsigned char MobilityInjuredLeft[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredLeft();

void init_MobilityInjuredLeft()
{
    BGSDefaultObject_ctor(MobilityInjuredLeft, "MobilityInjuredLeft", 4, "Keyword applied to indicate actor's left mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredLeft);
}
}   // namespace ns_init_MobilityInjuredLeft

// @f4 0x142a14ea0  shared/formulas/CombatFormulas.cpp:983
extern unsigned char MobilityInjuredRight[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MobilityInjuredRight();

void init_MobilityInjuredRight()
{
    BGSDefaultObject_ctor(MobilityInjuredRight, "MobilityInjuredRight", 4, "Keyword applied to indicate actor's right mobility condition has been injured");
    atexit_atonexit(atexit_MobilityInjuredRight);
}

// @f4 0x142a14ee0  shared/formulas/CombatFormulas.cpp:997
namespace ns_init_OneHandBlockEquipSlot {
extern unsigned char OneHandBlockEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_OneHandBlockEquipSlot();

void init_OneHandBlockEquipSlot()
{
    BGSDefaultObject_ctor(OneHandBlockEquipSlot, "OneHandBlockEquipSlot_DO", 0x7c, "Equip slot used for blocking with one-handed weapons");
    atexit_atonexit(atexit_OneHandBlockEquipSlot);
}
}   // namespace ns_init_OneHandBlockEquipSlot

// @f4 0x142a14f20  shared/formulas/CombatFormulas.cpp:936
namespace ns_init_PlayerCoverSoundWeaponAIn {
extern unsigned char PlayerCoverSoundWeaponAIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAIn();

void init_PlayerCoverSoundWeaponAIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAIn, "PlayerCoverSoundWeaponAIn", 0x84, "Sound played when entering cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAIn

// @f4 0x142a14f60  shared/formulas/CombatFormulas.cpp:941
namespace ns_init_PlayerCoverSoundWeaponAKeyword {
extern unsigned char PlayerCoverSoundWeaponAKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAKeyword();

void init_PlayerCoverSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAKeyword, "PlayerCoverSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play cover sounds");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAKeyword);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAKeyword

// @f4 0x142a14fa0  shared/formulas/CombatFormulas.cpp:937
namespace ns_init_PlayerCoverSoundWeaponAOut {
extern unsigned char PlayerCoverSoundWeaponAOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponAOut();

void init_PlayerCoverSoundWeaponAOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponAOut, "PlayerCoverSoundWeaponAOut", 0x84, "Sound played when exiting cover with Weapon A");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponAOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponAOut

// @f4 0x142a14fe0  shared/formulas/CombatFormulas.cpp:938
namespace ns_init_PlayerCoverSoundWeaponDefaultIn {
extern unsigned char PlayerCoverSoundWeaponDefaultIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultIn();

void init_PlayerCoverSoundWeaponDefaultIn()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultIn, "PlayerCoverSoundWeaponDefaultIn", 0x84, "Sound played when entering cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultIn);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142a15020  shared/formulas/CombatFormulas.cpp:939
namespace ns_init_PlayerCoverSoundWeaponDefaultOut {
extern unsigned char PlayerCoverSoundWeaponDefaultOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCoverSoundWeaponDefaultOut();

void init_PlayerCoverSoundWeaponDefaultOut()
{
    BGSDefaultObject_ctor(PlayerCoverSoundWeaponDefaultOut, "PlayerCoverSoundWeaponDefaultOut", 0x84, "Sound played when exiting cover with default weapon");
    atexit_atonexit(atexit_PlayerCoverSoundWeaponDefaultOut);
}
}   // namespace ns_init_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142a15060  shared/formulas/CombatFormulas.cpp:943
namespace ns_init_PlayerGrenadeMineArmedSound_DO {
extern unsigned char PlayerGrenadeMineArmedSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerGrenadeMineArmedSound_DO();

void init_PlayerGrenadeMineArmedSound_DO()
{
    BGSDefaultObject_ctor(PlayerGrenadeMineArmedSound_DO, "PlayerGrenadeMineArmedSound_DO", 0x84, "Sound played when the player's grenade/mine is armed and ready to throw");
    atexit_atonexit(atexit_PlayerGrenadeMineArmedSound_DO);
}
}   // namespace ns_init_PlayerGrenadeMineArmedSound_DO

// @f4 0x142a150a0  shared/formulas/CombatFormulas.cpp:988
namespace ns_init_StumbleStartAction {
extern unsigned char StumbleStartAction[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_StumbleStartAction();

void init_StumbleStartAction()
{
    BGSDefaultObject_ctor(StumbleStartAction, "ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
    atexit_atonexit(atexit_StumbleStartAction);
}
}   // namespace ns_init_StumbleStartAction

// @f4 0x142a150e0  shared/formulas/CombatFormulas.cpp:992
namespace ns_init_SubsegmentDefaultExplosion {
extern unsigned char SubsegmentDefaultExplosion[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_SubsegmentDefaultExplosion();

void init_SubsegmentDefaultExplosion()
{
    BGSDefaultObject_ctor(SubsegmentDefaultExplosion, "SubsegmentDefaultExplosion_DO", 0x5a, "Default explosion effect used when we remove a subsegment based on limb damage.");
    atexit_atonexit(atexit_SubsegmentDefaultExplosion);
}
}   // namespace ns_init_SubsegmentDefaultExplosion

// @f4 0x142a15120  shared/formulas/CombatFormulas.cpp:335
namespace ns_init_VATSStrangerChance {
extern unsigned char VATSStrangerChance[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSStrangerChance();

void init_VATSStrangerChance()
{
    BGSDefaultObject_ctor(VATSStrangerChance, "VATSStrangerChance", 0xb, "Global variable for odds of Mysterious Stranger");
    atexit_atonexit(atexit_VATSStrangerChance);
}
}   // namespace ns_init_VATSStrangerChance

// @f4 0x142a17a00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float fBS2HkScaleSC_CombatFormulas;

float init_bhkConvert_fBS2HkScaleSC_CombatFormulas()
{
    fBS2HkScaleSC_CombatFormulas = 1.0f / fHk2BSScaleSC_CombatFormulas;
    return 1.0f / fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatFormulas

// @f4 0x142a209a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxAngleToConsiderForwardC_CombatFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas()
{
    fMaxAngleToConsiderForwardC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatFormulas

// @f4 0x142a209c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas {
extern float DEG_15_CombatFormulas;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas = DEG_15_CombatFormulas;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatFormulas

// @f4 0x142a23df0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleS_CombatFormulas;

void init_Movement_Constants_fSmallAngleS_CombatFormulas()
{
    fSmallAngleS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatFormulas

// @f4 0x142a23e10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas {
extern float DEG_1_CombatFormulas;
extern float fSmallAngleSpeedS_CombatFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas()
{
    fSmallAngleSpeedS_CombatFormulas = DEG_1_CombatFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatFormulas

// @f4 0x142a29780  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatFormulas;
extern Point3 vBS2HkScaleSC_CombatFormulas;

// Static initializer: a uniform vector built from the base value.
void init_bhkConvert_vBS2HkScaleSC_CombatFormulas()
{
    float value = fBS2HkScaleSC_CombatFormulas;
    vBS2HkScaleSC_CombatFormulas.x = value;
    vBS2HkScaleSC_CombatFormulas.y = value;
    vBS2HkScaleSC_CombatFormulas.z = value;
}

// @f4 0x142a297b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas {
extern float fHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_1_CombatFormulas;
extern float vHk2BSScaleSC_m128_f32_2_CombatFormulas;

void init_bhkConvert_vHk2BSScaleSC_CombatFormulas()
{
	vHk2BSScaleSC_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_1_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
	vHk2BSScaleSC_m128_f32_2_CombatFormulas = fHk2BSScaleSC_CombatFormulas;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatFormulas

// @f4 0x142b92290
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatFormulas() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}

// @f4 0x142b92330
namespace ns_atexit_ActionAttackMissed {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionAttackMissed;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionAttackMissed() { BGSDefaultObject_dtor(&ActionAttackMissed); }
}   // namespace ns_atexit_ActionAttackMissed

// @f4 0x142b92340
namespace ns_atexit_ActionLegsCritical {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsCritical;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsCritical() { BGSDefaultObject_dtor(&ActionLegsCritical); }
}   // namespace ns_atexit_ActionLegsCritical

// @f4 0x142b92350
namespace ns_atexit_ActionLegsHeal {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionLegsHeal;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionLegsHeal() { BGSDefaultObject_dtor(&ActionLegsHeal); }
}   // namespace ns_atexit_ActionLegsHeal

// @f4 0x142b92360
namespace ns_atexit_ActorAllowSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorAllowSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorAllowSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorAllowSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorAllowSubsegmentDamage_DO

// @f4 0x142b92370
namespace ns_atexit_ActorPreventSubsegmentDamage_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorPreventSubsegmentDamage_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorPreventSubsegmentDamage_DO() { BGSDefaultObject_dtor(&ActorPreventSubsegmentDamage_DO); }
}   // namespace ns_atexit_ActorPreventSubsegmentDamage_DO

// @f4 0x142b92380
namespace ns_atexit_AttackInjuredAlt1 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt1;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt1() { BGSDefaultObject_dtor(&AttackInjuredAlt1); }
}   // namespace ns_atexit_AttackInjuredAlt1

// @f4 0x142b92390
namespace ns_atexit_AttackInjuredAlt2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredAlt2;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredAlt2() { BGSDefaultObject_dtor(&AttackInjuredAlt2); }
}   // namespace ns_atexit_AttackInjuredAlt2

// @f4 0x142b923a0
namespace ns_atexit_AttackInjuredLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredLeft() { BGSDefaultObject_dtor(&AttackInjuredLeft); }
}   // namespace ns_atexit_AttackInjuredLeft

// @f4 0x142b923b0
namespace ns_atexit_AttackInjuredRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_AttackInjuredRight() { BGSDefaultObject_dtor(&AttackInjuredRight); }
}   // namespace ns_atexit_AttackInjuredRight

// @f4 0x142b923c0
namespace ns_atexit_CombatGunButtImageSpaceModifier_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGunButtImageSpaceModifier_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CombatGunButtImageSpaceModifier_DO() { BGSDefaultObject_dtor(&CombatGunButtImageSpaceModifier_DO); }
}   // namespace ns_atexit_CombatGunButtImageSpaceModifier_DO

// @f4 0x142b923d0
namespace ns_atexit_DeathclawAOEAttackExplosion {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DeathclawAOEAttackExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_DeathclawAOEAttackExplosion() { BGSDefaultObject_dtor(&DeathclawAOEAttackExplosion); }
}   // namespace ns_atexit_DeathclawAOEAttackExplosion

// @f4 0x142b923e0
namespace ns_atexit_FailSafeCameraPath_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FailSafeCameraPath_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FailSafeCameraPath_DO() { BGSDefaultObject_dtor(&FailSafeCameraPath_DO); }
}   // namespace ns_atexit_FailSafeCameraPath_DO

// @f4 0x142b923f0
namespace ns_atexit_FatManExplosionsFormList_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FatManExplosionsFormList_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FatManExplosionsFormList_DO() { BGSDefaultObject_dtor(&FatManExplosionsFormList_DO); }
}   // namespace ns_atexit_FatManExplosionsFormList_DO

// @f4 0x142b92400
namespace ns_atexit_IgnoreExplosionKnockdownAV_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreExplosionKnockdownAV_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreExplosionKnockdownAV_DO() { BGSDefaultObject_dtor(&IgnoreExplosionKnockdownAV_DO); }
}   // namespace ns_atexit_IgnoreExplosionKnockdownAV_DO

// @f4 0x142b92410
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreWeapAccBonusInUI;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreWeapAccBonusInUI() { BGSDefaultObject_dtor(&IgnoreWeapAccBonusInUI); }

// @f4 0x142b92420
namespace ns_atexit_KeywordCanBeThrownDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanBeThrownDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanBeThrownDO_SC() { BGSDefaultObject_dtor(&KeywordCanBeThrownDO_SC); }
}   // namespace ns_atexit_KeywordCanBeThrownDO_SC

// @f4 0x142b92430
namespace ns_atexit_KeywordCanUnarmedBlock_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanUnarmedBlock_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanUnarmedBlock_DO() { BGSDefaultObject_dtor(&KeywordCanUnarmedBlock_DO); }
}   // namespace ns_atexit_KeywordCanUnarmedBlock_DO

// @f4 0x142b92440
namespace ns_atexit_KeywordCannotUsePowerArmor_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCannotUsePowerArmor_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCannotUsePowerArmor_DO() { BGSDefaultObject_dtor(&KeywordCannotUsePowerArmor_DO); }
}   // namespace ns_atexit_KeywordCannotUsePowerArmor_DO

// @f4 0x142b92450
namespace ns_atexit_KeywordDisableTunneling_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordDisableTunneling_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordDisableTunneling_DO() { BGSDefaultObject_dtor(&KeywordDisableTunneling_DO); }
}   // namespace ns_atexit_KeywordDisableTunneling_DO

// @f4 0x142b92460
namespace ns_atexit_KeywordTeammateDontUseAmmo_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordTeammateDontUseAmmo_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordTeammateDontUseAmmo_DO() { BGSDefaultObject_dtor(&KeywordTeammateDontUseAmmo_DO); }
}   // namespace ns_atexit_KeywordTeammateDontUseAmmo_DO

// @f4 0x142b92470
namespace ns_atexit_MobilityInjuredLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredLeft;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredLeft() { BGSDefaultObject_dtor(&MobilityInjuredLeft); }
}   // namespace ns_atexit_MobilityInjuredLeft

// @f4 0x142b92480
namespace ns_atexit_MobilityInjuredRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MobilityInjuredRight;
void BGSDefaultObject_dtor(void *object);

void atexit_MobilityInjuredRight() { BGSDefaultObject_dtor(&MobilityInjuredRight); }
}   // namespace ns_atexit_MobilityInjuredRight

// @f4 0x142b92490
namespace ns_atexit_OneHandBlockEquipSlot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OneHandBlockEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_OneHandBlockEquipSlot() { BGSDefaultObject_dtor(&OneHandBlockEquipSlot); }
}   // namespace ns_atexit_OneHandBlockEquipSlot

// @f4 0x142b924a0
namespace ns_atexit_PlayerCoverSoundWeaponAIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAIn

// @f4 0x142b924b0
namespace ns_atexit_PlayerCoverSoundWeaponAKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAKeyword() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAKeyword); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAKeyword

// @f4 0x142b924c0
namespace ns_atexit_PlayerCoverSoundWeaponAOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponAOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponAOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponAOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponAOut

// @f4 0x142b924d0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultIn;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultIn() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultIn); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultIn

// @f4 0x142b924e0
namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCoverSoundWeaponDefaultOut;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCoverSoundWeaponDefaultOut() { BGSDefaultObject_dtor(&PlayerCoverSoundWeaponDefaultOut); }
}   // namespace ns_atexit_PlayerCoverSoundWeaponDefaultOut

// @f4 0x142b924f0
namespace ns_atexit_PlayerGrenadeMineArmedSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerGrenadeMineArmedSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerGrenadeMineArmedSound_DO() { BGSDefaultObject_dtor(&PlayerGrenadeMineArmedSound_DO); }
}   // namespace ns_atexit_PlayerGrenadeMineArmedSound_DO

// @f4 0x142b92500
namespace ns_atexit_StumbleStartAction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StumbleStartAction;
void BGSDefaultObject_dtor(void *object);

void atexit_StumbleStartAction() { BGSDefaultObject_dtor(&StumbleStartAction); }
}   // namespace ns_atexit_StumbleStartAction

// @f4 0x142b92510
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubsegmentDefaultExplosion;
void BGSDefaultObject_dtor(void *object);

void atexit_SubsegmentDefaultExplosion() { BGSDefaultObject_dtor(&SubsegmentDefaultExplosion); }

// @f4 0x142b92520
namespace ns_atexit_VATSStrangerChance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSStrangerChance;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSStrangerChance() { BGSDefaultObject_dtor(&VATSStrangerChance); }
}   // namespace ns_atexit_VATSStrangerChance
