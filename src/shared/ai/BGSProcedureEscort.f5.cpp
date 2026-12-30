// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/TESObjectCELL.h"

// @f4 0x1406ce7c0  shared/ai/BGSProcedureEscort.cpp:1070
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class TESWorldSpace;
class BSPathingAvoidNodeArray;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
};
struct BSPathingGoal {
  float fTargetAngle;
  char facingPoint[8];
  float fTargetAngleTolerance;
  char goalData[0x3b - 0x10];
  unsigned char flags;
  void SetAngleToFace(const float &angle, const float &tolerance) {
    flags &= ~8;
    flags |= 4;
    const float limit = tolerance;
    fTargetAngle = angle;
    if (limit != FLT_MIN)
      fTargetAngleTolerance = limit;
  }
};
template <class T> struct BSTFlags {
  T bits;
  void Set(T mask) { bits |= mask; }
  void Set(T mask, bool b) {
    if (b)
      Set(mask);
    else
      Clear(mask);
  }
  void Clear(T mask) { bits &= ~mask; }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static __forceinline void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  char requestStart[0x48 - 0x10];
  BSPathingGoal Goal;
  char avoidanceData[0xba - 0x84];
  BSTFlags<unsigned short> avoidFlags;
  char pathOptions[0xd8 - 0xbc];
  BSTFlags<unsigned> pathFlags;
  char requestTail[0x140 - 0xdc];
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      p->IncRef();
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U> &p) : ptr(p.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->DecRef())
      delete old;
  }
  __forceinline void Set(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        p->IncRef();
      ptr = p;
      if (old && !old->DecRef())
        delete old;
    }
  }
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool);
extern bool TESPackage_GetIsCreated(TESPackage *);
extern bool Actor_IsFollowing_2(Actor *, Actor *);
// The current solution is compared with the request by address. Both release
// the same intrusive count and dispatch the same virtual destructor.
extern bool Actor_GetCurrentPathingRequest(const Actor *, BSTSmartPointer<BSPathingRequest> &);
extern bool Actor_IsPathingComplete(const Actor *);
extern void Actor_StopMoving(Actor *, float);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
extern void Actor_BuildRequest_TESObjectCELL(Actor *, const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                          TESObjectCELL *, TESWorldSpace *, float, BSPathingAvoidNodeArray *, bool);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *, const BSTSmartPointer<BSPathingRequest> &);

static inline bool TestFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}

static __forceinline bool IsFollowingLeader(Actor *follower, Actor *leader) {
  AIProcess *process = follower->pCurrentProcess;
  if (process) {
    TESPackage *package = AIProcess_GetPackageThatIsRunning_2(process);
    if (package && TESPackage_GetIsCreated(package) && Actor_IsFollowing_2(follower, leader))
      return true;
  }
  return false;
}

// Both lookups fill one pointer slot. ActorPointer takes over the reference and
// releases the saved actor at the end of the iteration.
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, Actor *&spSmartPointerOut);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, Actor *&spSmartPointerOut);
class ActorPointer {
public:
  Actor *ptr;
  explicit ActorPointer(ActorHandle &handle) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, resolved);
    ptr = resolved;
  }
  explicit ActorPointer(const ActorHandle &handle) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, resolved);
    ptr = resolved;
  }
  ~ActorPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};

// The location destructor runs once after each use and twice on exit.
extern void BSPathingLocation_dtor(BSPathingLocation *);
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *apActor);
  BSPathingLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell,
                                        TESWorldSpace *apWorldSpace);
  bool ComputeLowPathDistance(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                              float *apReturnDistance);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern TESObjectREFR *pPlayer_2;
extern ActorHandle hPlayer_2;
extern float fAIEscortStartStopDelayTime_uValue_str;

class IAIWorldLocation {
public:
  virtual void vf0();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual bool IsAtLocation(TESObjectREFR *apRef) const;
  virtual float GetAngle() const;
  virtual const NiPoint3 *GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual void GetOuterBoundRadius();
  virtual float GetRadius() const;
  virtual void IsMobile();
  virtual bool HasAngle() const;
  virtual void GetPreferSoftPathing();
  virtual float GetAngleTolerance() const;
  virtual void GetWorldLocation();
  virtual void IsSpherical();
  virtual void GetAsRef();
  virtual bool IsValid() const;
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class IAITarget {
public:
  virtual void TargetMethod0();
};
class IPackageDataAIWorldLocationHandle : public IAITarget, public IPackageData {};
class DistanceData : public IPackageData {
public:
  float value;
};

class EscortIterator : public BSTArrayIteratorBase {
  ActorHandle *p;

public:
  EscortIterator(ActorHandle *item) : p(item) {}
  const ActorHandle &operator*() const { return *p; }
  EscortIterator &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const EscortIterator &rhs) const { return p != rhs.p; }
};
class EscortedActorArray : public BSTArray<ActorHandle, BSTArrayHeapAllocator> {
public:
  __forceinline EscortIterator begin() const { return !size ? 0 : static_cast<ActorHandle *>(data); }
  __forceinline EscortIterator end() const { return !size ? 0 : static_cast<ActorHandle *>(data) + size; }
  __forceinline bool Contains(const ActorHandle &handle) const { return Find(handle) != ~0u; }
  __forceinline unsigned Find(const ActorHandle &handle) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i) {
      if (static_cast<ActorHandle *>(data)[i] == handle)
        found = i;
    }
    return found;
  }
};

struct CleanUpContext {
  Actor *pActor;
  void *pData;
};
struct BGSProcedureEscortExecState {
  virtual void vf0();
  virtual void CleanUp(const CleanUpContext &arContext);
  const IAIWorldLocation *pDestination;
  EscortedActorArray EscortedActorsA;
  BSTSmartPointer<BSPathingRequest> spPathRequest;
  char stateData[0x68 - 0x30];
  float fStartStopDelay;
  AITimeStamp WaitEventTime;
  float fDistEscorterToGoal;
  float fDistEscortedToGoal;
  bool bInitialized;
  bool bPreferPreferredPath;
  bool bWaitingForEscortedActors;
  bool bEscorterArrived;
  bool bSucceeded;
};
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESPackage *pQuest;
  BGSPackageDataList *data;
  void *rActorPackage;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureEscortExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
  void SetNodeSucceeded();
  void SetNodeFailed();
};
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);

class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitState(BGSProcessContext &arContext) const;
  ParameterArray Parameters;
};

class BGSProcedureEscort : public BGSProcedureBase {
  __forceinline IPackageData *Param(const BGSProcessContext &context, unsigned index) const {
    return Parameters.GetParam(index, context.Data());
  }
  __forceinline bool RideHorse(const BGSProcessContext &context) const {
    IPackageData *ride = Param(context, 6);
    return ride ? ride->Boolean() : false;
  }

protected:
  void CreateFollower(Actor &, Actor &, IPackageDataAIWorldLocationHandle *, TESPackage *, float, float,
                      bool) const;
  void ProcessLow(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ce7c0
void BGSProcedureEscort::ProcessLow(BGSProcessContext &arContext) const {
  Actor *pleader = arContext.package->rProcessingActor;
  AIProcess *process = pleader->pCurrentProcess;
  if (!process)
    return;
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(process);
  BGSProcedureEscortExecState *state = arContext.state;
  if (!state->bInitialized)
    InitState(arContext);
  if (!state->pDestination || !state->pDestination->IsValid() || !state->EscortedActorsA.size) {
    arContext.SetNodeFailed();
    if (!Actor_IsPathingComplete(pleader))
      Actor_StopMoving(pleader, 1.0f);
    return;
  }
  DistanceData *range = static_cast<DistanceData *>(Param(arContext, 3));
  float frange = range ? range->value : 0.0f;
  DistanceData *minData = static_cast<DistanceData *>(Param(arContext, 4));
  float fminRadius = minData ? minData->value : state->pDestination->GetRadius();
  DistanceData *maxData = static_cast<DistanceData *>(Param(arContext, 5));
  float fmaxRadius = maxData ? maxData->value : state->pDestination->GetRadius() + 100.0f;
  float fleaderDistance = 0.0f;
  float ffollowerDistance = 0.0f;
  BSTSmartPointer<BSPathingRequest> spcurrentRequest;
  Actor_GetCurrentPathingRequest(pleader, spcurrentRequest);
  bool bsamePath = spcurrentRequest.ptr == state->spPathRequest.ptr;
  const IAIWorldLocation *pdest = state->pDestination;
  NiPoint3 destcoord = *pdest->GetLocation();
  TESObjectCELL *pcell = pdest->GetCell();
  TESWorldSpace *pworld = pdest->GetWorldSpace();
  BSPathingLocation leaderLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pleader);
  BSPathingLocation destLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(destcoord, pcell, pworld);
  bool bwait = false;
  BSTSingletonSDMBase_pinstanceS_Pathing->ComputeLowPathDistance(leaderLocation, destLocation, &fleaderDistance);
  unsigned index = 0;
  state->fDistEscorterToGoal = fleaderDistance;
  state->fDistEscortedToGoal = FLT_MAX;
  for (EscortIterator iter = state->EscortedActorsA.begin(), end = state->EscortedActorsA.end();
       iter != end; ++iter) {
    ActorHandle handle(*iter);
    ActorPointer spescortedActor(handle);
    Actor *pfollower = spescortedActor.ptr;
    if (!pfollower) {
      EscortedActorArray &actors = state->EscortedActorsA;
      if (actors.size == 1) {
        if (actors.data)
          actors.size = 0;
      } else {
        actors.MoveItems(actors.data, index, index + 1, actors.size - index - 1, sizeof(ActorHandle));
        --actors.size;
      }
      break;
    }
    if (!TestFlag(pfollower, 11)) {
      if (pfollower == pPlayer_2) {
        BSPathingLocation followerLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pfollower);
        BSTSingletonSDMBase_pinstanceS_Pathing->ComputeLowPathDistance(followerLocation, destLocation, &ffollowerDistance);
        if (TESObjectREFR_GetDistanceSqFromReference(pleader, pfollower, false, true, true) > frange * frange &&
            fleaderDistance < ffollowerDistance) {
          state->fDistEscortedToGoal = ffollowerDistance < state->fDistEscortedToGoal
                                           ? ffollowerDistance
                                           : state->fDistEscortedToGoal;
          bwait = true;
        }
        BSPathingLocation_dtor(&followerLocation);
      } else if (!IsFollowingLeader(pfollower, pleader)) {
        IPackageDataAIWorldLocationHandle *destination =
            static_cast<IPackageDataAIWorldLocationHandle *>(Param(arContext, 2));
        CreateFollower(*pfollower, *pleader, destination, package, fminRadius, fmaxRadius,
                       RideHorse(arContext));
      }
    }
    ++index;
  }
  if (bwait) {
    Actor_StopMoving(pleader, 1.0f);
    state->fStartStopDelay = fAIEscortStartStopDelayTime_uValue_str;
  } else if (bsamePath && state->pDestination->IsAtLocation(pleader)) {
    unsigned count = state->EscortedActorsA.size;
    unsigned arrived = 0;
    for (EscortIterator iter = state->EscortedActorsA.begin(), end = state->EscortedActorsA.end();
         iter != end; ++iter) {
      ActorPointer spescortedActor(*iter);
      Actor *pfollower = spescortedActor.ptr;
      if (!pfollower)
        continue;
      if (TestFlag(pfollower, 11) || state->pDestination->IsAtLocation(pfollower))
        ++arrived;
      else if (!IsFollowingLeader(pfollower, pleader)) {
        IPackageDataAIWorldLocationHandle *destination =
            static_cast<IPackageDataAIWorldLocationHandle *>(Param(arContext, 2));
        CreateFollower(*pfollower, *pleader, destination, package, fminRadius, fmaxRadius,
                       RideHorse(arContext));
      }
    }
    if (arrived >= count) {
      AIProcess_SetCurrentActionComplete(process, true);
      Actor_StopMoving(pleader, 1.0f);
      arContext.SetNodeSucceeded();
      state->bSucceeded = true;
      CleanUpContext cleanUpContext = {arContext.package->rProcessingActor, arContext.package->rActorPackage};
      state->CleanUp(cleanUpContext);
    }
  } else if (!bsamePath || Actor_IsPathingComplete(pleader)) {
    const bool mount = RideHorse(arContext);
    if (!BGSProcedureBase_MountOrDismountHorse(arContext, mount)) {
      BSTSmartPointer<PathingRequest> sprequest(new PathingRequest);
      Actor_BuildRequest_TESObjectCELL(pleader, sprequest, destcoord, pcell, pworld, state->pDestination->GetRadius(), 0,
                    false);
      PathingRequest *request = sprequest.ptr;
      BSTFlags<unsigned> &flags = request->pathFlags;
      const bool escortPlayer = state->EscortedActorsA.Contains(hPlayer_2);
      if (escortPlayer) {
        flags.Clear(0x400);
      }
      flags.Set(0x80, escortPlayer);
      BSTFlags<unsigned short> &avoid = request->avoidFlags;
      if (state->bPreferPreferredPath)
        avoid.Set(8);
      else
        avoid.Clear(8);
      if (state->pDestination->HasAngle()) {
        float angle = state->pDestination->GetAngle();
        request->Goal.SetAngleToFace(angle, state->pDestination->GetAngleTolerance());
      }
      Actor_SetPathfindingGoal_BSTSmartPointer(pleader, sprequest);
      state->fStartStopDelay = fAIEscortStartStopDelayTime_uValue_str;
      BSTSmartPointer<BSPathingRequest> sprequestResult;
      Actor_GetCurrentPathingRequest(pleader, sprequestResult);
      if (sprequest.ptr == sprequestResult.ptr)
        state->spPathRequest.Set(sprequest.ptr);
    }
  }
  BSPathingLocation_dtor(&destLocation);
  BSPathingLocation_dtor(&leaderLocation);
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
