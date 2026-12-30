// Functions of game/ai/combat/CombatAIFormulas_Misc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include "shared/CombatBlackboardKey.h"

// @f4 0x14123eb60  game/ai/combat/CombatAIFormulas_Misc.cpp:83
extern float fCombatDetectionRangeOffset_uValue_str;
extern float fCombatDetectionRangeMax_uValue_str;

float Actor_CalculateDetectionRange(float minimum, float maximum, float weight);

float CombatAIFormulas_CalcDetectionRange(float minimum, float maximum)
{
    float zero = 0.0f;
    float value = Actor_CalculateDetectionRange(minimum, maximum, zero) - fCombatDetectionRangeOffset_uValue_str;
    if (value > fCombatDetectionRangeMax_uValue_str)
        return fCombatDetectionRangeMax_uValue_str;
    else if (value < zero)
        return zero;
    else
        return value;
}

// @f4 0x14123ed60  game/ai/combat/CombatAIFormulas_Misc.cpp:128
namespace ns_CombatAIFormulas_CalcEffectiveDistance {

class IMovementState
{
public:
    virtual ~IMovementState();

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
};

enum FLY_STATE
{
    FLY_STATE_NONE = 0,     // guess (Skyrim value names)
    FLY_STATE_PERCHED = 5   // guess
};

class ActorState : public IMovementState
{
public:
    virtual void UnknownVirtualF8();   // placeholder, unused here
    // Pure here; Actor's version tests fly state 3 (meaning of the slot unknown).
    virtual bool UnknownVirtual100() const = 0;

    // Bits 14-16 hold the fly state (see Actor::SetFlyState).
    FLY_STATE GetFlyState() const { return (FLY_STATE)((uiFlags01 >> 14) & 7); }
    // Name is a guess: flying and the slot-0x100 test is false.
    bool IsFlyingNotHovering() const { return IsFlying() && !UnknownVirtual100(); }
    bool IsFlying() const
    {
        FLY_STATE eState = GetFlyState();
        return eState != FLY_STATE_NONE && eState != FLY_STATE_PERCHED;
    }

    uint32_t uiFlags01;  // guess
    uint32_t uiFlags02;  // guess
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apOther);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class CombatAIFormulas
{
public:
    static void CalcEffectiveDistance(Actor* apActor, Actor* apTarget, float& arfEffectiveDistanceMin, float& arfEffectiveDistanceMax);
};

extern SettingT<GameSettingCollection> fCombatFlightEffectiveDistance;
extern SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime;

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x14123ed60
void CombatAIFormulas::CalcEffectiveDistance(Actor* apActor, Actor* apTarget, float& arfEffectiveDistanceMin, float& arfEffectiveDistanceMax)
{
    arfEffectiveDistanceMin = 0.0f;
    arfEffectiveDistanceMax = 0.0f;

    if (apActor->IsFlyingNotHovering())
    {
        arfEffectiveDistanceMin = fCombatFlightEffectiveDistance.uValue.f;
        arfEffectiveDistanceMax = fCombatFlightEffectiveDistance.uValue.f;
    }
    else if (apTarget)
    {
        NiPoint3 actorAnticpatedLocation;
        NiPoint3 targetAnticipatedLocation;
        CombatUtilities::CalculateAnticipatedLocation(apActor, fCombatEffectiveDistanceAnticipateTime.uValue.f, actorAnticpatedLocation);
        CombatUtilities::CalculateAnticipatedLocation(apTarget, fCombatEffectiveDistanceAnticipateTime.uValue.f, targetAnticipatedLocation);

        float fCurrentDistSq = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
        float fToTargetFutureSq = CombatUtilities::CalculateDistanceSquared(apActor, targetAnticipatedLocation);
        float fDX = actorAnticpatedLocation.x - targetAnticipatedLocation.x;
        float fDY = actorAnticpatedLocation.y - targetAnticipatedLocation.y;
        float fDZ = actorAnticpatedLocation.z - targetAnticipatedLocation.z;
        float fBothFutureSq = fDX * fDX + fDY * fDY + fDZ * fDZ;

        float fMinSq = Min(fCurrentDistSq, Min(fToTargetFutureSq, fBothFutureSq));
        float fMaxSq = Max(fCurrentDistSq, Max(fToTargetFutureSq, fBothFutureSq));

        arfEffectiveDistanceMin = sqrtf(fMinSq);
        arfEffectiveDistanceMax = sqrtf(fMaxSq);
    }
}
}   // namespace ns_CombatAIFormulas_CalcEffectiveDistance

// @f4 0x14123eee0  game/ai/combat/CombatAIFormulas_Misc.cpp:175
namespace ns_CombatAIFormulas_CalcAcquireObjectRanges {
extern float AITimer_fTimer;

class AITimeStamp {
public:
  float fTime;
  float GetAge() const { return AITimer_fTimer - fTime; }
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const;
};
class Actor;
class CombatState {
public:
  float GetUnreachableTargetDistance(Actor *apTarget) const;
};
class CombatInventory {
public:
  char inventoryState[0x1b4];
  float fMaximumRange;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard *pCombatBlackboard;
  bool IsTargetUnreachable() const { return pCombatState->GetUnreachableTargetDistance(0) > 0.0f; }
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x328];
  CombatController *pCombatController;
};

class CombatRange {
public:
  float fMin;
  float fMax;
  void Set(float afMin, float afMax) {
    fMin = afMin;
    fMax = afMax;
  }
};

extern const CombatRange CombatRange_ZERO;
extern const CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;
extern float CombatUtilities_CalculatePrimaryAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);

class CombatUtilities {
public:
  static bool IsActorUsingUnarmed(Actor *apActor);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};

extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance;
extern SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax;
extern SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime;
extern SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset;

class CombatAIFormulas {
public:
  static void CalcAcquireObjectRanges(Actor *apActor, Actor *apTarget, CombatRange &arAcquireRange);
};

static inline bool IsUsingRangedWeapon(Actor *apActor) {
  float fRangedDistance = fCombatRangedDistance.uValue.f;
  return CombatUtilities_CalculatePrimaryAttackRange(apActor, 0) > fRangedDistance;
}
static inline bool IsRecentlyDisarmed(const Actor *apActor) {
  bool bDisarmed = false;
  if (apActor->pCombatController)
    bDisarmed = apActor->pCombatController->pCombatBlackboard->GetValue(CombatDisarmedTimeStampKey).GetAge() < fCombatAcquireObjectDisarmedTime.uValue.f;
  return bDisarmed;
}
static inline bool IsTargetUnreachable(const Actor *apActor) {
  bool bUnreachable = false;
  if (apActor->pCombatController)
    bUnreachable = apActor->pCombatController->IsTargetUnreachable();
  return bUnreachable;
}

// src: PC_PDB_2019 0x14123eee0
void CombatAIFormulas::CalcAcquireObjectRanges(Actor *apActor, Actor *apTarget, CombatRange &arAcquireRange) {
  arAcquireRange = CombatRange_ZERO;
  if (IsRecentlyDisarmed(apActor)) {
    arAcquireRange.Set(fCombatAcquireObjectDisarmedDistanceMin.uValue.f, fCombatAcquireObjectDisarmedDistanceMax.uValue.f);
  } else if (IsTargetUnreachable(apActor) || IsUsingRangedWeapon(apActor)) {
    arAcquireRange.Set(fCombatAcquireObjectRangedDistanceMin.uValue.f, fCombatAcquireObjectRangedDistanceMax.uValue.f);
  } else {
    bool bUnarmed = CombatUtilities::IsActorUsingUnarmed(apActor);
    arAcquireRange.Set(bUnarmed ? fCombatAcquireObjectUnarmedDistanceMin.uValue.f : fCombatAcquireObjectCloseDistanceMin.uValue.f,
                       bUnarmed ? fCombatAcquireObjectUnarmedDistanceMax.uValue.f : fCombatAcquireObjectCloseDistanceMax.uValue.f);
  }
  float fWeaponRange = 0.0f;
  if (apActor->pCombatController)
    fWeaponRange = apActor->pCombatController->pCombatInventory->fMaximumRange;
  fWeaponRange += fCombatAcquireObjectOptimalRangeOffset.uValue.f;
  float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
  if (fDistanceSquared > arAcquireRange.fMax * arAcquireRange.fMax && fDistanceSquared > fWeaponRange * fWeaponRange) {
    float fDistance = sqrtf(fDistanceSquared) - fWeaponRange;
    float fMaximum = fCombatAcquireObjectMaximumDistance.uValue.f;
    fDistance = fDistance < fMaximum ? fDistance : fMaximum;
    arAcquireRange.fMax = arAcquireRange.fMax > fDistance ? arAcquireRange.fMax : fDistance;
  }
}
}   // namespace ns_CombatAIFormulas_CalcAcquireObjectRanges
