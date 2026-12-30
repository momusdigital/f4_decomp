// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"
#include "types/CombatInventory.h"
#include "types/CombatState.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatTargetMap.h"

// @f4 0x1410f9cc0  game/ai/combat/CombatBehaviorCloseMovement.cpp:668
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCircle_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  void Release(T *p) { if (p) p->DecRefCount(); }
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


// The heading query occupies virtual slot 199 on the primary actor interface.
struct ActorQueries {
  void (*baseMethods[199])();
  float (*GetHeading)(const Actor *);
};
static inline float Heading(const Actor *actor) {
  return (*reinterpret_cast<const ActorQueries *const *>(actor))->GetHeading(actor);
}

class CombatBehaviorController;
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T value) : flags(value) {}
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x20];
  float fLowMovementDelta;
  char cacheState[0x178 - 0x94];
  Actor *spCachedAttacker, *spCachedTarget;
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

extern bool Actor_IsMovementAnimationDriven(Actor const *self);
extern bool Actor_IsPointInAimCone(Actor const *self, class NiPoint3 const &arPoint,
                          float afFOV);
extern float BSRandom_Float0To1();
extern float CombatAIFormulas_CalcCircleAngle(class Actor *apActor, class Actor *apTarget);
extern void BSUtilities_RotateVector_2(class NiPoint3 const &arVector, float afAngle,
                          class NiPoint3 &arRotatedVector,
                          unsigned int auiAxis);
extern float Actor_GetRadius(Actor const *self);
// Speed and direction are passed as 32-bit enum values.
extern float CombatPath_CalculateSpeed_DIRECTION(class Actor *apActor, int aeSpeed, int aeDirection);
extern float CombatTargetLocationSearch_CalculateActorSize(class Actor *apActor);
extern float CombatTargetLocationSearch_CalculateActorWidth(float afActorSize, float afDistance);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *self, bool abFailed);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *self);
class CombatBehaviorContextCloseMovement;
extern CombatBehaviorContextCloseMovement *CombatBehaviorContextChild_GetContext_CombatBehaviorContextCloseMovement(void *self);

class CombatPath : public NiRefObject {
public:
  virtual void PathSlot2();
  virtual void PathSlot3();
  virtual void PathSlot4();
  virtual void PathSlot5();
  virtual void PathSlot6();
  virtual void Start();
};
class CombatTargetLocation {
public:
  virtual ~CombatTargetLocation();
  virtual void DeleteThis();
  long refCount;
  void AddRef() { _InterlockedIncrement(&refCount); }
  void Release() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement {
public:
  CombatTrackTargetAimController* state;
  CombatTargetLocation *spTargetLocation;
  void SetLocation(CombatTargetLocation *value) {
    CombatTargetLocation *old = spTargetLocation;
    if (old != value) {
      if (value)
        value->AddRef();
      spTargetLocation = value;
      if (old)
        old->Release();
    }
  }
};
struct CombatTargetLocationAngle {
  float angle, width, start, end;
};
extern CombatTargetMap *BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern float DEG_60_CombatBehaviorCloseMovement, fCombatCircleViewConeAngle_uValue_str, DEG_1_CombatBehaviorCloseMovement, fCombatCircleMinMovementDistance_uValue_str,
    DEG_360_CombatBehaviorCloseMovement, AITimer_fTimer;
// The by-value actor handle is passed by address in a caller-owned copy.
extern CombatTargetLocation *CombatTargetMap_ReserveTarget_uint(CombatTargetMap *, unsigned,
                                           const ActorHandle &,
                                           const CombatTargetLocationAngle &,
                                           const NiPoint3 &);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float,
                                 CombatFlagsT<__int64>);
// This shared smart pointer assignment receives a path in this call.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *);
static inline float WrapAngle(float a) {
  float r = fmodf(a, DEG_360_CombatBehaviorCloseMovement);
  if (r < 0.0f)
    r += DEG_360_CombatBehaviorCloseMovement;
  return r;
}
class CombatBehaviorCircle {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1410f9cc0
void CombatBehaviorCircle::Enter() {
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetLoc = target->data.Location;
  if (!Actor_IsMovementAnimationDriven(attacker) &&
      Actor_IsPointInAimCone(attacker, targetLoc, DEG_60_CombatBehaviorCloseMovement)) {
    c = CurrentController();
    if (c->pCombatState->bTargetKnown) {
      NiPoint3 vec = spattacker.actor->data.Location - target->data.Location;
      const float squared = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
      const float reach = CurrentController()->pCombatInventory->fOptimalMinRange;
      if (squared < reach * reach)
        vec *= reach / vec.Length();
      NiPoint3 newLocation = NiPoint3::ZERO;
      bool left = BSRandom_Float0To1() <= 0.5f;
      float angle = CombatAIFormulas_CalcCircleAngle(attacker, target);
      for (unsigned attempt = 0; attempt < 2; left = !left, ++attempt) {
        BSUtilities_RotateVector_2(vec, left ? -angle : angle, newLocation, 2);
        newLocation += targetLoc;
        if (!Actor_IsPointInAimCone(target, newLocation, DEG_1_CombatBehaviorCloseMovement * fCombatCircleViewConeAngle_uValue_str))
          continue;
        float minimum = fCombatCircleMinMovementDistance_uValue_str;
        float radius = Actor_GetRadius(attacker);
        if (!(radius > minimum))
          radius = minimum;
        float speed = CombatPath_CalculateSpeed_DIRECTION(attacker, 2, left ? 2 : 3);
        if (!c->CheckStraightPath(newLocation, speed, radius,
                                  c->pCombatState->bTarget360LOS ? 9 : 1))
          continue;
        NiPoint3 newLocationOffset = newLocation - targetLoc;
        float heading =
            newLocationOffset.x == 0.0f && newLocationOffset.y == 0.0f
                ? Heading(attacker)
                : newLocationOffset.GetZAngleFromVector();
        float distance = newLocationOffset.Length();
        float width = CombatTargetLocationSearch_CalculateActorWidth(CombatTargetLocationSearch_CalculateActorSize(attacker), distance);
        CombatTargetLocationAngle arc;
        arc.angle = WrapAngle(heading);
        arc.width = width;
        arc.start = WrapAngle(arc.angle - 0.5f * width);
        arc.end = WrapAngle(arc.angle + 0.5f * width);
        CombatTargetLocation *reservation = CombatTargetMap_ReserveTarget_uint(
            BSTSingletonSDMBase_pinstanceS_CombatTargetMap, sptarget.actor->GetFormID(),
            ActorHandle(CurrentController()->hAttacker), arc, newLocationOffset);
        if (reservation) {
          reservation->AddRef();
          NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath,
                        CombatPathUtilities_CreateStraightPath(spattacker.actor, newLocation, -1.0f, 2));
          spPath.ptr->Start();
          CombatBehaviorContextChild_GetContext_CombatBehaviorContextCloseMovement(this)->SetLocation(reservation);
          CheckPathTimer.fStartTime = AITimer_fTimer;
          CheckPathTimer.fTargetTime = 0.1f;
          reservation->Release();
          break;
        }
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend(thread);
  }
}
}   // namespace ns_CombatBehaviorCircle_Enter
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")

// @f4 0x1410fa710  game/ai/combat/CombatBehaviorCloseMovement.cpp:809
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorBackoff_Enter {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<Actor *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.ptr->m_uiRefCount >> 11) != index) {
      out.Set(0);
    }
  } else
    out.reset();
  return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) {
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

class CombatInventory {
public:
  char inventoryState[0x1b4];
  float reach;
};
class CombatState {
public:
  char trackingState[0x22];
  bool melee;
};
template <class T> class CombatFlagsT;
class CombatController {
public:
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
  char controllerState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerLinks[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatRange {
public:
  float min, max;
};

class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatPath;
template <> class NiPointer<CombatPath> {
public:
  CombatPath *ptr;
};
class CombatPath {
public:
  virtual void UnresolvedSlot0();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void UnresolvedSlot4();
  virtual void UnresolvedSlot5();
  virtual void UnresolvedSlot6();
  virtual void Start();
  enum SPEED : int;
  enum DIRECTION : int;
  static float CalculateSpeed(Actor *, SPEED, DIRECTION);
};
class CombatBehaviorBackoff {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Enter();
};
extern float DEG_60_CombatBehaviorCloseMovement, fCombatBackoffMinDistanceMult_uValue_str, AITimer_fTimer;
class CombatUtilities {
public:
  static bool IsActorMovingAway(Actor *, Actor *);
};
// Both actor queries take the attacker as their first argument.
extern bool Actor_IsMovementAnimationDriven(const Actor *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
class CombatAIFormulas {
public:
  static void CalcAdvanceRanges(Actor *, Actor *, CombatRange &);
};

template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(T v) : bits(v) {}
};

class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float,
                                        CombatFlagsT<__int64>);
};
// The shared assignment takes the path member and the result of
// CreateStraightPath.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *,
                                            CombatPath *);

// src: PC_PDB_2019 0x1410fa710
void CombatBehaviorBackoff::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = CurrentController();
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetPos = target->data.Location;

  if (!CombatUtilities::IsActorMovingAway(target, attacker) &&
      !Actor_IsMovementAnimationDriven(attacker) &&
      Actor_IsPointInAimCone(attacker, targetPos, DEG_60_CombatBehaviorCloseMovement) &&
      CurrentController()->pCombatState->melee) {
    float reach = CurrentController()->pCombatInventory->reach;
    CombatRange advanceRanges = {0, 0};
    CombatAIFormulas::CalcAdvanceRanges(attacker, target, advanceRanges);
    NiPoint3 pos = attacker->data.Location;
    NiPoint3 vec = pos - targetPos;
    reach += advanceRanges.min;
    float threshold = fCombatBackoffMinDistanceMult_uValue_str * reach;
    if (vec.x * vec.x + vec.y * vec.y + vec.z * vec.z < threshold * threshold) {
      reach -= vec.UnitizeGetLength();
      NiPoint3 offset;
      NiPoint3 destination;
      offset.x = vec.x * reach;
      offset.y = vec.y * reach;
      offset.z = vec.z * reach;
      destination.x = pos.x + offset.x;
      destination.y = pos.y + offset.y;
      destination.z = pos.z + offset.z;
      float speed = CombatPath::CalculateSpeed(
          attacker, static_cast<CombatPath::SPEED>(2),
          static_cast<CombatPath::DIRECTION>(1));
      if (CurrentController()->CheckStraightPath(destination, speed, 64.f, 1)) {
        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreateStraightPath(
                                   attacker, destination, -1.f, 2));
        spPath.ptr->Start();
        CheckPathTimer.fStartTime = AITimer_fTimer;
        CheckPathTimer.fTargetTime = .1f;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorBackoff_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
