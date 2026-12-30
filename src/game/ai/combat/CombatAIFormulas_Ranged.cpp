// Functions of game/ai/combat/CombatAIFormulas_Ranged in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "AITimeStamp.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <float.h>
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "ActorState.h"
#include "AIProcess.h"
#include "TESObjectREFR.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "shared/BGSEquipIndex.h"
#include "shared/Form.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/BGSSkinForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSPropertySheet.h"
#include "shared/BGSPreloadable.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "types/LOADED_REF_DATA.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/CombatController.h"
#include "types/CastPowerItem.h"
#include "shared/NiTFlags.h"
#include "types/TESDescription.h"
#include "types/TBO_InstanceData.h"
#include "types/TESFaction.h"
#include "types/TESPackage.h"
#include "enums/BSContainer.h"

// @f4 0x14123f4d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Ranged_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Ranged_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_3917b636_operator_call

// @f4 0x14123f520  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Ranged_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x14123f610  game/ai/combat/CombatAIFormulas_Ranged.cpp:150
namespace ns_CombatAIFormulas_CalcRangedBowAttackChance {
float LerpByFactor(float value, float from, float to);
float CombatAIFormulas_CalcRangedModifiedOffensiveMult(void* actor);
float CombatAIFormulas_Interpolate_2(float value, float fromLow, float fromHigh, float toLow, float toHigh);

extern float fCombatRangedBowAttackChanceMin_uValue_str;
extern float fCombatRangedBowAttackChanceMax_uValue_str;
extern float fCombatRangedBowAttackChanceLastAttackBonusTime_uValue_str;
extern float fCombatRangedBowAttackChanceLastAttackBonus_uValue_str;
extern float AITimer_fTimer;


struct CombatState {
    uint8_t unk00[0x58];
    AITimeStamp lastHit;
};

struct CombatProcess {
    uint8_t unk00[0x48];
    CombatState* state;
};

struct CombatActor {
    float CombatAIFormulas_CalcRangedBowAttackChance();

    uint8_t unk000[0x328];
    CombatProcess* process;
};

// The actor's aggression, raised while recently hit.
float CombatActor::CombatAIFormulas_CalcRangedBowAttackChance() {
    float base = LerpByFactor(CombatAIFormulas_CalcRangedModifiedOffensiveMult(this), fCombatRangedBowAttackChanceMin_uValue_str, fCombatRangedBowAttackChanceMax_uValue_str);
    if (process) {
        AITimeStamp hit = process->state->lastHit;
        float elapsed = AITimer_fTimer - hit.fTimeStamp;
        float limit = fCombatRangedBowAttackChanceLastAttackBonusTime_uValue_str;
        if (elapsed >= limit) {
            elapsed = limit;
        }
        return CombatAIFormulas_Interpolate_2(elapsed, 0.0f, limit, 0.0f, fCombatRangedBowAttackChanceLastAttackBonus_uValue_str * base) + base;
    }
    return base;
}
}   // namespace ns_CombatAIFormulas_CalcRangedBowAttackChance

// @f4 0x14123f760  game/ai/combat/CombatAIFormulas_Ranged.cpp:189
namespace ns_CombatAIFormulas_CalcRangedGunAttackChance {
extern float fCombatRangedGunAttackChanceMin_uValue_str;
extern float fCombatRangedGunAttackChanceMax_uValue_str;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcRangedModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedGunAttackChance()
{
    return LerpByFactor(CombatAIFormulas_CalcRangedModifiedOffensiveMult(), fCombatRangedGunAttackChanceMin_uValue_str, fCombatRangedGunAttackChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunAttackChance

// @f4 0x14123f790  game/ai/combat/CombatAIFormulas_Ranged.cpp:200
namespace ns_CombatAIFormulas_CalcRangedGunFireWaitTime {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate(float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate_2(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(arActor);
    if (injuries > 1)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f790
float CombatAIFormulas::CalcRangedGunFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
  float maxWait =
      CombatAIFormulas_Interpolate(offensive, fCombatRangedGunFireWaitTimeMax.uValue.f,
                    fCombatRangedGunFireWaitTimeMin.uValue.f);
  time += BSRandom_Float(0.0f, BSRandom_Float(0.0f, maxWait));
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  time += CombatAIFormulas_Interpolate_2(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = BSRandom_Float(
        multMin,
        CombatAIFormulas_Interpolate_2(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunFireWaitTime

// @f4 0x14123f980  game/ai/combat/CombatAIFormulas_Ranged.cpp:233
namespace ns_CombatAIFormulas_CalcRangedGunSuppressionFireWaitTime {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate(float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate_2(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(arActor);
    if (injuries > 1)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return BSRandom_Float(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f980
float CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
  float maxWait =
      CombatAIFormulas_Interpolate(offensive, fCombatRangedGunSuppressionFireWaitTimeMax.uValue.f,
                    fCombatRangedGunSuppressionFireWaitTimeMin.uValue.f);
  time += BSRandom_Float(0.0f, BSRandom_Float(0.0f, maxWait));
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  time += CombatAIFormulas_Interpolate_2(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = BSRandom_Float(
        multMin,
        CombatAIFormulas_Interpolate_2(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunSuppressionFireWaitTime

// @f4 0x14123fb70  game/ai/combat/CombatAIFormulas_Ranged.cpp:277
namespace ns_CombatAIFormulas_CalcRangedGunBurstFireTime {

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};



class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class TESObjectCELL;
class BGSInventoryList;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;         // +0xB8
    OBJ_REFR data;                      // +0xC0
    LOADED_REF_DATA* pLoadedData;       // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;              // meaning unknown
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10A
    bool bPredestroyed;                 // +0x10B
    uint32_t uiUnknown10C;              // meaning unknown
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class TESPackage;
class TESFaction;
class MagicItem;
class TESRace;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;                 // +0x2D4
    NiPoint3 EditorLocCoord;                  // +0x2D8
    NiPoint3 EditorLocRot;                    // +0x2E4
    TESForm* pEditorLocForm;                  // +0x2F0
    BGSLocation* pEditorLocation;             // +0x2F8
    AIProcess* pCurrentProcess;               // +0x300
    ActorMover* pActorMover;                  // +0x308
    BGSKeyword* pSpeakingAnimArchType;        // +0x310
    uint64_t uiUnknown318;                    // meaning unknown
    TESPackage* pInitialPackage;              // +0x320
    CombatController* pCombatController;      // +0x328
    TESFaction* pVendorFaction;               // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360,
        uiUnknown368;                         // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;      // +0x370
    uint32_t uiUnknown378;                    // meaning unknown
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;          // +0x380
    BSPointerHandle<Actor> hMyKiller;                     // +0x384
    float fCheckMyDeadBodyTimer;              // +0x388
    float fVoiceTimer;                        // +0x38C
    float fVoiceLengthTotal;                  // +0x390
    float fUnderWaterTimer;                   // +0x394
    int iThiefCrimeStamp;                     // +0x398
    int iActionValue;                         // +0x39C
    float fTimeronAction;                     // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer; // +0x3A4
    unsigned int iIntimidateBribeDayStamp;    // +0x3A8
    float fEquippedWeight;                    // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;   // meaning unknown
    ActorMagicCaster* pMagicCastersA[4];      // +0x3C8
    MagicItem* pSelectedSpell[4];             // +0x3E8
    CastPowerItem* pCastPowerItems;           // +0x408
    TESForm* pSelectedPower;                  // +0x410
    TESRace* pRace;                           // +0x418
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};


class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};







class TESModel : public BaseFormComponent
{
public:
    const char* cModel;         // 0x08 a BSFixedString in the game
    void* pTexturesA;           // 0x10
    void* pMaterialsA;          // 0x18
    uint32_t* pAddonsA;         // 0x20
    uint8_t uiNumTextures;      // 0x28
    uint8_t uiNumTexturesSRGB;  // 0x29
    uint8_t uiNumAddons;        // 0x2A
    uint8_t NumMaterials;       // 0x2B
    uint8_t cFlags;             // 0x2C
};

// Race record data; only the flags word is named (name is a guess).
struct RACE_DATA
{
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint32_t uiFlags;      // +0x58 guess
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable
{
public:
    TESModel pSkeletonModel[2];          // +0xC0
    TESModel pSkeletonChargenModel[2];   // +0x120
    RACE_DATA Data;                      // +0x180
};

class TESObject : public TESForm
{
};

// BoundData, ObjectTemplate, PreviewTransform and SoundTagComponent in the pdb; not used here.
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};


class TESIcon : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};







// Projectile record data; only the flags word is named (name is a guess).
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // +0x00
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    BGSProjectileData Data;  // +0xC0
};

class TESAmmo;


class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    // Type name from the SetupBowData symbol. SetFireSeconds writes the fire time.
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;  // +0x00 name is a guess (GetProjectile reads it first)
        float fFireSeconds;                  // +0x08
    };

    struct InstanceData : TBO_InstanceData
    {
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint64_t uiUnknown58;  // meaning unknown
        uint64_t uiUnknown60;  // meaning unknown
        TESAmmo* pAmmo;               // +0x68 name is a guess (passed to GetProjectile as the ammo)
        uint64_t uiUnknown70;  // meaning unknown
        uint64_t uiUnknown78;  // meaning unknown
        uint64_t uiUnknown80;  // meaning unknown
        uint64_t uiUnknown88;  // meaning unknown
        uint64_t uiUnknown90;  // meaning unknown
        RangedData* pRangedData;      // +0x98 name is a guess
        uint64_t uiUnknownA0;  // meaning unknown
        uint64_t uiUnknownA8;  // meaning unknown
        uint64_t uiUnknownB0;  // meaning unknown
        uint64_t uiUnknownB8;  // meaning unknown
        uint64_t uiUnknownC0;  // meaning unknown
        uint64_t uiUnknownC8;  // meaning unknown
        float fMaxRange;              // +0xD0 name is a guess: scaled into the burst distance limits
        uint32_t uiUnknownD4;  // meaning unknown
        uint64_t uiUnknownD8;  // meaning unknown
        uint64_t uiUnknownE0;  // meaning unknown
        uint64_t uiUnknownE8;  // meaning unknown
        uint64_t uiUnknownF0;  // meaning unknown
        uint64_t uiUnknownF8;  // meaning unknown
        uint64_t uiUnknown100; // meaning unknown
        uint64_t uiUnknown108; // meaning unknown
        unsigned int uiFlags;         // +0x110 name is a guess
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    InstanceData weaponData;  // +0x198
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;                                  // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apOtherRef);  // parameter names are guesses
};

class CombatFormulas
{
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);  // parameter name is a guess
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class CombatAIFormulas
{
public:
    static float CalcRangedGunRecoil(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float Interpolate(float afValue, float afInMin, float afInMid, float afInMax, float afOutMin,
                             float afOutMid, float afOutMax);  // parameter names are guesses
    static float CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                            const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult;
extern const float TESObjectWEAP_fDefaultFireSeconds;  // default fire time (0.0) when the weapon has no ranged data

// src: PC_PDB_2019 0x14123fb70
float CombatAIFormulas::CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                                   const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    typedef TESObjectWEAP::InstanceData InstanceData;

    float fRecoil = CalcRangedGunRecoil(apActor, arWeapon);
    InstanceData* pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    TESAmmo* pAmmo = pData ? pData->pAmmo : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.pAmmo;
    BGSProjectile* pProjectile = static_cast<TESObjectWEAP*>(arWeapon.pObject)->GetProjectile(pAmmo, pData);

    float fFireTime;
    float fCrippledMult = 0.0f;
    if (fRecoil > 0.0f && !(pProjectile && (bool)((pProjectile->Data.uiFlags >> 12) & 1)))
    {
        fFireTime = Interpolate(fRecoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
            fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
            fCombatRangedGunBurstFireTimeMax.uValue.f, fCombatRangedGunBurstFireTimeMid.uValue.f,
            fCombatRangedGunBurstFireTimeMin.uValue.f);
    }
    else
    {
        fFireTime = fCombatRangedGunBurstFireTimeContinuous.uValue.f;
    }

    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    const bool bChargeFire = pData ? ((pData->uiFlags >> 9) & 1) != 0
        : ((static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.uiFlags >> 9) & 1) != 0;
    float fChargeTime;
    if (bChargeFire)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arWeapon.pObject);
        float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
        TESObjectWEAP::RangedData* pRangedData = (pData && pData->pRangedData) ? pData->pRangedData
            : pWeapon->weaponData.pRangedData;
        if (pRangedData)
            fFireSeconds = pRangedData->fFireSeconds;
        fChargeTime = fCombatRangedGunChargeFireTimeMult.uValue.f * fFireSeconds;
    }
    else
    {
        fChargeTime = 0.0f;
    }
    fFireTime += fChargeTime;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    float fMinDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
    fMinDistance = fMinDistance > fCombatRangedGunBurstFireTimeMinDistance.uValue.f ? fMinDistance
        : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
    float fMaxDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
    if (fMaxDistance >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f)
        fMaxDistance = fCombatRangedGunBurstFireTimeMaxDistance.uValue.f;
    float fDistanceMult = MapRangeClamped(fDistanceSquared, fMinDistance * fMinDistance,
        fMaxDistance * fMaxDistance, fCombatRangedGunBurstFireTimeDistanceMult.uValue.f,
        -fCombatRangedGunBurstFireTimeDistanceMult.uValue.f);

    const bool bCanBeCrippled = ((apActor->pRace->Data.uiFlags >> 19) & 1) != 0;  // name is a guess
    if (bCanBeCrippled)
    {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
        else if (uiCrippled != 0)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
    }

    float fVariance = BSRandom::Float(-fCombatRangedGunBurstFireTimeVarianceMult.uValue.f,
        fCombatRangedGunBurstFireTimeVarianceMult.uValue.f);
    return (fDistanceMult + 1.0f + fVariance + fCrippledMult) * fFireTime;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunBurstFireTime

// @f4 0x14123fdf0  game/ai/combat/CombatAIFormulas_Ranged.cpp:308
namespace ns_CombatAIFormulas_CalcRangedGunSuppressionBurstFireTime {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418];
  TESRace *pRace;
};

extern const float TESObjectWEAP_fDefaultFireSeconds;
class TESAmmo;
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  bool IsContinuous() const { return ((flags >> 12) & 1) != 0; }
};

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x68];
    TESAmmo *pAmmo;
    char equipAndAim[0x28];
    RangedData *pRangedData;
    char effectsAndSpeed[0x30];
    float fMinRange;
    char handling[0x3c];
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Range() const {
    return data ? data->fMinRange : object->WeaponData.fMinRange;
  }
  bool HasFlag(unsigned bit) const {
    return data ? data->HasFlag(bit) : object->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern BGSProjectile *TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
                                    const TESObjectWEAP::InstanceData *);
extern float CombatAIFormulas_Interpolate_4(float, float, float, float, float, float, float);
extern float BSRandom_Float(float, float);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR *, const TESObjectREFR *);
extern float CombatAIFormulas_Interpolate_2(float, float, float, float, float);
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMid;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMax;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeVarianceMult;

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionBurstFireTime(Actor *, Actor *,
                                                     const Weapon &);
};

// src: PC_PDB_2019 0x14123fdf0
float CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(
    Actor *apActor, Actor *apTarget, const Weapon &arWeapon) {
  float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
  const TESAmmo *ammo =
      arWeapon.data ? arWeapon.data->pAmmo : arWeapon.object->WeaponData.pAmmo;
  BGSProjectile *projectile =
      TESObjectWEAP_GetProjectile(arWeapon.object, ammo, arWeapon.data);
  float time;
  if (recoil > 0.0f && (!projectile || !projectile->IsContinuous()))
    time = CombatAIFormulas_Interpolate_4(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                         fCombatRangedGunAutomaticRecoilMid.uValue.f,
                         fCombatRangedGunAutomaticRecoilMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMid.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMin.uValue.f);
  else
    time = BSRandom_Float(
        fCombatRangedGunSuppressionBurstFireTimeContinuousMin.uValue.f,
        fCombatRangedGunSuppressionBurstFireTimeContinuousMax.uValue.f);

  float charge =
      arWeapon.HasFlag(9)
          ? fCombatRangedGunChargeFireTimeMult.uValue.f * arWeapon.ChargeTime()
          : 0.0f;
  time += charge;
  float distance = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(apActor, apTarget);
  float nearRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
  nearRange = nearRange > fCombatRangedGunBurstFireTimeMinDistance.uValue.f
                  ? nearRange
                  : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
  float farRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
  farRange = farRange >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 ? fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 : farRange;
  float distanceMult = CombatAIFormulas_Interpolate_2(
      distance, nearRange * nearRange, farRange * farRange,
      fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f,
      -fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f);
  float injuryMult = 0.0f;
  if (apActor->pRace->HasFlag(19)) {
    unsigned injuries = CombatFormulas_GetNumCrippledAttackConditions(*apActor);
    if (injuries > 1)
      injuryMult = BSRandom_Float(
          fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
    else if (injuries)
      injuryMult = BSRandom_Float(
          fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
  }
  float variance = BSRandom_Float(
      -fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f,
      fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f);
  return (1.0f + distanceMult + variance + injuryMult) * time;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunSuppressionBurstFireTime

// @f4 0x141240070  game/ai/combat/CombatAIFormulas_Ranged.cpp:337
namespace ns_CombatAIFormulas_CalcRangedGunCooldownTime {
class MovementControllerNPC;



// src: PC_PDB_2019 (ActorState base extent)
class ActorState {
public:
    virtual void unresolvedVfunc0();
    virtual void unresolvedVfunc1();
    virtual void unresolvedVfunc2();
    virtual void unresolvedVfunc3();
    virtual void unresolvedVfunc4();
    virtual void unresolvedVfunc5();
    virtual void unresolvedVfunc6();
    virtual float GetMovementSpeed() const;  // src: reasoned from the movement-speed threshold

private:
    uint32_t movementFlags;
    uint32_t actionFlags;
};

// src: reasoned partial layout for the race flags
class TESRace : public TESForm {
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    unsigned int raceFlags;

    bool UsesCrippledAttackCooldown() const  // src: reasoned from the cooldown calculation
    {
        return ((raceFlags >> 19) & 1u) != 0;
    }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
    // Unmodeled event interfaces and event sources.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    TESRace* pRace;
};



struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: reasoned from the weapon overrides and bolt charge time
class TESObjectWEAP : public TESForm {
public:
    struct RangedData {
        uint64_t : 64;
        float boltChargeTime;
    };

    struct InstanceData : public TBO_InstanceData {
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64;
        RangedData* rangedData;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64;
        unsigned int flags;

        bool HasChargingAttack() const
        {
            return (flags & (1u << 9)) != 0;
        }
    };

private:
    // Other weapon form components precede the default instance data.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    InstanceData weaponData;

    float GetBoltChargeTime(const InstanceData* instanceData) const;

};

// src: PC_PDB_2019 (object instance layout and template)
class BGSObjectInstance {
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    const T* GetObject() const { return static_cast<const T*>(object); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(instanceData.get());
    }
};

class CombatAIFormulas {
public:
    static float CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float CalcRangedModifiedOffensiveMult(Actor& actor);
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    static float Interpolate(float value, float min, float mid, float max,
                             float minResult, float midResult, float maxResult);
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& actor);
};

namespace BSRandom {
    float Float(float min, float max);
}

float LerpByFactor(float factor, float max, float min);
float MapRangeClamped(float value, float min, float max, float minResult, float maxResult);

extern const float TESObjectWEAP_fDefaultFireSeconds;
extern const float real_3f800000;

inline float TESObjectWEAP::GetBoltChargeTime(const InstanceData* instanceData) const
{
    float chargeTime = TESObjectWEAP_fDefaultFireSeconds;
    const RangedData* rangedData;
    if ((instanceData && (rangedData = instanceData->rangedData)) ||
        (rangedData = weaponData.rangedData)) {
        chargeTime = rangedData->boltChargeTime;
    }
    return chargeTime;
}

// src: PC_PDB_2019 (game settings)
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult;

// src: reasoned from the race gate and crippled attack count
// Q14: Keep the random draws in their respective return branches.
static inline float CalcCrippledCooldown(const Actor& actor)
{
    if (actor.pRace->UsesCrippledAttackCooldown()) {
        const unsigned int conditions = CombatFormulas::GetNumCrippledAttackConditions(actor);
        if (conditions > 1) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledMultipleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledMultipleTimeMax.uValue.f);
        }
        if (conditions != 0) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledSingleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledSingleTimeMax.uValue.f);
        }
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x141240070
float CombatAIFormulas::CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const float offense = CalcRangedModifiedOffensiveMult(*apActor);
    const float maxCooldown = LerpByFactor(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                                         fCombatRangedGunCooldownTimeMin.uValue.f);
    const float cooldown = BSRandom::Float(0.0f, BSRandom::Float(0.0f, maxCooldown));

    const TESObjectWEAP::InstanceData* instanceData = arWeapon.GetInstanceData();
    // Q14: Select the charging-attack flag separately in each branch.
    bool usesChargingAttack;
    if (instanceData) {
        usesChargingAttack = instanceData->HasChargingAttack();
    } else {
        usesChargingAttack = arWeapon.GetObject()->weaponData.HasChargingAttack();
    }

    float chargeCooldown;
    if (usesChargingAttack) {
        const TESObjectWEAP* weapon = arWeapon.GetObject();
        const float chargeTime = weapon->GetBoltChargeTime(arWeapon.GetInstanceData());
        chargeCooldown = fCombatRangedGunChargeCooldownTimeMult.uValue.f * chargeTime;
    } else {
        chargeCooldown = 0.0f;
    }

    const float recoil = CalcRangedGunRecoil(apActor, arWeapon);
    const float recoilCooldown = Interpolate(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
        fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMax.uValue.f, fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
    float totalCooldown = recoilCooldown + (chargeCooldown + cooldown);

    totalCooldown += CalcCrippledCooldown(*apActor);

    const float movementSpeed = apActor->GetMovementSpeed();
    float movementMultiplier = 0.0f;
    if (movementSpeed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
        const float minMultiplier = fCombatRangedGunCooldownMovementSpeedMultMin.uValue.f;
        const float maxMultiplier = MapRangeClamped(movementSpeed, fCombatRangedGunMovementSpeedMin.uValue.f,
            fCombatRangedGunMovementSpeedMax.uValue.f, minMultiplier, fCombatRangedGunCooldownMovementSpeedMultMax.uValue.f);
        movementMultiplier = BSRandom::Float(minMultiplier, maxMultiplier);
    }

    const float variance = fCombatRangedGunCooldownTimeVarianceMult.uValue.f;
    return (BSRandom::Float(-variance, variance) + real_3f800000 + movementMultiplier) * totalCooldown;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunCooldownTime

// @f4 0x1412402a0  game/ai/combat/CombatAIFormulas_Ranged.cpp:371
namespace ns_CombatAIFormulas_CalcRangedGunRecoil {
// src: the shared symbol map (settings named by their keys in the game's data)
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult;
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult;

class BGSAimModel {
public:
    uint8_t pad000[0x40];
    float fRecoilMaxDegPerShot;   // +0x40
    uint8_t pad044[4];
    float fRecoilHipMult;         // +0x48
};

class TESRace {
public:
    uint8_t pad000[0x1D8];
    uint32_t uiFlags;   // +0x1D8
};

class Actor {
public:
    bool IsInSittingSleepingState(bool includeTransitions);
    uint32_t GetWeaponState() const { return (uiActorState >> 14) & 0xF; }
    // True in weapon states 6 and 8.
    bool IsSighted() const { return ((GetWeaponState() - 6) & ~2u) == 0; }

    uint8_t pad000[0x134];
    uint32_t uiActorState;   // +0x134
    uint8_t pad138[0x2E0];
    TESRace* pRace;          // +0x418
};

class CombatFormulas {
public:
    static uint32_t GetNumCrippledAttackConditions(const Actor& actor);
};

class TESObjectWEAP {
public:
    struct InstanceData {
        bool IsAutomatic() const { return (uiFlags >> 15) & 1; }
        uint8_t pad000[0x88];
        BGSAimModel* pAimModel;   // +0x88
        uint8_t pad090[0x80];
        uint32_t uiFlags;         // +0x110
    };

    float GetShotsPerSecond(const InstanceData* instance) const;

    uint8_t pad000[0x198];
    InstanceData WeaponData;   // +0x198
};

template <class T>
class BGSObjectInstanceT {
public:
    BGSAimModel* GetAimModel() const { return pInstanceData ? pInstanceData->pAimModel : pObject->WeaponData.pAimModel; }
    bool IsAutomatic() const { return pInstanceData ? pInstanceData->IsAutomatic() : pObject->WeaponData.IsAutomatic(); }
    T* pObject;                            // +0x00
    typename T::InstanceData* pInstanceData;   // +0x08
};

class CombatAIFormulas {
public:
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

// src: the shared symbol map (name and signature)
float CombatAIFormulas::CalcRangedGunRecoil(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const BGSAimModel* pAimModel = arWeapon.GetAimModel();
    if (!pAimModel || apActor->IsInSittingSleepingState(true))
        return 0.0f;

    float crippledMult;
    if ((uint8_t)(apActor->pRace->uiFlags >> 19) & 1) {
        const uint32_t crippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (crippled > 1)
            crippledMult = fAimModelRecoilMaxDegMultipleCrippledLimbMult.uValue.f;
        else if (crippled != 0)
            crippledMult = fAimModelRecoilMaxDegSingleCrippledLimbMult.uValue.f;
        else
            crippledMult = 1.0f;
    } else {
        crippledMult = 1.0f;
    }
    const float recoil = crippledMult * pAimModel->fRecoilMaxDegPerShot;

    const float stanceMult = apActor->IsSighted() ? 1.0f : pAimModel->fRecoilHipMult;

    float rate = 1.0f;
    if (arWeapon.IsAutomatic())
        rate = arWeapon.pObject->GetShotsPerSecond(arWeapon.pInstanceData);

    return stanceMult * recoil * rate;
}
}   // namespace ns_CombatAIFormulas_CalcRangedGunRecoil

// @f4 0x141240610  game/ai/combat/CombatAIFormulas_Ranged.cpp:431
extern "C" float CombatAIFormulas_CalcModifiedDefensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_3(float, float, float, float);

extern float fCombatRangedGunReloadBehindCoverChanceMin_uValue_str;
extern float fCombatRangedGunReloadBehindCoverChanceMid_uValue_str;
extern float fCombatRangedGunReloadBehindCoverChanceMax_uValue_str;

void CombatAIFormulas_CalcRangedGunReloadBehindCoverChance()
{
    CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcModifiedDefensiveMultOffset(), fCombatRangedGunReloadBehindCoverChanceMin_uValue_str, fCombatRangedGunReloadBehindCoverChanceMid_uValue_str, fCombatRangedGunReloadBehindCoverChanceMax_uValue_str);
}

// @f4 0x141240640  game/ai/combat/CombatAIFormulas_Ranged.cpp:441
namespace ns_CombatAIFormulas_CalcTimeUntilReload_CombatAIFormulas_Ranged {
class Actor;

// What the visit callback captures: the actor and the running minimum.
struct MinimumCaptures
{
    Actor** actor;
    float* minimum;
};

struct MinimumVisitor
{
    MinimumCaptures* captures;
};

extern float real_7f7fffff;     // FLT_MAX

void AIProcess_ForEachEquippedItem_lambda_4a42bf54(void* manager, char type, MinimumVisitor* visitor);

class Actor
{
public:
    char pad000[0x300];
    AIProcess* manager;              // 0x300
};

// The smallest value the visitor finds among the manager's type-0x2B entries (FLT_MAX when none).
float CombatAIFormulas_CalcTimeUntilReload_CombatAIFormulas_Ranged(Actor* apActor)
{
    float ftime = real_7f7fffff;
    MinimumCaptures captures = { &apActor, &ftime };
    void* manager = apActor->manager;
    MinimumVisitor visitor = { &captures };
    AIProcess_ForEachEquippedItem_lambda_4a42bf54(manager, 0x2B, &visitor);
    return ftime;
}
}   // namespace ns_CombatAIFormulas_CalcTimeUntilReload_CombatAIFormulas_Ranged

// @f4 0x1412406a0  game/ai/combat/CombatAIFormulas_Ranged.cpp:461
namespace ns_CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT {
extern const float TESObjectWEAP_fDefaultFireSeconds;
class TESObjectWEAP {
public:
  struct RangedData {
    char projectileData[8];
    float chargeTime;
  };
  struct InstanceData {
    char equipment[0x98];
    RangedData *pRangedData;
    char targeting[0x28];
    float fSpeed;
    char handling[0xc];
    float fAttackDelaySec;
    char firing[0x34];
    unsigned uiFlags;
    char damage[0x1c];
    unsigned short usAmmoCapacity;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char components[0x198];
  InstanceData WeaponData;
  float ChargeTime(const InstanceData *data) const {
    float result = TESObjectWEAP_fDefaultFireSeconds;
    if (data && data->pRangedData)
      return data->pRangedData->chargeTime;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->chargeTime;
    return result;
  }
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *spInstanceData;
  unsigned short Capacity() const {
    return spInstanceData ? spInstanceData->usAmmoCapacity
                          : pObject->WeaponData.usAmmoCapacity;
  }
  bool HasFlag(unsigned bit) const {
    return spInstanceData ? spInstanceData->HasFlag(bit)
                          : pObject->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern unsigned Actor_GetCurrentAmmoCount(const Actor *, BGSEquipIndex);
extern float CombatAIFormulas_CalcRangedGunRecoil(Actor *, const Weapon &);
extern float CombatAIFormulas_Interpolate_4(float, float, float, float, float, float, float);
extern float CombatAIFormulas_CalcRangedModifiedOffensiveMult(Actor &);
extern float CombatAIFormulas_Interpolate(float, float, float);
extern float TESObjectWEAP_GetShotsPerSecond(const TESObjectWEAP *,
                           const TESObjectWEAP::InstanceData *);
extern float CombatAIFormulas_Interpolate_2(float, float, float, float, float);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
class CombatAIFormulas {
public:
  static float CalcTimeUntilReload(Actor *, const Weapon &, BGSEquipIndex);
};

// src: PC_PDB_2019 0x1412406a0
float CombatAIFormulas::CalcTimeUntilReload(Actor *apActor,
                                            const Weapon &arWeapon,
                                            BGSEquipIndex aEquipIndex) {
  float time = FLT_MAX;
  if (arWeapon.Capacity()) {
    unsigned rounds;
    if (arWeapon.HasFlag(3)) {
      unsigned available = Actor_GetCurrentAmmoCount(apActor, aEquipIndex);
      rounds = available < 1 ? available : 1;
    } else {
      rounds = Actor_GetCurrentAmmoCount(apActor, aEquipIndex);
    }
    float recoil = CombatAIFormulas_CalcRangedGunRecoil(apActor, arWeapon);
    if (arWeapon.HasFlag(15)) {
      float burst =
          CombatAIFormulas_Interpolate_4(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMid.uValue.f,
                        fCombatRangedGunBurstFireTimeMin.uValue.f);
      float offense = CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor);
      float cooldown =
          CombatAIFormulas_Interpolate(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                        fCombatRangedGunCooldownTimeMin.uValue.f) *
          0.25f;
      float recoilTime =
          CombatAIFormulas_Interpolate_4(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
      const TESObjectWEAP *object = arWeapon.pObject;
      float shots = TESObjectWEAP_GetShotsPerSecond(object, arWeapon.spInstanceData);
      float volleys = rounds / (shots * burst);
      float cycle = recoilTime + cooldown + burst;
      time = volleys * cycle;
    } else {
      const TESObjectWEAP *weapon = arWeapon.pObject;
      float chargeTime = weapon->ChargeTime(arWeapon.spInstanceData);
      float chargeSpeed = arWeapon.spInstanceData
                              ? arWeapon.spInstanceData->fSpeed
                              : weapon->WeaponData.fSpeed;
      float attackDelay, speed;
      if (arWeapon.spInstanceData) {
        attackDelay = arWeapon.spInstanceData->fAttackDelaySec;
        speed = arWeapon.spInstanceData->fSpeed;
      } else {
        attackDelay = weapon->WeaponData.fAttackDelaySec;
        speed = weapon->WeaponData.fSpeed;
      }
      chargeTime /= chargeSpeed;
      attackDelay /= speed;
      float shotTime = attackDelay > chargeTime ? attackDelay : chargeTime;
      shotTime = shotTime > fCombatRangedGunShotTime.uValue.f
                     ? shotTime
                     : fCombatRangedGunShotTime.uValue.f;
      float wait = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcRangedModifiedOffensiveMult(*apActor),
                                 fCombatRangedGunFireWaitTimeMax.uValue.f,
                                 fCombatRangedGunFireWaitTimeMin.uValue.f);
      float recoilWait =
          CombatAIFormulas_Interpolate_2(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
      time = (recoilWait + (wait * 0.25f + shotTime)) * rounds;
    }
  }
  return time;
}
}   // namespace ns_CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT

// @f4 0x1412409d0  game/ai/combat/CombatAIFormulas_Ranged.cpp:517
namespace ns_CombatAIFormulas_CalcRangedThrowChance {
extern float fCombatRangedThrowChanceMin_uValue_str;
extern float fCombatRangedThrowChanceMax_uValue_str;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedThrowChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), fCombatRangedThrowChanceMin_uValue_str, fCombatRangedThrowChanceMax_uValue_str);
}
}   // namespace ns_CombatAIFormulas_CalcRangedThrowChance

// @f4 0x141240a00  game/ai/combat/CombatAIFormulas_Ranged.cpp:528
extern float fCombatRangedGrenadeThrowChanceMin_uValue_str;
extern float fCombatRangedGrenadeThrowChanceMax_uValue_str;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcRangedGrenadeThrowChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), fCombatRangedGrenadeThrowChanceMin_uValue_str, fCombatRangedGrenadeThrowChanceMax_uValue_str);
}

// @f4 0x141240a40  game/ai/AIProcess.h:1380
namespace ns_CombatAIFormulas_Ranged_lambda_9030f98b_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatAIFormulas_Ranged_lambda_9030f98b_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_9030f98b_operator_call

// @f4 0x141240a70  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatAIFormulas_Ranged_lambda_a298c9eb_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x141240a90  game/ai/combat/CombatAIFormulas_Ranged.cpp:266
namespace ns_ShouldUseBurstFire {
struct Target
{
    char pad000[0xc0];
    uint32_t flags;             // 0xc0
    bool IsFlagSet() const { return (flags >> 12) & 1; }
};

struct Source
{
    char pad000[0x200];
    void* defaultValue;         // 0x200
};

struct Provider
{
    char pad000[0x68];
    void* value;                // 0x68
};

struct Holder
{
    void* GetValue() const { Provider* p = provider; if (p) return p->value; return source->defaultValue; }
    Source* source;       // 0x00
    Provider* provider;   // 0x08
};

Target* TESObjectWEAP_GetProjectile(Source* source, void* value, Provider* provider);

bool ShouldUseBurstFire(Holder* arWeapon, float afRecoil)
{
    Target* target = TESObjectWEAP_GetProjectile(arWeapon->source, arWeapon->GetValue(), arWeapon->provider);
    if (afRecoil > 0.0f && (!target || !target->IsFlagSet()))
        return true;
    return false;
}
}   // namespace ns_ShouldUseBurstFire

// @f4 0x141240b80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Ranged_lambda_8e161735_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatAIFormulas_Ranged_lambda_8e161735_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_8e161735_operator_call

// @f4 0x141240c00  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Ranged_lambda_30c6048b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141240c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Ranged_lambda_c1c1bb87_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Ranged_lambda_c1c1bb87_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_c1c1bb87_operator_call

// @f4 0x141240cb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Ranged_lambda_c1c1bb87_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x141240d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Ranged_lambda_3f71f6ae_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAIFormulas_Ranged_lambda_3f71f6ae_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAIFormulas_Ranged_lambda_3f71f6ae_operator_call

// @f4 0x141240d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Ranged_lambda_3f71f6ae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Ranged_lambda_3f71f6ae_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Ranged_lambda_3f71f6ae_helper_func_cdecl

// @f4 0x141240df0  game/ai/AIProcess.h:1441
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatAIFormulas_Ranged_lambda_a7112686_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}

// @f4 0x141240e30  game/ai/AIProcess.h:1453
namespace ns_CombatAIFormulas_Ranged_lambda_89926b15_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* object);

// Releases the object reached through a double indirection and reports success.
uint32_t CombatAIFormulas_Ranged_lambda_89926b15_operator_call(void*** handle)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**handle);
    return BSContainer::Continue;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_89926b15_operator_call

// @f4 0x141240ed0  game/ai/AIProcess.h:1441
namespace ns_CombatAIFormulas_Ranged_lambda_92c3e4f2_operator_call {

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

uint32_t CombatAIFormulas_Ranged_lambda_92c3e4f2_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_92c3e4f2_operator_call

// @f4 0x141240f30  game/ai/AIProcess.h:1441
namespace ns_CombatAIFormulas_Ranged_lambda_0ace15a6_operator_call {
// src: reasoned name. Per-entry callback: for entries whose form has the wanted form type, computes a value through CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT and
// keeps the smallest one seen; always continues.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x18 - 0x08];
    uint32_t value;         // 18
};

struct Evaluator;
float CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(Evaluator* evaluator, FormEntry* entry, uint32_t value);

struct MinimumState
{
    Evaluator** evaluator;
    float* minimum;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FormTypeMinimumFunctor
{
    const uint8_t* formType;
    MinimumState** state;

    ForEachResult operator()(FormEntry& entry);
};

ForEachResult FormTypeMinimumFunctor::operator()(FormEntry& entry)
{
    if (entry.form->formType == *formType) {
        MinimumState* s = *state;
        float value = CombatAIFormulas_CalcTimeUntilReload_BGSObjectInstanceT(*s->evaluator, &entry, entry.value);
        float current = *s->minimum;
        if (current >= value)
            current = value;
        *s->minimum = current;
    }
    return kContinue;
}
}   // namespace ns_CombatAIFormulas_Ranged_lambda_0ace15a6_operator_call

// @f4 0x141241140  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_4a42bf54(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_c794d273(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_4a42bf54(process, 0x2b, &slot);
}

// @f4 0x142ac22c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Ranged {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Ranged();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Ranged() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Ranged);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Ranged

// @f4 0x142ac22f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Ranged()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac2300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged

// @f4 0x142ac2310  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged);
}

// @f4 0x142ac2320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged

// @f4 0x142ac2330  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged);
}

// @f4 0x142ac2340  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Ranged {
extern float DEG_1_CombatAIFormulas_Ranged;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Ranged;

void init_DEG_15_CombatAIFormulas_Ranged()
{
	DEG_15_CombatAIFormulas_Ranged = real_41700000 * DEG_1_CombatAIFormulas_Ranged;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Ranged

// @f4 0x142ac2360  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatAIFormulas_Ranged;
extern float DEG_1_CombatAIFormulas_Ranged;

void init_DEG_1_CombatAIFormulas_Ranged()
{
    DEG_1_CombatAIFormulas_Ranged = DEG_TO_RAD_CombatAIFormulas_Ranged;
}

// @f4 0x142ac2380  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Ranged[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Ranged()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Ranged, 0);
}

// @f4 0x142ac2390  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatAIFormulas_Ranged;
extern float fBS2HkScaleSC_CombatAIFormulas_Ranged;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Ranged()
{
    fBS2HkScaleSC_CombatAIFormulas_Ranged = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Ranged;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Ranged;
}

// @f4 0x142ac23b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Ranged {
extern float DEG_15_CombatAIFormulas_Ranged;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Ranged;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Ranged()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Ranged = DEG_15_CombatAIFormulas_Ranged;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Ranged

// @f4 0x142ac23d0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_CombatAIFormulas_Ranged;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAIFormulas_Ranged;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAIFormulas_Ranged()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatAIFormulas_Ranged = DEG_15_CombatAIFormulas_Ranged;
}

// @f4 0x142ac23f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Ranged {
extern float DEG_1_CombatAIFormulas_Ranged;
extern float fSmallAngleS_CombatAIFormulas_Ranged;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Ranged()
{
    fSmallAngleS_CombatAIFormulas_Ranged = DEG_1_CombatAIFormulas_Ranged;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Ranged

// @f4 0x142ac2410  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatAIFormulas_Ranged;
extern float fSmallAngleSpeedS_CombatAIFormulas_Ranged;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Ranged()
{
    fSmallAngleSpeedS_CombatAIFormulas_Ranged = DEG_1_CombatAIFormulas_Ranged;
}

// @f4 0x142ac2430  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Ranged {
extern float fBS2HkScaleSC_CombatAIFormulas_Ranged;
extern float vBS2HkScaleSC_CombatAIFormulas_Ranged;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Ranged;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Ranged;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Ranged()
{
	vBS2HkScaleSC_CombatAIFormulas_Ranged = fBS2HkScaleSC_CombatAIFormulas_Ranged;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Ranged = fBS2HkScaleSC_CombatAIFormulas_Ranged;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Ranged = fBS2HkScaleSC_CombatAIFormulas_Ranged;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Ranged

// @f4 0x142ac2460  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatAIFormulas_Ranged;
extern float vHk2BSScaleSC_CombatAIFormulas_Ranged;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Ranged;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Ranged;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Ranged()
{
	vHk2BSScaleSC_CombatAIFormulas_Ranged = fHk2BSScaleSC_CombatAIFormulas_Ranged;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Ranged = fHk2BSScaleSC_CombatAIFormulas_Ranged;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Ranged = fHk2BSScaleSC_CombatAIFormulas_Ranged;
}

// @f4 0x142bee320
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

// @f4 0x142bee380
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Ranged()
{
}

// @f4 0x142bee390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Ranged

// @f4 0x142bee3a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatAIFormulas_Ranged()
{
}

// @f4 0x142bee3b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Ranged
