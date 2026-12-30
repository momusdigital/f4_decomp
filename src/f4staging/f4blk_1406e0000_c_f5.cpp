// src/f4staging/f4blk_1406e0000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406ec010
namespace f4m_1406ec010 {
// Fallout 4 1.10.163, BGSProcedurePatrol::InitExecState.
// src: PC_PDB_2019 0x1406ec010

class Actor;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcedureSitSleepExecState;
class BGSProcedureUseIdleMarkerExecState;
class ActorPackage;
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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

// One piece of a package's data.  src: PC_PDB_2019 IPackageData
class IPackageData {
public:
    virtual ~IPackageData();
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
void* PackageDataArray_GetAt_1406c09e0(void* apParameters, unsigned int auiIndex, void* apPackageDataList);

// Actor::GetCurrentPathingRequest.  src: f4decomp_symbols.json 0x140dae8e0
bool FUN_140dae8e0(const Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRetRequest);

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

// The state one node of a procedure tree keeps.  src: PC_PDB_2019 IProcedureTreeExecState
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// One procedure tree item's own state.  src: PC_PDB_2019 BGSTypedItem
template <class T, class Base>
class BGSTypedItem : public Base {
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
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
    BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    void* spPathRequest;                  // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    void* spNextPathRequest;              // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    void* spNextPath;                     // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>
    void* spToOneAheadMarkerPathRequest;  // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    void* spOneToTwoAheadMarkerPathRequest; // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>
    void* spBuildingNextPathQueue;        // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>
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

// The interface every procedure implements.  src: PC_PDB_2019 IProcedure
class IProcedure {
public:
    virtual ~IProcedure();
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
    return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
        const_cast<ParameterArray*>(&Parameters), auiIndex, &arContext.rParams.PackageData)));
}

// Reads one of the procedure's parameters as a value, or the default when it is absent.
// src: PC_PDB_2019 0x1400100d0, 0x140010110
template <class T, class R>
R BGSProcedureBase::GetParam(BGSProcessContext& arContext, unsigned int auiIndex, R aDefault) const
{
    BGSPackageDataList& rList = arContext.rParams.PackageData;
    IPackageData* const pData = static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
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
    FUN_140dae8e0(&rActor, spcurrentPath);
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
}   // namespace f4m_1406ec010
