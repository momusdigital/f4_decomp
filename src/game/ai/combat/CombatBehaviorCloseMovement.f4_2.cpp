// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/TESObjectCELL.h"

// @f4 0x1410f7450  game/ai/combat/CombatBehaviorCloseMovement.cpp:116
namespace ns_CombatBehaviorContextCloseMovement_CheckOutOfRange {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float reach;
};
class CombatState {
public:
  char trackingState[0x22];
  bool melee;
};
class CombatBehaviorController;
class TaskQueueInterface;
enum PROCESS_TYPE { PROCESS_HIGH };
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
  void ChangeProcessLevel(PROCESS_TYPE, PROCESS_TYPE);
};
class CombatRange {
public:
  float min, max;
};
class CombatTargetLocation;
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
extern float fCombatAcquireTargetRange_uValue_str, fCombatAnticipateTime_uValue_str;
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement {
public:
  CombatTrackTargetAimController* spAimController;
  CombatTargetLocation *spTargetLocation;
  bool CheckOutOfRange() const;
};
extern void CombatAIFormulas_CalcAdvanceRanges(class Actor *apActor, class Actor *apTarget,
                          class CombatRange &arRange);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(class TESObjectREFR const *apRef1,
                           class TESObjectREFR const *apRef2);
extern bool CombatTargetLocation_CheckAngle(CombatTargetLocation const *self,
                          class NiPoint3 const &arTargetLocation,
                          class NiPoint3 const &arPoint, float afAngleMult);
extern float CombatUtilities_CalculateAnticipatedMeleeDistanceSquared(class Actor *apAttacker, class Actor *apTarget,
                           float afTime);
extern bool CombatState_GetTargetLastKnownLocation(CombatState const *self,
                          class NiPoint3 &arLastKnownLocation);
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(class TESObjectREFR const *apRef,
                           class NiPoint3 const &arLocation);
// src: PC_PDB_2019 0x1410f7450
bool CombatBehaviorContextCloseMovement::CheckOutOfRange() const {
  bool outside = true;
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
  CombatState *state = CurrentController()->pCombatState;
  Actor *attacker = spattacker.actor, *target = sptarget.actor;
  CombatRange advanceRanges = {0, 0};
  CombatAIFormulas_CalcAdvanceRanges(attacker, target, advanceRanges);
  float range = state->melee ? advanceRanges.min +
                                   CurrentController()->pCombatInventory->reach
                             : fCombatAcquireTargetRange_uValue_str;
  if (spTargetLocation && !(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(attacker, target) >= range * range) &&
      CombatTargetLocation_CheckAngle(spTargetLocation, target->location, attacker->location,
                    1.0f))
    outside = false;
  else if (state->melee)
    outside = CombatUtilities_CalculateAnticipatedMeleeDistanceSquared(attacker, target, fCombatAnticipateTime_uValue_str) > range * range;
  else {
    NiPoint3 lastKnownLocation;
    if (CombatState_GetTargetLastKnownLocation(state, lastKnownLocation) &&
        CombatUtilities_CalculateDistanceSquared_NiPoint3(attacker, lastKnownLocation) < range * range)
      outside = false;
  }
  return outside;
}
}   // namespace ns_CombatBehaviorContextCloseMovement_CheckOutOfRange
