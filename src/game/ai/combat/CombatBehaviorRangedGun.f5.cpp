// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include <math.h>
#include <float.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSAimModel.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/HandleManager.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/ActionOutput.h"

// @f4 0x14088f050  game/ai/combat/CombatBehaviorRangedGun.cpp:235
namespace ns_CombatBehaviorContextGun_GetDesiredGunState {
// The states a gun can be in.  // src: PC_PDB_2019 GUN_STATE (enumerator names not in the facts)
enum GUN_STATE
{
    GUN_STATE_0 = 0,
    GUN_STATE_1 = 1,
    GUN_STATE_2 = 2,
    GUN_STATE_3 = 3,
    GUN_STATE_4 = 4,
    GUN_STATE_5 = 5,
    GUN_STATE_6 = 6,
    GUN_STATE_7 = 7,
    GUN_STATE_8 = 8
};


class CombatProjectileAimController;
class TBO_InstanceData;


// The table of objects that handles point at.  // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSUntypedPointerHandle<21,5>::hNull
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// Turns handles into objects.  // src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>, 0x140023870
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<T*>(spSmartPointerOut)->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return static_cast<T*>(spSmartPointerOut) != nullptr;
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cached actor pointer together with the handle to resolve when it is null.
struct CombatHandlePtrProxy
{
    Actor* pObject;            // 0x0
    ActorHandle hObject;       // 0x8

    CombatHandlePtrProxy(const NiPointer<Actor>& aspObject, ActorHandle ahObject)
        : pObject(aspObject)
    {
        hObject.iBits = (aspObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }
};

// Holds the resolved reference for the scope of the local.
struct CombatHandlePtr
{
    NiPointer<Actor> spObject;   // 0x0
    Actor* pObject;              // 0x8

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
    {
        if (arProxy.hObject.iBits != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
};

// The combat behaviour thread running on this thread; only two links of it are read here, by offset.
class CombatBehaviorThread;
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 CombatBehaviorContextGun (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    GUN_STATE GetDesiredGunState() const;

    AITimer TargetUpdateTimer;                                          // 0x00
    AITimer GunStateUpdateTimer;                                        // 0x08
    NiPointer<CombatProjectileAimController> spAimController;           // 0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController; // 0x18
    CombatProjectileAimController* pCurrentAimController;               // 0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                           // 0x28
    BGSEquipIndex EquipIndex;                                           // 0x38
};

// GetAngleDelta
float GetAngleDelta_BGSProcedureActivate(float afAngle1, float afAngle2);
// Actor::GetLookAtHeading
float Actor_GetLookAtHeading(Actor* apActor);
// Actor::GetAimHeading
float Actor_GetAimHeading(Actor* apActor);
// Actor::GetActualAimHeading
float Actor_GetActualAimHeading(Actor* apActor);
// Actor::GetAimModel
BGSAimModel* Actor_GetAimModel(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatUtilities::CalculateDistanceSquared
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(Actor* apActorA, Actor* apActorB);
// CombatPathUtilities::GetDesiredSpeed
int CombatPathUtilities_GetDesiredSpeed(Actor* apActor);

// Combat settings (float values) and constants.
extern float fCombatRangedGunReadyHeadingAngleMin_uValue_str;        // heading limit in degrees, gun states 1-3
extern float fCombatRangedGunReadyHeadingAngleMax_uValue_str;        // heading limit in degrees, other gun states
extern float fCombatRangedGunSightedLastSeenTime_uValue_str;        // longest time since the target was last seen
extern float fCombatRangedGunSightedDistanceMin_uValue_str;        // distance limit, gun states 6 and 8
extern float fCombatRangedGunSightedDistanceMax_uValue_str;        // distance limit, other gun states
extern const float DEG_1_CombatBehaviorRangedGun;  // DEG_1, one degree in radians
extern float AITimer_fTimer;        // the AI timer's current time

// src: PC_PDB_2019 0x14088f050
GUN_STATE CombatBehaviorContextGun::GetDesiredGunState() const
{
    GUN_STATE eState = GUN_STATE_3;

    const char* pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
        reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
    CombatHandlePtr spattacker(CombatHandlePtrProxy(
        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x178),     // cached attacker
        *reinterpret_cast<const ActorHandle*>(pController + 0x68)));         // attacker handle

    Actor* pAttacker = spattacker.pObject;
    float fLookAtHeading = Actor_GetLookAtHeading(pAttacker);
    if (fLookAtHeading < FLT_MAX)
    {
        float fAngle;
        if (pAttacker->nGunState - 1 <= 2)
        {
            float fAimAngle = fabsf(GetAngleDelta_BGSProcedureActivate(Actor_GetAimHeading(pAttacker), fLookAtHeading));
            float fActualAimAngle = fabsf(GetAngleDelta_BGSProcedureActivate(Actor_GetActualAimHeading(pAttacker), fLookAtHeading));
            fAngle = fActualAimAngle + (fabsf(fLookAtHeading) - fabsf(fLookAtHeading)) < fAimAngle ? fActualAimAngle : fAimAngle;
        }
        else
        {
            fAngle = fabsf(GetAngleDelta_BGSProcedureActivate(Actor_GetAimHeading(pAttacker), fLookAtHeading));
        }

        float fMaxAngle = (pAttacker->nGunState - 1 <= 2 ? fCombatRangedGunReadyHeadingAngleMin_uValue_str : fCombatRangedGunReadyHeadingAngleMax_uValue_str) * DEG_1_CombatBehaviorRangedGun;
        if (!(fAngle > fMaxAngle))
        {
            eState = GUN_STATE_5;
            pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
            const char* pCombatState = *reinterpret_cast<char* const*>(pController + 0x48);
            AITimeStamp kTargetLastSeen = *reinterpret_cast<const AITimeStamp*>(pCombatState + 0x48);
            if (AITimer_fTimer - kTargetLastSeen.fTimeStamp < fCombatRangedGunSightedLastSeenTime_uValue_str)
            {
                const BGSAimModel* pAimModel = Actor_GetAimModel(pAttacker, EquipIndex);
                if (pAimModel != nullptr
                    && !(1.0f > *reinterpret_cast<const float*>(reinterpret_cast<const char*>(pAimModel) + 0x28)))
                {
                    pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                        reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
                    CombatHandlePtr sptarget(CombatHandlePtrProxy(
                        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x180),   // cached target
                        *reinterpret_cast<const ActorHandle*>(pController + 0x6c)));       // target handle

                    const bool bSighted = pAttacker->nGunState == 6 || pAttacker->nGunState == 8;
                    float fDistance = bSighted ? fCombatRangedGunSightedDistanceMin_uValue_str : fCombatRangedGunSightedDistanceMax_uValue_str;
                    if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR(pAttacker, sptarget.pObject) > fDistance * fDistance)
                        eState = CombatPathUtilities_GetDesiredSpeed(pAttacker) < 4 ? GUN_STATE_6 : GUN_STATE_5;
                }
            }
        }
    }

    return eState;
}
}   // namespace ns_CombatBehaviorContextGun_GetDesiredGunState

// @f4 0x140892070  game/ai/combat/CombatBehaviorRangedGun.cpp:945
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorGunReloadBehindCover_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

template <class T> class CombatFlagsT;
class CombatController {
public:
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
  bool CheckLocation(const NiPoint3 &, float, CombatFlagsT<int>) const;
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x10];
  CombatBlackboard *pCombatBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  void Ascend();
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern const float CombatPath_DEFAULT_RADIUS, real_bf800000;
extern float DEG_180_CombatBehaviorRangedGun, fCombatRangedGunReloadBehindCoverShuffleChance_uValue_str;

template <class T> class CombatFlagsT {
public:
  T value;
  CombatFlagsT(const T &v) : value(v) {}
};

class CombatPath : public NiRefObject {
public:
  enum SPEED { ShuffleSpeed = 3 };
  enum DIRECTION { PositiveSide = 2, NegativeSide = 3 };
  static float CalculateSpeed(Actor *, SPEED, DIRECTION);
  virtual unsigned GetClassType() const;
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  unsigned state, status;
  bool Active() const { return status >= 1 && status <= 4; }
};
class CombatBehaviorGunReload {
protected:
  void *currentAnimation;
};
class CombatBehaviorGunReloadBehindCover : public CombatBehaviorGunReload {
public:
  NiPointer<CombatPath> spPath;
  NiPoint3 StartLocation;
  void Update();
};

class ActionInput {
public:
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float f) : fData(f) {}
  };
  virtual ~ActionInput();
  NiPointer<TESObjectREFR> spRef, spTargetRef;
  class BGSAction *pAction;
  enum ACTIONPRIORITY {};
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  unsigned uiFlags;
};
namespace AnimationSystemUtils {
struct UtilsClipData {
  void *clip;
  void *bound;
  float timing[4];
  ~UtilsClipData();
};
} // namespace AnimationSystemUtils
struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
  __forceinline ~ClipArray() {
    if (data) {
      AnimationSystemUtils::UtilsClipData *p = (AnimationSystemUtils::UtilsClipData *)data;
      if (size) {
        size_t n = size;
        do {
          p->~UtilsClipData();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};

class CombatAnimation {
public:
  enum ANIM { CoverAction = 26, Shuffle = 29 };
  BGSActionData ActionData;
  ClipArray ClipData;
  unsigned eState;
  static bool Execute(Actor *, ANIM, ActionInput::Data);
  float GetLength();
};
class CombatMovementAnimation : public CombatAnimation {
public:
  NiPoint3 MovementVector, EndLocation;
  float fMovementDirection, fMovementDistance;
  CombatMovementAnimation(Actor *, ANIM, const NiPoint3 &);
  bool FindAnimation(float, float, float, float);
  bool Execute();
};

namespace BSRandom {
float Float0To1();
}

struct CombatPathUtilities {
  static CombatPath *CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
// The folded assignment receives the address of spPath and a path returned by the factory.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *);

static inline bool roll(float probability) { return BSRandom::Float0To1() <= probability; }
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
struct CombatBehaviorAccessors {
  static void Fail();
};
struct CombatAnimatedPath {
  static unsigned GetClassType();
};

// src: PC_PDB_2019 0x140892070
void CombatBehaviorGunReloadBehindCover::Update() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker.ptr, ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->Active())
      return;
    if (NiPoint3_INFINITY_POINT3 == StartLocation)
      CombatBehaviorController_pCurrentThread->Ascend();
    else if (spPath.ptr->status == 6 ||
             (spPath.ptr->GetClassType() == CombatAnimatedPath::GetClassType() &&
              !CombatAnimation::Execute(attacker, CombatAnimation::CoverAction, 0.0f)))
      CombatBehaviorAccessors::Fail();
    spPath = 0;
  } else if (attacker->nGunState != 4) {
    controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    Actor *target =
        ActorRef(ActorSource(controller->spCachedTarget.ptr, ActorHandle(controller->hTarget))).actor;
    __m128 diff = _mm_sub_ps(attacker->data.Location, target->data.Location);
    NiPoint3 delta(diff.m128_f32[0], diff.m128_f32[1], diff.m128_f32[2]);
    NiPoint3 movement = StartLocation - attacker->data.Location;
    NiPoint3 lateral = delta.Cross(NiPoint3::UNIT_Z);
    float side = movement.x * lateral.x + movement.y * lateral.y + movement.z * lateral.z;
    float speed =
        CombatPath::CalculateSpeed(attacker, CombatPath::ShuffleSpeed,
                                   side > 0.0f ? CombatPath::PositiveSide : CombatPath::NegativeSide);
    if (CombatBehaviorController_pCurrentThread->pController->pCombatController->CheckStraightPath(StartLocation, speed, real_bf800000,
                                                                         5)) {
      const NiPoint3 &start = StartLocation;
      NiPoint3 displacement;
      displacement.z = start.z - attacker->data.Location.z;
      displacement.y = start.y - attacker->data.Location.y;
      displacement.x = start.x - attacker->data.Location.x;
      NiPoint3A offset(displacement);
      CombatMovementAnimation shuffleAnim(attacker, CombatAnimation::Shuffle, offset);
      if (roll(fCombatRangedGunReloadBehindCoverShuffleChance_uValue_str) &&
          shuffleAnim.FindAnimation(0, shuffleAnim.fMovementDistance, 0, DEG_180_CombatBehaviorRangedGun)) {
        controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        if (controller->CheckLocation(shuffleAnim.EndLocation, shuffleAnim.GetLength(), 11))
          NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, shuffleAnim.Execute() ? CombatPathUtilities::CreateAnimatedPath(
                                                             attacker, shuffleAnim.EndLocation, 0)
                                                       : 0);
      }
      if (!spPath.ptr) {
        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath,
                      CombatPathUtilities::CreateStraightPath(attacker, StartLocation, CombatPath_DEFAULT_RADIUS, 3));
        spPath.ptr->Start();
      }
      StartLocation = NiPoint3_INFINITY_POINT3;
    } else
      CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_Update
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
