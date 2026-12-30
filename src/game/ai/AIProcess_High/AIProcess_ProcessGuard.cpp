#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AITimeStamp.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/ActorPackageData.h"
#include "NiPointer.h"
#include "types/HighProcessData.h"

class Actor;
class DetectionState;
class ExtraDataList;
class GuardActorPackageData;
class IAIWorldLocation;
class PackageLocation;
class PackageTarget;
class TESObjectREFR;
class TESPackage;
class TESQuest;

// src: PDB 1.10.155 (class template, the copy constructor)
template <class TObject, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
    BSPointerHandle(const THandle& arOther) : THandle(arOther) {}
};


// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull; // BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155)

// src: PDB 1.10.155 (class template and its members)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T HandleObject;
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apPtr)
    {
        if (apPtr && (apPtr->m_uiRefCount & 0x3ff) == 0) return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apPtr);
    }
};

// src: PDB 1.10.155 (class template, the handle constructor)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<typename TManager::HandleObject>
{
public:
    typedef typename TManager::HandleObject ObjectType;
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(const BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TManager::GetSmartPointer(arHandle, static_cast<NiPointer<ObjectType>&>(*this));
    }
};

// src: PDB 1.10.155 (enumerations and the enumerators used)
enum PTYPE { PTYPE_NONE = -1, PTYPE_GUARD = 14, PTYPE_FLEE = 22 };
enum DETECTION_PRIORITY { DETECTION_PRIORITY_NORMAL = 3 };

// src: PDB 1.10.155 (class, members)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    uint8_t unknown005[0xb];
};

// src: PDB 1.10.155 (class, members, the virtual slot this function calls)
class TESPackageData;
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool abSecondLocation, float afRadius, bool abSync);
    TESObjectREFR* ComputeInitialTarget(Actor* apActor);
    unsigned int GetLocationRadius(Actor* apActor);

    PACKAGE_DATA PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    uint8_t GetWorldSpace[0x28];
    TESQuest* pOwnerQuest;
    uint8_t unknown078[0x50];
};

// src: PDB 1.10.155 (class, members)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
    void AddGuard(Actor* apActor, unsigned __int64 auiGuardData, bool abAdd);
};


// src: PDB 1.10.155 (class, nested enumeration and members)
class GuardActorPackageData : public ActorPackageData
{
public:
    enum GUARD_STATE { GUARD_STATE_INIT = 0, GUARD_STATE_WAIT_TO_ATTACK = 1 };
    void IncWarningTimer(float afTime) { fGuardTimer += afTime; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetWarnedActor() const { return hGuardWarnedActor; }
    void SetWarnedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    GUARD_STATE eState;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hGuardWarnedActor;
    int iWarningCount;
    float fGuardTimer;
    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    PackageTarget* pSuspiciousOf;
    const IAIWorldLocation* pWarnFromLoc;
    bool bInterruptMode;
    bool bWaitingForWarnAnimToFinish;
    uint8_t unknown042[0x6];
};

// src: PDB 1.10.155 (class)
class PackageTarget
{
public:
    int GetTargValue() const;
};

// src: PDB 1.10.155 (class, members)
class DetectionState : public NiRefObject
{
public:
    uint8_t RecycleChildren[0x30];
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    uint8_t GetWorldSpace[0x10];
};

// src: PDB 1.10.155 (interface, virtual slots)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual bool IsRefAt(TESObjectREFR* apRef) const;
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual float GetRadius() const;
};

// src: PDB 1.10.155 (class, members)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abIgnore) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    float GetDistanceSqFromReference(const TESObjectREFR* apOther, bool abPathing, bool abVertical, bool abUsePathing) const;

    uint8_t GetOrientation[0xd0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, members)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    bool IsInSittingSleepingState(bool abSitSleep);
    bool IsImmobile() const;
    void EndInterruptPackage(bool abEnd);
    DetectionState* RequestDetectionState(Actor* apActor, DETECTION_PRIORITY aePriority);
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsPathingComplete() const;
    // Actor::DidPathingFail (src: PDB 1.10.155): the shared map has no name at this address.
    bool DidPathingFail() const;
};


// src: PDB 1.10.155 (class, members)
class ActorPackage
{
public:
    uint8_t unknown000[0x10];
    ActorPackageData* pData;
    uint8_t IsInSameSpaceAs[0x18];
};

// src: PDB 1.10.155 (class, members)
class AIProcess
{
public:
    // AIProcess::GetRunOncePackage (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetRunOncePackage();
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetPackageThatIsRunning();
    ActorPackageData* GetRunOncePackageInstanceData();
    void SetProcedureIndexRunning(int aiIndex);
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    bool IsRunningRunOnce() const;
    int CalculateMoveMode(Actor* apActor, float afMoveMode0, float afMoveMode1, float afMoveMode2, bool abPathing, bool abSprint);
    void SetActorsAnimation(Actor* apActor, int aiAnimation, bool abSet);
    template <class TFunctor>
    void ForEachActorKnowledge(TFunctor& arFunctor);
    void ProcessGuard(Actor* apActor);

    uint8_t unknown000[0x10];
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    uint8_t GetWorldSpace[0x74];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t unknown0c0[0x28];

private:
    void ProcessGuardStartTravelToLocation(Actor* apActor, GuardActorPackageData* apData);
    void ProcessGuardWaitToAttack(Actor* apActor, GuardActorPackageData* apData);
};

namespace GuardUtils
{
// src: PDB 1.10.155 (struct, members)
struct FindActorToWarn
{
    FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef, PackageTarget* apSuspiciousOf, Actor* apAlreadyWarnedActor, const IAIWorldLocation* apWarnOnlyArea, const IAIWorldLocation* apWarnAndAttackArea, const IAIWorldLocation* apAttackImmediatelyArea);
    TESObjectREFR* pGuardedRef;
    Actor& rActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    float fAlreadyWarningActorRadius2;
    const IAIWorldLocation* pWarnLocation;
    const IAIWorldLocation* pWarnAttackLocation;
    const IAIWorldLocation* pAttackLocation;
};
}

extern float AITimer_fTimer; // AITimer::fTimer (src: PDB 1.10.155)
extern unsigned __int64 appTimer_uiLastTime;
extern float fWarningTimer_uValue_str; // fWarningTimer setting value (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140e47d80 (function name, parameter and local names)
void AIProcess::ProcessGuard(Actor* apActor)
{
    GuardActorPackageData* pGuardData = static_cast<GuardActorPackageData*>(CurrentPackage.pData); // the guard package data pointer
    if (GetRunOncePackage() && GetRunOncePackage()->PackData.cPackType == PTYPE_GUARD)
        pGuardData = static_cast<GuardActorPackageData*>(GetRunOncePackageInstanceData());

    if (!pGuardData)
    {
        SetProcedureIndexRunning(-1);
    }
    else
    {
        if (pHigh) pHigh->bWeaponAlertDrawn = false;

        TESPackage* pCurrentPackage = GetPackageThatIsRunning(); // the running package pointer
        TESObjectREFR* pTarget = apActor; // the guarded target pointer
        TESObjectREFR* pInitialTarget = pCurrentPackage->ComputeInitialTarget(apActor); // the package's initial target
        if (pInitialTarget) pTarget = pInitialTarget;

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spholder(pTarget->spExtraList.pPtr->GetContainerReferenceHandle());
        if (spholder) pTarget = spholder;

        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

        if (sptarget != pTarget)
        {
            SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pTarget));
            sptarget = pTarget;
            pTarget->spExtraList.pPtr->AddGuard(apActor, appTimer_uiLastTime, true);
            pTarget->AddChange(0x80000000);
        }

        if (!IsRunningRunOnce() && apActor->IsInSittingSleepingState(false))
        {
            pGuardData->eState = GuardActorPackageData::GUARD_STATE_INIT;
            apActor->InitiateGetUpPackage();
            return;
        }

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spAlreadyWarnedActor(pGuardData->GetWarnedActor());
        GuardUtils::FindActorToWarn functor(*apActor, pCurrentPackage->pOwnerQuest, pTarget, pGuardData->pSuspiciousOf, spAlreadyWarnedActor, pGuardData->pWarnOnlyArea, pGuardData->pWarnAndAttackArea, pGuardData->pAttackImmediatelyArea);
        ForEachActorKnowledge(functor);
        if (functor.pActorToWarn) pGuardData->SetWarnedActor(functor.pActorToWarn->GetActorHandle());

        bool bWithinRadius = true; // whether the actor is within the guard radius
        float fRadius = 0.0f; // the guard radius
        if (!apActor->IsImmobile())
        {
            if (pGuardData->pWarnFromLoc)
            {
                bWithinRadius = pGuardData->pWarnFromLoc->IsRefAt(apActor);
                fRadius = pGuardData->pWarnFromLoc->GetRadius();
            }
            else if (pCurrentPackage->pPackLoc)
            {
                bWithinRadius = pCurrentPackage->IsActorAtLocation(apActor, false, -1.0f, false);
                fRadius = static_cast<float>(pCurrentPackage->GetLocationRadius(apActor));
            }
            else if (pTarget)
            {
                fRadius = pCurrentPackage->pPackTarg ? static_cast<float>(pCurrentPackage->pPackTarg->GetTargValue()) : 30.0f;
                bWithinRadius = apActor->GetDistanceSqFromReference(pTarget, false, false, true) < fRadius * fRadius;
            }

            if (pHigh)
            {
                if (pGuardData->eState != GuardActorPackageData::GUARD_STATE_INIT &&
                    ((apActor->IsPathingComplete() && !bWithinRadius) || apActor->DidPathingFail()))
                    ProcessGuardStartTravelToLocation(apActor, pGuardData);
                SetActorsAnimation(apActor, CalculateMoveMode(apActor, 0.0f, fRadius, fRadius * 2.0f, false, false), true);
            }
            else if ((apActor->IsPathingComplete() && !bWithinRadius) || apActor->DidPathingFail())
            {
                ProcessGuardStartTravelToLocation(apActor, pGuardData);
            }
        }

        if (pHigh)
        {
            switch (pGuardData->eState)
            {
            case GuardActorPackageData::GUARD_STATE_WAIT_TO_ATTACK:
                ProcessGuardWaitToAttack(apActor, pGuardData);
                break;
            case GuardActorPackageData::GUARD_STATE_INIT:
                ProcessGuardStartTravelToLocation(apActor, pGuardData);
                pGuardData->iWarningCount = 0;
                pGuardData->fGuardTimer = 0.0f;
                pGuardData->IncWarningTimer(fWarningTimer_uValue_str - 0.1f);
                break;
            }
        }

        if (GetRunOncePackage() && GetRunOncePackage()->PackData.cPackType == PTYPE_GUARD)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spwarned(pGuardData->GetWarnedActor());
            if (!spwarned)
            {
                apActor->EndInterruptPackage(false);
            }
            else
            {
                DetectionState* pDetectionState = apActor->RequestDetectionState(spwarned, DETECTION_PRIORITY_NORMAL); // the requested detection state
                AITimeStamp tLastDetected; // Q14: the last detected time copy, kept for the bytes (the PDB lists no such local); 1351 B with it (exact), 1345 B without it with 383 bytes differing
                if (pDetectionState) tLastDetected = pDetectionState->fLastDetectedTimeStamp;
                if (pDetectionState && AITimer_fTimer - tLastDetected.fTimeStamp > fWarningTimer_uValue_str)
                    apActor->EndInterruptPackage(false);
            }
        }
    }
}
