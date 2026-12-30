// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "AIProcess.h"
#include "shared/BSPathingLockData.h"
#include "shared/BGSPackageDataList.h"
#include "IMovementState.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/TESObjectCELL.h"
#include "NiPoint3A.h"
#include "types/PatrolActorPackageData.h"

// @f4 0x1406ecdc0  shared/ai/BGSProcedurePatrol.cpp:838
namespace ns_BGSProcedurePatrol_StartTravelToRef {
class Actor;
class AIProcess;
class TESObjectREFR;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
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
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xc0 - 0x30];
  NiPoint3 Angle;
  char locationData[0xe0 - 0xcc];
  TESForm *pObjectReference;
  bool IsHeadingMarkerReference() const throw() {
    return pObjectReference->IsHeadingMarker();
  }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const throw();
};
class ActorState : public IMovementState {
public:
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
  enum FlyState { Landed, TakingOff, Cruising, Hovering, Landing, Perching };
  FlyState GetFlyState() const { return static_cast<FlyState>(nFlyState); }
  bool IsFlying() const {
    return GetFlyState() != Landed && GetFlyState() != Perching;
  }
  bool IsCruising() const { return GetFlyState() == Cruising; }
};
extern const float real_00800000;
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void SetHeadingFlags() throw() {
    uiClientData &= ~2;
    uiClientData |= 1;
  }
};
class BSPathingStart {
public:
  BSPathingLocation Location;
  float Tangent;
  char endPadding[4];
  void SetHeading(float heading) throw() {
    Tangent = heading;
    Location.SetHeadingFlags();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  char location[0x2b];
  unsigned char uiClientData;
  char locationPadding[4];
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetHeading(float heading) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
  }
  void SetHeading(float heading, float tolerance) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
    if (tolerance != real_00800000)
      fTargetAngleTolerance = tolerance;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  unsigned priority;
  BSPathingStart Start;
  BSPathingGoal Goal;
};
class PathingRequest : public BSPathingRequest {};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *p) throw() : pPtr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  T *operator->() const throw() { return pPtr; }
};
class AIProcess {
public:
  void SetTarget(Actor *, RefHandle) throw();
  enum HEAD_TRACK_TYPE {};
  HEAD_TRACK_TYPE GetCurrentHeadTrackType() const throw();
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x128 - 0xe8];
  ActorState movement;
  char processState[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
class PatrolActorPackageData {
public:
  void *vtable;
  int patrolState;
  RefHandle GetCurrentReference() throw();
};
class BGSProcessContext;
struct CleanupContext {
  Actor *actor;
  void *packageContext;
};
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
  virtual void CleanUp(CleanupContext &);
  virtual void Process();
  virtual void Save();
  virtual void Load();
  virtual const BSFixedString &GetName() const;
};
class StateFactory {
public:
  virtual ~StateFactory();
  virtual IProcedureTreeExecState *Create();
  virtual void Destroy(IProcedureTreeExecState *);
};
extern void *BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern StateFactory *BSTFactoryManager_GetFactory_IProcedureTreeExecState(void *, const BSFixedString &);
class BGSProcedurePatrolExecState {
public:
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  IProcedureTreeExecState *pIdleMarkerState;
  char travelState[0x28];
  BSTSmartPointer<PathingRequest> spCurrentRequest;
  char queueState[0x28];
  bool bPathThroughReference;

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const throw();
};
struct BGSProcessParams {
  Actor *rProcessingActor;
  char packageData[0x10];
  void *rActorPackage;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
};
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern float fIdleMarkerAngleTolerance_uValue_str, DEG_TO_RAD_BGSProcedurePatrol;
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext &, bool) throw();
extern void SetDesiredMoveModeAndPathingSpeed_AIProcess(Actor &, AIProcess &, PathingRequest *, float,
                          float) throw();
class BGSProcedurePatrol {
protected:
  bool ShouldPathThroughReference(BGSProcessContext &,
                                  const TESObjectREFR &) const throw();
  void BuildAppropriatePathingRequest(const BGSProcessContext &,
                                      const TESObjectREFR &, float,
                                      BSTSmartPointer<PathingRequest> &) const
      throw();
  void StartTravelToRef(BGSProcessContext &, bool, bool) const throw();
};
// src: PC_PDB_2019 0x1406ecdc0
void BGSProcedurePatrol::StartTravelToRef(BGSProcessContext &arContext,
                                          bool abRideHorse,
                                          bool abImperative) const throw() {
  BGSProcedurePatrolExecState &state = *arContext.pExecState;
  bool wasPathThrough = state.bPathThroughReference;
  state.bPathThroughReference = false;
  if (state.pIdleMarkerState) {
    CleanupContext cleanUpContext = {arContext.pData->rProcessingActor,
                                     arContext.pData->rActorPackage};
    state.pIdleMarkerState->CleanUp(cleanUpContext);
    IProcedureTreeExecState *old = state.pIdleMarkerState;
    if (old) {
      const BSFixedString &name = old->GetName();
      StateFactory *factory = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), name);
      if (factory)
        factory->Destroy(old);
    }
    state.pIdleMarkerState = 0;
  }
  Actor &actor = *arContext.pData->rProcessingActor;
  if (BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse))
    return;
  if (actor.movement.IsFlying() && !actor.movement.IsCruising())
    return;
  if (!abImperative && !BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckPermissionForPathing())
    return;
  RefHandle href = state.pPatrolData->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(href, spref);
  if (spref) {
    AIProcess *process = actor.pCurrentProcess;
    if (process) {
      process->SetTarget(&actor, href);
      BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
      BSTSmartPointer<PathingRequest> &request = state.spCurrentRequest;
      BuildAppropriatePathingRequest(arContext, *spref,
                                     state.GetPatrolPointRadius(), request);
      if (!actor.pCurrentProcess->GetCurrentHeadTrackType()) {
        if (spref->pObjectReference->cFormType == 0x31)
          request->Goal.SetHeading(spref->Angle.z,
                                   DEG_TO_RAD_BGSProcedurePatrol * fIdleMarkerAngleTolerance_uValue_str);
        else if (spref->IsHeadingMarkerReference())
          request->Goal.SetHeading(spref->Angle.z);
      }
      state.bPathThroughReference =
          ShouldPathThroughReference(arContext, *spref);
      if (wasPathThrough)
        request->Start.SetHeading(actor.movement.GetMovementHeading());
      state.pPatrolData->patrolState = 2;
      if (!state.bPathThroughReference)
        request->Goal.fNormalizedSpeedAtGoal = 0;
      actor.SetPathfindingGoal(request.pPtr);
      PathingRequest *pathThrough =
          state.bPathThroughReference ? request.pPtr : 0;
      SetDesiredMoveModeAndPathingSpeed_AIProcess(actor, *process, pathThrough,
                    actor.GetDistanceSqFromReference(spref, false, false, true),
                    state.GetPatrolPointRadius());
    }
  } else {
    arContext.SetNodeFailed();
  }
}
}   // namespace ns_BGSProcedurePatrol_StartTravelToRef

// @f4 0x1406ef2c0  shared/ai/BGSProcedurePatrol.cpp:1670
namespace ns_BGSProcedurePatrol_StartTravelToRefLow {
class TESWorldSpace;
class Actor;

class TESObjectREFR;

template <class T> class NiPointer {
public:
  template <class Handle> explicit NiPointer(const Handle &h) throw();
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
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
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;

template <class T>
template <class Handle>
inline NiPointer<T>::NiPointer(const Handle &h) throw() : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class TESBoundObject : public TESForm {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy(void);
  virtual void PreModelLoaderQueueing(void);
  virtual bool GetEditorLocation(class NiPoint3 &, class NiPoint3 &,
                                 class TESForm *&, class TESForm *);
  virtual class BGSLocation *GetEditorLocation(void) const;
  virtual bool IsTalking(void) const;
  virtual void ForceEditorLocation(class BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, class TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned int);
  virtual void GetPreviousDynamicIdleCRCS(unsigned int *, unsigned int) const;
  virtual bool GetFullLODRef(void) const;
  virtual void SetFullLODRef(bool);
  virtual class BGSAnimationSequencer *GetSequencer(void) const;
  virtual bool QCanUpdateSync(void) const;
  virtual bool GetAllowPromoteToPersistent(void) const;
  virtual bool DoesFloat(void) const;
  char referenceComponents[0xb8 - 0x30];
  class TESObjectCELL *pParentCell;
  OBJ_REFR data;
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  const NiPoint3 &GetPosition() const { return data.Location; }
  ReferenceHandle GetHandle() throw();
  bool IsMarker() const throw();
  class TESWorldSpace *GetWorldSpace() const throw();
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
class BSPathingRequest;
class BSPathingAvoidNodeArray;
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char movementData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  float GetFlightRadius() const throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
class PatrolActorPackageData {
public:
  void *dispatch;
  unsigned eState;
  ReferenceHandle GetCurrentReference() throw();
};

extern const float real_00800000;
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  char location[0x2b];
  unsigned char uiClientData;
  char locationPadding[4];
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetHeading(float heading) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
  }
  void SetHeading(float heading, float tolerance) throw() {
    uiClientData &= ~8;
    uiClientData |= 4;
    TargetPoint.x = heading;
    if (tolerance != real_00800000)
      fTargetAngleTolerance = tolerance;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  volatile long uiRefCount;
  char startParameters[0x48 - 12];
  BSPathingGoal Goal;
  char restrictionsAndSearch[0xc0 - 0x48 - sizeof(BSPathingGoal)];
  float fRadius;
  char searchSettings[0x140 - 0xc4];
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  long DecRef() { return _InterlockedDecrement(&uiRefCount); }
  void DeleteThis() { delete this; }
};
extern void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() {
    return AllocateDefaultAlignedBytes(n);
  }
  PathingRequest() throw();
};
class PathingRequestFly : public PathingRequest {
public:
  ReferenceHandle hRef;
  const class TESIdleForm *pIdle;
  float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
  bool bUseHeightOffset;
  PathingRequestFly() throw();
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (p)
      p->IncRef();
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U> &rhs) throw() : ptr(rhs.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      old->DeleteThis();
  }
  const BSTSmartPointer &operator=(T *) throw();
  template <class U>
  const BSTSmartPointer &operator=(const BSTSmartPointer<U> &rhs) throw() {
    T *old = ptr;
    if (rhs.ptr)
      rhs.ptr->IncRef();
    ptr = rhs.ptr;
    if (old && old->DecRef() == 0)
      old->DeleteThis();
    return *this;
  }
  T *operator->() const { return ptr; }
};
class AIProcess {
public:
  void SetTarget(Actor *, ReferenceHandle) throw();
};
class BGSProcedurePatrolExecState {
public:
  void *dispatch;
  float fStandardPatrolPointRadius;
  PatrolActorPackageData *pPatrolData;
  char childProcedures[0x48 - 0x18];
  BSTSmartPointer<PathingRequest> spPathRequest;
};
struct BGSProcessParams {
  Actor *rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
};
class BGSProcedurePatrol {
protected:
  void StartTravelToRefLow(BGSProcessContext &, bool) const throw();
};
class PlayerCharacter {
public:
  bool IsSleepingorResting() throw();
};
extern PlayerCharacter *pPlayer_2;

class BGSProcedureBase {
public:
  static bool MountOrDismountHorse(BGSProcessContext &, bool) throw();
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned n) : previous(etMemContextS) {
    etMemContextS = n;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
extern float fIdleMarkerAngleTolerance_uValue_str, DEG_TO_RAD_BGSProcedurePatrol;
extern const float BSPathingRequest_fDefaultActorRadiusC;

// src: PC_PDB_2019 0x1406ef2c0
void BGSProcedurePatrol::StartTravelToRefLow(BGSProcessContext &arContext,
                                             bool abRideHorse) const throw() {
  Actor *actor = arContext.pData->rProcessingActor;
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  ReferenceHandle href = state->pPatrolData->GetCurrentReference();

  NiPointer<TESObjectREFR> spref;
  ReferenceManager::GetSmartPointer(href, spref);
  if (!spref) {
    arContext.SetNodeFailed();
    return;
  }
  process->SetTarget(actor, href);
  NiPointer<TESObjectREFR> sppatrolDestination(
      state->pPatrolData->GetCurrentReference());

  const bool flying = sppatrolDestination && sppatrolDestination->IsMarker() &&
                      sppatrolDestination->HasFormFlag(13);
  if (!pPlayer_2->IsSleepingorResting() &&
      !BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse)) {
    MemoryContextScope scope(0x4a);
    float radius = BSPathingRequest_fDefaultActorRadiusC;
    if (flying) {
      BSTSmartPointer<PathingRequestFly> request(new PathingRequestFly);
      request->hRef = actor->GetHandle();
      state->spPathRequest = request;
      radius = FLT_MAX;
    } else
      state->spPathRequest = new PathingRequest;
    actor->BuildRequest(state->spPathRequest, spref->GetPosition(),
                        spref->GetParentCell(), spref->GetWorldSpace(), radius,
                        0, false);
    PathingRequest *request = state->spPathRequest.ptr;
    bool marker = spref->IsMarker();
    request->Goal.uiClientData &= ~3;
    request->Goal.uiClientData |= marker ? 1 : 2;
    if (actor->DoesFloat() && spref->DoesFloat())
      state->spPathRequest->Goal.uiClientData |= 16;
    if (flying)
      state->spPathRequest->fRadius = actor->GetFlightRadius();
    if (spref->data.pObjectReference->cFormType == 0x31) {
      state->spPathRequest->Goal.SetHeading(spref->data.Angle.z,
                                            DEG_TO_RAD_BGSProcedurePatrol * fIdleMarkerAngleTolerance_uValue_str);
    } else if (spref->data.pObjectReference->IsHeadingMarker()) {
      state->spPathRequest->Goal.SetHeading(spref->data.Angle.z);
    }
    actor->SetPathfindingGoal(state->spPathRequest);
  }
  state->pPatrolData->eState = ::PatrolActorPackageData::PATROL_STATE_TRAVELING_TO_NEXT_REF;
}
}   // namespace ns_BGSProcedurePatrol_StartTravelToRefLow

// @f4 0x1406ef6f0  shared/ai/BGSProcedurePatrol.cpp:1776
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BGSProcedurePatrol_TravelingToNextRefLow {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;

class TESObjectREFR;

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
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
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  const unsigned *QHandle() const { return &iBits; }
  unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char transformData[0xd0 - 0x30];
  NiPoint3 Location;
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class Actor : public TESObjectREFR {
public:
  char movementData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
class PatrolActorPackageData {
public:
  void *dispatch;
  unsigned eState;
  float fCurrentTimeAtReference;
  ReferenceHandle GetCurrentReference() throw();
};
class BGSProcedurePatrolExecState {
public:
  void *dispatch;
  float fStandardPatrolPointRadius;
  PatrolActorPackageData *pPatrolData;

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const throw();
};
struct BGSProcessParams {
  Actor *rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  BGSProcedurePatrolExecState *pExecState;
  void SetNodeFailed() throw();
  void AtReference() {
    BGSProcedurePatrolExecState *current = pExecState;
    current->pPatrolData->fCurrentTimeAtReference = 0;
    current->pPatrolData->eState = 3;
  }
};
class BGSProcedurePatrol {
protected:
  void StartTravelToRefLow(BGSProcessContext &, bool) const throw();
  float TravelingToNextRefLow(BGSProcessContext &, bool, float) const throw();
};
class PlayerCharacter;
extern PlayerCharacter *pPlayer_2;
class ActorPackage {
public:
  char packageAndTarget[0x24];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
};
class PathingLockData : public BSPathingLockData {
public:
  char lockState[0x48 - sizeof(BSPathingLockData)];
  PathingLockData(const unsigned *, bool) throw();
  virtual ~PathingLockData() throw();
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
  BSPathingLocation MakePathingLocation(const TESObjectREFR *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern class ActorPackage *AIProcess_GetActorPackageThatIsRunning(AIProcess *self) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self,
                           class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight) throw();
extern int AIProcess_CalculateMoveMode(AIProcess *self, class Actor *apActor,
                         float afDistanceSq, float afShortDistSq,
                         float afLongDistSq, bool balarmcombat,
                         bool abpuretravel) throw();
extern void AIProcess_SetActorsAnimation(AIProcess *self, class Actor *apActor, int emovemode,
                          bool abCheckAlwaysRun) throw();
extern bool TESObjectREFR_Util_ExistInSameSpace(class TESObjectREFR const *apRef1,
                          class TESObjectREFR const *apRef2,
                          bool abSameIfSameLandData) throw();
extern float Actor_GetMoveModeSpeed(Actor const *self) throw();
extern bool Actor_DidPathingFail(Actor const *self) throw();
extern float Pathing_ComputeTeleportDoorPathLength(Pathing *self,
                           class BSPathingLocation const &aOrigin,
                           class BSPathingLocation const &aDestination,
                           float aMaxDist,
                           class BSPathingLockData *apActorLockData,
                           int aeDoorLockDisp) throw();
extern void Actor_ClearPath(Actor *self) throw();
extern void Actor_WarpActorAndFollowers_TESObjectREFR(Actor *self, class TESObjectREFR *apMarker,
                          bool abUseFollowerSpacing,
                          bool abMoveFollowersEvenIfVisible,
                          bool abUpdateData) throw();
extern bool Actor_IsPathingComplete(Actor const *self) throw();

// src: PC_PDB_2019 0x1406ef6f0
float BGSProcedurePatrol::TravelingToNextRefLow(BGSProcessContext &arContext,
                                                bool abRideHorse,
                                                float afTimeRemaining) const
    throw() {
  Actor *actor = arContext.pData->rProcessingActor;
  BGSProcedurePatrolExecState *state = arContext.pExecState;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return 0;
  ReferenceHandle href = state->pPatrolData->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  ReferenceManager::GetSmartPointer(href, spref);
  if (!spref) {
    arContext.SetNodeFailed();
    return 0;
  }
  bool teleport = false;
  if (PlayerCharacter_IsSleepingorResting(pPlayer_2))
    teleport = true;
  else if (Actor_DidPathingFail(actor)) {
    StartTravelToRefLow(arContext, abRideHorse);
    return 0;
  }
  int mode = 65;
  ActorPackage *package = AIProcess_GetActorPackageThatIsRunning(process);
  bool alwaysRun = false;
  if (package->HasFlag(13)) {
    float distSq = TESObjectREFR_GetDistanceSqFromReference(actor, spref, false, false, true);
    alwaysRun = distSq > 4096;
    if (alwaysRun) {
      float radius = state->GetPatrolPointRadius();
      float shortDist = radius * radius;
      mode = AIProcess_CalculateMoveMode(process, actor, distSq, shortDist, shortDist * 4,
                           false, false);
    }
  }
  AIProcess_SetActorsAnimation(process, actor, mode, alwaysRun);
  if (teleport) {
    bool sameSpace = TESObjectREFR_Util_ExistInSameSpace(actor, spref, true);
    float speed = Actor_GetMoveModeSpeed(actor);
    speed = speed > 1.f ? speed : 1.f;
    float distance;
    if (sameSpace) {
      NiPoint3 delta = spref->Location - actor->Location;
      distance =
          sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
    } else {
      PathingLockData actorLockData(actor->GetActorHandle().QHandle(), true);
      BSPathingLocation start = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(actor);
      BSPathingLocation end = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spref);
      distance =
          Pathing_ComputeTeleportDoorPathLength(BSTSingletonSDMBase_pinstanceS_Pathing, start, end, 4096, &actorLockData, 0);
    }
    if (distance != FLT_MAX) {
      afTimeRemaining -= distance / speed;
      arContext.AtReference();
      Actor_ClearPath(actor);
      Actor_WarpActorAndFollowers_TESObjectREFR(actor, spref, true, false, false);
      if (actor->HasFormFlag(5))
        afTimeRemaining = 0;
    } else
      afTimeRemaining = 0;
  } else if (Actor_IsPathingComplete(actor))
    arContext.AtReference();
  else
    afTimeRemaining = 0;
  return afTimeRemaining;
}
}   // namespace ns_BGSProcedurePatrol_TravelingToNextRefLow
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1406efa90  shared/ai/BGSProcedurePatrol.cpp:1925
namespace ns_BGSProcedurePatrol_AtRefLow {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
  }
  friend NiPoint3 operator-(NiPoint3 a, const NiPoint3 &b) {
    a -= b;
    return a;
  }
  float SquaredLength() const { return x * x + y * y + z * z; }
  float DistanceSquared(const NiPoint3 &rhs) const {
    return (*this - rhs).SquaredLength();
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;

  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      Delete();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) { handle = o.handle; }
  bool operator==(const BSPointerHandle &o) const { return handle == o.handle; }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char data[0xd0 - 0x30];
  NiPoint3 location;
  const NiPoint3 &GetPosition() const { return location; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const RefHandle &h) throw();
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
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

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &h) throw()
    : ptr(0) {
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(h, *this);
}
class PatrolActorPackageData {
public:
  char packageData[8];
  unsigned eState;
  float fCurrentTimeAtReference;
  RefHandle GetCurrentReference() throw();
};
class IPackageData {
public:
  char header[8];
  unsigned char flags;
  bool Repeatable() const { return (flags >> 1) & 1; }
};
class TESQuest;
struct BGSProcessParams {
  struct Actor {
    char actorData[0x300];
    void *process;
  } *actor;
  TESQuest* procedure;
  BGSPackageDataList *packageData;
};
struct PatrolExecState {
  char processState[16];
  PatrolActorPackageData *data;
  char patrolState[0x79 - 0x18];
  bool finished;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  PatrolExecState &rExecState;
  BGSPackageDataList &GetPackageData() const { return *rParams.packageData; }
};

extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(const void *, unsigned,
                                   BGSPackageDataList &) throw();
class BGSProcedurePatrol {
  void *vtable;
  char parameters[48];

protected:
  bool IsRepeatable(BGSProcessContext &context) const {
    IPackageData *p = BGSProcedureBase_ParameterArray_GetParam_2(parameters, 2, context.GetPackageData());
    if (p)
      return p->Repeatable();
    return false;
  }
  float AtRefLow(BGSProcessContext &arContext, bool abRideHorse,
                 float afTimeRemaining) const;
};

extern void BGSProcessContext_SetNodeFailed(BGSProcessContext *) throw();
extern float BGSProcedurePatrol_GetWaitTimeForPatrolPoint(const BGSProcedurePatrol *,
                           const BGSPackageDataList &,
                           const TESObjectREFR *) throw();

extern bool PatrolActorPackageData_SetNextReferenceForPatrol(PatrolActorPackageData *, bool, bool) throw();
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *) throw();
extern void BGSProcedurePatrol_StartTravelToRefLow(const BGSProcedurePatrol *, BGSProcessContext &,
                          bool) throw();
// src: PC_PDB_2019 0x1406efa90
float BGSProcedurePatrol::AtRefLow(BGSProcessContext &arContext,
                                   bool abRideHorse,
                                   float afTimeRemaining) const {
  PatrolExecState &state = arContext.rExecState;
  if (!arContext.rParams.actor->process)
    return 0;
  RefHandle href = state.data->GetCurrentReference();
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(href, spref);
  if (!spref.ptr) {
    BGSProcessContext_SetNodeFailed(&arContext);
    return 0;
  }
  TESObjectREFR *ref = spref.ptr;
  float waitTime = BGSProcedurePatrol_GetWaitTimeForPatrolPoint(this, arContext.GetPackageData(), ref);
  const float currentTime = state.data->fCurrentTimeAtReference;
  float wait = waitTime - currentTime;
  if (wait < 0)
    wait = 0;
  float remaining = afTimeRemaining - wait;
  if (remaining > 0) {

    if (!PatrolActorPackageData_SetNextReferenceForPatrol(state.data, IsRepeatable(arContext), false)) {
      state.finished = true;
      BGSProcessContext_SetNodeSucceeded(&arContext);
      return 0;
    }
    NiPointer<TESObjectREFR> spnewref(state.data->GetCurrentReference());
    if (spnewref.ptr &&
        (spnewref.ptr == ref || ref->GetPosition().DistanceSquared(
                                    spnewref.ptr->GetPosition()) < 0.001f))
      remaining = 0;
    RefHandle hnewRef = state.data->GetCurrentReference();
    if (href == hnewRef) {
      PatrolExecState &exec = arContext.rExecState;
      exec.data->fCurrentTimeAtReference = 0;
      exec.data->eState = 3;
      if (wait <= 0)
        remaining = 0;
    } else
      BGSProcedurePatrol_StartTravelToRefLow(this, arContext, abRideHorse);
  } else
    state.data->fCurrentTimeAtReference = currentTime + afTimeRemaining;
  return remaining;
}
}   // namespace ns_BGSProcedurePatrol_AtRefLow

// @f4 0x1406f0f30  shared/ai/BGSProcedurePatrol.cpp:905
namespace ns_BGSProcedurePatrolExecState_GetPatrolPointRadius {
struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

class TESBoundObject
{
public:
    virtual void Slot0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual bool Check();
    char pad08[0x1a - 8];
    uint8_t cFormType;                     // 0x1a
};

struct TESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
    char pad30[0xe0 - 0x30];
    TESBoundObject* baseObject;            // 0xe0
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
const uint32_t* PatrolActorPackageData_GetCurrentReference(void* patrolData, uint32_t* out) throw();

extern const float BSPathingRequest_fDefaultActorRadiusC;

struct BGSProcedurePatrolExecState
{
    char pad00[8];
    float fStandardPatrolPointRadius;                     // 0x08
    char pad0c[4];
    PatrolActorPackageData* pPatrolData;                 // 0x10
    float GetPatrolPointRadius();
};

float BGSProcedurePatrolExecState::GetPatrolPointRadius()
{
    float result = fStandardPatrolPointRadius;
    uint32_t handle;
    SmartPtr spref;
    const uint32_t* resolved = PatrolActorPackageData_GetCurrentReference(pPatrolData, &handle);
    spref.ptr = 0;
    ResolveHandle(resolved, spref);
    TESObjectREFR* refr = spref.ptr;
    if (refr)
    {
        TESBoundObject* base = refr->baseObject;
        if (base->cFormType == 0x31)
            result = BSPathingRequest_fDefaultActorRadiusC;
        else if (result == 0.0f || base->Check())
        {
            if (!(result > BSPathingRequest_fDefaultActorRadiusC))
                result = BSPathingRequest_fDefaultActorRadiusC;
        }
        NiRefObject* o = &refr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace ns_BGSProcedurePatrolExecState_GetPatrolPointRadius

// @f4 0x1406f1e50  gamebryo/corelibs/nimain/NiPoint3.h:727
struct Point2
{
    float x;
    float y;
};

bool NiPoint3_CloseEnoughXY(const Point2* first, const Point2* second, float tolerance)
{
    return fabsf(first->x - second->x) < tolerance && fabsf(first->y - second->y) < tolerance;
}
