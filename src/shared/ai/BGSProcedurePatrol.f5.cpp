// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/BGSTypedItem.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "ActorPackage.h"
#include "types/BGSProcedureUseIdleMarkerExecState.h"
#include "types/BGSProcedureSitSleepExecState.h"
#include "types/BGSProcessParams.h"

// @f4 0x1406ec010  shared/ai/BGSProcedurePatrol.cpp:223
namespace ns_BGSProcedurePatrol_InitExecState {
// Fallout 4 1.10.163, BGSProcedurePatrol::InitExecState.
// src: PC_PDB_2019 0x1406ec010

class Actor;
class BGSPackageFlagOverrides;
class BGSProcedureSitSleepExecState;
class BGSProcedureUseIdleMarkerExecState;
class HandleManager;
class IAIWorldLocation;
class IVisitProcedures;
class ObjectListIterInterface;
class TESBoundObject;
class TESObjectREFR;
class TESQuest;

// The element count and the heap block of the engine's dynamic array.  src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

// An object a handle can point at: the low 10 bits of its count are references, the rest its entry index.
// src: PC_PDB_2019 (BSHandleRefObject, QRefCount 0x14000b050, QHandleEntryIndex 0x14000afe0)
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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// An actor.  src: PC_PDB_2019 (Actor bases)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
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

private:
    NiPointer(const NiPointer& aRhs);
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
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
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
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
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// An intrusively counted object.  src: PC_PDB_2019 BSIntrusiveRefCounted (DecRef 0x140003ed0)
struct BSIntrusiveRefCounted {
    uint32_t IncRef() { return static_cast<uint32_t>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount))); }
    uint32_t DecRef() { return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }

    uint32_t uiRefCount;
};

// The reference-counting policy of BSTSmartPointer.  src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount (0x1400058f0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject)
    {
        if (apObject != 0) {
            apObject->IncRef();
        }
    }

    static void Release(T* apObject)
    {
        if (apObject != 0 && apObject->DecRef() == 0) {
            delete apObject;
        }
    }
};

// A smart pointer that holds a reference on an intrusively counted object.  src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Policy<T>::Release(pObject); }

    T* operator->() const { return pObject; }

    T* pObject;

private:
    BSTSmartPointer(const BSTSmartPointer& arRhs);
};


// Where a path starts.  src: PC_PDB_2019 BSPathingStart
class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// One request for a path.  src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
};

// The world location a target resolves to.  src: PC_PDB_2019 AIWorldLocationContext
class AIWorldLocationContext {
public:
    TESObjectREFR& rUser;
    const BGSPackageDataList& rPackageData;
    const TESQuest* pQuest;
};

// Who a target is resolved for.  src: PC_PDB_2019 AITargetContext (0x1406c38a0, QUser 0x1406c3890)
class AITargetContext {
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}

    TESObjectREFR& QUser() const { return rUser; }

    TESObjectREFR& rUser;
    const TESQuest* pQuest;
};

// A piece of package data that resolves to a world location.  src: PC_PDB_2019 IAIWorldLocationHandle
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    virtual ObjectListIterInterface* GetIterInterface();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;
};

// src: PC_PDB_2019 IPackageDataAIWorldLocationHandle
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {
};

// A piece of package data that resolves to a reference.  src: PC_PDB_2019 IAITarget (GetRefOrContainer 0x1406b1380)
class IAITarget : public IPackageDataAIWorldLocationHandle {
public:
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext& arContext) const;
    virtual TESBoundObject* GetObjectA(AITargetContext& arContext) const;
    virtual unsigned int GetAcquireType() const;
};

// Package data with a name and flags in one word.  src: PC_PDB_2019 BGSNamedPackageData
template <class T>
class BGSNamedPackageData : public T {
public:
    uint64_t NameAndFlags;
};

// Package data holding one value.  src: PC_PDB_2019 BGSPackageDataBasicTemplate
template <class T, class V>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T> {
public:
    V Data;
};

// A boolean package data: its value is the second flag bit.  src: PC_PDB_2019 BGSPackageDataBool (QData 0x140012000)
class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool QData() const { return ((NameAndFlags >> 1) & 1) != 0; }
};

// A float package data.  src: PC_PDB_2019 BGSPackageDataFloat
class BGSPackageDataFloat : public BGSPackageDataBasicTemplate<IPackageData, float> {
public:
    float QData() const { return Data; }
};

// BGSProcedureBase::ParameterArray::GetParam.  src: f4decomp_symbols.json 0x1406c09e0
void* PackageDataArray_GetAt(void* apParameters, unsigned int auiIndex, void* apPackageDataList);

// Actor::GetCurrentPathingRequest.  src: f4decomp_symbols.json 0x140dae8e0
bool Actor_GetCurrentPathingRequest(const Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRetRequest);

// The patrol points an actor walks.  src: PC_PDB_2019 PatrolActorPackageData (Init 0x140f57590, QHasPatrolPoints 0x140f57860)
class PatrolActorPackageData {
public:
    bool Init(Actor* apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInitialRef,
              bool abRepeatable, bool abStartAtNearestPoint, bool abWaitForOccupiedPoints);
    bool QHasPatrolPoints() const;
};

class BGSProcessContext;

// What a procedure is processing.  src: PC_PDB_2019 BGSProcessParams
class BGSProcessParams {
public:
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    ActorPackage& rActorPackage;
    IVisitProcedures& rVisitor;
    float fSeconds;
    unsigned int eProcessLevel;
    bool bPackageDone;
    bool bEvaluateConditions;
    bool bContinueProcessing;
    bool bProcedureControlsSpeedAtPathEnd;
    bool bLoadIntoFurniture;
};

// Package data pointing at a target.  src: PC_PDB_2019 BGSPackageDataPointerTemplate
template <class T, class Pointed>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
public:
    Pointed* Pointer;
};

class PackageTarget;

// A reference package data.  src: PC_PDB_2019 BGSPackageDataRef
class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget> {
};

// What the patrol procedure keeps while it runs.  src: PC_PDB_2019 BGSProcedurePatrolExecState
class PathingRequest;
class BSPathingSolution;
class BSActorPathingMessageQueue;
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
    BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    PathingRequest* spPathRequest;                  // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    PathingRequest* spNextPathRequest;              // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    BSPathingSolution* spNextPath;                     // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>
    PathingRequest* spToOneAheadMarkerPathRequest;  // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    PathingRequest* spOneToTwoAheadMarkerPathRequest; // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    BSActorPathingMessageQueue* spBuildingNextPathQueue;        // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

// What one procedure is run with.  src: PC_PDB_2019 BGSProcessContext (SetNodeFailed 0x140717100)
class BGSProcessContext {
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// The shared part of every procedure.  src: PC_PDB_2019 BGSProcedureBase
class BGSProcedureBase : public IProcedure {
public:
    // src: PC_PDB_2019 BGSProcedureBase::ParameterArray
    class ParameterArray {
    public:
        // src: PC_PDB_2019 BGSProcedureBase::ParameterArray::Parameter
        struct Parameter {
            uint64_t NameAndFlags;
            IPackageData* pData;
        };

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
    };

    template <class T>
    T* GetParam(BGSProcessContext& arContext, unsigned int auiIndex) const;

    template <class T, class R>
    R GetParam(BGSProcessContext& arContext, unsigned int auiIndex, R aDefault) const;

    ParameterArray Parameters;
    unsigned int uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;
};

// Reads one of the procedure's parameters as a pointer.  src: PC_PDB_2019 0x1406c3140
template <class T>
T* BGSProcedureBase::GetParam(BGSProcessContext& arContext, unsigned int auiIndex) const
{
    return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt(
        const_cast<ParameterArray*>(&Parameters), auiIndex, &arContext.rParams.PackageData)));
}

// Reads one of the procedure's parameters as a value, or the default when it is absent.
// src: PC_PDB_2019 0x1400100d0, 0x140010110
template <class T, class R>
R BGSProcedureBase::GetParam(BGSProcessContext& arContext, unsigned int auiIndex, R aDefault) const
{
    BGSPackageDataList& rList = arContext.rParams.PackageData;
    IPackageData* const pData = static_cast<IPackageData*>(PackageDataArray_GetAt(
        const_cast<ParameterArray*>(&Parameters), auiIndex, &rList));
    return pData != 0 ? static_cast<T*>(pData)->QData() : aDefault;
}

// A procedure with a fixed list of parameter types.  src: PC_PDB_2019 BGSProcedureTyped
template <class Base>
class BGSProcedureTyped : public Base {
};

// Walks an actor between patrol points.  src: PC_PDB_2019 BGSProcedurePatrol
class BGSProcedurePatrol : public BGSProcedureTyped<BGSProcedureBase> {
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// Gives the patrol state its patrol points, the first one the target resolves to.
// src: PC_PDB_2019 0x1406ec010
void BGSProcedurePatrol::InitExecState(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.rParams.rProcessingActor;
    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    if (rExecState.pPatrolData->QHasPatrolPoints()) {
        return;
    }

    AITargetContext targContext(rActor, arContext.rParams.pQuest);
    IAITarget* const pTarget = GetParam<IAITarget>(arContext, 0);

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentPath;
    Actor_GetCurrentPathingRequest(&rActor, spcurrentPath);
    rExecState.bPathThroughMarker = spcurrentPath.pObject != 0
        && spcurrentPath.pObject->Goal.fNormalizedSpeedAtGoal > 0.0f;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hfirstPointRef = pTarget->GetRefOrContainer(targContext);
    NiPointer<TESObjectREFR> spfirstPointRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hfirstPointRef, spfirstPointRef);
    if (spfirstPointRef.m_pObject != 0) {
        const bool bRepeatable = GetParam<BGSPackageDataBool, bool>(arContext, 2, false);
        const bool bStartAtNearestPoint = GetParam<BGSPackageDataBool, bool>(arContext, 3, false);
        rExecState.pPatrolData->Init(&rActor, hfirstPointRef,
                                     bRepeatable, bStartAtNearestPoint, false);
        if (rExecState.pPatrolData->QHasPatrolPoints()) {
            rExecState.fStandardPatrolPointRadius = GetParam<BGSPackageDataFloat, float>(arContext, 1, 0.0f);
        } else {
            arContext.SetNodeFailed();
        }
    } else {
        arContext.SetNodeFailed();
    }
}
}   // namespace ns_BGSProcedurePatrol_InitExecState

// @f4 0x1406ee010  shared/ai/BGSProcedurePatrol.cpp:1375
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSProcedurePatrol_UpdateBuildQueue {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Both path tangents occupy separate 16-byte aligned stack slots.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class PatrolActorPackageData {
public:
    // The caller supplies handle storage immediately after the object pointer.
    RefHandle &GetFutureReference(RefHandle &result, unsigned lookAhead, bool allowLoop);
};
template <class T> class NiPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const RefHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

template <> inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : pObject(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
class Pathing {
public:
    // The call passes result storage in the second argument and returns its address.
    BSPathingLocation &MakePathingLocation(BSPathingLocation &result, const TESObjectREFR *);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, loc);
        Location.uiClientData = clientData;
    }
    __forceinline void SetHeading(float angle) {
        Tangent = angle;
        (&Location.uiClientData)[0] &= ~2;
        (&Location.uiClientData)[0] |= 1;
    }
    __forceinline void SetMoving(bool moving) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= moving ? 8 : 0;
    }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    float GetZAngle(const NiPoint3 &, float) const;
    __forceinline float Heading(float fallback) const { return GetZAngle(Location.Location, fallback); }
    __forceinline void SetHeading(float angle) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= 4;
        TargetPoint.x = angle;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
};
class PathingRequest : public BSPathingRequest {};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
    volatile long refCount;
    bool IsValid() const;
    bool FindTangentOnPath(float, NiPoint3 &) const;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() {
        if (!_InterlockedDecrement(&refCount)) {
            BSPathingSolution_dtor(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
template<class T> class PathingPtr {
public:
    T *pPtr;
    explicit PathingPtr(T *p = 0) : pPtr(p) { if (p) p->AddRef(); }
    __forceinline ~PathingPtr() { T *old = pPtr; if (old) old->Release(); }
    T *operator->() const { return pPtr; }
    __forceinline void Clear() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            old->Release();
        }
    }
    PathingPtr &operator=(const PathingPtr &rhs) {
        T *old = pPtr;
        T *next = rhs.pPtr;
        if (next != old) {
            if (next) next->AddRef();
            pPtr = next;
            if (old) old->Release();
        }
        return *this;
    }
};
class BSActorPathingMessage {
public:
    int msgType;
    PathingPtr<BSPathingRequest> spRequest;
    PathingPtr<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};
class BSActorPathingMessageQueue {
public:
    volatile long refCount;
    bool TryPop(BSActorPathingMessage &);
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }
};
class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();
extern BSPathManager *BSPathManager_ctor(BSPathManager *);
extern bool BSPathManager_BuildPath(BSPathManager *, const PathingPtr<BSPathingRequest> &,
                           const PathingPtr<BSActorPathingMessageQueue> &, bool);
class BSPathManager {
public:
    static __forceinline BSPathManager *Instance() {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }
};
class BGSProcedurePatrolExecState {
public:
    void *methods;
    float fStandardPatrolPointRadius;
    PatrolActorPackageData *pPatrolData;
    BGSProcedureUseIdleMarkerExecState *pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState *pSitSleepExecState;
    char FurnTarget[0x20];
    PathingPtr<PathingRequest> spPathRequest, spNextPathRequest;
    PathingPtr<BSPathingSolution> spNextPath;
    PathingPtr<PathingRequest> spToOneAheadMarkerPathRequest, spOneToTwoAheadMarkerPathRequest;
    PathingPtr<BSActorPathingMessageQueue> spBuildingNextPathQueue;
protected:
    friend class BGSProcedurePatrol;
    float GetPatrolPointRadius() const;
};
class BGSProcessContext {
public:
    BGSProcessParams &rParams;
    BGSProcedurePatrolExecState &rExecState;
};
class BGSProcedurePatrol {
protected:
    bool UpdateBuildQueue(BGSProcessContext &, const TESObjectREFR &, bool) const;
};
extern void BGSProcedurePatrol_BuildAppropriatePathingRequest(const BGSProcedurePatrol *, const BGSProcessContext &, const TESObjectREFR &,
                          float, PathingPtr<PathingRequest> &);
extern const float TWOPI_BGSProcedurePatrol;
extern const float real_3f800000;
extern float fMaxAngleToBlendPathTangentsSC;
static const float pi = 3.141592654f;
static __forceinline float NormalizeAngle(float angle) {
    if (angle > pi) angle = fmodf(angle - -pi, 2.0f * pi) - pi;
    else if (angle < -pi) angle = fmodf(angle - -pi, 2.0f * pi) + pi;
    return angle;
}

// src: PC_PDB_2019 0x1406ee010
bool BGSProcedurePatrol::UpdateBuildQueue(BGSProcessContext &arContext,
    const TESObjectREFR &arCurrentPatrolReferenceC, bool abPathRepeatableC) const {
    MemoryContext memory(0x4a);
    BGSProcedurePatrolExecState &state = arContext.rExecState;
    bool success = true;
    BSActorPathingMessage pathMessage;
    while (state.spBuildingNextPathQueue.pPtr && state.spBuildingNextPathQueue->TryPop(pathMessage)) {
        if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr ||
            pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr) {
            bool failed = true;
            if (pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
                if (!state.spNextPathRequest.pPtr) {
                    RefHandle handle;
                    NiPointer<TESObjectREFR> sponeRefAhead(state.pPatrolData->GetFutureReference(handle, 1, abPathRepeatableC));
                    if (sponeRefAhead.pObject) {
                        BGSProcedurePatrol_BuildAppropriatePathingRequest(this, arContext, *sponeRefAhead.pObject, state.GetPatrolPointRadius(), state.spNextPathRequest);
                        PathingRequest *request = state.spNextPathRequest.pPtr;
                        BSPathingLocation start;
                        request->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(start, &arCurrentPatrolReferenceC));
                        BSPathingLocation_dtor(&start);
                        if (state.spPathRequest.pPtr) {
                            float heading = state.spPathRequest->Goal.Heading(arCurrentPatrolReferenceC.data.Angle.z);
                            state.spNextPathRequest->Start.SetHeading(heading);
                        }
                        float angle = sponeRefAhead->data.Angle.z;
                        AlignedPoint pathTangent = NiPoint3::ZERO;
                        if ((pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(real_3f800000, pathTangent)) ||
                            (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent))) {
                            if (pathTangent.x != 0 || pathTangent.y != 0)
                                angle = NiPoint3_GetZAngleFromVector(&pathTangent);
                        }
                        state.spNextPathRequest->Goal.SetHeading(angle);
                        state.spNextPathRequest->Goal.fNormalizedSpeedAtGoal = 1.0f;
                        failed = false;
                    }
                } else {
                    float incoming = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    float outgoing = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    AlignedPoint pathTangent = NiPoint3::ZERO;
                    if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                        pathMessage.spSolution->FindTangentOnPath(real_3f800000, pathTangent) &&
                        (pathTangent.x != 0 || pathTangent.y != 0)) {
                        incoming = NiPoint3_GetZAngleFromVector(&pathTangent);
                        failed = false;
                    } else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                               pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent) &&
                               (pathTangent.x != 0 || pathTangent.y != 0)) {
                        outgoing = NiPoint3_GetZAngleFromVector(&pathTangent);
                        failed = false;
                    }
                    incoming = NormalizeAngle(incoming);
                    outgoing = NormalizeAngle(outgoing);
                    if (!failed) {
                        float delta = outgoing - incoming;
                        if (delta > pi) delta -= TWOPI_BGSProcedurePatrol;
                        else if (delta < -pi) delta += TWOPI_BGSProcedurePatrol;
                        float heading = fabsf(NormalizeAngle(delta)) < fMaxAngleToBlendPathTangentsSC ? incoming + delta * 0.5f : outgoing;
                        state.spNextPathRequest->Goal.SetHeading(heading);
                        state.spNextPathRequest->Start.SetMoving(state.spPathRequest.pPtr &&
                            state.spPathRequest->Goal.fNormalizedSpeedAtGoal > 0.0f);
                        PathingPtr<BSPathingRequest> baseRequest(state.spNextPathRequest.pPtr);
                        BSPathManager_BuildPath(BSPathManager::Instance(), baseRequest, state.spBuildingNextPathQueue, true);
                    }
                }
                if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr)
                    state.spToOneAheadMarkerPathRequest.Clear();
                else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr)
                    state.spOneToTwoAheadMarkerPathRequest.Clear();
            }
            success = !failed;
        } else if (pathMessage.spRequest.pPtr == state.spNextPathRequest.pPtr &&
                   pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
            state.spNextPath = pathMessage.spSolution;
            state.spBuildingNextPathQueue.Clear();
        }
    }
    return success;
}
}   // namespace ns_BGSProcedurePatrol_UpdateBuildQueue
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1406ee810  shared/ai/BGSProcedurePatrol.cpp:1468
namespace ns_BGSProcedurePatrol_CreateQueueAndBuildPathToNextAndPathToFuture {
// BGSProcedurePatrol::CreateQueueAndBuildPathToNextAndPathToFuture: for a patrolling actor that is not flying, starts
// building the path on from the current patrol marker. With the next two markers known and the path running through
// the next one, it requests a path to the next marker and one from there to the marker after it; otherwise, with a
// path already under way and the path running through the current marker, it requests one path from the current to
// the next marker that keeps the present path's heading and speed and ends facing the next marker's heading.
// src: PC_PDB_2019 0x1406ee810 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// Private stand-ins for the types the kit does not ship with the members used here.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4A
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code. The
// thread's present context is etMemContextS in the PDB: the shared Setting header declares it as a thread-local word
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion and operator->, getPtr, the comparison with a pointer, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, QIndex and QAge)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor and its parameter)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
};

class HandleManager;

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of this instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries, the handle table: one instance of a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (GetSmartPointer and its parameters); the body as the game's own copy of this instance has it
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member, GetAngleOnReference)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const NiPoint3A& GetAngleOnReference() const { return data.Angle; }

    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0f0[0x20];
};


// src: PDB 1.10.155 (enumerators)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementState
{
    virtual ~IMovementState();
};

// src: PDB 1.10.155 (base, members, GetFlyState, GetFlying): a perching actor does not count as flying, as the game's
// own copy of GetFlying shows
class ActorState : public IMovementState
{
public:
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }

    bool GetFlying() const
    {
        FLY_STATE eFlyState = GetFlyState();
        return eFlyState != FLY_STATE_NONE && eFlyState != FLY_STATE_PERCHING;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PDB 1.10.155 (member)
class BGSProcessParams
{
public:
    Actor& rProcessingActor;
};

// src: PDB 1.10.155 (members, QActor, QExecState)
class BGSProcessContext
{
public:
    Actor& QActor() const { return rParams.rProcessingActor; }
    IProcedureTreeExecState& QExecState() const { return rExecState; }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
};

// src: PDB 1.10.155 (member, IncRef, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and their parameter), as the game's own copies show them
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor, operator=, operator->, GetPtr, operator!=)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr)
    {
        pPtr = apPtr;
        RefManager<T>::Acquire(apPtr);
    }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, operator=, the destructor); the three pointer members' range as one gap of their type,
// which gives the location its alignment
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation&);
    ~BSPathingLocation();

    NiPoint3 Location;
    uint64_t unknown010[0x3];
    uint8_t unknown028[0x3];
    unsigned char uiClientData;  // 2B
};

// src: PDB 1.10.155 (members, SetLocation, SetTangent, SetTangentType, SetStartsMoving and their parameters, the
// tangent types); the bodies as the game's own copies show them, the starts-moving bit (8) among them
class BSPathingStart
{
public:
    enum START_TANGENT_TYPE
    {
        START_TANGENT_NONE = 0,
        START_TANGENT_SET = 1,
        START_TANGENT_KEEP = 2,
        START_TANGENT_MASK = 3
    };

    // the location's client data belongs to the start, so it survives a new location
    void SetLocation(const BSPathingLocation& arDestination)
    {
        unsigned char uiClientData = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = uiClientData;
    }

    void SetTangent(const float aTangent) { Tangent = aTangent; }

    void SetTangentType(START_TANGENT_TYPE aeType)
    {
        Location.uiClientData &= ~START_TANGENT_MASK;
        Location.uiClientData |= aeType;
    }

    void SetStartsMoving(bool aValue)
    {
        Location.uiClientData = (Location.uiClientData & ~8) | (aValue ? 8 : 0);
    }

    BSPathingLocation Location;
    float Tangent;  // 30
};

// src: PDB 1.10.155 (members, SetTargetType and its parameter, the target types, QLocation, GetZAngle); SetTargetType
// as the game's own copy shows it
class BSPathingGoal
{
public:
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 4,
        FACE_TARGET_POINT = 8,
        FACE_TARGET_POINT_HEADING = 12,
        FACE_TARGET_MASK = 12
    };

    void SetTargetType(FACE_TARGET_TYPE aeType)
    {
        Location.uiClientData &= ~FACE_TARGET_MASK;
        Location.uiClientData |= aeType;
    }

    const BSPathingLocation& QLocation() const { return Location; }

    float GetZAngle(const NiPoint3&, float) const;

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;  // 0C
    BSPathingLocation Location;  // 10
    uint8_t unknown040[0x8];
    float fNormalizedSpeedAtGoal;  // 48
};

// src: PDB 1.10.155 (base, members, the destructor in slot 0, SetOrigin, SetInitialPathHeading, SetGoalAngleToFace,
// SetNormalizedSpeedAtGoal, QNormalizedSpeedAtGoal, SetStartsMoving, QGoal and their parameters); the setters as the
// game's own copies show them: SetGoalAngleToFace keeps the tolerance unless one is given (FLT_MIN, which its copy
// compares with, stands for none)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetOrigin(const BSPathingLocation& arOrigin) { Start.SetLocation(arOrigin); }

    void SetInitialPathHeading(float afInitialPathHeading)
    {
        Start.SetTangent(afInitialPathHeading);
        Start.SetTangentType(BSPathingStart::START_TANGENT_SET);
    }

    void SetGoalAngleToFace(float afTargetAngle, float afTolerance = FLT_MIN)
    {
        Goal.SetTargetType(BSPathingGoal::FACE_TARGET_ANGLE);
        Goal.TargetPoint.x = afTargetAngle;
        if (afTolerance != FLT_MIN)
            Goal.fTargetAngleTolerance = afTolerance;
    }

    void SetNormalizedSpeedAtGoal(float afSpeed) { Goal.fNormalizedSpeedAtGoal = afSpeed; }
    float QNormalizedSpeedAtGoal() const { return Goal.fNormalizedSpeedAtGoal; }

    void SetStartsMoving(bool aStartsMoving) { Start.SetStartsMoving(aStartsMoving); }

    const BSPathingGoal& QGoal() const { return Goal; }

    BSPathingStart Start;  // 10
    BSPathingGoal Goal;    // 48
    uint8_t unknown098[0xA8];
};

// src: PDB 1.10.155 (base)
class PathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155 (base, the constructor)
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSActorPathingMessageQueue();

    uint8_t unknown004[0x34];
};

// src: PDB 1.10.155 (QInstance, BuildPath)
class BSPathManager
{
public:
    static BSPathManager* QInstance();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>&, const BSTSmartPointer<BSActorPathingMessageQueue>&, bool);
};

class Pathing;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's local: the pathing singleton; the shared map does not name it
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PDB 1.10.155 (the singleton templates, QInstance and QInstancePtr); the template has one instance here, so
// QInstancePtr's zero-initialized local is read through its placeholder
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (class template BSTSDMTraits)
template <class T, class Op>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDMBase)
template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T& QInstance() { return *QInstancePtr(); }

    // The function-local static of QInstancePtr, which the game inlines here, read through its placeholder because the
    // checker binds only placeholders; it is zero-initialized, so there is no guard or registration to write.
    static T*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_Pathing; }
};

// src: PDB 1.10.155 (class template BSTSingletonSDM)
template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
};

// src: PDB 1.10.155 (base, MakePathingLocation)
class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR*);
};

// src: PDB 1.10.155 (GetCurrentReference, GetFutureReference)
class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(unsigned int, bool);
};

class BGSProcedurePatrol;

// src: PDB 1.10.155 (members, GetPatrolPointRadius); the procedure reads its protected radius
class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
    friend class BGSProcedurePatrol;

public:
    uint8_t unknown008[0x8];
    PatrolActorPackageData* pPatrolData;  // 10
    uint8_t unknown018[0x30];
    BSTSmartPointer<PathingRequest> spPathRequest;                     // 48
    BSTSmartPointer<PathingRequest> spNextPathRequest;                 // 50
    uint8_t unknown058[0x8];
    BSTSmartPointer<PathingRequest> spToOneAheadMarkerPathRequest;     // 60
    BSTSmartPointer<PathingRequest> spOneToTwoAheadMarkerPathRequest;  // 68
    BSTSmartPointer<BSActorPathingMessageQueue> spBuildingNextPathQueue;  // 70
    uint8_t unknown078[0x8];

protected:
    float GetPatrolPointRadius() const;
};

// src: PDB 1.10.155 (ShouldPathThroughReference, BuildAppropriatePathingRequest, CreateQueueAndBuildPathToNext-
// AndPathToFuture)
class BGSProcedurePatrol
{
protected:
    bool ShouldPathThroughReference(BGSProcessContext&, const TESObjectREFR&) const;
    void BuildAppropriatePathingRequest(const BGSProcessContext&, const TESObjectREFR&, float, BSTSmartPointer<PathingRequest>&) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, const bool abPathRepeatableC) const;
};

// src: PC_PDB_2019 0x1406ee810
void BGSProcedurePatrol::CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, const bool abPathRepeatableC) const
{
    AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);

    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.QExecState());  // Q14: the patrol exec state cast once, kept for the bytes (the PDB lists no such local; the cast at each use, or the reference declared after the flying test, makes the target DIFFER)

    if (arContext.QActor().GetFlying())
        return;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentRef(rExecState.pPatrolData->GetCurrentReference());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sponeRefAhead(rExecState.pPatrolData->GetFutureReference(1, abPathRepeatableC));
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptwoRefAhead(rExecState.pPatrolData->GetFutureReference(2, abPathRepeatableC));

    if (spcurrentRef && sponeRefAhead)
    {
        if (sptwoRefAhead && ShouldPathThroughReference(arContext, *sponeRefAhead))
        {
            // a path to the next marker, and one from it to the marker after it
            rExecState.spBuildingNextPathQueue = new BSActorPathingMessageQueue;

            BuildAppropriatePathingRequest(arContext, *sponeRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spToOneAheadMarkerPathRequest);
            rExecState.spToOneAheadMarkerPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(spcurrentRef));
            if (rExecState.spPathRequest != 0)
            {
                // leave the current marker the way the present path arrives at it
                const BSPathingGoal& rGoal = rExecState.spPathRequest->QGoal();  // Q14: the present path's goal, kept for the bytes (the PDB lists no such local; QGoal() written out at its uses makes the target DIFFER)
                float fHeading = rGoal.GetZAngle(rGoal.QLocation().Location, spcurrentRef->GetAngleOnReference().z);  // Q14: the heading toward the current marker, kept for the bytes (the PDB lists no such local; written out at its use makes the target DIFFER)
                rExecState.spToOneAheadMarkerPathRequest->SetInitialPathHeading(fHeading);
            }
            BSPathManager::QInstance()->BuildPath(rExecState.spToOneAheadMarkerPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);

            BuildAppropriatePathingRequest(arContext, *sptwoRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spOneToTwoAheadMarkerPathRequest);
            rExecState.spOneToTwoAheadMarkerPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(sponeRefAhead));
            BSPathManager::QInstance()->BuildPath(rExecState.spOneToTwoAheadMarkerPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);
        }
        else if (rExecState.spPathRequest != 0 && ShouldPathThroughReference(arContext, *spcurrentRef))
        {
            // one path from the current marker to the next, carrying on the present path's heading and speed
            rExecState.spBuildingNextPathQueue = new BSActorPathingMessageQueue;

            BuildAppropriatePathingRequest(arContext, *sponeRefAhead, rExecState.GetPatrolPointRadius(), rExecState.spNextPathRequest);
            rExecState.spNextPathRequest->SetOrigin(Pathing::QInstance().MakePathingLocation(spcurrentRef));
            const BSPathingGoal& rGoal = rExecState.spPathRequest->QGoal();  // Q14: the present path's goal, kept for the bytes (the PDB lists no such local; QGoal() written out at its uses makes the target DIFFER)
            float fHeading = rGoal.GetZAngle(rGoal.QLocation().Location, spcurrentRef->GetAngleOnReference().z);  // Q14: the heading toward the current marker, kept for the bytes (the PDB lists no such local; written out at its use makes the target DIFFER)
            rExecState.spNextPathRequest->SetInitialPathHeading(fHeading);
            rExecState.spNextPathRequest->SetGoalAngleToFace(sponeRefAhead->GetAngleOnReference().z);
            rExecState.spNextPathRequest->SetNormalizedSpeedAtGoal(0.0f);
            rExecState.spNextPathRequest->SetStartsMoving(0.0f < rExecState.spPathRequest->QNormalizedSpeedAtGoal());
            BSPathManager::QInstance()->BuildPath(rExecState.spNextPathRequest.GetPtr(), rExecState.spBuildingNextPathQueue, true);
        }
    }
}
}   // namespace ns_BGSProcedurePatrol_CreateQueueAndBuildPathToNextAndPathToFuture
