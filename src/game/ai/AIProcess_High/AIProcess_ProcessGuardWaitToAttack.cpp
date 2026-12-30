#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include <math.h>
#include "ActorValue.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSFaceGenAnimationData.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/DialogueItem.h"
#include "enums/ACTOR_LOS_LOCATION.h"
#include "enums/DETECTION_PRIORITY.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BSPathingAvoidNodeArray;
class GuardActorPackageData;
class GuardPackageData;
class TESWorldSpace;
extern bool IMovementState_RequestedMoving(IMovementState const *self);
extern class BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self, class Actor &arActor);
// The tracking type is an integer argument with value 1.
extern void SetHeadTrackTargetActorsOnly(struct HighProcessData &arData, struct MiddleHighProcessData &arMHData,
                          class Actor *apForActor, int aeType, class TESObjectREFR *apRef,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern bool Actor_IsImmobile(Actor const *self);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, class Actor *apActor, class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub, bool abStop,
                          bool abQue, bool abSayCallBack);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
extern bool Actor_IsKnockedOut(Actor const *self);
extern class ActorPackage *AIProcess_GetActorPackageThatIsRunning(AIProcess *self);
extern void AIProcess_ClearProcedureHeadTrackTarget(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern class GuardPackageData const *TESPackage_GetGuardPackageData(TESPackage const *self);
// The priority is passed as the integer 3.
extern int Actor_RequestDetectionLevel(Actor *self, class Actor *apTarget, int aePriority);
extern bool Actor_IsPathing(Actor const *self);
extern bool Actor_IsStopping(Actor const *self);
extern void NiPoint3_Unitize(NiPoint3 *self);
extern float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const *self);
extern void AIProcess_ProcessGuardWarn(AIProcess *self, class Actor *apActor, class Actor *apWarnActor);
// The last stack argument is the aim location, passed as the integer 3.
extern bool AIProcess_AimAtTarget(AIProcess *self, class Actor *apActor, class TESObjectREFR *apTarget,
                          bool abHighArc, float afAngleTolerance, int aeAimLocation);
extern void Actor_ForceDetect(Actor *self, class Actor *apTarget, bool abForceLOS, float afTime);
extern class ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void AIProcess_StartCombatFleePackage(AIProcess *self, class Actor *apActor, class Actor *apTarget);
extern bool AIProcess_EnterCombat(AIProcess *self, class Actor *apActor, class Actor *apTarget,
                          class Actor *apAlly);
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag);
extern void *operator_new(unsigned __int64 aSize);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
// Both path calls receive the address of a temporary owning pointer.
extern void Actor_BuildRequest_TESObjectCELL(Actor *self, void *aspRequest, class NiPoint3 const &aGoalLocation,
                          class TESObjectCELL *apCell, class TESWorldSpace *apWorldSpace,
                          float afTargetRadius, class BSPathingAvoidNodeArray *apAvoidNodes,
                          bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self, void *aspPathingRequest);
extern void AIProcess_ProcessGuardStartTravelToLocation(AIProcess *self, class Actor *apActor,
                          class GuardActorPackageData *apData);

extern float appTimer_fDelta;
extern const float DEG_TO_RAD_AIProcess_High;
extern SettingT<GameSettingCollection> fWarningWarnTimer;
extern SettingT<GameSettingCollection> fWarningTimer;
extern SettingT<GameSettingCollection> fAIIdleWaitTime;
extern SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees;
extern SettingT<GameSettingCollection> fGuardWarnApproachDistance;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Actor *pPlayer_2;
struct ActorMethods {
  void *base[192];
  bool (*IsDead)(Actor *, bool);
  void *attributes[6];
  float (*GetHeading)(Actor *);
  void *facing;
  void (*DrawWeapon)(Actor *, bool);
};
// Movement calls use the state subobject after the reference and magic target.
struct ActorComponents {
  TESObjectREFR reference;
  MagicTarget magicTarget;
  ActorState movement;
};

static inline ActorMethods *Methods(Actor *actor) {
  return *reinterpret_cast<ActorMethods **>(actor);
}

static inline float Value(Actor &actor, ActorValueInfo *info) { return actor.GetActorValue(*info); }

static inline bool TestFlag(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }

struct HighProcessData {
  char state[0x3e4];
  float alertTime;
  char dialogue[0x50];
  DialogueItem* greeting;
  char headTracking[0x133];
  bool alerted;
};
class GuardPackageData {
public:
  char data[12];
  int maxWarnings;
};
struct IAIWorldLocation {
  struct Methods {
    void *base[5];
    bool (*Includes)(const IAIWorldLocation *, Actor *);
  } *methods;
  bool Contains(Actor *ref) const { return methods->Includes(this, ref); }
};
class GuardActorPackageData {
public:
  void *methods;
  unsigned eState;
  ActorHandle hGuardWarnedActor;
  int iWarningCount;
  float fGuardTimer;
  IAIWorldLocation *pWarnOnlyArea, *pWarnAndAttackArea, *pAttackImmediatelyArea;
  void *pSuspiciousOf, *pWarnFromLoc;
  bool bInterruptMode, bWaitingForWarnAnimToFinish;
};
// The caller passes the address of a copy of the handle.
extern void GuardActorPackageData_SetWarnedActor(GuardActorPackageData *, const ActorHandle *);
class PathingRequest {
public:
  struct Methods {
    void (*destroy)(PathingRequest *, int);
  } *methods;
  long refCount;
  char parameters[116];
  struct Options {
    char data[3];
    unsigned char approach : 1, follow : 1, other : 6;
  } options;
};
// The constructor returns the initialized request in the result register.
extern PathingRequest *PathingRequest_ctor(void *);
struct RequestPtr {
  PathingRequest *ptr;
  RequestPtr(PathingRequest *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  __forceinline ~RequestPtr() {
    PathingRequest *request = ptr;
    if (request && !_InterlockedDecrement(&request->refCount))
      request->methods->destroy(request, 1);
  }
};
// The shared AIProcess layout omits this method. Its receiver precedes the actor and package data.
// src: PC_PDB_2019 0x140e5ca40
void ProcessGuardWaitToAttack(AIProcess *process, Actor *apActor, GuardActorPackageData *apData) {
  if (process->pHigh) {
    if (apData->bWaitingForWarnAnimToFinish) {
      apData->fGuardTimer += appTimer_fDelta;
      if (apData->fGuardTimer >= fWarningWarnTimer.Float()) {
        ++apData->iWarningCount;
        apData->fGuardTimer = 0;
        apData->bWaitingForWarnAnimToFinish = false;
      }
    }
    bool greeting = false;
    NiPointer<Actor> spwarnedActor;
    ActorHandle handle = apData->hGuardWarnedActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, spwarnedActor);
    bool moving = IMovementState_RequestedMoving(&reinterpret_cast<ActorComponents *>(apActor)->movement);
    Actor *&warned = spwarnedActor.m_pObject;
    if (!moving && process->pHigh)
      SetHeadTrackTargetActorsOnly(*process->pHigh, *process->pMiddleHigh, apActor, 1, warned,
                    AIProcess_GetFaceAnimationData(process, *apActor));
    if (process->pHigh->greeting) {
      greeting = true;
      if (Actor_IsImmobile(apActor))
        AIProcess_ProcessGreet_TESTopic(process, warned, 0, 0, false, false, false, false);
    }
    NiPointer<TESObjectREFR> spgeneric;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hGenericLocation, spgeneric);
    if (warned && !Methods(warned)->IsDead(warned, false) && warned->nLifeState != 1 &&
        !Actor_IsKnockedOut(warned) &&
        !TestFlag(*reinterpret_cast<const unsigned *>(warned->m_uFlags), 31) &&
        warned->nLifeState != 3) {
      IAIWorldLocation *immediate = apData->pAttackImmediatelyArea,
                       *attack = apData->pWarnAndAttackArea, *warn = apData->pWarnOnlyArea;
      bool inImmediate = immediate ? immediate->Contains(warned) : false;
      bool inAttack = inImmediate || (attack && attack->Contains(warned));
      bool inWarn = warn ? warn->Contains(warned) : false;
      bool waiting = apData->bWaitingForWarnAnimToFinish;
      if (!inAttack && !inWarn && !inImmediate) {
        ActorPackage *package = AIProcess_GetActorPackageThatIsRunning(process);
        if (!package || !TestFlag(package->iModifiedPackageFlag, 23))
          Methods(apActor)->DrawWeapon(apActor, false);
        AIProcess_ClearProcedureHeadTrackTarget(process, apActor, true);
        if (apData->bInterruptMode)
          Actor_EndInterruptPackage(apActor, false);
        else {
          apData->eState = 1;
          apData->iWarningCount = 0;
          apData->fGuardTimer = 0;
        }
      } else {
        if (process->pHigh)
          process->pHigh->alertTime = fAIIdleWaitTime.Float();
        process->pHigh->alerted = true;
        if (static_cast<int>(apActor->nWeaponState) < 3)
          Methods(apActor)->DrawWeapon(apActor, true);
        if ((!greeting && !waiting) || inImmediate) {
          TESPackage *package = AIProcess_GetPackageThatIsRunning_2(process);
          const GuardPackageData *settings = package ? TESPackage_GetGuardPackageData(package) : 0;
          int limit = settings ? settings->maxWarnings : 3;
          bool shouldWarn = apData->fGuardTimer >= fWarningTimer.Float() && !inImmediate &&
                            Actor_RequestDetectionLevel(apActor, warned, DETECTION_PRIORITY_NORMAL) > 0;
          bool shouldAttack = apData->iWarningCount > limit || inImmediate;
          apData->fGuardTimer += appTimer_fDelta;
          if (shouldWarn) {
            bool facing = false;
            if (!Actor_IsPathing(apActor) && !Actor_IsStopping(apActor)) {
              __declspec(align(16)) NiPoint3A offset;
              offset = warned->data.Location - apActor->data.Location;
              NiPoint3 toWarnedActor = offset;
              NiPoint3_Unitize(&toWarnedActor);
              float yaw = NiPoint3_GetUnclampedZAngleFromVector(&toWarnedActor);
              facing = fabsf(yaw - Methods(apActor)->GetHeading(apActor)) <
                       fAIUseWeaponToleranceDegrees.Float() * DEG_TO_RAD_AIProcess_High;
            }
            if (!facing)
              facing = apData->fGuardTimer >= fWarningTimer.Float() * 2;
            if (facing) {
              AIProcess_ProcessGuardWarn(process, apActor, warned);
              apData->fGuardTimer = 0;
              if (!inWarn)
                apData->bWaitingForWarnAnimToFinish = true;
              else
                apData->fGuardTimer = -fWarningWarnTimer.Float();
              AIProcess_AimAtTarget(process, apActor, warned, false,
                            fAIUseWeaponToleranceDegrees.Float() * DEG_TO_RAD_AIProcess_High, ACTOR_LOS_LOCATION_TORSO);
            }
          }
          if (shouldAttack) {
            Actor_ForceDetect(apActor, warned, false, -1.0f);
            bool started = true;
            if (Value(*apActor, BSTSingletonImplicit_ActorValue_QInstance().pAGGRESSION) == 0 &&
                Value(*apActor, BSTSingletonImplicit_ActorValue_QInstance().pCONFIDENCE) == 0)
              AIProcess_StartCombatFleePackage(process, apActor, warned);
            else {
              started = AIProcess_EnterCombat(process, apActor, warned, 0);
              if (warned == pPlayer_2)
                Actor_SetAngryAtPlayer(apActor, true);
            }
            if (started &&
                process->CurrentPackage.pData == reinterpret_cast<ActorPackageData *>(apData))
              apData->eState = 0;
          } else if (IMovementState_RequestedMoving(&reinterpret_cast<ActorComponents *>(apActor)->movement) &&
                     IMovementState_RequestedMoving(&reinterpret_cast<ActorComponents *>(warned)->movement)) {
            void *block = operator_new(0x140);
            RequestPtr request(block ? PathingRequest_ctor(block) : 0);
            {
              RequestPtr base(request.ptr);
              TESObjectCELL *cell = warned->pParentCell;
              Actor_BuildRequest_TESObjectCELL(apActor, &base, warned->data.Location, cell, TESObjectREFR_GetWorldSpace(warned),
                            fGuardWarnApproachDistance.Float(), 0, false);
            }
            PathingRequest::Options &options = request.ptr->options;
            options.approach = false;
            options.follow = true;
            RequestPtr base(request.ptr);
            Actor_SetPathfindingGoal_BSTSmartPointer(apActor, &base);
          }
        }
      }
      return;
    } else {
      if (apData->bInterruptMode)
        Actor_EndInterruptPackage(apActor, false);
      else {
        ActorHandle invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
        GuardActorPackageData_SetWarnedActor(apData, &invalid);
        apData->bWaitingForWarnAnimToFinish = false;
        apData->eState = 0;
        AIProcess_ProcessGuardStartTravelToLocation(process, apActor, apData);
        apData->iWarningCount = 0;
        apData->fGuardTimer = 0;
        apData->fGuardTimer = fWarningTimer.Float() - 0.1f;
      }
    }
  }
}
