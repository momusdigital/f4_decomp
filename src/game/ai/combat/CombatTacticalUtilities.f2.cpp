// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "shared/CombatState.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "types/CombatBehaviorResource.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBlackboard.h"

// @f4 0x1409b5550  game/ai/combat/CombatTacticalUtilities.cpp:200
namespace ns_CombatSuppressiveFireRequest_ctor {
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

struct CombatController;
class Actor : public TESObjectREFR {
public:
  char actorData[0x328 - 0xe0];
  CombatController *pCombatController;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
class CombatGroup;
class CombatInventory;
class CombatArea;
struct CombatController {
  char controllerData[0x40];
  CombatGroup* pCombatGroup;
  CombatState *pCombatState;
  CombatInventory* pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea* spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
extern float Actor_GetAimHeading(Actor const *self);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern bool CombatState_GetTargetLastSuspectedLocation(CombatState const *self,
                          class NiPoint3 &arLastSuspectedLocation);
extern bool Actor_IsPointInAimCone(Actor const *self, class NiPoint3 const &arPoint,
                          float afFOV) throw();
extern float CombatUtilities_CalculateRelativeDistance(class NiPoint3 const &arLocation1,
                           class NiPoint3 const &arLocation2,
                           class NiPoint3 const &arReferenceLocation) throw();
extern bool CombatCoverActorUtilities_IsActorUsingCover(class Actor const &arActor) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Suppressors {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  Suppressors() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
};
template <class T> class CombatFlagsT {
public:
  T value;
  CombatFlagsT(T v) : value(v) {}
  bool IsSet(int bit) const {
    return ((static_cast<unsigned>(value) >> bit) & 1) != 0;
  }
};
class CombatSuppressiveFireBehavior;
extern NiPoint3 NiPoint3_ZERO;
extern float DEG_360_CombatTacticalUtilities, DEG_180_CombatTacticalUtilities, DEG_1_CombatTacticalUtilities, fCombatCoverFlankTargetAimCone_uValue_str,
    fCombatCoverFlankTargetAimAngle_uValue_str, fCombatSuppressiveFireFallbackDistance_uValue_str, fCombatSuppressiveFireAdvanceDistance_uValue_str;
extern "C" float fmodf(float, float);
class CombatSuppressiveFireRequest {
public:
  Suppressors SuppressorArray;
  Actor *pActor;
  NiPoint3 ActorLocation, ThreatLocation;
  float fActorThreatAngle;
  CombatSuppressiveFireBehavior *spBehavior;
  int eType;
  CombatFlagsT<int> Flags;
  CombatSuppressiveFireRequest(Actor &, const NiPoint3 &, const NiPoint3 &,
                               CombatFlagsT<int>);
};
// src: PC_PDB_2019 0x1409b5550
CombatSuppressiveFireRequest::CombatSuppressiveFireRequest(
    Actor &arActor, const NiPoint3 &arThreatLocation,
    const NiPoint3 &arDestination, CombatFlagsT<int> aFlags)
    : pActor(&arActor), ActorLocation(arActor.location),
      ThreatLocation(arThreatLocation), spBehavior(0), Flags(aFlags.value) {
  eType = 0;
  NiPoint3 threatVec;
  threatVec.x = ActorLocation.x - ThreatLocation.x;
  threatVec.y = ActorLocation.y - ThreatLocation.y;
  threatVec.z = ActorLocation.z - ThreatLocation.z;
  if (threatVec.x == 0 && threatVec.y == 0) {
    float angle = fmodf(Actor_GetAimHeading(pActor) - DEG_180_CombatTacticalUtilities, DEG_360_CombatTacticalUtilities);
    if (angle < 0)
      angle += DEG_360_CombatTacticalUtilities;
    fActorThreatAngle = angle;
  } else
    fActorThreatAngle = NiPoint3_GetZAngleFromVector(&threatVec);
  if ((NiPoint3_ZERO.x == arDestination.x &&
       NiPoint3_ZERO.y == arDestination.y &&
       NiPoint3_ZERO.z == arDestination.z) ||
      Flags.IsSet(30))
    return;
  NiPoint3 targetLocation;
  if (arActor.pCombatController &&
      CombatState_GetTargetLastSuspectedLocation(arActor.pCombatController->pCombatState, targetLocation)) {
    CombatController *controller = arActor.pCombatController;
    ActorRef sptarget(
        ActorSource(controller->spCachedTarget, controller->hTarget));
    if (Actor_IsPointInAimCone(sptarget.actor, ActorLocation,
                      DEG_1_CombatTacticalUtilities * fCombatCoverFlankTargetAimCone_uValue_str) &&
        !Actor_IsPointInAimCone(sptarget.actor, arDestination,
                       fCombatCoverFlankTargetAimAngle_uValue_str * DEG_1_CombatTacticalUtilities * 2.0f)) {
      eType = 2;
    } else {
      float distance =
          CombatUtilities_CalculateRelativeDistance(ActorLocation, arDestination, targetLocation);
      int selected = 0;
      if (distance > fCombatSuppressiveFireFallbackDistance_uValue_str)
        selected = 3;
      else if (distance < -fCombatSuppressiveFireAdvanceDistance_uValue_str)
        selected = 1;
      else if (!CombatCoverActorUtilities_IsActorUsingCover(arActor))
        selected = 4;
      eType = selected;
    }
  } else
    eType = CombatCoverActorUtilities_IsActorUsingCover(arActor) ? 1 : 4;
}
}   // namespace ns_CombatSuppressiveFireRequest_ctor

// @f4 0x1409b5830  game/ai/combat/CombatTacticalUtilities.cpp:232
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatSuppressiveFireRequest_CalculateSuppressorScore {
// src: PC_PDB_2019 0x1409b5830 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
class Actor;


// src: PDB 1.10.155 (the struct template, its members)
template <class TFirstType, class TSecondType>
struct BSTTuple
{
    TFirstType First;
    TSecondType Second;
};


class CombatSuppressiveFireBehavior
{
public:
    enum TYPE
    {
        NONE = 0,
        ADVANCE = 1,
        FLANK = 2,
        FALLBACK = 3,
        TAKE_COVER = 4,
        TYPE_COUNT = 5
    };
};

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <class T>
class CombatFlagsT
{
};

template <>
class CombatFlagsT<int>
{
public:
    CombatFlagsT(int aiFlags) : Flags(aiFlags) {}
    bool QFlag(int aiFlag) const { return (Flags & aiFlag) != 0; }

    int Flags;    // 0x00
};

// src: PDB 1.10.155 (class, IsAttackingFromCover, the bitfields of its second word; the size, 0x10)
class ActorState
{
public:
    bool IsAttackingFromCover() const { return nStance >= 2 && nStance <= 5 && (nGunState == 6 || nGunState == 8); }

    uint8_t unknown000[0xc];
    unsigned int bReanimating : 1;          // 0x0c bit 0
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
};

class TESBoundObject;




// src: PDB 1.10.155 (bases TESObjectREFR, MagicTarget and ActorState; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint8_t unknown138[0x358];
};

// src: PDB 1.10.155 (class, the static methods used)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const NiPoint3& arPoint);
};

// src: PDB 1.10.155 (class, the static method used)
class CombatAIFormulas
{
public:
    static float CalcTimeUntilReload(Actor* apActor);
};

float GetAngleDelta(float afAngle1, float afAngle2);

extern const float fCombatCoverSuppressiveFireSuppressorDistance_uValue_str;
extern const float fCombatSuppressiveFireThreatDistance_uValue_str;
extern const float fCombatCoverSuppressiveFireSuppressorAngle_uValue_str;
extern const float fCombatSuppressiveFireScoreDistance_uValue_str;
extern const float fCombatSuppressiveFireScoreDistanceMax_uValue_str;
extern const float fCombatSuppressiveFireScoreAngle_uValue_str;
extern const float fCombatSuppressiveFireScoreAngleMax_uValue_str;
extern const float fCombatSuppressiveFireReloadCheckTime_uValue_str;
extern const float fCombatSuppressiveFireReloadCheckCoverTime_uValue_str;
extern const float fCombatSuppressiveFireReloadImmediateScoreMult_uValue_str;
extern const float fCombatSuppressiveFireReloadScoreMult_uValue_str;
extern const float fCombatSuppressiveFireScoreSelf_uValue_str;
extern const float real_3f800000;
extern float DEG_1_CombatTacticalUtilities;

// src: PDB 1.10.155 (base CombatEventT over CombatEvent, members, CalculateSuppressorScore with its parameters; the size, 0x50)
class CombatSuppressiveFireRequest
{
public:
    float CalculateSuppressorScore(Actor* apSuppressor, const NiPoint3& arTargetLocation) const;

    uint8_t unknown000[0x18];
    Actor* pActor;                                                      // 0x18
    NiPoint3 ActorLocation;                                             // 0x20
    NiPoint3 ThreatLocation;                                            // 0x2c
    float fActorThreatAngle;                                            // 0x38
    uint8_t unknown03c[4];
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                // 0x40
    CombatSuppressiveFireBehavior::TYPE eType;                          // 0x48
    CombatFlagsT<int> Flags;                                            // 0x4c
};

float CombatSuppressiveFireRequest::CalculateSuppressorScore(Actor* apSuppressor, const NiPoint3& arTargetLocation) const
{
    float fScore = 0.0f;    // the running score, accumulated through the nested tests (the PDB lists no such local)
    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apSuppressor, ActorLocation);    // the suppressor distance squared, a call result used twice (the PDB lists no such local)
    if (fDistanceSquared < fCombatCoverSuppressiveFireSuppressorDistance_uValue_str * fCombatCoverSuppressiveFireSuppressorDistance_uValue_str)
    {
        NiPoint3 threatVector = arTargetLocation - ThreatLocation;
        if (threatVector * threatVector < fCombatSuppressiveFireThreatDistance_uValue_str * fCombatSuppressiveFireThreatDistance_uValue_str)
        {
            __declspec(align(16)) NiPoint3A threatLocationA = ThreatLocation;    // Q14: the aligned threat location, kept for the bytes (560 bytes with it, 563 bytes as a plain member operand; the PDB lists no such local)
            threatVector = apSuppressor->data.Location - threatLocationA;
            float fAngleDelta = GetAngleDelta(fActorThreatAngle, threatVector.GetZAngleFromVector());    // the angle delta, a call result used twice (the PDB lists no such local)
            if (fabsf(fAngleDelta) < DEG_1_CombatTacticalUtilities * fCombatCoverSuppressiveFireSuppressorAngle_uValue_str)
            {
                float fTimeUntilReload = apSuppressor->nGunState == 4 ? 0.0f : CombatAIFormulas::CalcTimeUntilReload(apSuppressor);    // the reload time, a call result used twice (the PDB lists no such local)
                if (fTimeUntilReload > fCombatSuppressiveFireReloadCheckCoverTime_uValue_str || !apSuppressor->IsAttackingFromCover())
                {
                    fScore = fCombatSuppressiveFireScoreDistance_uValue_str * fCombatSuppressiveFireScoreDistance_uValue_str / fDistanceSquared;
                    if (fScore >= fCombatSuppressiveFireScoreDistanceMax_uValue_str)
                        fScore = fCombatSuppressiveFireScoreDistanceMax_uValue_str;
                    float fAngleScore = fCombatSuppressiveFireScoreAngle_uValue_str * DEG_1_CombatTacticalUtilities / fabsf(fAngleDelta);    // the clamped angle factor, adjusted below (the PDB lists no such local)
                    if (fAngleScore >= fCombatSuppressiveFireScoreAngleMax_uValue_str)
                        fAngleScore = fCombatSuppressiveFireScoreAngleMax_uValue_str;
                    fScore *= fAngleScore;
                    float fReloadFactor;    // the reload factor, assigned in the branches below (the PDB lists no such local)
                    if (fTimeUntilReload < fCombatSuppressiveFireReloadCheckTime_uValue_str)
                    {
                        if (Flags.QFlag(1))
                            fReloadFactor = fCombatSuppressiveFireReloadImmediateScoreMult_uValue_str;
                        else
                            fReloadFactor = fCombatSuppressiveFireReloadScoreMult_uValue_str;
                    }
                    else
                        fReloadFactor = real_3f800000;
                    fScore *= fReloadFactor;
                    fScore *= (apSuppressor == pActor ? fCombatSuppressiveFireScoreSelf_uValue_str : real_3f800000);
                }
            }
        }
    }
    return fScore;
}
}   // namespace ns_CombatSuppressiveFireRequest_CalculateSuppressorScore
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
