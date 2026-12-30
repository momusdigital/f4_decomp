#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "shared/BGSDefaultObjectManager.h"
#include "types/BGSAction.h"
#include "types/BGSSynchronizedAnimationManager.h"
#include "types/ActorPackageData.h"
#include "types/BGSDialogueBranch.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

class TESIdleForm;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

// The caller supplies handle storage after the reference and passes the returned pointer on.
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *self, Handle *result);
// The synchronized scene lookup receives the address of the temporary handle.
extern bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const BGSSynchronizedAnimationManager *self, const Handle *ahRef);

// Slot 36 returns the state used in the switch. Its inherited declaration has no result.
// The call takes the movement subobject directly after the reference and magic bases.
struct ActorMovementView : TESObjectREFR, MagicTarget {
  ActorState state;
};
struct SitSleepState {
  void *movementMethods[36];
  unsigned (*GetSitSleepState)(ActorState *);
};
static inline unsigned GetSitSleepState(ActorState &state) {
  return (*reinterpret_cast<SitSleepState **>(&state))->GetSitSleepState(&state);
}

class PlayerCharacter : public Actor {
public:
  char playerState[0xdfd - sizeof(Actor)];
  bool bForceQuestTargetRepath : 1;
  bool bSpeaking : 1;
  bool bIsSleeping : 1;
  bool bActorinSneakRange : 1;
  bool bGreetingPlayer : 1;
};
class TESBoundObject : public TESForm {};

typedef NiPointer<TESObjectREFR> RefPointer;
// The idle lookup takes a pointer slot. Assignment reloads the package target after retaining it.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, TESObjectREFR *&spSmartPointerOut);
// The package lookup can update its handle through the first argument.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, RefPointer &spSmartPointerOut);
struct HighProcessData {
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  TESIdleForm *pIdleToPlay;
  TESIdleForm *pTalkIdle;
  BSFixedString LoadingDynamicIdleFilename;
  Handle hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class IAIWorldLocation {
public:
  virtual void Slot0() = 0;
  virtual void Clone() = 0;
  virtual void RecycleChildren() = 0;
  virtual void IsInSameSpaceAs() = 0;
  virtual void GetRefDistanceSqFrom() = 0;
  virtual void IsRefAt() = 0;
  virtual void GetOrientation() = 0;
  virtual void GetLocationCoord() = 0;
  virtual void GetParentCell() = 0;
  virtual void GetWorldSpace() = 0;
  virtual void GetOuterBoundRadius() = 0;
  virtual void GetRadius() = 0;
  virtual void IsMobile() = 0;
  virtual void GetPathingShouldOrientAtEnd() = 0;
  virtual void GetPreferSoftPathing() = 0;
  virtual void GetPathingOrientAtEndTolerance() = 0;
  virtual void GetWorldLocation() = 0;
  virtual void IsSpherical() = 0;
  // The virtual call takes a hidden destination for the handle and returns its address.
  virtual Handle *GetReferenceHandle(Handle *result) = 0;
};
class GuardPackageData : public ActorPackageData {
public:
  char guardState[0x30];
  IAIWorldLocation *pWarnFromLoc;
  IAIWorldLocation *QWarnFromLoc() const { return pWarnFromLoc; }
};
class TESPackage;
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCharacter *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str;
extern __declspec(thread) TESForm *Script_pCrimeVictim;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

extern bool Actor_IsKnockedOut(Actor const *self);
extern bool Actor_IsKnockedDown(Actor const *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots);
// The greeting passes both dialogue enums as integers.
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);

class TESAIForm {};
class TESNPC {
public:
  char actorBase[0xf8];
  TESAIForm ai;
};
class TESWorldSpace;
extern TESForm *TESObjectCELL_GetOwner(const TESObjectCELL *);
extern TESNPC *Actor_GetNPC(const Actor *);
extern bool TESAIForm_GetNoSlowApproachAggroRadius(const TESAIForm *);
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);
// The handle result uses caller storage before the actor argument.
extern Handle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle *, TESObjectREFR *);
extern float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool);
extern float fGuardWarnStartApproachDistance_uValue_str, fGuardWarnApproachDistance_uValue_str;
extern void *operator_new(size_t);
struct BSPathingGoal {
  char target[0x10];
  BSPathingLocation Location;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
  char settings[0x140 - 0x88];
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  // Q14: Allocation failure branches around the constructor.
  static void *operator new(size_t n) throw() { return operator_new(n); }
};
template <class T> class RequestPtr {
public:
  T *ptr;
  RequestPtr(T *request) : ptr(request) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
class BSPathingAvoidNodeArray;
// A converting smart pointer temporary holds the request for each call.
extern void Actor_BuildRequest_TESObjectCELL(Actor *, const RequestPtr<BSPathingRequest> &,
                          const NiPoint3 &, TESObjectCELL *, TESWorldSpace *,
                          float, BSPathingAvoidNodeArray *, bool);
// The goal setter receives the same base request by reference.
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *,
                          const RequestPtr<BSPathingRequest> &);
static inline bool IsAnimationBlocked(const Actor *actor) {
  return (*reinterpret_cast<const unsigned *>(actor->m_uFlags) >> 31) & 1;
}

struct GreetingContext {
  PlayerCharacter *player;
};

// The shared process layout has no methods. The process pointer takes the first argument.
// src: PC_PDB_2019 0x140e43f90
void ProcessGuardWarn(AIProcess *process, Actor *apActor, Actor *apWarnActor) {
  if (!process->pHigh)
    return;
  process->pHigh->bPickNewIdle = true;
  GreetingContext greeting;
  BGSSynchronizedAnimationManager *manager;
  Handle sceneHandle;
  if (!process->pHigh)
    goto greet; // Idle data is unavailable.
  greeting.player = pPlayer_2;
  if (apActor == greeting.player && BSTSingletonSDMBase_pinstanceS_VATS->mode == 1)
    goto checkGreeting; // Skip the idle and join the greeting.
  manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
  if (BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(manager, TESObjectREFR_GetHandle(apActor, &sceneHandle)))
    goto greet; // A synchronized scene bypasses idle selection.
  switch (GetSitSleepState(reinterpret_cast<ActorMovementView *>(apActor)->state)) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    goto greet; // Other states go directly to the greeting.
  }
  if (apActor->nLifeState == 6 ||
      IsAnimationBlocked(apActor) || Actor_IsKnockedOut(apActor) ||
      Actor_IsKnockedDown(apActor))
    goto greet; // An unavailable actor skips the animation.
  {
    Handle invalid;
    invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
    TESObjectREFR *idleTarget = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(invalid, idleTarget);
    TESObjectREFR *target = apWarnActor;
    if (!target) {
      {
        RefPointer packageTarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, packageTarget);
        if (idleTarget != packageTarget) {
          TESObjectREFR *previous = idleTarget;
          if (packageTarget)
            packageTarget->IncRefCount();
          idleTarget = packageTarget;
          if (previous)
            previous->DecRefCount();
        }
      }
      target = process->pItemBeingUsed
                   ? process->pItemBeingUsed->IsReference()
                   : idleTarget;
    }
    if (process->pHigh->bPickNewIdle) {
      BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
      TESActionData action(ActionInput::Normal, apActor, defaults.objects[93],
                           target, ActionInput::Data(0));
      if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*apActor, action, process->pHigh->LoadingDynamicIdleFilename,
                        false) &&
          (action.pSequence || action.pAnimObjIdle)) {
        process->pHigh->bSkipVoiceEndIdleStop = false;
        process->pHigh->bPickNewIdle = false;
        float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
        if (process->pHigh)
          process->pHigh->fIdleTimer = timer;
        process->pHigh->pIdleToPlay = 0;
        process->pHigh->hIdleTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
      } else {
        process->pHigh->bPickNewIdle = true;
      }
    }
    if (idleTarget)
      idleTarget->DecRefCount();
  }
greet:
  greeting.player = pPlayer_2;
checkGreeting:
  if (greeting.player->bGreetingPlayer)
    return;
  TESObjectCELL *playerCell = greeting.player->pParentCell;
  Script_pCrimeVictim = TESObjectCELL_GetOwner(playerCell);
  AIProcess_ProcessGreet_DIALOGUE_TYPE(process, apActor, DT_COMBAT, DST_COMBAT_GUARD_TRESPASS, apWarnActor, 0, false, false, true,
                false);
  Script_pCrimeVictim = 0;
  if (TESAIForm_GetNoSlowApproachAggroRadius(&Actor_GetNPC(apActor)->ai))
    return;
  GuardPackageData *data = 0;
  if (!AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(process))
    data = static_cast<GuardPackageData *>(process->CurrentPackage.pData);
  IAIWorldLocation *target = data ? data->QWarnFromLoc() : 0;
  if (target) {
    Handle handle;
    if (apActor && !(apActor->m_uiRefCount & 0x3ff))
      handle.iBits = BSUntypedPointerHandle_21_5_hNull;
    else
      BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apActor);
    const Handle actorHandle = handle;
    Handle reference;
    if (target->GetReferenceHandle(&reference)->iBits != actorHandle.iBits)
      return;
  }
  float warnDistance = fGuardWarnStartApproachDistance_uValue_str;
  if (TESObjectREFR_GetDistanceFromReference(apWarnActor, apActor, false, false) > warnDistance) {
    RequestPtr<PathingRequest> request(new PathingRequest);
    {
      RequestPtr<BSPathingRequest> build(request);
      TESObjectCELL *cell = apWarnActor->pParentCell;
      Actor_BuildRequest_TESObjectCELL(apActor, build, apWarnActor->data.Location, cell,
                    TESObjectREFR_GetWorldSpace(apWarnActor), fGuardWarnApproachDistance_uValue_str, 0, false);
    }
    BSPathingLocation &location = request.ptr->Goal.Location;
    location.uiClientData &= ~1;
    location.uiClientData |= 2;
    Actor_SetPathfindingGoal_BSTSmartPointer(apActor, request);
  }
}
