// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatInventory.h"
#include "types/CombatState.h"
#include "types/CombatGroup.h"
#include "types/CombatBehavior.h"
#include "enums/COMBAT_STANCE.h"

// @f4 0x14118b5a0  game/ai/combat/CombatBehaviorRangedMovement.cpp:230
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorStrafe_Enter {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// No unwind frame surrounds the actor references or the movement animation.
// The calls in their lifetimes use nonthrowing declarations.
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned uiState;
  BSHandleRefObject *pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) throw() {
  if (aHandle.iBits) {
    unsigned uiIndex = aHandle.iBits & 0x1fffff;
    unsigned uiAge = aHandle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiAge ||
        (spSmartPointerOut->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h) : direct(a), handle() {
    handle.iBits = (a ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  __forceinline ActorRef(const ActorSource &source) throw() {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};


class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  char handles[0x18];
  ActorHandle hAttacker, hTarget;
  unsigned stanceState, eStance;
  char stanceData[0x100];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
};

struct BehaviorFrame {
  void *node;
  unsigned stackOffset, state;
};

struct BehaviorFrames {
  char *buffer;
  unsigned capacity, size;
  unsigned frameCapacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
  BehaviorFrame *entries() { return frameCapacity >> 31 ? local : heap; }
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};

struct CombatBehaviorThread {
  char state[0x128];
  struct Cursor {
    BehaviorFrames *frames;
    unsigned index, depth;
  } current;
  Cursor getCurrent() const { return current; }
  char data[0x20];
  CombatBehaviorController *pController;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern const float CombatPath_DEFAULT_RADIUS;
extern unsigned StrafeRestrictionTimer_uiOffset;
extern float AITimer_fTimer, DEG_60_CombatBehaviorRangedMovement, fCombatStrafeMaxAngle_uValue_str, DEG_1_CombatBehaviorRangedMovement, fCombatStrafeOffsetMult_uValue_str,
    fCombatStrafeDistanceMin_uValue_str, fCombatStrafeCrouchChance_uValue_str, fCombatStrafeCrouchDistanceMax_uValue_str, fCombatStrafeShuffleChance_uValue_str, fCombatStrafeShuffleDistanceMult_uValue_str, fCombatStrafeShuffleDistanceOffset_uValue_str,
    DEG_180_CombatBehaviorRangedMovement;
static inline bool elapsed(const AITimer &t) {
  return AITimer_fTimer - t.fStartTime >= t.fTargetTime;
}
static __forceinline AITimer &timer(CombatBehaviorThread *t) {
  CombatBehaviorThread::Cursor cursor = t->getCurrent();
  BehaviorFrames *f = cursor.frames;
  return *reinterpret_cast<AITimer *>(f->buffer + f->entries()[cursor.index].stackOffset +
                                      StrafeRestrictionTimer_uiOffset);
}
struct CombatRange {
  float min, max;
  float clamp(float value) const { return value > max ? max : (value < min ? min : value); }
};
template <class T> struct CombatFlagsT {
  T value;
  CombatFlagsT(T v) : value(v) {}
};

struct CombatPath;
struct PathTable {
  void *base[7];
  void (*start)(CombatPath *);
};

struct CombatPath {
  PathTable *vt;
  void IncRefCount();
  void DecRefCount();
  __forceinline void start() throw() { vt->start(this); }
};

struct CombatBehaviorStrafe {
  NiPointer<CombatPath> spPath;
  void Enter() throw();
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern void ActionInput_dtor(void *) throw();
extern void *BGSActionData_vftable[];
namespace AnimationSystemUtils {
struct UtilsClipData {
  void *clip;
  void *bound;
  float timing[4];
  ~UtilsClipData() throw();
};
} // namespace AnimationSystemUtils
struct BGSActionData {
  void **vt;
  char action[0x20];
  BSFixedString event;
  BSFixedString targetEvent;
  char flags[0x28];
  __forceinline ~BGSActionData() throw() {
    vt = BGSActionData_vftable;
    BSFixedString_dtor(&targetEvent);
    BSFixedString_dtor(&event);
    ActionInput_dtor(this);
  }
};

struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
  __forceinline ~ClipArray() throw() {
    if (data) {
      AnimationSystemUtils::UtilsClipData *p =
          static_cast<AnimationSystemUtils::UtilsClipData *>(data);
      if (size) {
        size_t remaining = size;
        do {
          p->~UtilsClipData();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatAnimation {
  BGSActionData ActionData;
  ClipArray ClipData;
};

struct CombatMovementAnimation : CombatAnimation {
  __forceinline ~CombatMovementAnimation() throw() {}
  unsigned eState;
  unsigned stateAlign;
  NiPoint3 MovementVector, EndLocation;
  float fMovementDirection, fMovementDistance;
};

extern bool Actor_IsMovementAnimationDriven(const Actor *) throw();
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float) throw();
extern float CombatAIFormulas_CalcStrafeDistance(Actor *) throw();
extern void CombatAIFormulas_CalcActiveOptimalRanges(Actor *, const NiPoint3 &, CombatRange &) throw();
extern float BSRandom_Float(float, float) throw();
extern void BSUtilities_RotateVector_2(const NiPoint3 &, float, NiPoint3 &, unsigned) throw();
extern bool CombatController_ChooseBestMovementDirection(const CombatController *, const NiPoint3 &, const NiPoint3 &,
                          float) throw();
extern float Actor_GetRadius(const Actor *) throw();
// The speed and direction enums occupy two 32-bit arguments.
extern float CombatPath_CalculateSpeed_DIRECTION(Actor *, int speed, int direction) throw();
extern bool CombatController_CheckStraightPath(const CombatController *, NiPoint3 &, float, float,
                          CombatFlagsT<int>) throw();
extern float BSRandom_Float0To1() throw();
extern bool CombatController_CheckAim(const CombatController *, const NiPoint3 &) throw();
// The stance call explicitly passes 2 as its second argument.
extern void CombatController_ChangeStance(CombatController *, int) throw();
extern bool Actor_IsStartingAction(Actor *) throw();
extern unsigned char Actor_GetMobilityCrippled(const Actor *) throw();
// Animation construction takes the local object, the actor, action 29 and a relative position.
extern void CombatMovementAnimation_ctor(CombatMovementAnimation *, Actor *, unsigned, const NiPoint3 &) throw();
extern bool CombatMovementAnimation_FindAnimation(CombatMovementAnimation *, float, float, float, float) throw();
extern float CombatAnimation_GetLength(CombatAnimation *) throw();
extern bool CombatController_CheckLocation(const CombatController *, const NiPoint3 &, float,
                          CombatFlagsT<int>) throw();
extern bool CombatMovementAnimation_Execute(CombatMovementAnimation *) throw();
extern CombatPath *CombatPathUtilities_CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>) throw();
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>) throw();
// Both calls assign the returned path to spPath through the folded pointer assignment.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *) throw();
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool) throw();
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *) throw();
static inline bool roll(float probability) { return BSRandom_Float0To1() <= probability; }
static inline float smaller(float a, float b) { return a < b ? a : b; }
static inline float square(const NiPoint3 &p) { return p.Dot(p); }

// src: PC_PDB_2019 0x14118b5a0
void CombatBehaviorStrafe::Enter() throw() {
  CombatController *active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(active->spCachedAttacker, active->hAttacker));
  active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(ActorSource(active->spCachedTarget, active->hTarget));

  Actor *actor = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &goal = target->data.Location;
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  if (elapsed(timer(CombatBehaviorController_pCurrentThread)) && !Actor_IsMovementAnimationDriven(actor) &&
      Actor_IsPointInAimCone(actor, goal, DEG_60_CombatBehaviorRangedMovement)) {
    CombatState *state = controller->pCombatState;
    if (!state->bTargetLost) {
      NiPoint3 targetVec;
      targetVec = actor->data.Location - goal;
      NiPoint3 displacement;
      displacement = -targetVec;
      float distance = targetVec.UnitizeGetLength();
      bool lineOfSight = state->bTarget360LOS;
      float arc = CombatAIFormulas_CalcStrafeDistance(actor) / distance;
      float angle = smaller(arc, DEG_1_CombatBehaviorRangedMovement * fCombatStrafeMaxAngle_uValue_str);
      float spread = angle * distance * fCombatStrafeOffsetMult_uValue_str;

      CombatRange optimalRange = {0, 0};
      CombatAIFormulas_CalcActiveOptimalRanges(actor, goal, optimalRange);
      float nearRange = distance;
      if (distance >= optimalRange.min)
        nearRange = optimalRange.clamp(distance - spread);
      float farRange =
          distance <= optimalRange.max ? optimalRange.clamp(distance + spread) : distance;
      NiPoint3 movementVectorArray[2];
      BSUtilities_RotateVector_2(targetVec * BSRandom_Float(nearRange, farRange), angle, movementVectorArray[0],
                    2);
      BSUtilities_RotateVector_2(targetVec * BSRandom_Float(nearRange, farRange), -angle, movementVectorArray[1],
                    2);
      bool direction = CombatController_ChooseBestMovementDirection(controller, movementVectorArray[1] + displacement,
                                     movementVectorArray[0] + displacement, 0.5f);

      for (unsigned n = 0; n < 2; direction = !direction, ++n) {
        if (spPath)
          break;
        NiPoint3 newLocation = goal + movementVectorArray[direction];
        float maxRadius = fCombatStrafeDistanceMin_uValue_str;
        float radius = smaller(Actor_GetRadius(actor) * 2.0f, maxRadius);
        float speed = CombatPath_CalculateSpeed_DIRECTION(actor, 2, direction ? 2 : 3);
        int flags = lineOfSight ? 0x2b : 0x23;
        if (!CombatController_CheckStraightPath(controller, newLocation, speed, radius, flags))
          continue;
        if (controller->eStance == 2 && roll(fCombatStrafeCrouchChance_uValue_str) &&
            square(actor->data.Location - newLocation) < fCombatStrafeCrouchDistanceMax_uValue_str * fCombatStrafeCrouchDistanceMax_uValue_str &&
            (!lineOfSight || CombatController_CheckAim(controller, newLocation)))
          CombatController_ChangeStance(controller, COMBAT_STANCE_CROUCH);
        if (roll(fCombatStrafeShuffleChance_uValue_str) && !Actor_IsStartingAction(actor) && !Actor_GetMobilityCrippled(actor)) {
          CombatMovementAnimation shuffleAnim;
          CombatMovementAnimation_ctor(&shuffleAnim, actor, 29, newLocation - actor->data.Location);
          float movementDistance = shuffleAnim.fMovementDistance;
          float factor = fCombatStrafeShuffleDistanceMult_uValue_str;
          float minimum = factor * movementDistance < movementDistance - fCombatStrafeShuffleDistanceOffset_uValue_str
                              ? factor * movementDistance
                              : movementDistance - fCombatStrafeShuffleDistanceOffset_uValue_str;
          if (!(minimum > 0))
            minimum = 0;
          if (CombatMovementAnimation_FindAnimation(&shuffleAnim, minimum, movementDistance, 0, DEG_180_CombatBehaviorRangedMovement) &&
              CombatController_CheckLocation(controller, shuffleAnim.EndLocation, CombatAnimation_GetLength(&shuffleAnim),
                            flags))
            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatMovementAnimation_Execute(&shuffleAnim)
                                       ? CombatPathUtilities_CreateAnimatedPath(actor, shuffleAnim.EndLocation, 0)
                                       : 0);
        }
        if (!spPath) {
          NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreateStraightPath(actor, newLocation, CombatPath_DEFAULT_RADIUS, 2));
          spPath->start();
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend(thread);
  }
}
}   // namespace ns_CombatBehaviorStrafe_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14118c350  game/ai/combat/CombatBehaviorRangedMovement.cpp:400
namespace ns_CombatBehaviorCrouch_Exit {
extern float fCombatCrouchDelayTime_uValue_str;
extern float AITimer_fTimer;
extern unsigned CrouchRestrictionTimer_uiOffset;

extern void CombatController_ClearStance(void* controller);

// src: PDB 1.10.155 (CombatBehaviorCrouch::CrouchTimer, AITimer)
struct CombatBehaviorCrouch
{
    float fTimer;
    float fTargetTime;
    void Exit();
};

// src: PDB 1.10.155
struct CombatControllerSlot
{
    char pad0[0x68];
    void* controller;
};

// src: PDB 1.10.155
struct CrouchTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CrouchTimerEntry* external;
    CrouchTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x24];
    CombatControllerSlot* controllerSlot;
};

// The per-thread combat state pointer.
extern __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

void CombatBehaviorCrouch::Exit() // src: PDB 1.10.155 (CombatBehaviorCrouch::Exit)
{
    if (fTargetTime > -FLT_MAX)
    {
        CombatController_ClearStance(CombatBehaviorController_pCurrentThread->controllerSlot->controller);

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = fCombatCrouchDelayTime_uValue_str;

        CombatTimerArray* timers = CombatBehaviorController_pCurrentThread->timerArray;
        CrouchTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[CombatBehaviorController_pCurrentThread->timerIndex].offset;
        unsigned char* destination = (unsigned char*)timers->base + CrouchRestrictionTimer_uiOffset + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }
}
}   // namespace ns_CombatBehaviorCrouch_Exit

// @f4 0x14118c450  game/ai/combat/CombatBehaviorRangedMovement.cpp:447
namespace ns_CombatBehaviorCheckRangedTarget_Update {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &, NiPointer<Actor> &);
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
  void Resolve(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatState {
  char detectionState[0x27];
  bool bTarget360LOS;
  char lastLocations[0x20];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
};

struct CombatAimController {
  char aimState[0x34];
  unsigned Flags;
  bool CheckFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  void *pCombatInventory, *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char inventoryAndStance[0x40];
  CombatAimController *pActiveAimController;
  char behaviorStateAfterAim[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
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
class CombatBehaviorContextRangedMovement;
extern CombatBehaviorContextRangedMovement *CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(void *);
extern bool CombatBehaviorContextRangedMovement_CheckOutOfRange(CombatBehaviorContextRangedMovement *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR *, const TESObjectREFR *);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern float AITimer_fTimer, fCombatCheckRangedTargetLastSeenTime_uValue_str, fCombatCheckRangedTargetLostLOSDistance_uValue_str, fCombatCheckRangedTargetUpdateTime_uValue_str;

// Q14: Keep the source and result together for the duration of the distance check.
struct TargetLookup {
  ActorRef result;
  ActorSource source;
  TargetLookup(CombatController *controller)
      : source(controller->spCachedTarget, ActorHandle(controller->hTarget)) {}
};

static inline bool TooClose(const ActorSource &attacker,
                            TargetLookup &&target, float range) {
  // Both temporary references are released before the distance call.
  Actor *actor = attacker.direct;
  ActorRef &targetRef = target.result;
  targetRef.Resolve(target.source);
  if (targetRef.held.ptr) {
    targetRef.held.ptr->DecRefCount();
    actor = attacker.direct;
  }

  ActorRef attackerRef;
  if (attacker.handle.iBits) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(attacker.handle, attackerRef.held);
    attackerRef.actor = attackerRef.held.ptr;
    actor = attackerRef.actor;
    if (actor) {
      actor->DecRefCount();
      actor = attackerRef.actor;
    }
  }
  return CombatUtilities_CalculateDistanceSquared_TESObjectREFR(actor, targetRef.actor) < range * range;
}
static inline ActorSource Attacker(CombatController *s) {
  return ActorSource(s->spCachedAttacker, ActorHandle(s->hAttacker));
}
class CombatBehaviorCheckRangedTarget {
public:
  AITimer UpdateTimer;
  void Update();
};

// src: PC_PDB_2019 0x14118c450
void CombatBehaviorCheckRangedTarget::Update() {
  if (AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    CombatController *controller =
        CombatBehaviorController_pCurrentThread->pController->pCombatController;
    if (controller->pActiveAimController &&
        controller->pActiveAimController->CheckFlag(5)) {
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    } else if (AITimer_fTimer - controller->pCombatState->LastSeen().fTimeStamp >
               fCombatCheckRangedTargetLastSeenTime_uValue_str) {
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    } else if (CombatBehaviorContextRangedMovement_CheckOutOfRange(CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(this))) {
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    } else if (!controller->pCombatState->bTarget360LOS) {
      float range = fCombatCheckRangedTargetLostLOSDistance_uValue_str;
      CombatController *current = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      if (TooClose(Attacker(current), TargetLookup(current), range))
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
    float interval = fCombatCheckRangedTargetUpdateTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatBehaviorCheckRangedTarget_Update

// @f4 0x14118e1e0  game/ai/combat/CombatBehaviorRangedMovement.cpp:829
namespace ns_CombatBehaviorAcquireOptimalRange_Update {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
class CombatArea;
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatState &GetCombatState() const { return *pCombatState; }
  CombatInventory *pCombatInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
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
    if (src.handle.iBits) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.m_pObject;
    } else
      actor = src.direct;
  }
};

class CombatPath : public NiRefObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  enum STATE { kIdle, kFirstActive, kLastActive = 4, kFailed = 6 };
  unsigned hActor;
  STATE eState;
  bool Active() const {
    return eState >= kFirstActive && eState <= kLastActive;
  }
  void Stop();
};
class CombatRange {
public:
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
  float fMinRange, fMaxRange;
};
class CombatAIFormulas {
public:
  static void CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
class CombatBehaviorContextFindAttackLocation {
public:
  static bool CheckTargetVisible();
};
extern float fCombatAcquireOptimalRangeUpdateTime_uValue_str;
class CombatBehaviorAcquireOptimalRange : public CombatBehavior {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Update() throw();
};
// src: PC_PDB_2019 0x14118e1e0
void CombatBehaviorAcquireOptimalRange::Update() throw() {
  spPath->Update();
  if (spPath->eState == CombatPath::kFailed) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (!spPath->Active() || CheckTargetChanged()) {
    CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  if (AITimer_fTimer - CheckPathTimer.fStartTime >= CheckPathTimer.fTargetTime) {
    NiPoint3 targetLocation;
    if (CurrentController()->GetCombatState().GetTargetLastSuspectedLocation(
            targetLocation)) {
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      CombatRange optimalRange;
      CombatAIFormulas::CalcOptimalRanges(spattacker.actor, targetLocation,
                                          optimalRange);
      float distance = CombatUtilities::CalculateDistanceSquared(
          spattacker.actor, targetLocation);
      if (distance >= optimalRange.fMinRange * optimalRange.fMinRange &&
          distance <= optimalRange.fMaxRange * optimalRange.fMaxRange &&
          CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
        spPath->Stop();
    }
    float interval = fCombatAcquireOptimalRangeUpdateTime_uValue_str;
    CheckPathTimer.fStartTime = AITimer_fTimer;
    CheckPathTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatBehaviorAcquireOptimalRange_Update

// @f4 0x141193f30  game/ai/combat/CombatDefs.h:119
// Reasoned: a range (min at 0x00, max at 0x04); clamps a value into it.
struct CombatRange_ClampDistance_Range
{
    float CombatRange_ClampDistance(float value) const;

    float minimum; // 0x00
    float maximum; // 0x04
};

float CombatRange_ClampDistance_Range::CombatRange_ClampDistance(float value) const
{
    float lo = minimum;
    if (value > maximum)
        return maximum;
    if (value < lo)
        return lo;
    return value;
}
