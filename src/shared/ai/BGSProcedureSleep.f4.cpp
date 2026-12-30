// Functions of shared/ai/BGSProcedureSleep in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BGSPackageDataList.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IAIWorldLocation.h"
#include "shared/BSPathingRequest.h"
#include "types/BGSVisitProceduresInitActorLocation.h"
#include "types/TESPackage.h"
#include "types/TESObjectCELL.h"
#include "shared/IPackageData.h"
#include "enums/FLY_STATE.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x1406ff250  shared/ai/BGSProcedureSleep.cpp:154
#pragma push_macro("VF1")
namespace ns_BGSProcedureSit_InitActorLocation {
#define VF1(n) virtual void vf##n();

class TESPackage;
class Actor;
class AIProcess;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t uiRefCount;
};

template <class T>
class NiPointer {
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

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


template <class H>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

extern bool Actor_DoesFly(const Actor *self);
extern bool TESObjectREFR_IsPerch(const TESObjectREFR *self);
extern bool Actor_SetFlyState(Actor *self, int aeState);

class AIProcess {
public:
    ObjectHandle GetOccupiedFurniture() const;
    ObjectHandle GetCurrentFurniture() const;
};

struct AITargetContext {
    class Actor *pActor;
    TESPackage *pPackage;
    AITargetContext(Actor *apActor, TESPackage *apPackage) : pActor(apActor), pPackage(apPackage) {}
};

class IAITarget {
public:
    virtual ~IAITarget();
    VF1(1) VF1(2) VF1(3)
    virtual ObjectHandle GetTargetHandle(const AITargetContext &arContext) const;
    VF1(5) VF1(6)
    virtual bool IsAtTarget(const AITargetContext &arContext, TESObjectREFR *apRef) const;
};


class BGSPackageDataTarget : public IAITarget, public IPackageData {
};

class Actor : public TESObjectREFR {
public:
    VF1(1000) VF1(1001) VF1(1002) VF1(1003) VF1(1004) VF1(1005) VF1(1006) VF1(1007) VF1(1008) VF1(1009) VF1(1010) VF1(1011)
    VF1(1012) VF1(1013) VF1(1014) VF1(1015) VF1(1016) VF1(1017) VF1(1018) VF1(1019) VF1(1020) VF1(1021) VF1(1022) VF1(1023)
    VF1(1024) VF1(1025) VF1(1026) VF1(1027) VF1(1028) VF1(1029) VF1(1030) VF1(1031) VF1(1032) VF1(1033) VF1(1034) VF1(1035)
    VF1(1036) VF1(1037) VF1(1038) VF1(1039) VF1(1040) VF1(1041) VF1(1042) VF1(1043) VF1(1044) VF1(1045) VF1(1046) VF1(1047)
    VF1(1048) VF1(1049) VF1(1050) VF1(1051) VF1(1052) VF1(1053) VF1(1054) VF1(1055) VF1(1056) VF1(1057) VF1(1058) VF1(1059)
    VF1(1060) VF1(1061) VF1(1062) VF1(1063) VF1(1064) VF1(1065) VF1(1066) VF1(1067) VF1(1068) VF1(1069) VF1(1070) VF1(1071)
    VF1(1072) VF1(1073) VF1(1074) VF1(1075) VF1(1076) VF1(1077) VF1(1078) VF1(1079) VF1(1080) VF1(1081) VF1(1082) VF1(1083)
    VF1(1084) VF1(1085) VF1(1086) VF1(1087) VF1(1088)
    virtual void vf2d0();
    VF1(2000) VF1(2001) VF1(2002) VF1(2003) VF1(2004) VF1(2005) VF1(2006) VF1(2007) VF1(2008) VF1(2009) VF1(2010) VF1(2011) VF1(2012) VF1(2013) VF1(2014) VF1(2015) VF1(2016) VF1(2017) VF1(2018) VF1(2019) VF1(2020) VF1(2021) VF1(2022) VF1(2023) VF1(2024) VF1(2025) VF1(2026) VF1(2027) VF1(2028) VF1(2029) VF1(2030) VF1(2031) VF1(2032) VF1(2033) VF1(2034) VF1(2035) VF1(2036) VF1(2037) VF1(2038) VF1(2039) VF1(2040) VF1(2041) VF1(2042) VF1(2043) VF1(2044) VF1(2045) VF1(2046) VF1(2047) VF1(2048) VF1(2049) VF1(2050) VF1(2051) VF1(2052) VF1(2053) VF1(2054) VF1(2055) VF1(2056) VF1(2057) VF1(2058) VF1(2059) VF1(2060) VF1(2061) VF1(2062) VF1(2063) VF1(2064) VF1(2065) VF1(2066) VF1(2067) VF1(2068) VF1(2069) VF1(2070) VF1(2071) VF1(2072) VF1(2073) VF1(2074) VF1(2075) VF1(2076) VF1(2077) VF1(2078) VF1(2079) VF1(2080) VF1(2081) VF1(2082) VF1(2083) VF1(2084) VF1(2085) VF1(2086)
    virtual void *vf590();
    char pad30[0x300 - 0x30];
    AIProcess *pCurrentProcess;
};

struct BGSProcessParams {
    Actor *pActor;
    TESPackage *pPackage;
    BGSPackageDataList *PackageData;
};

class BGSProcessContext {
public:
    BGSProcessParams *pPackageContext;
};

extern void BGSVisitProceduresInitActorLocation_SetInitialTarget(BGSVisitProceduresInitActorLocation *self, const IAITarget *apTarg);

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *GetParam(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    ParameterArray Parameters;
};

class BGSProcedureSit : public BGSProcedureBase {
public:
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406ff250
void BGSProcedureSit::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    BGSPackageDataList &rData = *arContext.pPackageContext->PackageData;
    Actor *pActor = arContext.pPackageContext->pActor;
    IPackageData *pData = Parameters.GetParam(0, rData);
    if (!pData)
        return;
    IAITarget *pTarget = static_cast<BGSPackageDataTarget *>(pData);
    if (!pTarget)
        return;
    AITargetContext targContext(pActor, arContext.pPackageContext->pPackage);
    BSPointerHandleSmartPointer<RefManager> spoccupiedFurniture(pActor->pCurrentProcess->GetOccupiedFurniture());
    bool bAtFurniture = spoccupiedFurniture && pTarget->IsAtTarget(targContext, spoccupiedFurniture);
    if (pActor->vf590() && bAtFurniture)
        return;
    BGSVisitProceduresInitActorLocation_SetInitialTarget(&arVisitor, pTarget);
    if (Actor_DoesFly(pActor)) {
        BSPointerHandleSmartPointer<RefManager> spcurrentFurniture(pActor->pCurrentProcess->GetCurrentFurniture());
        if (!(spcurrentFurniture && pTarget->IsAtTarget(targContext, spcurrentFurniture))) {
            ObjectHandle hfurniture = pTarget->GetTargetHandle(targContext);
            NiPointer<TESObjectREFR> spfurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hfurniture, spfurniture);
            if (spfurniture && TESObjectREFR_IsPerch(spfurniture))
                Actor_SetFlyState(pActor, FLY_STATE_PERCHING);
        }
    }
}
}   // namespace ns_BGSProcedureSit_InitActorLocation
#pragma pop_macro("VF1")

// @f4 0x1407003d0  shared/ai/BGSProcedureSleep.cpp:813
namespace ns_BGSProcedureSitSleepExecState_ProcessHigh {
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  template <class H> explicit NiPointer(const H &handle);
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
class AIProcess {
public:
  ObjectHandle GetCurrentFurniture() const;
  ObjectHandle GetOccupiedFurniture() const;
  void SetTarget(Actor *, ObjectHandle);
};
class ActorState {
public:
  struct Methods {
    void *other[36];
    unsigned (*GetSitSleepState)(ActorState *);
  } *methods;
};
class Actor {
public:
  char referenceComponents[0x128];
  ActorState state;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;
};
struct AITargetContext {
  Actor *actor;
  TESPackage *package;
};
class IAITarget {
public:
  struct Methods {
    void *base[4];
    ObjectHandle *(*GetTarget)(IAITarget *, ObjectHandle *,
                               const AITargetContext &);
    void *location[2];
    bool (*IsAtTarget)(IAITarget *, const AITargetContext &, TESObjectREFR *);
    bool (*HasNextTarget)(IAITarget *);
    void (*NextTarget)(IAITarget *);
  } *methods;
};
class BGSProcedureActivateExecState : public IProcedureTreeExecState {};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct PathRequest {
  BSPathingRequest *ptr;
  PathRequest() : ptr(0) {}
  ~PathRequest() {
    BSPathingRequest *request = ptr;
    if (request && !_InterlockedDecrement(&request->refCount))
      delete request;
  }
};
class BGSProcessContext {
public:
  struct State {
    Actor *actor;
    TESPackage *package;
  } *state;
};
class BGSProcedureSitSleepExecState {
public:
  void *behaviorType;
  IAITarget *pFurniture;
  BGSProcedureActivateExecState *pActivateExecState;
  BSPathingRequest *spPathRequest;
  bool bSleep, bIgnoreReservations;

protected:
  void ProcessHigh(BGSProcessContext &);
};
extern void BGSProcessContext_SetNodeFailed(BGSProcessContext *self);
extern void AIProcess_SetCurrentActionComplete(AIProcess *self, bool abValue);
extern void AIProcess_CloseEyes(AIProcess *self, class Actor &arActor);
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *self);
extern unsigned int TESObjectREFR_GetFirstFreeMarkerIndex(TESObjectREFR *self,
                                  class Actor const *apActorC,
                                  bool abIgnoreReservations);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const *self);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self,
                          class Actor const *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern void BGSProcedureSitSleepExecState_ProcessActivate(BGSProcedureSitSleepExecState *self,
                          class BGSProcessContext &arContext);
extern bool Actor_DidPathingFail(Actor const *self);
extern bool Actor_GetCurrentPathingRequest(Actor const *self, void *aspRetPathingSolution);
extern void BGSProcedureActivateExecState_GetPathingRequest(BGSProcedureActivateExecState *self,
                          void *arRequestOut);
extern void Actor_ClearPath(Actor *self);
extern void Actor_InitiateMovementBlockedPackage(Actor *self);
extern void BGSProcedureTreeExecStateFactory_DestroySafe(class IProcedureTreeExecState *apExecState);
// src: PC_PDB_2019 0x1407003d0
void BGSProcedureSitSleepExecState::ProcessHigh(BGSProcessContext &arContext) {
  Actor *actor = arContext.state->actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process) {
    BGSProcessContext_SetNodeFailed(&arContext);
    return;
  }
  if (!pFurniture) {
    BGSProcessContext_SetNodeFailed(&arContext);
    return;
  }
  NiPointer<TESObjectREFR> spcurrentFurniture(process->GetCurrentFurniture());
  NiPointer<TESObjectREFR> spoccupiedFurniture(process->GetOccupiedFurniture());
  TESPackage *package = arContext.state->package;
  AITargetContext targContext = {actor, package};
  unsigned desired = bSleep ? 7 : 3;
  unsigned other = bSleep ? 3 : 7;
  unsigned state = actor->state.methods->GetSitSleepState(&actor->state);
  bool atTarget = spoccupiedFurniture &&
                  pFurniture->methods->IsAtTarget(pFurniture, targContext,
                                                  spoccupiedFurniture);
  if ((state == desired || state == other) && atTarget) {
    AIProcess_SetCurrentActionComplete(process, true);
    if (bSleep)
      AIProcess_CloseEyes(process, *actor);
    BGSProcessContext_SetNodeSucceeded(&arContext);
    return;
  }
  ObjectHandle hgoalFurnitureRef;
  pFurniture->methods->GetTarget(pFurniture, &hgoalFurnitureRef, targContext);
  NiPointer<TESObjectREFR> spgoalFurnitureRef;
  RefrHandles::GetSmartPointer(hgoalFurnitureRef, spgoalFurnitureRef);
  bool finished = false;
  while (!finished) {
    if (spgoalFurnitureRef &&
        (spgoalFurnitureRef == spcurrentFurniture ||
         TESObjectREFR_GetFirstFreeMarkerIndex(spgoalFurnitureRef, actor, bIgnoreReservations) !=
             ~0u) &&
        TESObjectREFR_IsFurniture(spgoalFurnitureRef) &&
        TESObjectREFR_IsAnOwner(spgoalFurnitureRef, actor, true, false) &&
        !spgoalFurnitureRef.m_pObject->HasFormFlag(11))
      finished = true;
    else {
      if (!pFurniture->methods->HasNextTarget(pFurniture)) {
        spgoalFurnitureRef = 0;
        break;
      }
      pFurniture->methods->NextTarget(pFurniture);
      ObjectHandle next;
      hgoalFurnitureRef =
          *pFurniture->methods->GetTarget(pFurniture, &next, targContext);
      RefrHandles::GetSmartPointer(hgoalFurnitureRef, spgoalFurnitureRef);
    }
  }
  if (spgoalFurnitureRef) {
    process->SetTarget(actor, hgoalFurnitureRef);
    if ((state == desired || state == other) && spoccupiedFurniture &&
        pFurniture->methods->IsAtTarget(pFurniture, targContext,
                                        spoccupiedFurniture))
      BGSProcessContext_SetNodeSucceeded(&arContext);
    else {
      BGSProcedureSitSleepExecState_ProcessActivate(this, arContext);
      process->SetTarget(actor, hgoalFurnitureRef);
    }
    RefrHandles::GetSmartPointer(
        process->GetCurrentFurniture(),
        spcurrentFurniture);
    if (spcurrentFurniture) {
      if (Actor_DidPathingFail(actor)) {
        PathRequest spactorRequest, spactivateRequest;
        Actor_GetCurrentPathingRequest(actor, &spactorRequest);
        if (pActivateExecState) {
          BGSProcedureActivateExecState_GetPathingRequest(pActivateExecState, &spactivateRequest);
          if (spactorRequest.ptr == spactivateRequest.ptr) {
            Actor_ClearPath(actor);
            Actor_InitiateMovementBlockedPackage(actor);
          }
        }
      }
      return;
    }
  } else
    bIgnoreReservations = true;
  BGSProcedureTreeExecStateFactory_DestroySafe(pActivateExecState);
  pActivateExecState = 0;
  Actor_InitiateMovementBlockedPackage(actor);
  BGSProcessContext_SetNodeFailed(&arContext);
}
}   // namespace ns_BGSProcedureSitSleepExecState_ProcessHigh

// @f4 0x140700c00  shared/ai/BGSProcedureSleep.cpp:701
namespace ns_BGSProcedureSitSleepExecState_ProcessActivate {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char rotation[0x10];
  NiPoint3 Location;
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char state[0x130 - 0xe0];
  unsigned movement, action;
  char processState[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const ObjectHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
template <> inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &handle) : pObject(0) {
  RefHandles::GetSmartPointer(handle, *this);
}
class TESQuest;
struct BGSProcessParams {
  Actor *actor;
  void *package;
  BGSProcessParams(Actor *a, void *p) : actor(a), package(p) {}
};
class IAITarget {
public:
  virtual ~IAITarget();
  virtual void TargetSlot1();
  virtual void TargetSlot2();
  virtual void TargetSlot3();
  virtual ObjectHandle GetTarget(BGSProcessParams &);
  virtual TESBoundObject *GetAcquireObject(BGSProcessParams &);
};
class AIProcess {
public:
  char processData[0xdf];
  unsigned char ucProcessLevel;
  ObjectHandle GetCurrentFurniture() const;
};
class BGSProcedureActivateExecState : public IProcedureTreeExecState {};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  IProcedureTreeExecState *pExecState;
  bool bNodeSucceeded, bNodeFailed, bNodeRunning;
  BGSProcessContext(BGSProcessParams *data, IProcedureTreeExecState *state)
      : pData(data), pExecState(state), bNodeSucceeded(false), bNodeFailed(false), bNodeRunning(false) {}
};
class BGSProcedureSitSleepExecState {
  void *dispatch;
  IAITarget *pFurniture;
  BGSProcedureActivateExecState *pActivateExecState;
  BSPathingRequest *spPathRequest;
  bool bSleep, bIgnoreReservations;

protected:
  void ProcessActivate(BGSProcessContext &arContext);
};
extern void BGSProcedureActivateExecState_Process(BGSProcedureActivateExecState *, BGSProcessContext &);
extern unsigned AIProcess_GetFurnitureIndex(const AIProcess *);
extern void AIProcess_ClearFurniture(AIProcess *, Actor &, int);
extern void AIProcess_SetFurniture(AIProcess *, Actor &, ObjectHandle);
extern bool AIProcess_CalculateFurnitureEntryPointandAnimation(AIProcess *, Actor &, bool);
extern float AIProcess_GetFurnitureEntryAngle(const AIProcess *);
extern const NiPoint3 &AIProcess_GetFurnitureEntryPosition(const AIProcess *);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
extern IAIWorldLocation *BGSAIWorldLocationPointRadius_Allocate(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, float);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void BGSProcedureActivateExecState_Init_IAIWorldLocation(BGSProcedureActivateExecState *, IAITarget *, int, TESBoundObject *,
                          const IAIWorldLocation *, bool);
extern void BGSProcedureActivateExecState_SetPathRequest(BGSProcedureActivateExecState *, BSPathingRequest *const &);
extern void AIProcess_SetLastSeenLocation(AIProcess *, const NiPoint3 &);
extern bool TESObjectREFR_SetMarkerReserved(TESObjectREFR *, unsigned, Actor *, bool, bool);

struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual IProcedureTreeExecState *Create();
};
struct FactoryEntry {
  BSStringPool::Entry *key;
  IBSTCreator *value;
  FactoryEntry *next;
};
struct BSTFactoryManager {
  char managerState[12];
  unsigned capacity;
  char tableState[8];
  FactoryEntry *sentinel;
  FactoryEntry local[256];
  FactoryEntry *entries;
  __forceinline FactoryEntry *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uintptr_t>(name.pData), 0);
    FactoryEntry *found = 0;
    if (entries) {
      FactoryEntry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
};
extern BSTFactoryManager &BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureActivateExecState;
extern __declspec(thread) unsigned etMemContextS;
extern float fAIMarkerDestinationRadius_uValue_str;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
  ~ScopedMemoryTag() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x140700c00
void BGSProcedureSitSleepExecState::ProcessActivate(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  if (pActivateExecState) {
    BGSProcessContext activateContext(arContext.pData, pActivateExecState);
    BGSProcedureActivateExecState_Process(pActivateExecState, activateContext);
    return;
  }
  unsigned interaction = (actor->action >> 18) & 3;
  if (interaction != 0 && interaction != 2)
    return;
  BGSProcessParams targContext(actor, arContext.pData->package);
  ObjectHandle hfurniture = pFurniture->GetTarget(targContext);
  NiPointer<TESObjectREFR> spfurniture;
  RefHandles::GetSmartPointer(hfurniture, spfurniture);
  if (!spfurniture.pObject)
    return;
  NiPointer<TESObjectREFR> spcurrentFurniture(process->GetCurrentFurniture());
  bool exact = true;
  if (spcurrentFurniture.pObject != spfurniture.pObject || AIProcess_GetFurnitureIndex(process) == ~0u) {
    if (spcurrentFurniture.pObject)
      AIProcess_ClearFurniture(process, *actor, SIT_SLEEP_COUNT);
    AIProcess_SetFurniture(process, *actor, hfurniture);
    exact = !process->ucProcessLevel && AIProcess_CalculateFurnitureEntryPointandAnimation(process, *actor, false);
  }
  ScopedMemoryTag tag;
  float orientation = exact ? AIProcess_GetFurnitureEntryAngle(process) : 0.0f;
  unsigned fly = (actor->movement >> 14) & 7;
  float radius = fly && fly != 5 ? fAIMarkerDestinationRadius_uValue_str * 10.0f : fAIMarkerDestinationRadius_uValue_str;
  const NiPoint3 &position = exact ? AIProcess_GetFurnitureEntryPosition(process) : spfurniture.pObject->Location;
  TESObjectCELL *cell = spfurniture.pObject->pParentCell;
  IAIWorldLocation *location =
      BGSAIWorldLocationPointRadius_Allocate(position, cell, TESObjectREFR_GetWorldSpace(spfurniture.pObject), radius, orientation);
  FactoryEntry *factory = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().Find(BGSTypedItem_TypeName_BGSProcedureActivateExecState);
  pActivateExecState =
      factory && factory->value ? static_cast<BGSProcedureActivateExecState *>(factory->value->Create()) : 0;
  BGSProcedureActivateExecState_Init_IAIWorldLocation(pActivateExecState, pFurniture, 1, pFurniture->GetAcquireObject(targContext), location,
                exact);
  BGSProcedureActivateExecState_SetPathRequest(pActivateExecState, spPathRequest);
  AIProcess_SetLastSeenLocation(process, spfurniture.pObject->Location);
  BGSProcessContext activateContext(arContext.pData, pActivateExecState);
  BGSProcedureActivateExecState_Process(pActivateExecState, activateContext);
  if (exact)
    TESObjectREFR_SetMarkerReserved(spfurniture.pObject, AIProcess_GetFurnitureIndex(process), actor, true, false);
}
}   // namespace ns_BGSProcedureSitSleepExecState_ProcessActivate

// @f4 0x140701d30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureSit : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSit();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureSit_IProcedure_Create()
{
    return new BGSProcedureSit();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_Create

// @f4 0x140701dd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureSleep : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureSleep();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureSleep_IProcedure_Create()
{
    return new BGSProcedureSleep();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_Create
