// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <math.h>
#include "shared/BGSEquipIndex.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "shared/CombatBlackboardKey.h"
#include "enums/ACTOR_LOS_LOCATION.h"

// @f4 0x141164e50  game/ai/combat/CombatBehaviorMelee.cpp:324
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextMelee_StartAttack {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {}
  explicit BSScrapArray(uint32_t auiReserve) { InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T)); }
  ~BSScrapArray() {
    if (data) {
      Clear();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
  void Clear() {
    if (const uint32_t uiCount = size) {
      T *pItem = static_cast<T *>(data);
      unsigned __int64 uiLeft = uiCount;
      do {
        pItem->~T();
        ++pItem;
      } while (--uiLeft);
    }
  }
  void Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (&static_cast<T *>(data)[uiIndex]) T(arItem);
  }
  void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
    uint32_t uiTail = size - auiIndex - auiCount;
    uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
    MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
    size -= auiCount;
  }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class BSFixedString {
public:
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &aRhs) throw();
  const char *pData;
};

class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pFirst;
  ActorValueInfo *pActionPoints;
};
class ActorValueOwner {
public:
  virtual float GetActorValueBase(const ActorValueInfo &arInfo) const throw();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long uiRefCount;
};
class BGSObjectInstance {
public:
  ~BGSObjectInstance() {
    TBO_InstanceData *pData = pInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      delete pData;
  }
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR() throw();
  char formData[0x50];
};
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentMeleeAttackWeapon() const throw();
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const throw();
};
extern bool Actor_IsPathing(const Actor *self) throw();

class BGSAttackData {
public:
  char data[0x10];
  BSFixedString event;
  char data2[0x14];
  float fStrikeAngle;
  char data3[0x14];
  float fRecoveryTime;
};
extern float AITimer_fTimer;
class CombatAttackData {
public:
  struct AttackTimer {
    void Start(float afLength) {
      fStart = AITimer_fTimer;
      fLength = afLength;
    }
    float fStart;
    float fLength;
  };
  NiPointer<BGSAttackData> pAttackData;
  float attackVector[3];
  float attackTranslation[3];
  float fAttackLength;
  float fAttackTime;
  AttackTimer Timer;
};

class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimeStamp> CombatLastAnimationDrivenAttackTimeStampKey;

struct CombatInventory {
  char data[0x1bc];
  float fReach;
};
struct CombatController {
  char data[0x50];
  CombatInventory *pInventory;
  CombatBlackboard *pBlackboard;
  CombatBlackboard &Blackboard() const { return *pBlackboard; }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2) throw();
  static bool CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget) throw();
  static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking) throw();
};
enum STAGGER_MAGNITUDE {};
class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcAttackStagger(ActorValueOwner *apAttacker, ActorValueOwner *apTarget, const BGSObjectInstance &arItem) throw();
  static float CalcAttackActionPointsDrain(ActorValueOwner *apActor, BGSAttackData *apAttackData, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
};
class CombatAIFormulas {
public:
  static float CalcAttackChance(Actor *apActor, Actor *apTarget, BGSAttackData *apAttackData) throw();
};
namespace BSRandom {
float Float(float aMin, float aMax) throw();
float Float0To1() throw();
}

namespace AnimationSystemUtils {
class UtilsClipData {
public:
  ~UtilsClipData() throw();
  char data[0x20];
};
}
class ActionInput {
public:
  struct Data {
    Data(BGSEquipIndex aIndex) : uiData(aIndex.uiIndex) {}
    unsigned int uiData;
  };
  virtual ~ActionInput() throw();
  char inputData[0x20];
};
class ActionOutput {
public:
  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  char outputData[0x20];
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  unsigned int uiFlags;
};
class CombatAnimation {
public:
  enum ANIM { ANIM_ATTACK = 0 };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
  bool Execute() throw();
  static float CalculateEventTime(const Actor &arActor, const BSFixedString &arEvent) throw();
  void SetAnimEvent(const BSFixedString &arEvent) {
    ActionData.AnimEvent = arEvent;
    if (Clips.data) {
      Clips.Clear();
      Clips.size = 0;
    }
    uiClipIndex = 0;
  }
  BGSActionData ActionData;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> Clips;
  unsigned int uiClipIndex;
};

extern const BSFixedString FixedStrings_strHitFrame;
extern float fCombatAttackAnimationDrivenDelayTime_uValue_str, fCombatAttackCheckTargetRangeDistance_uValue_str, fCombatAttackStrikeAngleMult_uValue_str;

class CombatBehaviorContextMelee {
public:
  struct PotentialAttack {
    PotentialAttack(CombatAttackData *apAttack, float afChance) : pAttack(apAttack), fChance(afChance) {}
    PotentialAttack(const PotentialAttack &arOther) : pAttack(arOther.pAttack), fChance(arOther.fChance) {}
    CombatAttackData *pAttack;
    float fChance;
  };
  const CombatAttackData *StartAttack(Actor &arAttacker, Actor &arTarget) throw();
  bool CheckLimbCrippled(const CombatAttackData &arAttackData) const throw();
  bool CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData) throw();

protected:
  void CalculateAnimationData() throw();

public:
  BSTArray<CombatAttackData> AttackDataArray;
  BSTArray<CombatAttackData> ChargeAttackDataArray;
  int eType;
  float fReach;
  float fMinAttackDistance;
  float fMaxAttackDistance;
  float fSpeedMult;
  unsigned __int64 CurrentEquipmentSet;
  BGSObjectInstance Item;
  BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x141164e50
const CombatAttackData *CombatBehaviorContextMelee::StartAttack(Actor &arAttacker, Actor &arTarget) {
  CalculateAnimationData();
  CombatAttackData *pResult = 0;
  if (fMaxAttackDistance >= 0.0f) {
    if (AITimer_fTimer - CombatBehaviorController_pCurrentThread->pController->pCombatController->Blackboard().GetValue(CombatLastAnimationDrivenAttackTimeStampKey).fTimeStamp > fCombatAttackAnimationDrivenDelayTime_uValue_str ||
        !Actor_IsPathing(&arAttacker)) {
      float fRange = fReach + fMaxAttackDistance + CombatBehaviorController_pCurrentThread->pController->pCombatController->pInventory->fReach + fCombatAttackCheckTargetRangeDistance_uValue_str;
      if (CombatUtilities::CalculateDistanceSquared(&arAttacker, &arTarget) < fRange * fRange) {
        float fTargetAttackTime = 3.402823466e+38f;
        if (CombatUtilities::CalculateAnticipatedMeleeAttackResult(&arTarget, &arAttacker) &&
            CombatFormulas::CalcAttackStagger(&arTarget, &arAttacker, arTarget.GetCurrentMeleeAttackWeapon()) > 0)
          fTargetAttackTime = CombatAnimation::CalculateEventTime(arTarget, FixedStrings_strHitFrame);
        float fTotalChance = 0.0f;
        const ActorValueInfo *pActionPoints = BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints;
        bool bHasActionPoints = arAttacker.GetActorValue(*pActionPoints) > 0.0f;
        BSScrapArray<PotentialAttack> potentialAttackArray(AttackDataArray.size);
        for (unsigned int i = 0; i < AttackDataArray.size; ++i) {
          CombatAttackData &rAttackData = AttackDataArray[i];
          if (rAttackData.fAttackTime > 0.0f && AITimer_fTimer - rAttackData.Timer.fStart >= rAttackData.Timer.fLength &&
              rAttackData.fAttackTime < fTargetAttackTime) {
            if (!bHasActionPoints &&
                CombatFormulas::CalcAttackActionPointsDrain(&arAttacker, rAttackData.pAttackData, arAttacker.GetCurrentWeapon(EquipIndex)) > 0.0f)
              continue;
            float fChance = CombatAIFormulas::CalcAttackChance(&arAttacker, &arTarget, rAttackData.pAttackData);
            if (fChance > 0.0f) {
              potentialAttackArray.Add(PotentialAttack(&rAttackData, fChance));
              fTotalChance += fChance;
            }
          }
        }
        while (!pResult && potentialAttackArray.size) {
          float fRandom = BSRandom::Float(0.0f, fTotalChance);
          unsigned int uiIndex = 0xffffffff;
          unsigned int uiCount = potentialAttackArray.size;
          for (unsigned int i = 0; i < uiCount && uiIndex == 0xffffffff; ++i) {
            fRandom -= potentialAttackArray[i].fChance;
            uiIndex = fRandom < 0.0f ? i : 0xffffffff;
          }
          float fChance = potentialAttackArray[uiIndex].fChance;
          if (BSRandom::Float0To1() <= fChance) {
            CombatAttackData *pAttack = potentialAttackArray[uiIndex].pAttack;
            if (!CheckLimbCrippled(*pAttack) &&
                (pAttack->pAttackData->fStrikeAngle != 0.0f ||
                 CombatUtilities::IsTargetWithinStrikeAngle(&arAttacker, &arTarget, pAttack->pAttackData, fCombatAttackStrikeAngleMult_uValue_str, 0, false)) &&
                CheckAttack(arAttacker, arTarget, *pAttack)) {
              CombatAnimation attackAnim(&arAttacker, CombatAnimation::ANIM_ATTACK, EquipIndex);
              attackAnim.SetAnimEvent(pAttack->pAttackData->event);
              if (attackAnim.Execute()) {
                pResult = pAttack;
                pAttack->Timer.Start(pAttack->pAttackData->fRecoveryTime);
              }
            }
          }
          fTotalChance -= potentialAttackArray[uiIndex].fChance;
          potentialAttackArray.RemoveFast(uiIndex, 1);
        }
      }
    }
  }
  return pResult;
}
}   // namespace ns_CombatBehaviorContextMelee_StartAttack
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411656b0  game/ai/combat/CombatBehaviorMelee.cpp:218
namespace ns_CombatBehaviorContextMelee_CheckAttack {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
  NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
  NiPoint3 &operator+=(const NiPoint3 &o) {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern const NiPoint3 NiPoint3_ZERO;

__declspec(align(16)) class NiMatrix3 {
public:
  float entry[3][4];
  NiPoint3 operator*(const NiPoint3 &p) const {
    return NiPoint3(p.x * entry[0][0] + p.y * entry[1][0] + p.z * entry[2][0],
                    p.x * entry[0][1] + p.y * entry[1][1] + p.z * entry[2][1],
                    p.x * entry[0][2] + p.y * entry[1][2] + p.z * entry[2][2]);
  }
};

class BGSWorldLocation {
public:
  BGSWorldLocation(const NiPoint3 &p, TESForm *s) : pos(p), pSpace(s) {}
  NiPoint3 pos;
  TESForm *pSpace;
};

class ActorState {
public:
  virtual void v0();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual float GetSpeed();
  unsigned flags;
  unsigned GetKnockState() const { return flags & 0xe000000; }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  TESForm *GetSpace() const;
  char refData[0xc8];
  NiPoint3 location;
  char refData2[0x4c];
};
class Actor : public TESObjectREFR {
public:
  ActorState state;
  float GetHeading() { return (*(float (**)(Actor *))(*(void ***)this + 199))(this); }
};

class BGSAttackData {
public:
  char data[0x28];
  unsigned flags;
  float fStrikeAngle;
};

struct CombatAttackData {
  BGSAttackData *pAttackData;
  NiPoint3 attackVector;
  NiPoint3 attackTranslation;
  float fAttackLength;
  float fAttackTime;
};

struct CombatInventory {
  char data[0x1bc];
  float fReach;
};
struct CombatController {
  char data[0x50];
  CombatInventory *pInventory;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern bool CombatController_CheckMovement_BGSWorldLocation(const CombatController *self, const BGSWorldLocation &arWorldLoc, float afRadius);
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern Actor *TESObjectREFR_pPlayerRefr;
extern float fCombatAttackStationaryAttackDistance_uValue_str, fCombatAttackMovingAttackDistance_uValue_str, fCombatChargeAttackMinDistance_uValue_str, fCombatAttackAllowedOverrunDistance_uValue_str, fCombatAttackPlayerAnticipateMult_uValue_str, fCombatAttackDirectionalStrikeAngleMult_uValue_str, fCombatAttackMovingStrikeAngleMult_uValue_str;

extern float CombatUtilities_CalculateMeleeDistanceSquared(const Actor *apAttacker, const Actor *apTarget);
extern float CombatUtilities_CalculateAnticipatedLocationAndHeading(Actor *apActor, float afTime, NiPoint3 &arLocation);
extern float CombatAIFormulas_Interpolate_2(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax);
extern bool CombatUtilities_CheckStraightPath(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance);
extern bool CombatUtilities_IsActorMovingAway(Actor *apActor, Actor *apTarget);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
extern float CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(const Actor *apAttacker, const NiPoint3 &arAttackerLocation, const Actor *apTarget, const NiPoint3 &arTargetLocation);
extern NiPoint3 CombatUtilities_GetTargetAttackOffset(TESObjectREFR *apTarget, int aeLOSLocation);
extern bool CombatUtilities_CalculateMovementLOS_2(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction);
extern bool CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLocation, const NiPoint3 &arAttackerRotation, const NiPoint3 &arTargetLocation, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking);

class CombatBehaviorContextMelee {
public:
  bool CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData);
  char arrays[0x30];
  int eType;
  float fReach;
  float fMinAttackDistance;
  float fMaxAttackDistance;
  float fSpeedMult;
};

// src: PC_PDB_2019 0x1411656b0
bool CombatBehaviorContextMelee::CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData) {
  int result = 15;
  float attackTime = fSpeedMult * arAttackData.fAttackTime;
  float attackLength = arAttackData.fAttackLength;
  if (attackLength < 0.0f)
    attackLength = arAttacker.state.GetSpeed() * attackTime;
  float weaponReach = CombatBehaviorController_pCurrentThread->pController->pCombatController->pInventory->fReach;
  float targetMove = arTarget.state.GetSpeed() * attackTime;
  bool charge = ((arAttackData.pAttackData->flags >> 3) & 1) != 0;
  bool knocked = charge && arAttacker.state.GetKnockState() == 0x2000000;
  NiPoint3 anticipatedAttackerLocation(NiPoint3_ZERO);
  NiPoint3 anticipatedAttackerRotation(NiPoint3_ZERO);
  NiPoint3 anticipatedTargetLocation(NiPoint3_ZERO);
  float maxDistance = attackLength + fReach + weaponReach + targetMove;
  if (CombatUtilities_CalculateMeleeDistanceSquared(&arAttacker, &arTarget) > maxDistance * maxDistance) {
    result = 8;
  } else {
    NiMatrix3 attackerOrientation;
    const NiPoint3 &attackerLocation = arAttacker.location;
    if (!CombatController_CheckMovement_BGSWorldLocation(
            CombatBehaviorController_pCurrentThread->pController->pCombatController,
            BGSWorldLocation(arAttacker.GetOrientation(attackerOrientation) * arAttackData.attackTranslation + attackerLocation,
                             arAttacker.GetSpace()),
            0.0f)) {
      result = 9;
    } else {
      anticipatedAttackerLocation = arAttacker.location;
      if (arAttackData.fAttackLength < 0.0f) {
        anticipatedAttackerRotation.z = CombatUtilities_CalculateAnticipatedLocationAndHeading(&arAttacker, attackTime, anticipatedAttackerLocation);
      } else {
        anticipatedAttackerRotation.z = arAttacker.GetHeading();
        if (attackLength > fCombatAttackStationaryAttackDistance_uValue_str) {
          const NiPoint3 &attackVector = arAttackData.attackVector;
          anticipatedAttackerLocation += attackerOrientation * attackVector;
          if (attackLength > fCombatAttackMovingAttackDistance_uValue_str) {
            float time = attackLength / attackTime;
            float minDistance = attackLength - fMinAttackDistance;
            if (!(minDistance > 0.0f))
              minDistance = 0.0f;
            if (knocked)
              minDistance = 0.0f;
            else if (charge)
              minDistance = fCombatChargeAttackMinDistance_uValue_str + weaponReach;
            else if (minDistance > fCombatAttackAllowedOverrunDistance_uValue_str * 2.0f)
              minDistance -= fCombatAttackAllowedOverrunDistance_uValue_str;
            else
              minDistance = CombatAIFormulas_Interpolate_2(minDistance, fCombatAttackMovingAttackDistance_uValue_str, fCombatAttackAllowedOverrunDistance_uValue_str * 2.0f, 0.0f, fCombatAttackAllowedOverrunDistance_uValue_str);
            if (!CombatUtilities_CheckStraightPath(&arAttacker, arAttacker.location, anticipatedAttackerLocation, time, minDistance)) {
              result = 10;
              goto done;
            }
          }
        }
      }
      float targetTime;
      if (charge && attackLength > 0.0f)
        targetTime = (anticipatedAttackerLocation - arAttacker.location).Length() * attackTime / attackLength;
      else
        targetTime = attackTime;
      if (&arTarget == TESObjectREFR_pPlayerRefr && !CombatUtilities_IsActorMovingAway(&arTarget, &arAttacker))
        targetTime *= fCombatAttackPlayerAnticipateMult_uValue_str;
      CombatUtilities_CalculateAnticipatedLocation(&arTarget, targetTime, anticipatedTargetLocation);
      float distanceSq = CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(&arAttacker, anticipatedAttackerLocation, &arTarget, anticipatedTargetLocation);
      bool moved = (anticipatedAttackerLocation - arAttacker.location).SqrLength() > fCombatAttackMovingAttackDistance_uValue_str * fCombatAttackMovingAttackDistance_uValue_str;
      float reach = (moved ? 0.9f : 1.0f) * fReach + weaponReach;
      if (distanceSq > reach * reach) {
        result = 11;
      } else {
        bool hasAngle = arAttackData.pAttackData->fStrikeAngle != 0.0f;
        if ((moved || hasAngle) &&
            !CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3(&arAttacker, &arTarget, anticipatedAttackerLocation, anticipatedAttackerRotation, anticipatedTargetLocation,
                           arAttackData.pAttackData, hasAngle ? fCombatAttackDirectionalStrikeAngleMult_uValue_str : fCombatAttackMovingStrikeAngleMult_uValue_str, 0, false)) {
          result = 12;
        } else {
          NiPoint3 attackerLOSLocation(anticipatedAttackerLocation + CombatUtilities_GetTargetAttackOffset(&arAttacker, ACTOR_LOS_LOCATION_TORSO));
          NiPoint3 targetLOSLocation(anticipatedTargetLocation + CombatUtilities_GetTargetAttackOffset(&arTarget, ACTOR_LOS_LOCATION_TORSO));
          if (!CombatUtilities_CalculateMovementLOS_2(arAttacker, arTarget, attackerLOSLocation, targetLOSLocation, 0, 0, 0))
            result = 13;
        }
      }
    }
  }
done:
  return result == 15;
}
}   // namespace ns_CombatBehaviorContextMelee_CheckAttack
