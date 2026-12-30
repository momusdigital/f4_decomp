#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BaseFormComponent.h"
#include "BSSpinLock.h"
#include <math.h>
#include "Setting.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IPackageData.h"
#include "shared/TESPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/ActorPackageData.h"
#include "types/BGSIdleCollection.h"
#include "types/BGSPackageFlagOverrides.h"
extern SettingT<GameSettingCollection> fAIPatrolHysteresisWidth;

// src: PC_PDB_2019 0x1406edb40 (the function name, its parameters and the local)
// src: PDB 1.10.155 (class, member and parameter names, bases and layouts of every type below)

class PackageLocation;
class PackageTarget;
class TESIdleForm;
class TESQuest;
class TESWorldSpace;
class PatrolActorPackageData;

// src: PDB 1.10.155
enum FLY_STATE : int
{
    FLY_STATE_NONE = 0x0,
    FLY_STATE_TAKEOFF = 0x1,
    FLY_STATE_CRUISING = 0x2,
    FLY_STATE_HOVERING = 0x3,
    FLY_STATE_LANDING = 0x4,
    FLY_STATE_PERCHING = 0x5,
    FLY_STATE_ACTION = 0x6,
};


// src: PDB 1.10.155 (size 0x10, the name and flags word at 0x8; its low byte holds the flags)
class BGSNamedPackageData : public IPackageData
{
public:
    bool GetLoop() const { return (((unsigned __int8)NameAndFlags >> 1) & 1) != 0; }
    unsigned __int64 NameAndFlags;   // 0x8
};


// src: PDB 1.10.155 (size 0x38)
class BGSProcedureBase : public IProcedure
{
public:
    // src: PDB 1.10.155 (size 0x20)
    class ParameterArray
    {
    public:
        // src: PDB 1.10.155 (size 0x8)
        union Parameter
        {
            unsigned __int8 ucUID;
            IPackageData* pPointer;
        };

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;   // 0x0
        bool bPointerMode;                                        // 0x18
    };

    ParameterArray Parameters;                  // 0x8
    unsigned int uiFlags;                       // 0x28
    BGSPackageFlagOverrides* pFlagOverrides;    // 0x30
};

// src: PDB 1.10.155 (size 0x20)
class TESBoundObject : public TESForm
{
public:
    unsigned __int64 BoundData;   // 0x20
};

// src: PDB 1.10.155 (the static X marker)
extern TESBoundObject* pXMarker;

// src: PDB 1.10.155 (size 0x10)
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;   // 0x8
};

// src: PDB 1.10.155 (size 0x48; the cell flags at 0x40)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;      // 0x30
    BSSpinLock GrassTaskLock;        // 0x38
    unsigned __int16 sCellFlags;     // 0x40
};


// src: PDB 1.10.155 (size 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned __int8 ucMaxSpeed;
    unsigned __int16 iFOBehaviorFlags;
    unsigned __int16 iPackageSpecificFlags;
};

// src: PDB 1.10.155 (size 0x50; the idle collection at 0x48)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;               // 0x20
    TESPackageData* pPackData;           // 0x30
    PackageLocation* pPackLoc;           // 0x38
    PackageTarget* pPackTarg;            // 0x40
    BGSIdleCollection* pIdleCollection;   // 0x48
};


// src: PDB 1.10.155 (size 0x18; the patrol data at 0x10)
class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
public:
    float fStandardPatrolPointRadius;       // 0x8
    PatrolActorPackageData* pPatrolData;    // 0x10

protected:
    float GetPatrolPointRadius() const;

    friend class BGSProcedurePatrol;
};

// src: PDB 1.10.155 (size 0x20; the package data at 0x10)
class BGSProcessParams
{
public:
    Actor* rProcessingActor;            // 0x0
    TESQuest* pQuest;                   // 0x8
    BGSPackageDataList* PackageData;    // 0x10
};

// src: PDB 1.10.155 (size 0x14; the exec state at 0x8)
class BGSProcessContext
{
public:
    BGSProcessParams* rParams;             // 0x0
    IProcedureTreeExecState* rExecState;   // 0x8
    bool bNodeDone;                        // 0x10
    bool bNodeSucceeded;                   // 0x11
    bool bSuccessCompletesPackage;         // 0x12

    BGSProcessParams* GetParams() const { return rParams; }
};


// src: PDB 1.10.155 (size 0x38; the references at 0x18)
class PatrolActorPackageData : public ActorPackageData
{
public:
    int eState;   // 0x8
    float fCurrentTimeAtReference;   // 0xc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> References;   // 0x18
    unsigned int iLoopAroundIndex;   // 0x30
    bool bCircularArray;             // 0x34

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(unsigned int auiIndex, bool abLoop);
};



// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>; GetSmartPointer kept copy 0x14000ac90)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

class BGSProcedurePatrol : public BGSProcedureBase
{
protected:
    bool ShouldPathThroughReference(BGSProcessContext& arContext, const TESObjectREFR& arReferenceC) const;

    float GetWaitTimeForPatrolPoint(const BGSPackageDataList& arPackageData, const TESObjectREFR* apReference) const;
};

// BGSProcedureBase::ParameterArray::GetParam
void* PackageDataArray_GetAt(void* apParameters, unsigned int auiIndex, void* apPackageData);
// AIProcess::GetPackageThatIsRunning
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);
// TESObjectREFR::IsMarker (const member in the map; the shared TESObjectREFR.h does not declare it)
bool TESObjectREFR_IsMarker(const TESObjectREFR* apReference);
// TESObjectREFR::GetWorldSpace (const member in the map; the shared TESObjectREFR.h does not declare it)
TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* apReference);

// src: PC_PDB_2019 0x1406edb40
bool BGSProcedurePatrol::ShouldPathThroughReference(BGSProcessContext& arContext, const TESObjectREFR& arReferenceC) const
{
    BGSProcedurePatrolExecState* pExecState = static_cast<BGSProcedurePatrolExecState*>(arContext.rExecState);
    Actor* pActor = arContext.rParams->rProcessingActor;
    TESBoundObject* pObjectReference = arReferenceC.data.pObjectReference;

    bool bPathThrough = pObjectReference != nullptr
        && (pObjectReference->cFormType == 49
            || pObjectReference->IsHeadingMarker()
            || pObjectReference == pXMarker);

    if (pActor->nFlyState != FLY_STATE_NONE && pActor->nFlyState != FLY_STATE_PERCHING)
    {
        bPathThrough = TESObjectREFR_IsMarker(&arReferenceC) && ((unsigned __int8)(arReferenceC.iFormFlags >> 13) & 1) != 0;
    }
    else if (bPathThrough)
    {
        const BGSPackageDataList& packageData = *arContext.rParams->PackageData;
        if (GetWaitTimeForPatrolPoint(packageData, &arReferenceC) > 0.0f)
        {
            bPathThrough = false;
        }
        else
        {
            BGSPackageDataList* packageDataForParam = arContext.rParams->PackageData;
            BGSNamedPackageData* pParam = static_cast<BGSNamedPackageData*>(
                PackageDataArray_GetAt(&const_cast<BGSProcedurePatrol*>(this)->Parameters, 2, packageDataForParam));
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sponeRefAhead(
                pExecState->pPatrolData->GetFutureReference(1, pParam ? pParam->GetLoop() : false));
            bPathThrough = sponeRefAhead != 0;
        }

        if (bPathThrough)
        {
            AIProcess* pCurrentProcess = pActor->pCurrentProcess;
            if (pCurrentProcess != nullptr)
            {
                TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
                if (pPackage != nullptr)
                {
                    BGSIdleCollection* pIdleCollection = pPackage->pIdleCollection;
                    if (pIdleCollection != nullptr && pIdleCollection->cIdleCount > 0)
                        bPathThrough = false;
                }
            }

            if (bPathThrough)
            {
                if (pExecState->pPatrolData->References.size <= 2)
                {
                    TESObjectCELL* pParentCell = arReferenceC.pParentCell;
                    TESObjectCELL* pActorCell = pActor->pParentCell;
                    if (pParentCell == nullptr || (pParentCell->sCellFlags & 1) == 0)
                        pParentCell = nullptr;

                    bool bSameSpace;
                    if (!(pActorCell != nullptr && (pActorCell->sCellFlags & 1) != 0 || (pActorCell = nullptr, pParentCell != nullptr)))
                        bSameSpace = TESObjectREFR_GetWorldSpace(pActor) == TESObjectREFR_GetWorldSpace(&arReferenceC);
                    else
                        bSameSpace = pActorCell == pParentCell;

                    if (bSameSpace)
                    {
                        const float fHysteresis = fAIPatrolHysteresisWidth.Float();
                        const float fRadius = pExecState->GetPatrolPointRadius();
                        // Q14: the widened radius taken on both sides, written as a doubled sum: the game copies the radius,
                        // adds the hysteresis and scales the copy by 2; (fRadius + fHysteresis) * 2.0f keeps the radius in place
                        const float fWidth = (fRadius + fHysteresis) + (fRadius + fHysteresis);
                        if (fabsf(pActor->data.Location.x - arReferenceC.data.Location.x) < fWidth
                            && fWidth > fabsf(pActor->data.Location.y - arReferenceC.data.Location.y))
                        {
                            bPathThrough = false;
                        }
                    }
                }
            }
        }
    }

    return bPathThrough;
}
