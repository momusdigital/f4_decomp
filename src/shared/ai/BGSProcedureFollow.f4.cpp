// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <utility>
#include <new>
#include "Setting.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "shared/BGSPackageDataList.h"
#include "BSPointerHandle.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedure.h"
#include "shared/IBSTCreator.h"
#include "types/TESPackage.h"
#include "types/IPackageDataAIWorldLocationHandle.h"

// @f4 0x1406da600  shared/ai/BGSProcedureFollow.cpp:193
namespace ns_BGSProcedureFollow_InitExecState {

template <uint32_t IndexBits = 21, uint32_t AgeBits = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};





struct HandleEntry {
    volatile uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                arHandle.uiHandle = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        arHandle.uiHandle = 0;
        return false;
    }

    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        return false;
    }
};

void AIProcess_SetFollowTarget(AIProcess* apProcess, BSPointerHandle<TESObjectREFR> ahTarget);

struct ActorBodyBlock {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
};


class BGSProcedureTargetContext {
public:
    Actor* pActor;
    void* pContextData;
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual BSPointerHandle<TESObjectREFR> GetTargetHandle(const BGSProcedureTargetContext& arContext) const;
    virtual void GetObjectA();
    virtual void GetAcquireType();
    virtual void IsValidTarget();
    virtual bool HasMoreTargets() const;
    virtual void AdvanceTarget();
};

class BGSProcedureDataTarget : public IAITarget, public IPackageData {
public:
};

struct BGSProcedureDataBool {
    void* vtable;
    bool bFlag0 : 1;
    bool bValue : 1;
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState {
public:
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unk0C;
    uint64_t pEndWhenFollowerAtLocation;
    uint64_t pEndWhenLeaderAtLocation;
    uint64_t pEndWhenLeaderLeavesLocation;
    uint64_t spRequest_pPtr;
    uint64_t spTargetNotFollowingPathBuildingQueue_pPtr;
    uint64_t spTargetNotFollowingPathRequest_pPtr;
    uint64_t spTargetNotFollowingPathNextPath_pPtr;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    bool bFlag68;
    bool bFlag69;
};

class TESQuest;
struct BGSProcessParams {
    Actor* pActor;
    TESQuest* pContextData;
    TESPackage* pPackage;
};

class BGSProcessContext {
public:
    void SetNodeFailed();

    TESPackage* GetPackage() const {
        return rParams.pPackage;
    }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void* BGSProcedureBase_ParameterArray_GetParam_2(const void* apParamArray, uint32_t auiIndex, TESPackage* apPackage);

class BGSProcedureFollow {
public:
    virtual ~BGSProcedureFollow();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    uint64_t paramsData[6];
};

// src: PC_PDB_2019 0x1406da600
void BGSProcedureFollow::InitExecState(BGSProcessContext& arContext) const {
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;

    IPackageData* pRawTarget = static_cast<IPackageData*>(BGSProcedureBase_ParameterArray_GetParam_2(paramsData, 0, arContext.GetPackage()));
    BGSProcedureDataTarget* pTarget = static_cast<BGSProcedureDataTarget*>(pRawTarget);
    if (pTarget) {
        BGSProcedureTargetContext targContext;
        targContext.pContextData = arContext.rParams.pContextData;
        targContext.pActor = pActor;

        BSPointerHandle<TESObjectREFR> htarget = pTarget->GetTargetHandle(targContext);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);

        while (!sptarget && pTarget->HasMoreTargets()) {
            pTarget->AdvanceTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                pTarget->GetTargetHandle(targContext),
                sptarget);
        }

        if (!sptarget) {
            arContext.SetNodeFailed();
            return;
        }

        rExecState.hTarget = htarget;
        if (pActor->pCurrentProcess) {
            AIProcess_SetFollowTarget(pActor->pCurrentProcess, htarget);
        }

        BGSProcedureDataBool* pBool3 = static_cast<BGSProcedureDataBool*>(BGSProcedureBase_ParameterArray_GetParam_2(paramsData, 3, arContext.GetPackage()));
        rExecState.bFlag69 = pBool3 ? pBool3->bValue : false;

        BGSProcedureDataBool* pBool5 = static_cast<BGSProcedureDataBool*>(BGSProcedureBase_ParameterArray_GetParam_2(paramsData, 5, arContext.GetPackage()));
        rExecState.bFlag68 = pBool5 ? pBool5->bValue : false;
    } else {
        arContext.SetNodeFailed();
    }
}
}   // namespace ns_BGSProcedureFollow_InitExecState

// @f4 0x1406da820  shared/ai/BGSProcedureFollow.cpp:311
namespace ns_BGSProcedureFollow_Process {
class TESQuest;
class IPackageData;


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's unit sees this body; it keeps no pointer to arSmartPointerOut, so the caller keeps the resolved
    // pointer in a register across later calls. noalias states that here.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

// Package data the procedure reads: a bool keeps its value in bit 1 of the flags byte, a float at +0x10.
class IPackageData
{
public:
    virtual ~IPackageData();
    uint8_t ucFlags;     // 08
    uint8_t pad09[7];
};

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (ucFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public IPackageData
{
public:
    float fValue;        // 10
};

class BGSProcessParams
{
public:
    Actor* pActor;                       // 00
    TESQuest* pQuest;                    // 08
    BGSPackageDataList* pPackageData;    // 10
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;               // 00
    IProcedureTreeExecState& rExecState;     // 08
    bool bNodeDone;                          // 10
    bool bNodeSucceeded;                     // 11
    bool bSuccessCompletesPackage;           // 12
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abMatchSpeed);

    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    uint8_t pad0c[0x50];                      // 0c
    float fMinDistance;                       // 5c
    float fMaxDistance;                       // 60
};

void* PackageDataArray_GetAt(void* apArray, unsigned int auiIndex, void* apPackageData);

extern float fFollowSlowdownZoneWidth_uValue_str;
extern float fFollowMatchSpeedZoneWidth_uValue_str;

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext) const;   // 48

    template <class T> const T* GetParamL(unsigned int auiIndex, BGSPackageDataList* apList) const
    {
        return (const T*)PackageDataArray_GetAt((void*)Parameters, auiIndex, apList);
    }

    uint8_t Parameters[0x20];   // 08
};

// src: PC_PDB_2019 0x1406da820
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406da820
void BGSProcedureFollow::Process(BGSProcessContext& arContext) const
{
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);

    const BGSPackageDataBool* pMatchSpeed = GetParamL<BGSPackageDataBool>(4, arContext.rParams.pPackageData);
    bool bMatchSpeed = pMatchSpeed ? pMatchSpeed->GetValue() : false;

    float fMin = fFollowSlowdownZoneWidth_uValue_str;
    const BGSPackageDataFloat* pMin = GetParamL<BGSPackageDataFloat>(1, arContext.rParams.pPackageData);
    if (pMin)
        fMin = pMin->fValue;
    rExecState.fMinDistance = fMin;

    float fMax = fFollowMatchSpeedZoneWidth_uValue_str;
    const BGSPackageDataFloat* pMax = GetParamL<BGSPackageDataFloat>(2, arContext.rParams.pPackageData);
    if (pMax)
        fMax = pMax->fValue;
    rExecState.fMaxDistance = fMax;

    if (!(rExecState.fMaxDistance >= rExecState.fMinDistance))
    {
        float fTemp = rExecState.fMinDistance;
        rExecState.fMinDistance = rExecState.fMaxDistance;
        rExecState.fMaxDistance = fTemp;
    }

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
    if (sptarget)
    {
        rExecState.Process(arContext, bMatchSpeed);
    }
    else
    {
        InitExecState(arContext);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
        if (sptarget)
            rExecState.Process(arContext, bMatchSpeed);
    }
}
}   // namespace ns_BGSProcedureFollow_Process

// @f4 0x1406dac60  shared/ai/BGSProcedureFollow.cpp:393
namespace ns_BGSProcedureFollowTo_InitExecState {
class Actor;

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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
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
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class AIProcess {
public:
  void AIProcess_SetFollowTarget(ObjectHandle ahRef);
};
class Actor {
public:
  char actorData[0x300];
  AIProcess *currentProcess;
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class BGSProcedureFollowToExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
  const IAIWorldLocation *pLocation;
  char pad18[0x50];
  bool bFlag68;
  bool bFlag69;
  char pad6a[2];
  bool bProtectLeader;
};

struct BGSProcessParams {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureFollowToExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
  void SetNodeFailed();
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *AllocateLocation(BGSProcessContext &, unsigned, const IAIWorldLocation *&) const;
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.BGSProcedureBase_ParameterArray_GetParam_2(index, context.Data());
    return pParam ? pParam->Boolean() : false;
  }
};

class BGSProcedureFollowTo : public BGSProcedureBase {
public:
  char pad[0x38 - 0x20];
  bool bProtectLeader;
  virtual void InitExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406dac60
void BGSProcedureFollowTo::InitExecState(BGSProcessContext &arContext) const {
  BGSProcedureFollowToExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  TargetData *pTarget = static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam_2(0, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(actor, arContext.package->package);
    ObjectHandle htarget = pTarget->GetTarget(targContext);
    NiPointer<TESObjectREFR> sptarget;
    RefrHandles::GetSmartPointer(htarget, sptarget);
    while (!sptarget && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      RefrHandles::GetSmartPointer(pTarget->GetTarget(targContext), sptarget);
    }
    if (sptarget) {
      pState->hTarget = htarget;
      if (actor.currentProcess)
        actor.currentProcess->AIProcess_SetFollowTarget(htarget);
      AllocateLocation(arContext, 1, pState->pLocation);
      pState->bFlag69 = GetBool(arContext, 4);
      pState->bFlag68 = GetBool(arContext, 6);
      pState->bProtectLeader = bProtectLeader;
    } else
      arContext.SetNodeFailed();
  } else
    arContext.SetNodeFailed();
}
}   // namespace ns_BGSProcedureFollowTo_InitExecState

// @f4 0x1406deed0  shared/ai/BGSProcedureFollow.cpp:1888
namespace ns_BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest {
class PathingRequest
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00 (scalar deleting destructor)

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeletingDestructor(1);
	}

	long uiRefCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : ptr(0) {}
	template <class U>
	BSTSmartPointer(const BSTSmartPointer<U>& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	BSTSmartPointer(BSTSmartPointer&& a_rhs) : ptr(a_rhs.ptr) { a_rhs.ptr = 0; }
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	BSTSmartPointer& operator=(BSTSmartPointer&& a_rhs)
	{
		if (ptr != a_rhs.ptr) {
			T* old = ptr;
			ptr = a_rhs.ptr;
			a_rhs.ptr = old;
		}
		return *this;
	}

	T* operator->() const { return ptr; }

	T* ptr;
};

class HandlerData : public PathingRequest
{
public:
	uint8_t  unk10[0x80];
	uint32_t pending;  // 90
};

class IMovementSetGoal
{
public:
	virtual void Unk00();
	virtual void SetGoal();
	virtual void SetRequestRestrictions();
	virtual void Notify(void* a_key, const BSTSmartPointer<PathingRequest>& a_data);  // 18
};

class MovementControllerAI
{
public:
	virtual void Unk00();
	virtual void RegisterInterface();
	virtual void Unk02();
	virtual IMovementSetGoal* QueryInterface(const void* a_id);  // 18
};

struct HandlerSource;
MovementControllerAI** Actor_QMovementControllerNPC(HandlerSource* a_source);

extern const uint8_t IMovementSetGoal_TypeString;  // interface id

// src: reasoned - hands the current data to the source's sink, then makes the queued data current.
struct BGSProcedureFollowExecState
{
	void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData();
	void BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest(HandlerSource* a_source);

	uint64_t                     unk00;    // 00
	uint64_t                     unk08;    // 08
	uint64_t                     pEndWhenFollowerAtLocation;    // 10
	uint64_t                     pEndWhenLeaderAtLocation;    // 18
	uint64_t                     pEndWhenLeaderLeavesLocation;    // 20
	BSTSmartPointer<HandlerData> queued;   // 28
	uint64_t                     spTargetNotFollowingPathBuildingQueue;    // 30
	BSTSmartPointer<HandlerData> current;  // 38
	uint8_t                      key[8];   // 40
};

void BGSProcedureFollowExecState::BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest(HandlerSource* arActorC)
{
	current->pending = 0;
	if (*Actor_QMovementControllerNPC(arActorC)) {
		IMovementSetGoal* sink = (*Actor_QMovementControllerNPC(arActorC))->QueryInterface(&IMovementSetGoal_TypeString);
		if (sink)
			sink->Notify(key, current);
	}
	std::swap(current, queued);
	BGSProcedureFollowExecState_ClearTargetNotFollowingPathData();
}
}   // namespace ns_BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest

// @f4 0x1406e06e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_Create {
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
    ParameterArray() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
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

class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFollow();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureFollow_IProcedure_Create()
{
    return new BGSProcedureFollow();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_Create

// @f4 0x1406e0780  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);


template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
};

class BGSPackageFlagOverrides;
class BGSProcedureBase : public IProcedure {
    struct ParameterArray {
        struct Parameter;
        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
        ParameterArray() : bPointerMode(false) {}
    } Parameters;
    unsigned uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();
};
class BGSProcedureFollowTo : public BGSProcedureBase {
    bool bProtectLeader;
public:
    BGSProcedureFollowTo() : bProtectLeader(false) {}
    virtual ~BGSProcedureFollowTo();
};

template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1406e0780
IProcedure* BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSProcedureFollowTo), 0, false);
    return new (storage) BGSProcedureFollowTo;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_Create

// @f4 0x142a5b170  shared/ai/BGSProcedureFollow.cpp:71
namespace ns_init_bEndOfPathTracksTargetWhenTargetNotFollowingPathS {
// src: PC_PDB_2019 0x142a5b170: bEndOfPathTracksTargetWhenTargetNotFollowingPathS. One definition, two functions: its dynamic initializer 0x142a5b170 and its atexit
// destructor 0x142bba300.
SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI", false);
}   // namespace ns_init_bEndOfPathTracksTargetWhenTargetNotFollowingPathS

// @f4 0x142a5b1d0  shared/ai/BGSProcedureFollow.cpp:70
// src: PC_PDB_2019 0x142a5b1d0: bUseTargetNotFollowingPathBehaviorS. One definition, two functions: its dynamic initializer 0x142a5b1d0 and its atexit
// destructor 0x142bba340.
SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);

// @f4 0x142a5bb00  shared/ai/BGSProcedureFollow.cpp:81
namespace ns_init_uFollowingCompanionFailsBeforeWarpAttempt {
// src: PC_PDB_2019 0x142a5bb00: uFollowingCompanionFailsBeforeWarpAttempt. One definition, two functions: its dynamic initializer 0x142a5bb00 and its atexit
// destructor 0x142bba600.
SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
}   // namespace ns_init_uFollowingCompanionFailsBeforeWarpAttempt

// @f4 0x142bba300
// src: PC_PDB_2019 0x142a5b170: bEndOfPathTracksTargetWhenTargetNotFollowingPathS. One definition, two functions: its dynamic initializer 0x142a5b170 and its atexit
// destructor 0x142bba300.
SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI", false);

// @f4 0x142bba340
namespace ns_atexit_bUseTargetNotFollowingPathBehaviorS {
// src: PC_PDB_2019 0x142a5b1d0: bUseTargetNotFollowingPathBehaviorS. One definition, two functions: its dynamic initializer 0x142a5b1d0 and its atexit
// destructor 0x142bba340.
SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);
}   // namespace ns_atexit_bUseTargetNotFollowingPathBehaviorS

// @f4 0x142bba380
// src: PC_PDB_2019 0x142a5b250: fDefaultTimeAheadToCalculateGoalS. One definition, two functions: its dynamic initializer 0x142a5b250 and its atexit
// destructor 0x142bba380.
SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS("fDefaultTimeAheadToCalculateGoal:Pathfinding", 2.0f);

// @f4 0x142bba3c0
// src: PC_PDB_2019 0x142a5b2c0: fDistanceToStopMultiplierToBuildNewPathS. One definition, two functions: its dynamic initializer 0x142a5b2c0 and its atexit
// destructor 0x142bba3c0.
SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS("fDistanceToStopMultiplierToBuildNewPath:Pathfinding", 1.2f);

// @f4 0x142bba400
// src: PC_PDB_2019 0x142a5b330: fFollowingCompanionFailsAtDistanceRatio. One definition, two functions: its dynamic initializer 0x142a5b330 and its atexit
// destructor 0x142bba400.
SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio("fFollowingCompanionFailsAtDistanceRatio", 2.0f);

// @f4 0x142bba440
// src: PC_PDB_2019 0x142a5b3a0: fFollowingCompanionPreferredWarpDistance. One definition, two functions: its dynamic initializer 0x142a5b3a0 and its atexit
// destructor 0x142bba440.
SettingT<INISettingCollection> fFollowingCompanionPreferredWarpDistance("fFollowingCompanionPreferredWarpDistance", 400.0f);

// @f4 0x142bba480
// src: PC_PDB_2019 0x142a5b450: fMaxSpeedPercentageReachedToMakeNewPathS. One definition, two functions: its dynamic initializer 0x142a5b450 and its atexit
// destructor 0x142bba480.
SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS("fMaxSpeedPercentageReachedToMakeNewPath:Pathfinding", 0.1f);

// @f4 0x142bba4c0
// src: PC_PDB_2019 0x142a5b4c0: fMaxTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b4c0 and its atexit
// destructor 0x142bba4c0.
SettingT<INISettingCollection> fMaxTimeToStartMovingS("fMaxTimeToStartMoving:Pathfinding", 1.0f);

// @f4 0x142bba500
// src: PC_PDB_2019 0x142a5b530: fMinTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b530 and its atexit
// destructor 0x142bba500.
SettingT<INISettingCollection> fMinTimeToStartMovingS("fMinTimeToStartMoving:Pathfinding", 0.25f);

// @f4 0x142bba540
// src: PC_PDB_2019 0x142a5b5a0: fPathDistanceOnNewPathToCheckSpeedS. One definition, two functions: its dynamic initializer 0x142a5b5a0 and its atexit
// destructor 0x142bba540.
SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS("fDistanceToCheck:Pathfinding", 100.0f);

// @f4 0x142bba580
// src: PC_PDB_2019 0x142a5b610: fPercentageOfRadiusToStartPathingIntoRequestS. One definition, two functions: its dynamic initializer 0x142a5b610 and its atexit
// destructor 0x142bba580.
SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS("fPercentageOfRadiusToStartPathingIntoRequest:Pathfinding", 0.8f);

// @f4 0x142bba5c0
// src: PC_PDB_2019 0x142a5b680: fPrecentageMinRadiusToGetFollowersToS. One definition, two functions: its dynamic initializer 0x142a5b680 and its atexit
// destructor 0x142bba5c0.
SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS("fPrecentageMinRadiusToGetFollowersTo:Pathfinding", 0.9f);

// @f4 0x142bba600
// src: PC_PDB_2019 0x142a5bb00: uFollowingCompanionFailsBeforeWarpAttempt. One definition, two functions: its dynamic initializer 0x142a5bb00 and its atexit
// destructor 0x142bba600.
SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
