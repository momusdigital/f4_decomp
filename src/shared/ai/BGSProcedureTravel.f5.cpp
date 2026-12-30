// Functions of shared/ai/BGSProcedureTravel in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AIProcess.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>
#include <intrin.h>
#include "Actor.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/PackageLocation.h"
#include "types/EquippedItemData.h"
#include "types/BGSEquipSlot.h"

// @f4 0x140702c70  shared/ai/BGSProcedureTravel.cpp:322
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class ActorEquipManager;
class BGSProcedureTravelExecState;
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    T *old = m_pObject;
    if (old)
      old->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

// The travel procedure tests the result of slot 90 and ignores the result of slot 249.
struct ActorTravelVTable {
  void (*before90[90])();
  bool (*query90)(Actor *);
  void (*before249[158])();
  void (*notify249)(Actor *);
};
inline const ActorTravelVTable *TravelMethods(Actor *actor) {
  return *reinterpret_cast<const ActorTravelVTable *const *>(actor);
}
// The secondary dispatch returns a state number that the procedure compares against zero.
struct TravelStateVTable {
  void (*before36[36])();
  int (*query36)(ActorState *);
};
inline int QueryTravelState(ActorState *state) {
  return (*reinterpret_cast<const TravelStateVTable *const *>(state))->query36(state);
}
inline bool IsFlying(const ActorState *state) {
  unsigned int flight = state->nFlyState;
  return flight != 0 && flight != 5;
}
inline bool GetActorFlag22(const Actor *actor) {
  unsigned int flags;
  memcpy(&flags, actor->m_uFlags, sizeof flags);
  return (flags >> 22) & 1;
}
inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

class TESPackage {
public:
  char pad00[0x20];
  unsigned int uiPackFlags;
  bool GetPackFlag1() const { return (uiPackFlags >> 1) & 1; }
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount> &arOther) : pPtr(arOther.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  ~BSTSmartPointer() {
    T *pold = pPtr;
    if (pold && _InterlockedDecrement(&pold->uiRefCount) == 0)
      delete pold;
  }
  const BSTSmartPointer &operator=(T *apPtr);
  void reset() {
    T *pold = pPtr;
    if (pold) {
      pPtr = 0;
      if (_InterlockedDecrement(&pold->uiRefCount) == 0)
        delete pold;
    }
  }
  T *operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
  T *pPtr;
};

extern void *operator_new(unsigned __int64 aSize);

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  void SetAngleToFace(float afAngle, float afTolerance) {
    ucGoalClientData &= ~8;
    ucGoalClientData |= 4;
    fGoalAngle = afAngle;
    if (afTolerance != FLT_MIN)
      fGoalAngleTolerance = afTolerance;
  }
  void SetGoalType(bool abSoft) {
    ucGoalClientData &= ~3;
    ucGoalClientData |= abSoft ? 1 : 2;
  }
  void SetPreferPreferredPath(bool abPrefer) {
    if (abPrefer)
      usFlags |= 8;
    else
      usFlags &= ~8;
  }
  volatile long uiRefCount;
  char pad0c[0x48 - 0xc];
  float fGoalAngle;
  float pad4c[2];
  float fGoalAngleTolerance;
  NiPoint3 GoalLocation;
  char pad64[0x83 - 0x64];
  unsigned char ucGoalClientData;
  char pad84[0xba - 0x84];
  unsigned short usFlags;
  char padbc[0x140 - 0xbc];
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  virtual ~PathingRequest();
  // The caller skips construction on a null allocation.
  static void *operator new(size_t aSize) throw() { return operator_new(aSize); }
};
extern unsigned int PathingRequest_GetClassType();
extern unsigned int PathingRequestFly_GetClassType();

#define VF1(n) virtual void unresolved_vfunc_##n();
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  VF1(l1) VF1(l2) VF1(l3) VF1(l4)
  virtual bool IsAtLocation(TESObjectREFR *apRef) const;
  virtual float GetAngle() const;
  virtual const NiPoint3 *GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  VF1(l10)
  virtual float GetRadius() const;
  virtual bool unresolved_vfunc_l12() const;
  virtual bool HasAngle() const;
  VF1(l14)
  virtual float GetAngleTolerance() const;
  VF1(l16) VF1(l17)
  virtual ObjectRefHandle GetTargetHandle() const;
  VF1(l19)
  virtual bool unresolved_vfunc_l20() const;
};
class IPackageDataAIWorldLocationHandle {
public:
  virtual ~IPackageDataAIWorldLocationHandle();
  VF1(h1)
  virtual const PackageLocation *GetPackageLocation() const;
};

#undef VF1

struct BGSProcessParams {
  Actor *rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureTravelExecState *state;
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes a handle and an output reference without a manager instance.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern bool Actor_IsImmobile(Actor const *self);
extern bool Actor_IsAnimationDriven(Actor const *self);
extern bool Actor_IsPassengerOnMount(Actor const *self);
// The output is compared directly with spRequest and released as a request at the end of the block.
extern bool Actor_GetCurrentPathingRequest(Actor const *self, BSTSmartPointer<BSPathingRequest> &);
extern bool Actor_IsPathingComplete(Actor const *self);
extern bool Actor_DidPathingFail(Actor const *self);
extern bool Actor_IsPathValid(Actor const *self);
extern void Actor_SetAllowWarpOnFailureInDialogue(Actor *self, bool aValue);
extern void Actor_InitiateMovementBlockedPackage(Actor *self);
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
extern bool TESObjectREFR_IsSkyMarker(TESObjectREFR const *self);
extern void Actor_InitiateLandingPackage(Actor *self, TESObjectREFR *apLandingMarker, bool abAllowSearch,
                          bool abAllowSearchNearDest, bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
extern void Actor_InitiateLandingPackageAtLocation(Actor *self, const PackageLocation *apPackLoc, bool abAllowSearch,
                          bool abAllowSearchNearDest, bool abUseFlightHeightOffset);
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);
extern bool BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BGSAIOperationsMeter *self);
extern void Actor_BuildRequest_TESObjectCELL(Actor *self, const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace,
                          float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self, const BSTSmartPointer<BSPathingRequest> &aspPathingRequest);
extern void AIProcess_SetLastSeenLocation(AIProcess *self, const NiPoint3 &loc);
extern bool BGSAIOperationsMeter_CheckPermissionForPathing(BGSAIOperationsMeter *self);
extern const NiPoint3 *AIProcess_GetLastSeenLocation(AIProcess const *self);
extern void BGSAIOperationsMeter_LogPathing(BGSAIOperationsMeter *self);
extern void Actor_StopMoving(Actor *self, float afDecelerationMult);
extern bool Actor_IsPathing(Actor const *self);
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *self);
extern bool AIProcess_GetPackageIdleDone(AIProcess const *self);
extern void AIProcess_ResetPackageIdleTimer(AIProcess *self);
extern bool AIProcess_GetForceRotate(AIProcess const *self);
extern int AIProcess_GetCurrentHeadTrackType(AIProcess const *self);
extern bool Actor_RequestRotate(Actor *self, float afTargetAngle, float afAngleTolerance);
extern bool TESPackage_GetOncePerDay(TESPackage *self);
extern void AIProcess_SetEvalTimer(AIProcess *self, float afTime);

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long uiRefCount;
};
struct BGSObjectInstance {
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
struct EquippedItem {
  BGSObjectInstance Item;
  const BGSEquipSlot *pEquipSlot;
  BGSEquipIndex EquipIndex;
  NiPointer<EquippedItemData> spData;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  // The element releases run in the caller before the buffer is freed.
  __forceinline ~BSScrapArray() {
    if (this->data) {
      T *pitems = static_cast<T *>(this->data);
      const uint32_t n = size;
      for (uint32_t i = 0; i < n; ++i, ++pitems)
        pitems->~T();
      this->Deallocate();
      size = 0;
    }
  }
};
struct CollectEquippedFunc {
  BSScrapArray<EquippedItem> *pitemArray;
};
extern void AIProcess_ForEachEquippedItem_lambda_04b6ef10(AIProcess *, unsigned char, const CollectEquippedFunc &);
extern void ActorEquipManager_UnequipItems(ActorEquipManager *self, Actor *apActor,
                          const BSScrapArray<EquippedItem> &arEquippedItemArray, bool abQueueEquip);

extern __declspec(thread) unsigned int etMemContextS;
struct MemoryTagScope {
  MemoryTagScope(unsigned int auiTag) : uiSavedTag(etMemContextS) { etMemContextS = auiTag; }
  ~MemoryTagScope() { etMemContextS = uiSavedTag; }
  unsigned int uiSavedTag;
};

extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern Actor *TESObjectREFR_pPlayerRefr;
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern float fAIMoveDistanceToRecalcTravelToActor_uValue_str;
extern float fAIMoveDistanceToRecalcTravelPath_uValue_str;

inline float SqrLength(const NiPoint3 &arPoint) {
  return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}
inline bool ModifiedFlag21(const ActorPackage *apPackage) { return (apPackage->iModifiedPackageFlag >> 21) & 1; }

class BGSProcedureTravelExecState {
public:
  virtual ~BGSProcedureTravelExecState();

protected:
  void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse);

  void UpdateActorSpeed(BGSProcessContext &arContext, float afRadius);
  bool GetUseSoftRadius() const;
  const IAIWorldLocation *pDestination;
  const IPackageDataAIWorldLocationHandle *pPackLocData;
  BSTSmartPointer<PathingRequest> spRequest;
  bool bNewPackage;
  bool bDoneClothesChange;
  bool bPreferPreferredPath;
  bool bAtDestination;
  bool bForceSoftRadius;
  bool bForceHardRadius;
  bool bIgnoreHeading;
  bool bSearchForLandingSite;
  bool bAllowWarpingInDialogue;
  bool bTriggeredLandingProcedure;
};

class DestinationReference : public NiPointer<TESObjectREFR> {
public:
  explicit DestinationReference(const ObjectRefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};

// src: PC_PDB_2019 0x140702c70
void BGSProcedureTravelExecState::ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) {
  Actor *pactor = arContext.package->rProcessingActor;
  bNewPackage = false;
  AIProcess *pprocess = pactor->pCurrentProcess;
  if (!pprocess)
    return;
  TESPackage *ppackage = AIProcess_GetPackageThatIsRunning_2(pprocess);
  if (!ppackage)
    return;
  bool bdone;
  if (spRequest && PathingRequest_GetClassType() == PathingRequestFly_GetClassType())
    spRequest.reset();
  const float fradius = pDestination->GetRadius();
  bool bpathFailed = false;
  bool bpathing = false;
  bool bpathComplete = true;
  const int istate = QueryTravelState(pactor);
  DestinationReference spdestRef(pDestination->GetTargetHandle());
  const bool bself = spdestRef && spdestRef == pactor;
  if (Actor_IsImmobile(pactor) ||
      (bAtDestination && (Actor_IsAnimationDriven(pactor) || pDestination->IsAtLocation(pactor) || bself)))
    bdone = true;
  else
    bdone = false;
  bool bpassenger = false;
  if (!bdone) {
    bpassenger = Actor_IsPassengerOnMount(pactor);
    if (abRideHorse && bpassenger)
      bdone = true;
  }
  if (bdone) {
    spRequest.reset();
  } else {
    bAtDestination = bdone = false;
    BSTSmartPointer<BSPathingRequest> spactorCurrentRequest;
    Actor_GetCurrentPathingRequest(pactor, spactorCurrentRequest);
    bool bwithin = false;
    if (spRequest && spRequest.pPtr == spactorCurrentRequest.pPtr) {
      const bool bdestIsActor = spdestRef && AsActor(spdestRef);
      const NiPoint3 diff = spRequest->GoalLocation - *pDestination->GetLocation();
      const float flimit = bdestIsActor ? fAIMoveDistanceToRecalcTravelToActor_uValue_str : fAIMoveDistanceToRecalcTravelPath_uValue_str;
      bwithin = flimit * flimit > SqrLength(diff);
    }
    if (bwithin) {
      bpathComplete = Actor_IsPathingComplete(pactor);
      bpathFailed = Actor_DidPathingFail(pactor);
      bpathing = Actor_IsPathValid(pactor);
      bdone = bAtDestination = bpathComplete && !bpathFailed;
    }
    if (bTriggeredLandingProcedure)
      bTriggeredLandingProcedure = !IsFlying(pactor);
  }
  if (!bdone && !bTriggeredLandingProcedure) {
    if ((bpathComplete || bpathFailed) && !bAtDestination) {
      if (bpathFailed) {
        spRequest.reset();
        Actor_SetAllowWarpOnFailureInDialogue(pactor, bAllowWarpingInDialogue);
        Actor_InitiateMovementBlockedPackage(pactor);
        return;
      }
      if (Actor_IsInSittingSleepingState(pactor, false)) {
        TravelMethods(pactor)->notify249(pactor);
        return;
      }
      if (!Actor_IsInSittingSleepingState(pactor, false)) {
        if (IsFlying(pactor)) {
          TESObjectREFR *pdestRef = spdestRef;
          if (pdestRef) {
            if (!TESObjectREFR_IsSkyMarker(pdestRef)) {
              if (pactor->nFlyState == 2) {
                Actor_InitiateLandingPackage(pactor, pdestRef, false, bSearchForLandingSite, false, false);
                bTriggeredLandingProcedure = true;
              } else {
                TravelMethods(pactor)->notify249(pactor);
              }
            }
          } else if (pPackLocData) {
            Actor_InitiateLandingPackageAtLocation(pactor, pPackLocData->GetPackageLocation(), false, bSearchForLandingSite, false);
          }
          return;
        }
        if (!BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse) && !bpassenger && !bself) {
          if (BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)) {
            BGSProcedureTravelExecState *pstate = arContext.state;
            {
              MemoryTagScope tag(0x4a);
              UpdateActorSpeed(arContext, fradius);
              spRequest = new PathingRequest;
              Actor_BuildRequest_TESObjectCELL(pactor, spRequest, *pDestination->GetLocation(), pDestination->GetCell(),
                            pDestination->GetWorldSpace(), fradius, 0, false);
            }
            if (pDestination->HasAngle() && !bIgnoreHeading) {
              const float fangle = pDestination->GetAngle();
              spRequest->SetAngleToFace(fangle, pDestination->GetAngleTolerance());
            }
            spRequest->SetGoalType(GetUseSoftRadius());
            spRequest->SetPreferPreferredPath(pstate->bPreferPreferredPath);
            if (TravelMethods(pactor)->query90(pactor) && pDestination->unresolved_vfunc_l20())
              spRequest->ucGoalClientData |= 0x10;
            if (!Actor_SetPathfindingGoal_BSTSmartPointer(pactor, spRequest))
              return;
            AIProcess_SetLastSeenLocation(pprocess, *pDestination->GetLocation());
            bpathFailed = Actor_DidPathingFail(pactor);
            bpathComplete = Actor_IsPathingComplete(pactor);
            bdone = (bpathComplete || pactor == TESObjectREFR_pPlayerRefr) && bAtDestination;
          }
        }
      }
    }
    if (bpathing && !bdone && !bself && !Actor_IsInSittingSleepingState(pactor, false) && BGSAIOperationsMeter_CheckPermissionForPathing(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter) &&
        pDestination->unresolved_vfunc_l12()) {
      const NiPoint3 *plast = AIProcess_GetLastSeenLocation(pprocess);
      if (plast) {
        const bool bdestIsActor = spdestRef && AsActor(spdestRef);
        const NiPoint3 last = *plast;
        NiPoint3 diff = last;
        diff -= *pDestination->GetLocation();
        const float flimit = bdestIsActor ? fAIMoveDistanceToRecalcTravelToActor_uValue_str : fAIMoveDistanceToRecalcTravelPath_uValue_str;
        if (SqrLength(diff) > flimit * flimit || (!bAtDestination && bpathComplete)) {
          if (!BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse)) {
            MemoryTagScope tag(0x4a);
            BGSAIOperationsMeter_LogPathing(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter);
            UpdateActorSpeed(arContext, fradius);
            spRequest = new PathingRequest;
            Actor_BuildRequest_TESObjectCELL(pactor, spRequest, *pDestination->GetLocation(), pDestination->GetCell(),
                          pDestination->GetWorldSpace(), fradius, 0, false);
            spRequest->SetGoalType(GetUseSoftRadius());
            spRequest->SetPreferPreferredPath(bPreferPreferredPath);
            if (pDestination->HasAngle() && !bIgnoreHeading)
              spRequest->SetAngleToFace(pDestination->GetAngle(), pDestination->GetAngleTolerance());
            if (TravelMethods(pactor)->query90(pactor) && pDestination->unresolved_vfunc_l20())
              spRequest->ucGoalClientData |= 0x10;
            if (!Actor_SetPathfindingGoal_BSTSmartPointer(pactor, spRequest))
              return;
            AIProcess_SetLastSeenLocation(pprocess, *pDestination->GetLocation());
            bpathFailed = Actor_DidPathingFail(pactor);
            bpathComplete = Actor_IsPathingComplete(pactor);
          }
        }
      }
    }
    if (bdone) {
      if (!Actor_IsPathing(pactor))
        BGSProcessContext_SetNodeSucceeded(&arContext);
    } else if (Actor_IsInSittingSleepingState(pactor, false)) {
      TravelMethods(pactor)->notify249(pactor);
    }
    if (bself) {
      if (!Actor_IsInSittingSleepingState(pactor, false))
        Actor_StopMoving(pactor, 1.0f);
      bAtDestination = bself;
    }
    return;
  }
  if (!AIProcess_GetPackageIdleDone(pprocess))
    AIProcess_ResetPackageIdleTimer(pprocess);
  if (GetActorFlag22(pactor) && !bIgnoreHeading && pDestination->HasAngle() && istate == 0 &&
      !AIProcess_GetForceRotate(pprocess) && AIProcess_GetCurrentHeadTrackType(pactor->pCurrentProcess) == 0) {
    Actor_RequestRotate(pactor, pDestination->GetAngle(), pDestination->GetAngleTolerance());
  }
  if (ppackage->GetPackFlag1() && !TESPackage_GetOncePerDay(ppackage))
    AIProcess_SetEvalTimer(pprocess, 0.0f);
  const ActorPackage *pcurrent = pprocess->CurrentPackage.pPackage ? &pprocess->CurrentPackage : 0;
  if (!bDoneClothesChange && pcurrent && ModifiedFlag21(pcurrent)) {
    bDoneClothesChange = true;
    BSScrapArray<EquippedItem> itemArray;
    CollectEquippedFunc collectA = {&itemArray};
    AIProcess_ForEachEquippedItem_lambda_04b6ef10(pactor->pCurrentProcess, 0x2b, collectA);
    CollectEquippedFunc collectB = {&itemArray};
    AIProcess_ForEachEquippedItem_lambda_04b6ef10(pactor->pCurrentProcess, 0x2c, collectB);
    ActorEquipManager_UnequipItems(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, pactor, itemArray, false);
  }
  BGSProcessContext_SetNodeSucceeded(&arContext);
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")
