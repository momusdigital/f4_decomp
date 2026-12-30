// Functions of shared/ai/BGSProcedureTravel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "shared/IProcedureTreeExecState.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "AIProcess.h"
#include "types/TESObjectCELL.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingRestrictions.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/MovementActorAvoidanceParameters.h"
#include "types/MeanderSettingsData.h"
#include "types/IMovementParameters.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESFileContainer.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "OBJ_REFR.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "enums/FLY_STATE.h"

// @f4 0x140703940  shared/ai/BGSProcedureTravel.cpp:709
namespace ns_BGSProcedureTravelExecState_ProcessNonHighFlight {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectHandle GetHandle();
};
class Actor : public TESObjectREFR {};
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
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual float GetAngle() const;
  virtual const NiPoint3 &GetPosition() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual void GetOuterBoundRadius();
  virtual void GetRadius();
  virtual void IsMobile();
  virtual bool HasAngle() const;
  virtual void GetPreferSoftPathing();
  virtual void GetPathingOrientAtEndTolerance();
  virtual void GetWorldLocation();
  virtual void IsSpherical();
  virtual ObjectHandle GetRef() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
  char start[0x48 - 0xc];
  float targetAngle;
  char targetPoint[8];
  float fTargetAngleTolerance;
  char goalLocation[0x83 - 0x58];
  unsigned char goalFlags;
  char requestData[0x140 - 0x84];
};
class PathingRequest : public BSPathingRequest {};
class PathingRequestFlyLand : public PathingRequest {
public:
  PathingRequestFlyLand();
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  unsigned hRef;
  char flightData[0x10];
  float fLandRadius, fLandHeight;
  bool bPerch;
  unsigned hLandTarget;
  NiPoint3 GroundLocation;
  int eLandType;
  float fMaxDistance, fFlightRadius;
  unsigned short usFlightFlags;
};
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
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
  template <class U> void Set(const RequestPtr<U> &other) {
    T *old = ptr;
    if (other.ptr)
      _InterlockedIncrement(&other.ptr->refCount);
    ptr = other.ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
struct BGSProcessParams {
  Actor *rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureTravelExecState {
protected:
  void *dispatch;
  const IAIWorldLocation *pDestination;
  const IPackageDataAIWorldLocationHandle* pPackLocData;
  RequestPtr<PathingRequest> spRequest;
  bool bNewPackage, bDoneClothesChange, bPreferPreferredPath, bAtDestination;
  bool bForceSoftRadius, bForceHardRadius, bIgnoreHeading, bSearchForLandingSite;
  bool bAllowWarpingInDialogue, bTriggeredLandingProcedure;
  void ProcessNonHighFlight(BGSProcessContext &arContext);
};
extern bool Actor_GetCurrentPathingRequest(const Actor *, RequestPtr<BSPathingRequest> &);
extern bool Actor_IsPathingComplete(const Actor *);
extern bool TESObjectREFR_IsSkyMarker(const TESObjectREFR *);
extern void Actor_WarpActorAndFollowers_NiPoint3(Actor *, const NiPoint3 &, float, float, TESObjectCELL *, TESWorldSpace *, bool,
                          bool, bool);
extern void Actor_StopFlight(Actor *, bool);
extern void BGSProcessContext_SetNodeSucceeded(BGSProcessContext *);
extern void Actor_StartFlight(Actor *, int);
extern void Actor_BuildRequest_TESObjectCELL(Actor *, const RequestPtr<BSPathingRequest> &, const NiPoint3 &, TESObjectCELL *,
                          TESWorldSpace *, float, void *, bool);
extern bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR *);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *, const RequestPtr<BSPathingRequest> &);

// src: PC_PDB_2019 0x140703940
void BGSProcedureTravelExecState::ProcessNonHighFlight(BGSProcessContext &arContext) {
  Actor *actor = arContext.pData->rProcessingActor;
  RequestPtr<BSPathingRequest> spcurRequest;
  Actor_GetCurrentPathingRequest(actor, spcurRequest);
  if (spRequest.ptr && spRequest.ptr == spcurRequest.ptr) {
    if (Actor_IsPathingComplete(actor)) {
      if (!bTriggeredLandingProcedure) {
        NiPointer<TESObjectREFR> spdestRef(pDestination->GetRef());
        if (!spdestRef.pObject || !TESObjectREFR_IsSkyMarker(spdestRef.pObject)) {
          bTriggeredLandingProcedure = true;
          Actor_WarpActorAndFollowers_NiPoint3(actor, pDestination->GetPosition(), pDestination->GetAngle(), 0.0f,
                        pDestination->GetCell(), pDestination->GetWorldSpace(), false, false, true);
          Actor_StopFlight(actor, true);
        }
      }
      BGSProcessContext_SetNodeSucceeded(&arContext);
    }
  } else {
    Actor_StartFlight(actor, FLY_STATE_CRUISING);
    RequestPtr<PathingRequestFlyLand> landing(new PathingRequestFlyLand);
    landing.ptr->hRef = actor->GetHandle().iBits;
    ObjectHandle hrefDestination = pDestination->GetRef();
    NiPointer<TESObjectREFR> sprefDestination;
    RefHandles::GetSmartPointer(hrefDestination, sprefDestination);
    {
      RequestPtr<BSPathingRequest> request(landing);
      const IAIWorldLocation *dest = pDestination;
      Actor_BuildRequest_TESObjectCELL(actor, request, dest->GetPosition(), dest->GetCell(), dest->GetWorldSpace(), -1.0f, 0,
                    false);
    }
    if (pDestination->HasAngle()) {
      float angle = pDestination->GetAngle();
      landing.ptr->goalFlags &= ~8;
      landing.ptr->goalFlags |= 4;
      landing.ptr->targetAngle = angle;
      landing.ptr->fTargetAngleTolerance = 0.0f;
    }
    if (sprefDestination.pObject) {
      landing.ptr->eLandType = TESObjectREFR_IsDragonCrashMarker(sprefDestination.pObject) ? 2 : 0;
      landing.ptr->hLandTarget = sprefDestination.pObject->GetHandle().iBits;
    }
    landing.ptr->bPerch = true;
    landing.ptr->fLandRadius = 200.0f;
    landing.ptr->fLandHeight = 400.0f;
    Actor_SetPathfindingGoal_BSTSmartPointer(actor, landing);
    spRequest.Set(landing);
  }
}
}   // namespace ns_BGSProcedureTravelExecState_ProcessNonHighFlight

// @f4 0x140703d40  shared/ai/BGSProcedureTravel.cpp:779
#pragma push_macro("VF1")
namespace ns_BGSProcedureTravelExecState_ProcessMiddleHigh {
class Actor;
#define VF1(n) virtual void vf##n();

class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESPackage;
class TESObjectREFR;


template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Base>
class BSPointerHandle : protected Base {
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle &other) { this->handle = other.handle; }
    const unsigned *Raw() const { return &this->handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &);
struct SmartPtr {
    TESObjectREFR *p;
    __forceinline SmartPtr(const unsigned *ahHandle) : p(0) { ResolveHandle(ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
};

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSolution {
public:
    virtual ~BSPathingSolution();
    long refCount;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

void *AllocateDefaultAlignedBytes(size_t size);

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
    char pad10[0x83 - 0x10];
    unsigned char flags83;
    char pad84[0x140 - 0x84];
};

class PathingRequestFly : public PathingRequest {
public:
};


template <class T, class Policy>
class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy> &other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T *old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    void Reset() {
        T *old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
    const BSTSmartPointer &operator=(T *apRhs);
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(class AIProcess *self);
extern unsigned PathingRequest_GetClassType();
extern unsigned PathingRequestFly_GetClassType();
extern bool Actor_GetCurrentPathingRequest(const class Actor *self, void *aspRetPathingSolution);
extern bool Actor_IsPathingComplete(const class Actor *self);
extern bool Actor_DidPathingFail(const class Actor *self);
extern bool Actor_IsPathValid(const class Actor *self);
unsigned *AIProcess_GetCurrentFurnitureHandle(void *, unsigned *);


class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    VF1(1) VF1(2) VF1(3)
    virtual float GetRefDistanceSqFrom(class Actor *) const;
    virtual bool IsRefAt(class Actor *) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3 &GetLocationCoord() const;
    virtual TESObjectCELL *GetParentCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    VF1(10)
    virtual float GetRadius() const;
    VF1(12)
    virtual bool GetPathingShouldOrientAtEnd() const;
    VF1(14) VF1(15) VF1(16) VF1(17)
    virtual ObjectHandle GetAsRef() const;
    VF1(19)
    virtual bool IsAirborne() const;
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
    virtual bool vf2d0();
    VF1(2000) VF1(2001) VF1(2002) VF1(2003) VF1(2004) VF1(2005) VF1(2006) VF1(2007) VF1(2008) VF1(2009) VF1(2010) VF1(2011)
    VF1(2012) VF1(2013) VF1(2014) VF1(2015) VF1(2016) VF1(2017) VF1(2018) VF1(2019) VF1(2020) VF1(2021) VF1(2022) VF1(2023)
    VF1(2024) VF1(2025) VF1(2026) VF1(2027) VF1(2028) VF1(2029) VF1(2030) VF1(2031) VF1(2032) VF1(2033) VF1(2034) VF1(2035)
    VF1(2036) VF1(2037) VF1(2038) VF1(2039) VF1(2040) VF1(2041) VF1(2042) VF1(2043) VF1(2044) VF1(2045) VF1(2046) VF1(2047)
    VF1(2048) VF1(2049) VF1(2050) VF1(2051) VF1(2052) VF1(2053) VF1(2054) VF1(2055) VF1(2056) VF1(2057) VF1(2058) VF1(2059)
    VF1(2060) VF1(2061) VF1(2062) VF1(2063) VF1(2064) VF1(2065) VF1(2066) VF1(2067) VF1(2068) VF1(2069) VF1(2070) VF1(2071)
    VF1(2072) VF1(2073) VF1(2074) VF1(2075) VF1(2076) VF1(2077) VF1(2078) VF1(2079) VF1(2080) VF1(2081) VF1(2082) VF1(2083)
    VF1(2084) VF1(2085) VF1(2086) VF1(2087) VF1(2088) VF1(2089) VF1(2090) VF1(2091) VF1(2092) VF1(2093) VF1(2094) VF1(2095)
    VF1(2096) VF1(2097) VF1(2098) VF1(2099) VF1(2100) VF1(2101) VF1(2102) VF1(2103) VF1(2104) VF1(2105) VF1(2106) VF1(2107)
    VF1(2108) VF1(2109) VF1(2110) VF1(2111) VF1(2112) VF1(2113) VF1(2114) VF1(2115) VF1(2116) VF1(2117) VF1(2118) VF1(2119)
    VF1(2120) VF1(2121) VF1(2122) VF1(2123) VF1(2124) VF1(2125) VF1(2126) VF1(2127) VF1(2128) VF1(2129) VF1(2130) VF1(2131)
    VF1(2132) VF1(2133) VF1(2134) VF1(2135) VF1(2136) VF1(2137) VF1(2138) VF1(2139) VF1(2140) VF1(2141) VF1(2142) VF1(2143)
    VF1(2144) VF1(2145) VF1(2146) VF1(2147) VF1(2148) VF1(2149) VF1(2150) VF1(2151) VF1(2152) VF1(2153) VF1(2154) VF1(2155)
    VF1(2156) VF1(2157)
    virtual void vf7c8();
    char pad30[0x130 - 0x30];
    unsigned flags130;
    char pad134[0x300 - 0x134];
    AIProcess *process;
    bool IsPassengerOnMount() const;
    bool IsInSittingSleepingState(bool abIncludeMount);
    bool IsImmobile() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest, const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool bWalkingExitsOnly);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspPathingRequest);
    void SetHeading(float afAngle);
    void StopMoving(float afDecelerationMult);
    void InitiateMovementBlockedPackage();
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    struct ActorData {
        Actor *pActor;
    } *pData;
};

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext &arContext, bool abMount);
};

class BGSProcedureTravelExecState {
protected:
    virtual void vf0();
    void ProcessNonHighFlight(BGSProcessContext &arContext);
    void ProcessMiddleHigh(BGSProcessContext &arContext, bool abRideHorse);
    bool GetUseSoftRadius() const;
    const IAIWorldLocation *pDestination;
    const IPackageDataAIWorldLocationHandle* pPackLocData;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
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

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryTag {
    unsigned saved;
    ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
    ~ScopedMemoryTag() { etMemContextS = saved; }
};
extern float fAIMoveDistanceToRecalcTravelToActor_uValue_str;
extern float fAIMoveDistanceToRecalcTravelPath_uValue_str;
extern float real_3f800000;

// src: PC_PDB_2019 0x140703d40
void BGSProcedureTravelExecState::ProcessMiddleHigh(BGSProcessContext &arContext, bool abRideHorse) {
    Actor *pActor = arContext.pData->pActor;
    bNewPackage = false;
    AIProcess *process = pActor->process;
    if (!process || !AIProcess_GetPackageThatIsRunning_2(process))
        return;
    unsigned level = (pActor->flags130 >> 14) & 7;
    if (level == 0 || level == 5) {
        if (spRequest.ptr && PathingRequest_GetClassType() == PathingRequestFly_GetClassType())
            spRequest.Reset();
        if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
            return;
        float fRadius = pDestination->GetRadius();
        bool bPathFailed = false;
        bool bPathComplete = true;
        if (abRideHorse && pActor->IsPassengerOnMount())
            return;
        if (bAtDestination && pDestination->IsRefAt(pActor)) {
            spRequest.Reset();
        } else {
            bAtDestination = false;
            BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
            Actor_GetCurrentPathingRequest(pActor, &spactorCurrentRequest);
            if (spRequest.ptr && spRequest.ptr == static_cast<void *>(spactorCurrentRequest.ptr)) {
                bPathComplete = Actor_IsPathingComplete(pActor);
                bPathFailed = Actor_DidPathingFail(pActor);
                Actor_IsPathValid(pActor);
                bAtDestination = bPathComplete && !bPathFailed;
            }
        }
        if (!bAtDestination && (bNewPackage || (bPathComplete && !bPathFailed))) {
            if (pActor->IsInSittingSleepingState(false)) {
                pActor->vf7c8();
                return;
            }
            if (!pActor->IsImmobile()) {
                ScopedMemoryTag tag;
                spRequest = new PathingRequest;
                pActor->BuildRequest(spRequest, pDestination->GetLocationCoord(), pDestination->GetParentCell(), pDestination->GetWorldSpace(), fRadius, 0, false);
                if (pActor->vf2d0() && pDestination->IsAirborne())
                    spRequest.ptr->flags83 |= 0x10;
                PathingRequest *r = spRequest.ptr; bool soft = GetUseSoftRadius(); r->flags83 &= 0xfc; r->flags83 |= soft ? 1 : 2;
                if (!pActor->SetPathfindingGoal(spRequest))
                    return;
            }
        }
        unsigned hFurn;
        SmartPtr spcurrentFurniture(AIProcess_GetCurrentFurnitureHandle(process, &hFurn));
        if (!bAtDestination && !bPathFailed) {
            if (pActor->IsInSittingSleepingState(false)) {
                pActor->vf7c8();
                return;
            }
            SmartPtr spdestRef(pDestination->GetAsRef().Raw());
            Actor *pTargetActor = 0;
            if (spdestRef.p)
                pTargetActor = spdestRef.p->formType == 0x41 ? static_cast<Actor *>(spdestRef.p) : 0;
            bool bTargetIsActor;
            if (pTargetActor) bTargetIsActor = true; else bTargetIsActor = false;
            const NiPoint3 &loc = pDestination->GetLocationCoord();
            const NiPoint3 *last = process->GetLastSeenLocation();
            float distSq;
            if (last) {
                float dx = last->x - loc.x;
                float dy = last->y - loc.y;
                float dz = last->z - loc.z;
                distSq = dx * dx + dy * dy + dz * dz;
            } else {
                distSq = 0.0f;
            }
            float thresh = bTargetIsActor ? fAIMoveDistanceToRecalcTravelToActor_uValue_str : fAIMoveDistanceToRecalcTravelPath_uValue_str;
            if (distSq > thresh * thresh ||
                (pDestination->GetRefDistanceSqFrom(pActor) > fRadius * fRadius && bPathComplete)) {
                if (!BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse)) {
                    ScopedMemoryTag tag;
                    spRequest = new PathingRequest;
                    pActor->BuildRequest(spRequest, pDestination->GetLocationCoord(), pDestination->GetParentCell(), pDestination->GetWorldSpace(), fRadius, 0, false);
                    process->SetLastSeenLocation(loc);
                    if (pActor->vf2d0() && pDestination->IsAirborne())
                        spRequest.ptr->flags83 |= 0x10;
                    PathingRequest *r = spRequest.ptr; bool soft = GetUseSoftRadius(); r->flags83 &= 0xfc; r->flags83 |= soft ? 1 : 2;
                    pActor->SetPathfindingGoal(spRequest);
                }
            }
        } else {
            if (pDestination->GetPathingShouldOrientAtEnd() && !bIgnoreHeading)
                pActor->SetHeading(pDestination->GetOrientation());
            pActor->StopMoving(real_3f800000);
            if (bAtDestination) {
                arContext.SetNodeSucceeded();
            } else if (bPathFailed) {
                spRequest.Reset();
                pActor->InitiateMovementBlockedPackage();
            }
        }

    } else {
        ProcessNonHighFlight(arContext);
    }
}
}   // namespace ns_BGSProcedureTravelExecState_ProcessMiddleHigh
#pragma pop_macro("VF1")

// @f4 0x140704470  shared/ai/BGSProcedureTravel.cpp:967
namespace ns_BGSProcedureTravelExecState_ProcessLow {
class TESWorldSpace;
class BSPathingAvoidNodeArray;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

void* AllocateDefaultAlignedBytes(size_t uiSize);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            if (apPtr)
                RefManager::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};


struct BSPathingGoal
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint8_t uiUnknown38;   // meaning unknown
    uint8_t uiUnknown39;   // meaning unknown
    uint8_t uiUnknown3A;   // meaning unknown
    uint8_t uiRadiusFlags;   // name is a guess; the low two bits pick the goal radius kind (1 soft, 2 hard)
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};






struct BSPathingStartArray;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }
};

class TESObjectREFR;
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual void UnknownVirtual18();
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float UnknownVirtual30() const;
    virtual const NiPoint3& UnknownVirtual38() const;
    virtual TESObjectCELL* UnknownVirtual40() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float UnknownVirtual58() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
};




class TESFileArray;





class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class BGSInventoryList;


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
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


class ActorState
{
public:
    virtual ~ActorState();
    uint32_t uiUnknown08;   // meaning unknown; bits 14-16 are the flight state
    uint32_t uiUnknown0C;   // meaning unknown
};


class bhkNonSupportContactEvent;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void StopMoving(float);
    bool IsImmobile() const;
    void SetHeading(float);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*,
        float, BSPathingAvoidNodeArray*, bool);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>&);

    uint32_t m_uFlags;               // NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

static_assert(sizeof(BSPathingRequest) == 0x140, "BSPathingRequest size");
static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor layout");

unsigned int PathingRequest_GetClassType();  // PathingRequest::GetClassType
unsigned int PathingRequestFly_GetClassType();  // PathingRequestFly::GetClassType
void* AIProcess_GetPackageThatIsRunning_2(AIProcess* pProcess);  // AIProcess::GetPackageThatIsRunning
bool Actor_IsWaitingOnPath(Actor* pActor);         // Actor::IsPathing (pack name; a second function under the same name)
bool Actor_IsPathing(Actor* pActor);         // Actor::IsPathing

class BGSProcessParams
{
public:
    Actor* pActor;
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase
{
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abRideHorse);
};


class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
protected:
    void ProcessLow(BGSProcessContext& arContext, bool abRideHorse);
    void ProcessNonHighFlight(BGSProcessContext& arContext);
    bool GetUseSoftRadius() const;

public:
    const IAIWorldLocation* pDestination;
    const IPackageDataAIWorldLocationHandle* pPackLocData;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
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

// src: PC_PDB_2019 0x140704470
void BGSProcedureTravelExecState::ProcessLow(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor* pActor = arContext.rParams.pActor;
    bNewPackage = false;
    if (!pActor->pCurrentProcess || !AIProcess_GetPackageThatIsRunning_2(pActor->pCurrentProcess) || Actor_IsWaitingOnPath(pActor))
        return;

    unsigned int flightState = (pActor->ActorState::uiUnknown08 >> 14) & 7;
    if (flightState != 0 && flightState != 5)
    {
        ProcessNonHighFlight(arContext);
        return;
    }

    // Drop a request left over from flying (reading of the check is a guess).
    if (spRequest.pPtr && PathingRequest_GetClassType() == PathingRequestFly_GetClassType())
        spRequest = 0;

    bAtDestination = pDestination->IsRefAt(pActor);
    if (bAtDestination)
    {
        if (Actor_IsPathing(pActor))
            pActor->StopMoving(1.0f);
        arContext.SetNodeSucceeded();
        return;
    }

    float fRadius = pDestination->UnknownVirtual58();
    bool bNotPathing = !Actor_IsPathing(pActor);
    if (BGSProcedureBase::MountOrDismountHorse(arContext, abRideHorse))
        return;

    if (!bAtDestination)
    {
        if (bNotPathing && !pActor->IsImmobile())
        {
            AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x4a), false, 0, 0);
            spRequest = new PathingRequest;
            pActor->BuildRequest(spRequest, pDestination->UnknownVirtual38(), pDestination->UnknownVirtual40(),
                pDestination->GetWorldSpace(), fRadius, 0, false);
            PathingRequest* pRequest = spRequest.pPtr;
            bool bSoftRadius = GetUseSoftRadius();
            pRequest->Goal.uiRadiusFlags &= ~3;
            pRequest->Goal.uiRadiusFlags |= bSoftRadius ? 1 : 2;
            pActor->SetPathfindingGoal(spRequest);
        }
    }
    else
    {
        if (pDestination->GetPathingShouldOrientAtEnd() && !bIgnoreHeading)
            pActor->SetHeading(pDestination->UnknownVirtual30());
        arContext.SetNodeSucceeded();
    }
}
}   // namespace ns_BGSProcedureTravelExecState_ProcessLow

// @f4 0x140705540  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureTravel_IProcedure_Create {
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

class BGSProcedureTravel : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureTravel();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureTravel_IProcedure_Create()
{
    return new BGSProcedureTravel();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureTravel_IProcedure_Create
