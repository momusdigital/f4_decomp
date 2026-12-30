// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include "shared/BGSTypedItem.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BGSAIWorldLocation.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "ActorPackage.h"
#include "AIProcess.h"
#include "shared/IAIWorldLocationHandle.h"
#include "NiAVObject.h"
#include "types/BGSProcedureUseIdleMarkerExecState.h"
#include "types/BSPathingSolution.h"
#include "types/BSActorPathingMessageQueue.h"
#include "Actor.h"
#include "types/ActorPackageData.h"
#include "types/IAITarget.h"
#include "types/PackageTarget.h"
#include "types/BGSProcedureSitSleepExecState.h"
#include "types/PathingRequest.h"
#include "types/CustomActorPackageData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESPackage.h"
#include "types/BSActorPathingMessage.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/IBSTCreator.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x1406ec780  shared/ai/BGSProcedurePatrol.cpp:567
namespace ns_BGSProcedurePatrol_ProcessHigh {
class Actor;
class AIProcess;
class TESObjectREFR;
class BGSProcessContext;

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

class TESFormBase {
public:
  virtual ~TESFormBase();
  virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4(); virtual void formVf5();
  virtual void formVf6(); virtual void formVf7(); virtual void formVf8(); virtual void formVf9(); virtual void formVf10();
  virtual void formVf11(); virtual void formVf12(); virtual void formVf13(); virtual void formVf14();
  virtual void formVf15(); virtual void formVf16(); virtual void formVf17(); virtual void formVf18();
  virtual void formVf19(); virtual void formVf20(); virtual void formVf21(); virtual void formVf22();
  virtual void formVf23(); virtual void formVf24(); virtual void formVf25(); virtual void formVf26();
  virtual void formVf27(); virtual void formVf28(); virtual void formVf29(); virtual void formVf30();
  virtual void formVf31(); virtual void formVf32(); virtual void formVf33(); virtual void formVf34();
  virtual void formVf35(); virtual void formVf36(); virtual void formVf37(); virtual void formVf38();
  virtual void formVf39(); virtual void formVf40(); virtual void formVf41(); virtual void formVf42();
  virtual void formVf43(); virtual void formVf44(); virtual void formVf45(); virtual void formVf46();
  virtual void formVf47(); virtual void formVf48(); virtual void formVf49(); virtual void formVf50();
  virtual void formVf51(); virtual void formVf52(); virtual void formVf53(); virtual void formVf54();
  virtual void formVf55(); virtual void formVf56(); virtual void formVf57(); virtual void formVf58();
  virtual void formVf59(); virtual void formVf60(); virtual void formVf61(); virtual void formVf62();
  virtual void formVf63(); virtual void formVf64(); virtual void formVf65(); virtual void formVf66();
  virtual void formVf67(); virtual void formVf68(); virtual void formVf69(); virtual void formVf70();
  virtual void formVf71(); virtual void formVf72(); virtual void formVf73(); virtual void formVf74();
  virtual void formVf75(); virtual void formVf76(); virtual void formVf77(); virtual void formVf78();
  virtual void formVf79(); virtual void formVf80(); virtual void formVf81(); virtual void formVf82();
  virtual void formVf83(); virtual void formVf84(); virtual void formVf85(); virtual void formVf86();
  virtual void formVf87(); virtual void formVf88(); virtual void formVf89(); virtual void formVf90();
  virtual void formVf91(); virtual void formVf92(); virtual void formVf93(); virtual void formVf94();
  virtual void formVf95(); virtual void formVf96(); virtual void formVf97(); virtual void formVf98();
  virtual void formVf99(); virtual void formVf100(); virtual void formVf101(); virtual void formVf102();
  virtual void formVf103(); virtual void formVf104(); virtual void formVf105(); virtual void formVf106();
  virtual void formVf107(); virtual void formVf108(); virtual void formVf109(); virtual void formVf110();
  virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
  virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
  virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
  virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
  virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
  virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
  virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
  virtual void formVf139();
  virtual NiAVObject *Get3D() const;
  virtual void refrVf141(); virtual void refrVf142(); virtual void refrVf143(); virtual void refrVf144();
  virtual void refrVf145(); virtual void refrVf146(); virtual void refrVf147(); virtual void refrVf148();
  virtual void refrVf149(); virtual void refrVf150(); virtual void refrVf151(); virtual void refrVf152();
  virtual void refrVf153(); virtual void refrVf154(); virtual void refrVf155(); virtual void refrVf156();
  virtual void refrVf157(); virtual void refrVf158(); virtual void refrVf159(); virtual void refrVf160();
  virtual void refrVf161(); virtual void refrVf162(); virtual void refrVf163(); virtual void refrVf164();
  virtual void refrVf165(); virtual void refrVf166(); virtual void refrVf167(); virtual void refrVf168();
  virtual void refrVf169(); virtual void refrVf170(); virtual void refrVf171(); virtual void refrVf172();
  virtual void refrVf173(); virtual void refrVf174(); virtual void refrVf175(); virtual void refrVf176();
  virtual void refrVf177(); virtual void refrVf178(); virtual void refrVf179(); virtual void refrVf180();
  virtual void refrVf181(); virtual void refrVf182(); virtual void refrVf183(); virtual void refrVf184();
  virtual void refrVf185(); virtual void refrVf186(); virtual void refrVf187(); virtual void refrVf188();
  virtual void refrVf189(); virtual void refrVf190(); virtual void refrVf191(); virtual void refrVf192();
  virtual void refrVf193(); virtual void refrVf194(); virtual void refrVf195(); virtual void refrVf196();
  virtual void refrVf197(); virtual void refrVf198(); virtual void refrVf199(); virtual void refrVf200();
  virtual void refrVf201(); virtual void refrVf202(); virtual void refrVf203(); virtual void refrVf204();
  virtual void refrVf205(); virtual void refrVf206(); virtual void refrVf207(); virtual void refrVf208();
  virtual void refrVf209(); virtual void refrVf210(); virtual void refrVf211(); virtual void refrVf212();
  virtual void refrVf213(); virtual void refrVf214(); virtual void refrVf215(); virtual void refrVf216();
  virtual void refrVf217(); virtual void refrVf218(); virtual void refrVf219(); virtual void refrVf220();
  virtual void refrVf221(); virtual void refrVf222(); virtual void refrVf223(); virtual void refrVf224();
  virtual void refrVf225(); virtual void refrVf226(); virtual void refrVf227(); virtual void refrVf228();
  virtual void refrVf229(); virtual void refrVf230(); virtual void refrVf231(); virtual void refrVf232();
  virtual void refrVf233(); virtual void refrVf234(); virtual void refrVf235(); virtual void refrVf236();
  virtual void refrVf237(); virtual void refrVf238(); virtual void refrVf239(); virtual void refrVf240();
  virtual void refrVf241(); virtual void refrVf242(); virtual void refrVf243(); virtual void refrVf244();
  virtual void refrVf245(); virtual void refrVf246(); virtual void refrVf247(); virtual void refrVf248();
  virtual void InitiateGetUpPackage();
  char formState[0x18];
};
class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
  char referenceState[0xf8];
  bool IsSkyMarker() const;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &arPointer) : m_pObject(arPointer.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  T &operator*() const { return *m_pObject; }
};
template <class T, class Handle> class BSPointerHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &aRhs) const { return this->iBits == aRhs.iBits; }
  NiPointer<T> get() const {
    NiPointer<T> spPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spPointer);
    return spPointer;
  }
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > getSmartPointer() const {
    return BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> >(*this);
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum SIT_SLEEP_STATE {
  kSitSleep_WaitingForSitAnim = 2,
  kSitSleep_IsSitting = 3,
  kSitSleep_WaitingForSleepAnim = 6,
  kSitSleep_IsSleeping = 7
};
enum FLY_STATE { kFly_None = 0, kFly_Cruising = 2, kFly_Perching = 5 };
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void moveVf1(); virtual void moveVf2(); virtual void moveVf3(); virtual void moveVf4(); virtual void moveVf5();
  virtual void moveVf6(); virtual void moveVf7(); virtual void moveVf8(); virtual void moveVf9(); virtual void moveVf10();
  virtual void moveVf11(); virtual void moveVf12(); virtual void moveVf13(); virtual void moveVf14();
  virtual void moveVf15(); virtual void moveVf16(); virtual void moveVf17(); virtual void moveVf18();
  virtual void moveVf19(); virtual void moveVf20(); virtual void moveVf21(); virtual void moveVf22();
  virtual void moveVf23(); virtual void moveVf24(); virtual void moveVf25(); virtual void moveVf26();
  virtual void moveVf27(); virtual void moveVf28(); virtual void moveVf29(); virtual void moveVf30();
  virtual void moveVf31(); virtual void moveVf32(); virtual void moveVf33(); virtual void moveVf34();
  virtual void moveVf35();
  virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};
class ActorState : public IMovementState {
public:
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
  unsigned int nLifeState : 4;
  unsigned int nKnockState : 4;
  unsigned int nMeleeAttackState : 3;
  unsigned int stateFlags2;
  FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }
  bool IsFlying() const { return GetFlyState() != kFly_None && GetFlyState() != kFly_Perching; }
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  long uiRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
  const BSTSmartPointer &operator=(T *apRhs);
  operator T *() const { return pPtr; }
};
class Actor : public TESObjectREFR, public ActorState {
public:
  char actorData[0x1c8];
  AIProcess *pCurrentProcess;
  bool CanMove() const;
  bool CanFly() const;
  void StartFlight(FLY_STATE aeState);
  bool IsInSittingSleepingState(bool abIncludeMount);
  void InitiateLandingPackage(TESObjectREFR *apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest,
                              bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
};
extern bool Actor_GetCurrentPathingRequest(const Actor *self, BSTSmartPointer<PathingRequest> &aspRetPathingRequest);
extern bool Actor_IsPathing(const Actor *self);
extern bool Actor_IsPathValid(const Actor *self);
extern bool Actor_DoesFly(const Actor *self);

class AIProcess {
public:
  ObjectRefHandle GetCurrentFurniture() const;
  ObjectRefHandle GetOccupiedFurniture() const;
};
class PatrolActorPackageData {
public:
  enum PATROL_STATE { kNone = 0, kTravelToRef = 1, kTravelingToNextRef = 2, kAtRef = 3 };
  void *vtbl;
  PATROL_STATE eState;
  ObjectRefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
  bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
};
class BGSPackageDataBool : public IPackageData {
public:
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureSitSleepExecState {
public:
  void Process(BGSProcessContext &arContext);
};
class BGSProcedureTreeExecStateFactory {
public:
  static void DestroySafe(IProcedureTreeExecState *apExecState);
};
class BGSProcedurePatrolExecState {
public:
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  BGSProcedureUseIdleMarkerExecState* pIdleMarkerState;
  BGSProcedureSitSleepExecState *pSitSleepState;
  char travelState[0x20];
  BSTSmartPointer<PathingRequest> spCurrentRequest;
  PathingRequest* pRequestState;
  BSPathingSolution* pBuiltRequests;
  char queueState[0x10];
  BSActorPathingMessageQueue* pBuildQueue;
  bool bComplete;
  bool bAtRef;
  bool bStartFlight;
  bool IsBuildQueueEmpty() const { return pBuildQueue == 0; }

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const;
};
class TESQuest;
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESQuest* pQuest;
  BGSPackageDataList *PackageData;
  char processState[0x1b];
  bool bProcedureControlsSpeedAtPathEnd;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  BGSProcedurePatrolExecState *pExecState;
  BGSPackageDataList &GetPackageDataList() const { return *pData->PackageData; }
  void SetNodeFailed();
};
class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
  BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> &arRef, float afRadius, float afZRadius);
  virtual bool IsRefAt(TESObjectREFR *apThatRef) const;
  char refRadiusState[0x10];
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1(); virtual void procVf2(); virtual void procVf3(); virtual void procVf4(); virtual void procVf5();
  virtual void procVf6(); virtual void procVf7(); virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern float fAIPatrolHysteresisWidth_uValue_str;
extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(BGSProcedureBase::ParameterArray *self, unsigned int aiIndex,
                                   BGSPackageDataList &aPackageDataList);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
  bool GetParamBool(BGSProcessContext &arContext, unsigned int aiIndex) const {
    BGSPackageDataBool *pParam = static_cast<BGSPackageDataBool *>(
        BGSProcedureBase_ParameterArray_GetParam_2(const_cast<ParameterArray *>(&Params), aiIndex, arContext.GetPackageDataList()));
    if (pParam)
      return pParam->bValue;
    return false;
  }
  void ProcessHigh(BGSProcessContext &arContext) const;
  void AtRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void StartAtRefBehavior(BGSProcessContext &arContext) const;
  void StartTravelToRef(BGSProcessContext &arContext, bool abRideHorse, bool abImperative) const;
  void TravelingToNextRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext &arContext, bool abPathRepeatableC) const;
  bool UpdateBuildQueue(BGSProcessContext &arContext, const TESObjectREFR &arCurrentPatrolReferenceC,
                        bool abPathRepeatableC) const;
  bool ShouldPathThroughReference(BGSProcessContext &arContext, const TESObjectREFR &arReferenceC) const;
  bool StartUsingQueuedBuiltPath(BGSProcessContext &arContext, bool abRideHorseC) const;
  void ClearBuildQueueAndRequests(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ec780
void BGSProcedurePatrol::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->rProcessingActor;
  BGSProcedurePatrolExecState *pState = arContext.pExecState;
  AIProcess *pProcess = pActor->pCurrentProcess;
  if (!pProcess)
    return;
  if (pActor->DoGetSitSleepState() == 0 && !pActor->CanMove())
    return;
  PatrolActorPackageData *pPatrolData = pState->pPatrolData;
  if (!pPatrolData) {
    arContext.SetNodeFailed();
    return;
  }
  if (pState->bStartFlight) {
    if (pActor->CanFly()) {
      if (pActor->Get3D()) {
        pActor->StartFlight(kFly_Cruising);
        pState->bStartFlight = false;
      }
      return;
    }
    pState->bStartFlight = false;
  }
  bool bRideHorse = GetParamBool(arContext, 4);
  if (pState->bAtRef) {
    AtRef(arContext, bRideHorse);
  } else if (pState->pSitSleepState) {
    if (pPatrolData->GetCurrentReference() == pProcess->GetOccupiedFurniture() &&
        (pActor->DoGetSitSleepState() == kSitSleep_WaitingForSitAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSitting ||
         pActor->DoGetSitSleepState() == kSitSleep_WaitingForSleepAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSleeping)) {
      BGSProcedureTreeExecStateFactory::DestroySafe(reinterpret_cast<IProcedureTreeExecState *>(pState->pSitSleepState));
      pState->pSitSleepState = 0;
      StartAtRefBehavior(arContext);
    } else {
      pState->pSitSleepState->Process(arContext);
      BSTSmartPointer<PathingRequest> spactorCurrentRequest;
      Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
      pState->spCurrentRequest = spactorCurrentRequest.pPtr;
    }
  } else {
    if (pPatrolData->eState == PatrolActorPackageData::kNone) {
      StartProcedure(arContext);
      if (pState->pPatrolData->QHasPatrolPoints())
        pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
    }
    if (pActor->IsInSittingSleepingState(false) &&
        !(pPatrolData->GetCurrentReference() == pProcess->GetCurrentFurniture())) {
      pActor->InitiateGetUpPackage();
    } else if (!(pState->spCurrentRequest && Actor_IsPathing(pActor) && !Actor_IsPathValid(pActor))) {
      if (pPatrolData->eState != PatrolActorPackageData::kTravelToRef) {
        BSTSmartPointer<PathingRequest> spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
        if (!spactorCurrentRequest || spactorCurrentRequest != pState->spCurrentRequest)
          StartTravelToRef(arContext, GetParamBool(arContext, 4), true);
      }
      if (Actor_DoesFly(pActor)) {
        NiPointer<TESObjectREFR> spref = pPatrolData->GetCurrentReference().get();
        if (spref) {
          if (spref->IsSkyMarker()) {
            if (pActor->GetFlyState() != kFly_Cruising) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              pActor->InitiateGetUpPackage();
              return;
            }
          } else {
            if (pActor->IsFlying()) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              if (pActor->GetFlyState() == kFly_Cruising)
                pActor->InitiateLandingPackage(spref, false, false, false, false);
              else
                pActor->InitiateGetUpPackage();
              return;
            }
          }
        }
      }
      if (pState->pPatrolData->QHasPatrolPoints()) {
        switch (pPatrolData->eState) {
        case PatrolActorPackageData::kTravelToRef: {
          BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref =
              pPatrolData->GetCurrentReference().getSmartPointer();
          bool bRepeatable = GetParamBool(arContext, 2);
          float fRadiusPadding = fAIPatrolHysteresisWidth_uValue_str;
          BGSAIWorldLocationRefRadius tempDest(spref, pState->GetPatrolPointRadius() + fRadiusPadding, 180.0f);
          bool bTravel = true;
          if (spref && tempDest.IsRefAt(pActor)) {
            if (!pState->pBuildQueue) {
              CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
              bTravel = pState->IsBuildQueueEmpty();
            } else if (UpdateBuildQueue(arContext, *spref, bRepeatable) && !pState->pBuiltRequests) {
              bTravel = false;
            }
            if (bTravel && !pState->pBuiltRequests && ShouldPathThroughReference(arContext, *spref)) {
              pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, true);
              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                  pPatrolData->GetCurrentReference(), spref);
            }
          }
          if (bTravel) {
            if (pState->pBuiltRequests) {
              StartUsingQueuedBuiltPath(arContext, bRideHorse);
              ClearBuildQueueAndRequests(arContext);
              if (pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, false))
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
            } else {
              StartTravelToRef(arContext, bRideHorse, false);
            }
          }
          break;
        }
        case PatrolActorPackageData::kTravelingToNextRef:
          TravelingToNextRef(arContext, bRideHorse);
          break;
        case PatrolActorPackageData::kAtRef:
          AtRef(arContext, bRideHorse);
          break;
        }
      }
    }
  }
  if (!pState->bComplete)
    arContext.pData->bProcedureControlsSpeedAtPathEnd = true;
}
}   // namespace ns_BGSProcedurePatrol_ProcessHigh

// @f4 0x1406ed110  shared/ai/BGSProcedurePatrol.cpp:1057
namespace ns_BGSProcedurePatrol_StartAtRefBehavior {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// A BSTArray of event sinks on the heap allocator.
struct Unknown6ED110SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// A form with bounds.  src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESForm {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}




// The per-actor data of a patrol package.  src: PC_PDB_2019 PatrolActorPackageData
class PatrolActorPackageData : public ActorPackageData {
public:
    // src: PC_PDB_2019 PatrolActorPackageData::PATROL_STATE
    enum PATROL_STATE {
    };

    // src: f4decomp_symbols.json (PatrolActorPackageData::GetCurrentReference)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();

    PATROL_STATE eState;
    float fCurrentTimeAtReference;
};

class TESQuest;
class IVisitProcedures;

// src: PC_PDB_2019 BGSProcessParams
struct BGSProcessParams {
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    ActorPackage& rActorPackage;
    IVisitProcedures& rVisitor;
};

// The state of a running patrol.  src: PC_PDB_2019 BGSProcedurePatrolExecState
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
};

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// A patrol procedure.  src: PC_PDB_2019 BGSProcedurePatrol
class BGSProcedurePatrol {
protected:
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
};

// Starts waiting at the current patrol point; the idle timer is cleared unless the point is a form of type 0x31.
// src: PC_PDB_2019 0x1406ed110
void BGSProcedurePatrol::StartAtRefBehavior(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.rParams.rProcessingActor;
    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    AIProcess* pProcess = rActor.pCurrentProcess;
    if (pProcess) {
        rExecState.pPatrolData->fCurrentTimeAtReference = 0.0f;
        rExecState.pPatrolData->eState = static_cast<PatrolActorPackageData::PATROL_STATE>(3);
        rActor.ClearLookAtTarget();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = rExecState.pPatrolData->GetCurrentReference();
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        if (!spref || spref->data.pObjectReference->formType != 0x31) {
            pProcess->SetIdleTimer(0.0f);
        }
    }
}
}   // namespace ns_BGSProcedurePatrol_StartAtRefBehavior

// @f4 0x1406ed1d0  shared/ai/BGSProcedurePatrol.cpp:938
namespace ns_BGSProcedurePatrol_TravelingToNextRef {
class Actor;
class BGSProcedurePatrol;
class PatrolPathQueue;


class TESBoundObject {};

class TESFurniture : public TESBoundObject {
public:
    bool CanSleepOn();
};

class TESObjectREFR {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    bool IsFurniture() const;

    unsigned char referenceBases[0x20];
    BSHandleRefObject handleRefObject;
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {
public:
    unsigned char actorData[0x218];
    AIProcess* currentProcess;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    template <class Handle>
    explicit NiPointer(const Handle& handle);
    ~NiPointer() {
        if (ptr)
            ptr->handleRefObject.DecRefCount();
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int INDEX_BITS, unsigned int GENERATION_BITS>
class BSUntypedPointerHandle {
    uint32_t handle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>&, NiPointer<T>&);
};

template <class T>
template <class Handle>
NiPointer<T>::NiPointer(const Handle& handle) : ptr(nullptr) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

class PatrolActorPackageData {
public:
    ObjectRefHandle GetCurrentReference();
    bool SetNextReferenceForPatrol(bool repeatPatrol, bool skipQueuedPath);
};

class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
    virtual bool IsRefAt(TESObjectREFR*) const;
};

class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>&, float radius, float height);
    bool IsRefAt(TESObjectREFR*) const override;

private:
    ObjectRefHandle reference;
    float radius;
    float height;
    float angleTolerance;
    bool checkHeading;
};

class IAITarget {
public:
    virtual ~IAITarget();
};

class BGSPackageDataBool : public IPackageData {
public:
    unsigned char valueFlags;
};

enum PACK_TARG_TYPE { PACK_TARG_REFERENCE };

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);
};

class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
    void* worldLocation;
    PackageTarget* target;
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
    void InitSit(IAITarget*);
    void InitSleep(IAITarget*);
};

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

public:
    virtual ~BGSProcedurePatrolExecState();

protected:
    float GetPatrolPointRadius() const;

private:
    float patrolPointRadius;
    PatrolActorPackageData* patrolData;
    IProcedureTreeExecState* travelState;
    BGSProcedureSitSleepExecState* furnitureState;
    BGSPackageDataRef furnitureTarget;
    BSTSmartPointer<BSPathingRequest> travelRequest;
    BSTSmartPointer<BSPathingRequest> queuedRequest;
    PatrolPathQueue* builtPathQueue;
    unsigned char otherPathingState[0x18];
    bool pathingActive;
    bool atReference;
};

class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;
    TESQuest* pQuest;
    const BGSPackageDataList* PackageData;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    BGSProcessParams* data;
    BGSProcedurePatrolExecState* execState;
};

class BSFixedString {
public:
    const char* text;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create();
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int&, uint64_t, unsigned int);
}

template <class K, class Creator, unsigned int Capacity, template <class> class Singleton>
class BSTFactoryManager {
public:
    struct Entry {
        K key;
        Creator* creator;
        Entry* next;
    };

    Entry* FindEntry(const K& key, unsigned int hash) const {
        if (entries) {
            Entry* entry = entries + ((entryCount - 1) & hash);
            if (entry && entry->next) {
                const char* name = key.text;
                do {
                    if (entry->key.text == name)
                        break;
                    entry = entry->next;
                    if (entry && entry == endEntry)
                        return nullptr;
                } while (entry);
                return entry;
            }
        }
        return nullptr;
    }

private:
    unsigned char tableData[0xc];
    unsigned int entryCount;
    unsigned char freeEntryData[8];
    Entry* endEntry;
    Entry inlineEntries[Capacity];
    Entry* entries;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    ProcedureExecStateFactory;
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
extern const float fAIPatrolHysteresisWidth_uValue_str;
extern const float real_43340000;

void* PackageDataArray_GetAt(void*, unsigned int, void*);

struct ParameterArray {
    uint64_t* ParametersA_pBuffer;
    unsigned char arrayData[0x10];
    bool bPointerMode;

    bool GetRepeatPatrol(const BGSPackageDataList* dataList) {
        const BGSPackageDataBool* repeat = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt(this, 2, const_cast<BGSPackageDataList*>(dataList)));
        return repeat ? (repeat->valueFlags & 2) != 0 : false;
    }
};

bool Actor_GetCurrentPathingRequest(const Actor*, BSTSmartPointer<BSPathingRequest>&); // GetCurrentPathingRequest
bool Actor_DidPathingFail(const Actor*); // DidPathingFail
bool Actor_IsPathingComplete(const Actor*); // IsPathingComplete
void SetDesiredMoveModeAndPathingSpeed_AIProcess(Actor*, AIProcess*, BSPathingRequest*, float distanceSq, float arrivalRadius); // UpdateMovementMode

class BGSProcedurePatrol {
public:
    virtual ~BGSProcedurePatrol();

protected:
    void TravelingToNextRef(BGSProcessContext&, bool) const;
    void StartTravelToRef(BGSProcessContext&, bool, bool) const;
    void StartAtRefBehavior(BGSProcessContext&) const;
    bool UpdateBuildQueue(BGSProcessContext&, const TESObjectREFR&, bool) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext&, bool) const;
    void ClearBuildQueueAndRequests(BGSProcessContext&) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext&, bool) const;

private:
    mutable ParameterArray packageData;
};

// src: reasoned name from the patrol procedure and its travel-phase callees
void BGSProcedurePatrol::TravelingToNextRef(BGSProcessContext& arContext, bool abRideHorse) const {
    BGSProcedurePatrolExecState& state = *arContext.execState;
    Actor* actor = arContext.data->rProcessingActor;
    BSTSmartPointer<BSPathingRequest> spactorRequest;
    Actor_GetCurrentPathingRequest(actor, spactorRequest);
    if (state.travelRequest.get() == spactorRequest.get() && Actor_DidPathingFail(actor)) {
        StartTravelToRef(arContext, abRideHorse, false);
    } else if (AIProcess* process = actor->currentProcess) {
        NiPointer<TESObjectREFR> spref(state.patrolData->GetCurrentReference());

        if (TESObjectREFR* patrolPoint = spref.get()) {
            const float radius = state.GetPatrolPointRadius();
            const float distanceSq = actor->GetDistanceSqFromReference(patrolPoint, false, false, true);
            SetDesiredMoveModeAndPathingSpeed_AIProcess(actor, process, nullptr, distanceSq, radius);
            if (spref.get() && spref.get()->IsFurniture() && !state.furnitureState) {
                TESFurniture* furniture = static_cast<TESFurniture*>(spref.get()->baseObject);
                ProcedureExecStateFactory& factory = BSTSingletonImplicit<ProcedureExecStateFactory>::QInstance();
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState.text), 0);
                ProcedureExecStateFactory::Entry* entry = factory.FindEntry(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState, hash);
                IBSTCreator<IProcedureTreeExecState>* creator = entry ? entry->creator : nullptr;
                BGSProcedureSitSleepExecState* furnitureState =
                    creator ? static_cast<BGSProcedureSitSleepExecState*>(creator->Create()) : nullptr;
                PackageTarget* target = state.furnitureTarget.target;
                state.furnitureState = furnitureState;
                target->SetTargType(PACK_TARG_REFERENCE);
                target->SetTargReference(spref.get());
                if (furniture->CanSleepOn())
                    state.furnitureState->InitSleep(&state.furnitureTarget);
                else
                    state.furnitureState->InitSit(&state.furnitureTarget);
            }
        }

        if (!state.furnitureState) {
            if (spref.get() && state.pathingActive) {
                ParameterArray& patrolParameters = packageData;
                const bool repeatPatrol = patrolParameters.GetRepeatPatrol(arContext.data->PackageData);
                const bool clearQueue = !UpdateBuildQueue(arContext, *spref.get(), repeatPatrol);
                bool startedTravel = false;
                const bool pathingComplete = Actor_IsPathingComplete(actor);

                if (pathingComplete) {
                    if (state.builtPathQueue && state.patrolData->SetNextReferenceForPatrol(repeatPatrol, false)) {
                        StartUsingQueuedBuiltPath(arContext, abRideHorse);
                        startedTravel = true;
                        goto rebuildQueue;
                    }
                    if (!state.builtPathQueue)
                        goto advancePatrol;
                } else {
                    bool atReference;
                    {
                        const float arrivalPadding = fAIPatrolHysteresisWidth_uValue_str;
                        const float radius = state.GetPatrolPointRadius() + arrivalPadding;
                        BGSAIWorldLocationRefRadius tempDest(spref, radius, real_43340000);
                        atReference = tempDest.IsRefAt(actor);
                    }
                    if (!atReference)
                        goto finishPatrol;
                }

                if (!state.queuedRequest.get()) {
                advancePatrol:
                    const bool repeat = patrolParameters.GetRepeatPatrol(arContext.data->PackageData);
                    if (state.patrolData->SetNextReferenceForPatrol(repeat, true)) {
                        StartTravelToRef(arContext, abRideHorse, false);
                        startedTravel = true;
                        goto rebuildQueue;
                    } else if (pathingComplete) {
                        state.atReference = true;
                        arContext.SetNodeSucceeded();
                        goto rebuildQueue;
                    }
                }

            finishPatrol:
                if (clearQueue) {
                rebuildQueue:
                    ClearBuildQueueAndRequests(arContext);
                    if (startedTravel)
                        CreateQueueAndBuildPathToNextAndPathToFuture(arContext, repeatPatrol);
                }
            } else if (Actor_IsPathingComplete(actor)) {
                StartAtRefBehavior(arContext);
            }
        }
    }
}
}   // namespace ns_BGSProcedurePatrol_TravelingToNextRef

// @f4 0x1406ed620  shared/ai/BGSProcedurePatrol.cpp:1085
namespace ns_BGSProcedurePatrol_AtRef {
// src: PC_PDB_2019 0x1406ed620

class TESObjectREFR;
class AIProcess;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};



template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspPointer);
};


class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESBoundObject* pObjectReference;
    char pade8[0x110 - 0xE8];
};


class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetFurnitureState() const; // +0x120
    uint32_t uiStateFlags;
    uint32_t pad0c;
    unsigned int GetSitSleepState() const { return (uiStateFlags >> 14) & 7; }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool IsCloseTo(const BSPathingLocation& arOther, float afDistance) const;
    char pad00[0x2A];
    uint8_t ucFlags;
    char pad2b[0x5];
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    long uiRefCount;
    char pad0c[0x58 - 0xC];
    BSPathingLocation kGoal;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
    const BSTSmartPointer& operator=(T* apPtr);
    void Reset()
    {
        T* p = pPtr;
        if (p) {
            pPtr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

class TESQuest;
class BGSProcessParams
{
public:
    Actor* pActor;
    TESQuest* pad08;
    BGSPackageDataList* pDataList;
    void* pCleanUp;
    void* pad20;
    float fTimeDelta;
};

class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();
    bool SetNextReferenceForPatrol(bool abLoop, bool abReverse);
    char pad00[0xC];
    float fTimeAtPoint;
};

struct ProcedureCleanUpContext
{
    Actor* pActor;
    void* pCleanUp;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(ProcedureCleanUpContext& arContext);
};

class BGSProcessContext;

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abFlag);
    void Process(BGSProcessContext& arContext);
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
    friend class BGSProcedurePatrol;
protected:
    float GetPatrolPointRadius() const;
public:
    char pad08[0x8];
    PatrolActorPackageData* pPatrolData;              // +10
    BGSProcedureUseIdleMarkerExecState* pIdleState;   // +18
    char pad20[0x48 - 0x20];
    BSTSmartPointer<PathingRequest> spPathRequest;    // +48
    char pad50[0x8];
    BSPathingSolution* pQueuedPath;                                // +58
    char pad60[0x70 - 0x60];
    BSActorPathingMessageQueue* pPendingRequest;                            // +70
    char pad78;
    bool bAtPatrolPoint;                              // +79
};

class BGSProcessContext
{
public:
    BGSPackageDataList* GetDataList() const { return rParams.pDataList; }
    BGSProcessParams& rParams;
    BGSProcedurePatrolExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};


template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xC];
    unsigned int uiCapacity;    // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;           // +18
    char pad20[0x1820 - 0x20];
    Entry* pEntries;            // +1820
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactory;

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* apState);
};

struct BGSPackageDataBool
{
    void* vtable;
    uint8_t bFlag0 : 1;
    uint8_t bLoop : 1;
};

// BGSProcedureBase::ParameterArray::GetParam
BGSPackageDataBool* BGSProcedureBase_ParameterArray_GetParam_2(void* apArray, uint32_t auiIndex, BGSPackageDataList* apList);
// BGSProcessContext::SetNodeSucceeded
void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* apContext);
// Actor::GetCurrentPathingSolution
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<PathingRequest>& arspRequest);
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture();  // GetOccupiedFurniture
    void SetPickNewIdle(bool abPick);
};

extern "C" Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern "C" float fAIPatrolHysteresisWidth_uValue_str;
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;

class BGSProcedurePatrol
{
protected:
    void AtRef(BGSProcessContext& arContext, bool abRideHorse) const;
    void StartTravelToRef(BGSProcessContext& arContext, bool abRideHorse, bool abFlag) const;
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
    bool UpdateBuildQueue(BGSProcessContext& arContext, const TESObjectREFR& arRef, bool abLoop) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, bool abRideHorse) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& arContext) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abRideHorse) const;
    float GetWaitTimeForPatrolPoint(const BGSPackageDataList& arList, const TESObjectREFR* apRef) const;
    __forceinline bool GetLoop(BGSProcessContext& arContext) const
    {
        BGSPackageDataBool* pLoop = BGSProcedureBase_ParameterArray_GetParam_2((void*)ParamArray, 2, arContext.GetDataList());
        if (pLoop) {
            return pLoop->bLoop;
        }
        return false;
    }
    void* vtable;
    char ParamArray[0x30];
};

void BGSProcedurePatrol::AtRef(BGSProcessContext& arContext, bool abRideHorse) const
{
    Actor* pActor = arContext.rParams.pActor;
    BGSProcedurePatrolExecState& rExecState = arContext.rExecState;
    AIProcess* pProcess = pActor->pCurrentProcess;
    if (!pProcess) {
        return;
    }
    BSPointerHandle<TESObjectREFR> href = rExecState.pPatrolData->GetCurrentReference();
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
    if (!spref) {
        if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
            StartTravelToRef(arContext, abRideHorse, false);
        } else {
            rExecState.bAtPatrolPoint = true;
            BGSProcessContext_SetNodeSucceeded(&arContext);
        }
        return;
    }

    BSTSmartPointer<PathingRequest> spactorCurrentRequest;
    Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
    if (spactorCurrentRequest.get() != rExecState.spPathRequest.get()) {
        rExecState.spPathRequest.Reset();
    }

    bool bAtRef = false;
    if (rExecState.spPathRequest.get()) {
        ActorState& rState = *pActor;
        unsigned int uiState = rState.GetSitSleepState();
        if (uiState == 0 || uiState == 5) {
            if (rState.GetFurnitureState() && rExecState.pPatrolData->GetCurrentReference() == pProcess->GetOccupiedFurniture()) {
                bAtRef = true;
            } else {
                const BSPathingLocation& rGoal = rExecState.spPathRequest.get()->kGoal;
                if (!((rGoal.ucFlags & 2) > 0)) {
                    BSPathingLocation refLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spref);
                    float fPad = fAIPatrolHysteresisWidth_uValue_str;
                    bAtRef = rGoal.IsCloseTo(refLoc, rExecState.GetPatrolPointRadius() + fPad);
                }
            }
        }
    }

    if (bAtRef) {
        float fWaitTime = GetWaitTimeForPatrolPoint(*arContext.GetDataList(), spref);
        if (fWaitTime > 0.0f || rExecState.bAtPatrolPoint) {
            if (spref->pObjectReference->cFormType == 0x31) {
                if (!rExecState.pIdleState) {
                    IProcedureTreeExecState* pNew = 0;
                    const ExecStateFactory::Entry* pEntry = BSTSingletonImplicit<ExecStateFactory>::QInstance().Find(BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes);
                    if (pEntry) {
                        const IBSTCreator<IProcedureTreeExecState>* pCreator = pEntry->pValue;
                        if (pCreator) {
                            pNew = pCreator->Create();
                        }
                    }
                    rExecState.pIdleState = static_cast<BGSProcedureUseIdleMarkerExecState*>(pNew);
                    rExecState.pIdleState->Init(href, false);
                }
                rExecState.pIdleState->Process(arContext);
                pProcess->SetPickNewIdle(false);
                BSTSmartPointer<PathingRequest> spactorCurrentRequest2;
                Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest2);
                rExecState.spPathRequest = spactorCurrentRequest2.get();
            }
            if (rExecState.bAtPatrolPoint) {
                BGSProcessContext_SetNodeSucceeded(&arContext);
                return;
            }
        }

        bool bClear = !UpdateBuildQueue(arContext, *spref, GetLoop(arContext));
        bool bCreate = !(rExecState.pPatrolData->fTimeAtPoint > 0.0f);
        rExecState.pPatrolData->fTimeAtPoint += arContext.rParams.fTimeDelta;
        if (!(fWaitTime > rExecState.pPatrolData->fTimeAtPoint) && !rExecState.pPendingRequest) {
            if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
                if (rExecState.pIdleState) {
                    ProcedureCleanUpContext cleanUpContext = { arContext.rParams.pActor, arContext.rParams.pCleanUp };
                    rExecState.pIdleState->CleanUp(cleanUpContext);
                    BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pIdleState);
                    rExecState.pIdleState = 0;
                }
                BSPointerHandle<TESObjectREFR> hnewRef = rExecState.pPatrolData->GetCurrentReference();
                if (href == hnewRef) {
                    StartAtRefBehavior(arContext);
                    rExecState.bAtPatrolPoint = true;
                } else if (rExecState.pQueuedPath) {
                    StartUsingQueuedBuiltPath(arContext, abRideHorse);
                    bCreate = true;
                } else {
                    StartTravelToRef(arContext, abRideHorse, false);
                }
            } else {
                rExecState.bAtPatrolPoint = true;
                BGSProcessContext_SetNodeSucceeded(&arContext);
            }
        }
        if (bCreate || bClear) {
            ClearBuildQueueAndRequests(arContext);
            if (bCreate) {
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, abRideHorse);
            }
        }
    } else {
        rExecState.bAtPatrolPoint = false;
        StartTravelToRef(arContext, abRideHorse, false);
    }
}
}   // namespace ns_BGSProcedurePatrol_AtRef

// @f4 0x1406eedf0  shared/ai/BGSProcedurePatrol.cpp:1526
namespace ns_BGSProcedurePatrol_StartUsingQueuedBuiltPath {
class HandleManager;

// Reference-counted base of the game's objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};


// Base of the objects held by BSTSmartPointer.
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) {
        if (apObject && apObject->DecRefCount() == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject) {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    template <class U>
    BSTSmartPointer(U* const& apObject) : pObject(apObject) {
        if (apObject) {
            RefManager<U>::Acquire(apObject);
        }
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = nullptr; }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    BSTSmartPointer& operator=(BSTSmartPointer&& arPointer) {
        if (pObject != arPointer.pObject) {
            T* old = pObject;
            pObject = arPointer.pObject;
            arPointer.pObject = old;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted {};

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abUseBound, bool abSkipDisabled) const;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

class Actor;

class AIProcess {
public:
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
};

class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingRequest {};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetGoal : public IMovementInterface {
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& aspSolution, const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unk02();
    virtual IMovementInterface* QueryInterface(const BSFixedString& arName);
};

enum FLY_STATE {
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

class ActorState {
public:
    virtual ~ActorState();

    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(flyState); }
    bool IsFlying() const { return GetFlyState() != FLY_STATE_NONE && GetFlyState() != FLY_STATE_PERCHING; }

    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
    uint32_t stateFlags2;
};

class TESObjectREFRBody : public TESObjectREFR {
public:
    uint8_t pad30[0xF8];
};

class Actor : public TESObjectREFRBody, public ActorState {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    uint8_t pad138[0x1C8];
    AIProcess* currentProcess;
};

class PatrolActorPackageData {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();

    uint8_t pad00[0x8];
    uint32_t iState;
};

class IProcedureTreeExecState;

struct ProcedureExecArgs {
    Actor* pActor;
    void* pPackage;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void Exit(const ProcedureExecArgs& arArgs);
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual const BSFixedString& GetName() const;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int SIZE, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactoryManager;

void SetDesiredMoveModeAndPathingSpeed_AIProcess(Actor* apActor, AIProcess* apProcess, PathingRequest* apRequest, float afDistanceSq, float afRadius);

extern const BSFixedString IMovementSetGoal_TypeString;

class BGSProcedurePatrol;

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

protected:
    float GetPatrolPointRadius() const;

public:

    uint8_t pad00[0x10];
    PatrolActorPackageData* pPackageData;
    IProcedureTreeExecState* pSubState;
    uint8_t pad20[0x28];
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmartPointer<PathingRequest> spQueuedRequest;
    BSTSmartPointer<BSPathingSolution> spQueuedSolution;
    uint8_t pad60[0x18];
    bool bPathThroughReference;
};

struct BGSProcessParams {
    Actor* rProcessingActor;
    uint8_t pad08[0x10];
    void* rActorPackage;
};

class BGSProcessContext {
public:
    BGSProcessParams* pData;
    BGSProcedurePatrolExecState* pExecState;
};

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abAllowMount);
};

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    bool ShouldPathThroughReference(BGSProcessContext& arContext, const TESObjectREFR& arRef) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abAllowMount) const;
};

// src: PC_PDB_2019 0x1406eedf0
bool BGSProcedurePatrol::StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abRideHorseC) const {
    Actor* actor = arContext.pData->rProcessingActor;
    BGSProcedurePatrolExecState* state = arContext.pExecState;
    AIProcess* process = actor->currentProcess;
    if (state->pSubState) {
        ProcedureExecArgs cleanUpContext = {actor, arContext.pData->rActorPackage};
        state->pSubState->Exit(cleanUpContext);
        IProcedureTreeExecState* subState = state->pSubState;
        if (subState) {
            const IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ExecStateFactoryManager>::QInstance().GetFactory(subState->GetName());
            if (creator) {
                creator->Destroy(subState);
            }
        }
        state->pSubState = nullptr;
    }
    bool waiting;
    if (MountOrDismountHorse(arContext, abRideHorseC) || (actor->IsFlying() && actor->GetFlyState() != FLY_STATE_CRUISING)) {
        waiting = true;
    } else {
        waiting = false;
        IMovementSetGoal* setGoal = static_cast<IMovementSetGoal*>(actor->QMovementControllerNPC()->QueryInterface(IMovementSetGoal_TypeString));
        if (setGoal) {
            setGoal->SetPath(state->spQueuedSolution, state->spQueuedRequest.get());
        }
        {
            BSTSmartPointer<PathingRequest> oldRequest(static_cast<BSTSmartPointer<PathingRequest>&&>(state->spQueuedRequest));
            state->spQueuedRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(state->spRequest);
            state->spRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(oldRequest);
        }
        BSPointerHandle<TESObjectREFR> href = state->pPackageData->GetCurrentReference();
        NiPointer<TESObjectREFR> spcurrentRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spcurrentRef);
        if (spcurrentRef) {
            state->bPathThroughReference = ShouldPathThroughReference(arContext, *spcurrentRef);
        }
        if (process) {
            process->SetTarget(actor, href);
            PathingRequest* path = state->bPathThroughReference ? state->spRequest.get() : nullptr;
            SetDesiredMoveModeAndPathingSpeed_AIProcess(actor, process, path, actor->GetDistanceSqFromReference(spcurrentRef, false, false, true),
                          state->GetPatrolPointRadius());
        }
        state->pPackageData->iState = 2;
    }
    return !waiting;
}
}   // namespace ns_BGSProcedurePatrol_StartUsingQueuedBuiltPath

// @f4 0x1406f0150  shared/ai/BGSProcedurePatrol.cpp:789
namespace ns_BGSProcedurePatrolExecState_ctor {
extern const BSFixedString kPackageDataRef2TypeName;

template <class A, class B, const BSFixedString& Name>
class BGSPackageDataPointerTemplate : public IAIWorldLocationHandle, public IPackageData {
public:
    BGSPackageDataPointerTemplate();
    virtual void getWorldLocation();
    virtual void getPackageData();
    char reserved[16];
};

class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    BGSPackageDataRef() {}
};


class PatrolActorPackageData {
public:
    PatrolActorPackageData();
};

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) unsigned int etMemContextS;

class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    BGSProcedurePatrolExecState();  // src: PC_PDB_2019 0x1406f0150

    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
    BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    PathingRequest* spPathRequest;
    PathingRequest* spNextPathRequest;
    BSPathingSolution* spNextPath;
    PathingRequest* spToOneAheadMarkerPathRequest;
    PathingRequest* spOneToTwoAheadMarkerPathRequest;
    BSActorPathingMessageQueue* spBuildingNextPathQueue;
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

BGSProcedurePatrolExecState::BGSProcedurePatrolExecState()
    : fStandardPatrolPointRadius(0.0f)
    , pPatrolData(nullptr)
    , pUseIdleMarkerExecState(nullptr)
    , pSitSleepExecState(nullptr)
    , FurnTarget()
    , spPathRequest(nullptr)
    , spNextPathRequest(nullptr)
    , spNextPath(nullptr)
    , spToOneAheadMarkerPathRequest(nullptr)
    , spOneToTwoAheadMarkerPathRequest(nullptr)
    , spBuildingNextPathQueue(nullptr)
    , bPathThroughMarker(false)
    , bCompleted(false)
    , bInitInFlight(false)
{
    struct Saved { unsigned int value; } saved;
    saved.value = etMemContextS;
    etMemContextS = 0x70;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* raw = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x40, 0, false);
    PatrolActorPackageData* data = nullptr;
    if (raw)
        data = new (raw) PatrolActorPackageData();
    pPatrolData = data;
    etMemContextS = saved.value;
}
}   // namespace ns_BGSProcedurePatrolExecState_ctor

// @f4 0x1406f0750  shared/ai/BGSProcedurePatrol.cpp:2137
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSProcedurePatrolExecState_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS


// The memory context the thread allocates for (thread-local).  src: PC_PDB_2019 (enum key); the value's name is unknown
enum MEM_CONTEXT { MEM_CONTEXT_UNRESOLVED_70 = 0x70 };

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// Sets the thread's memory context for the scope and restores the previous one on exit.  src: PC_PDB_2019 (members)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abSkip, const char* apFile, int aiLine) : ePreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePreviousContext; }

    MEM_CONTEXT ePreviousContext;
};

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }
};

// A reference-counting pointer.  src: PC_PDB_2019 (class key)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            RefCount::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0)
            delete object;
    }
    BSTSmartPointer& operator=(T* apRhs)
    {
        T* oldObject = pObject;
        if (apRhs != oldObject) {
            if (apRhs)
                RefCount::Acquire(apRhs);
            pObject = apRhs;
            if (oldObject && oldObject->DecRef() == 0)
                delete oldObject;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) { return operator=(aRhs.pObject); }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};



// The load buffer an actor package's data reads from.  src: PC_PDB_2019 (constructor), 0x10 bytes
class ActorPackageLoadFormBuffer {
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apBuffer);

    BGSLoadFormBuffer* unresolved_00;
    TESPackage* unresolved_08;
};

// A path request, reference counted, deleted through its virtual destructor.  src: PC_PDB_2019 (class key)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (class key)
class PathingRequest : public BSPathingRequest {
};

// A built path, reference counted.  src: PC_PDB_2019 (destructor)
class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// The allocator core of a small array: the capacity, whose high bit says the items are in the local buffer.
// src: PC_PDB_2019 (class key, Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity;
};

// A small array's allocator: a local buffer of N bytes, or the heap block.  src: PC_PDB_2019 (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { uiCapacity = 0x80000000; }

    void* QBuffer() { return (uiCapacity & 0x80000000) ? cLocalBuffer : pHeapBuffer; }

    union {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

// A dynamic array.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};


// Q14: BSSpinLock.h declares no constructor; the game's inline one zeroes both fields (the out-of-line queue
// constructor 0x14000d3a0 shows it), so the queue's lock is constructed through this derived class.
class BSActorPathingMessageQueueLock : public BSSpinLock {
public:
    BSActorPathingMessageQueueLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The queue a path manager posts its build results to.  src: PC_PDB_2019 (scalar deleting destructor), 0x38 bytes
class BSActorPathingMessageQueue {
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<0x18> > messages;
    BSActorPathingMessageQueueLock lock;
};

// The path manager singleton.  src: PC_PDB_2019 (constructor, BuildPath)
class BSPathManager {
public:
    BSPathManager();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
        const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& aspQueue, bool abHighPriority);
};

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();
extern "C" int __cdecl atexit(void(__cdecl*)(void));

// The path manager's function-local instance.
inline BSPathManager& GetPathManager()
{
    // Q14: the instance's construction guard written out, the instance and its guard bound by address
    if (!(BSPathManager_QInstance_local_static_guard & 1)) {
        BSPathManager_QInstance_local_static_guard |= 1;
        new (&BSPathManager_QInstance_instance) BSPathManager();
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return BSPathManager_QInstance_instance;
}

// A stream the pathing objects read themselves from.  src: PC_PDB_2019 (class key); the two read slots' names are reasoned
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void unresolved_30();
    virtual void unresolved_38();
    virtual void unresolved_40();
    virtual void unresolved_48();
    virtual void unresolved_50();
    virtual void unresolved_58();
    virtual void unresolved_60();
    virtual void ReadPathingRequest(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
    virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

    // Q14: the reads go through the base class, so the calls stay virtual as in the game (a call on the local stream
    // object would be bound directly).
    // Reads a request from any stream.
    static void Read(BSPathingStreamRead& arStream, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
    {
        arStream.ReadPathingRequest(aspRequest);
    }
    // Reads a solution from any stream.
    static void Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
    {
        arStream.ReadPathingSolution(aspSolution);
    }
};

// Reads the pathing objects of a save.  src: PC_PDB_2019 (constructor, destructor)
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* unresolved_08;
};

// The data a package keeps per actor.  src: PC_PDB_2019 (class key); the load slot's name is reasoned
class ActorPackageData {
public:
    virtual ~ActorPackageData();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void LoadGame(ActorPackageLoadFormBuffer* apBuffer);
};

// The patrol package's data.  src: PC_PDB_2019 (constructor), 0x40 bytes
class PatrolActorPackageData : public ActorPackageData {
public:
    PatrolActorPackageData();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* unresolved_08;
    void* unresolved_10;
    void* unresolved_18;
    void* unresolved_20;
    void* unresolved_28;
    void* unresolved_30;
    void* unresolved_38;
};

// The base of the procedure tree's execution states.  src: PC_PDB_2019 (class key, LoadGame)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void unresolved_30();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

// Makes an execution state by name.  src: PC_PDB_2019 (class key); the slot's name is reasoned
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;
};

// The CRC of a key, as the scatter tables hash it.  src: PC_PDB_2019 (GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& aiCRC, uint64_t auiData, uint32_t auiSeed);
}

// One entry of a scatter table: the key, the value, the next entry of the chain.  src: PC_PDB_2019 (class key)
template <class Key, class T>
struct BSTScatterTableEntry {
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

// The hash of a scatter table's key.  src: PC_PDB_2019 (class key)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& aKey) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return hash;
    }
};


// The factories of a product type, by name: a scatter table with a fixed buffer of N entries.
// src: PC_PDB_2019 (class key, QInstance); 0x1828 bytes for N = 256; field names are reasoned
template <class Key, class Creator, uint32_t N, template <class> class Singleton>
class BSTFactoryManager {
public:
    typedef BSTScatterTableEntry<Key, Creator*> Entry;

    const Entry* Find(const Key& aKey) const
    {
        uint32_t hash = BSTScatterTableDefaultHashPolicy<Key>()(aKey);
        const Entry* found = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key.pData == aKey.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        return found;
    }

    bool GetAt(const Key& aKey, Creator*& arValue) const
    {
        const Entry* entry = Find(aKey);
        bool found = entry != nullptr;
        if (found)
            arValue = entry->value;
        return found;
    }

    void* unresolved_00;
    uint32_t unresolved_08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    Entry EntryBuffer[N];
    Entry* pEntries;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> >::QInstance
ProcedureTreeExecStateFactory& BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

// Makes the execution state registered under a name, or returns null.
inline IProcedureTreeExecState* CreateExecState(const BSFixedString& aName)
{
    IProcedureTreeExecState* result = nullptr;
    IBSTCreator<IProcedureTreeExecState>* creator;
    if (BSTSingletonImplicit_QInstance_IProcedureTreeExecState().GetAt(aName, creator) && creator)
        result = creator->CreateImpl();
    return result;
}

// The factory names of the two child execution states.
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;   // BGSProcedureUseIdleMarkerExecState's
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;   // BGSProcedureSitSleepExecState's

// The child execution states a patrol runs at an idle marker or a bed.  src: PC_PDB_2019 (field types)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState {
};
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
};

// A package data reference (32 bytes; members not modelled).  src: PC_PDB_2019 (field type)
class BGSPackageDataRef {
public:
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    PackageTarget* unresolved_18;
};

// The patrol procedure's execution state.  src: PC_PDB_2019 (class layout), 0x80 bytes
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
    BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spNextPathRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spNextPath;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spToOneAheadMarkerPathRequest;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spOneToTwoAheadMarkerPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spBuildingNextPathQueue;
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

// src: PC_PDB_2019 0x1406f0750
void BGSProcedurePatrolExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    AutoMemContext memContext(MEM_CONTEXT_UNRESOLVED_70, false, nullptr, 0);
    unresolved_10();

    apLoadGameBuffer->LoadDataEndian(&fStandardPatrolPointRadius, 4, 4);
    pPatrolData = new PatrolActorPackageData;
    ActorPackageLoadFormBuffer ploadBuffer(apLoadGameBuffer);
    pPatrolData->LoadGame(&ploadBuffer);

    bool buseIdleMarkerState;
    apLoadGameBuffer->LoadDataEndian(&buseIdleMarkerState, 1, 1);
    if (buseIdleMarkerState) {
        pUseIdleMarkerExecState = static_cast<BGSProcedureUseIdleMarkerExecState*>(CreateExecState(BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes));
        pUseIdleMarkerExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    bool bsitSleepExecState;
    apLoadGameBuffer->LoadDataEndian(&bsitSleepExecState, 1, 1);
    if (bsitSleepExecState) {
        pSitSleepExecState = static_cast<BGSProcedureSitSleepExecState*>(CreateExecState(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState));
        pSitSleepExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    BSPathingStreamRead::Read(stream, sprequest);
    spPathRequest = sprequest;

    apLoadGameBuffer->LoadDataEndian(&bPathThroughMarker, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bCompleted, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bInitInFlight, 1, 1);

    spNextPathRequest = nullptr;
    spNextPath = nullptr;
    spToOneAheadMarkerPathRequest = nullptr;
    spOneToTwoAheadMarkerPathRequest = nullptr;
    spBuildingNextPathQueue = nullptr;

    BSPathingStreamRead::Read(stream, sprequest);
    spNextPathRequest = sprequest;
    BSPathingStreamRead::Read(stream, spNextPath);
    BSPathingStreamRead::Read(stream, sprequest);
    spToOneAheadMarkerPathRequest = sprequest;
    BSPathingStreamRead::Read(stream, sprequest);
    spOneToTwoAheadMarkerPathRequest = sprequest;

    if (!spNextPath.get() && (spNextPathRequest.get() || spToOneAheadMarkerPathRequest.get() || spOneToTwoAheadMarkerPathRequest.get())) {
        spBuildingNextPathQueue = new BSActorPathingMessageQueue;
        if (spNextPathRequest.get())
            GetPathManager().BuildPath(spNextPathRequest, spBuildingNextPathQueue, true);
        if (spToOneAheadMarkerPathRequest.get())
            GetPathManager().BuildPath(spToOneAheadMarkerPathRequest, spBuildingNextPathQueue, true);
        if (spOneToTwoAheadMarkerPathRequest.get())
            GetPathManager().BuildPath(spOneToTwoAheadMarkerPathRequest, spBuildingNextPathQueue, true);
    }
}
}   // namespace ns_BGSProcedurePatrolExecState_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1406f1d20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingLocation {
public:
    // src: PC_PDB_2019
    BSPathingLocation(const BSPathingLocation& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint64_t unk28;
};

// src: PC_PDB_2019 0x1406f1d20
template <>
uint32_t BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(const BSPathingLocation& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingLocation));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingLocation*>(data) + index) BSPathingLocation(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2
