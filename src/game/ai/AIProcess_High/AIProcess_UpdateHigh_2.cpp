#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include <math.h>
#include "BSFaceGenAnimationData.h"
#include "shared/TESPackageData.h"
#include "types/Calendar.h"
#include "types/PackageLocation.h"
#include "types/PACKAGE_DATA.h"
#include "types/PACK_SCHED_DATA.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

class BSPathingAvoidNodeArray;
class PlayerCharacter;
class TESWorldSpace;

class PackageSchedule {
public:
    PACK_SCHED_DATA psData;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture); // +0x250
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageowner, bool bignoredistance,
                                         float afOtherRadius, bool bInfurniture);                                 // +0x258
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);                                    // +0x260
    const NiPoint3 GetLocationCoord(Actor* apActor);
    bool GetFlag1() const { return (PackData.iPackFlags >> 1) & 1; }
    bool GetFlag2() const { return (PackData.iPackFlags >> 2) & 1; }
    PACKAGE_DATA PackData;     // 0x20
    TESPackageData* pPackData; // 0x30
    PackageLocation* pPackLoc; // 0x38
    char pad40[0x10];
    PackageSchedule packSched; // 0x50
    char pad5c[0x64];
    int ePROCEDURE_TYPE;       // 0xc0
    unsigned int uiRefCount;   // 0xc4
};
// TESBoundObject is only forward-declared in the kit; the listing calls TESForm::IsHeadingMarker on it (+0x511)
class TESBoundObject : public TESForm {};
struct HighProcessData {
    char pad000[0x368];
    float fDetectListTimer;       // 0x368
    char pad36c[0xc];
    float fPackageEvalTimer;      // 0x378
    char pad37c[0x1c];
    float fDelayTimer;            // 0x398
    char pad39c[0x40];
    float fGreetingTimer;         // 0x3dc
    char pad3e0[0x14];
    float fDyingTimer;            // 0x3f4
    char pad3f8[0x58];
    float fScriptPackageEndTime;  // 0x450
    char pad454[0x123];
    bool bContinuingPackageforPC; // 0x577
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer is a template member in the PDB; it
// is given here as the free function BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive because the listing keeps the target pointers in rbx across
// calls and releases them without a reload (+0x30c, +0x82f), which this cl only does when it sees the callee body.
// EQUAL at its own address (big/tried/0x14080ec30).
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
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

// vftable stand-ins: the kit's Actor and TESObjectREFR carry no virtual list
#define VF4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define VF8(p) VF4(p##x) VF4(p##y)
#define VF32(p) VF8(p##a) VF8(p##b) VF8(p##c) VF8(p##d)
struct RefrVirt {
    VF32(a) VF32(b) VF32(c) VF8(d)
    virtual void e0();
    virtual NiPoint3 GetStartingAngle(); // slot 105 (+0x348)
    VF32(f) VF32(g) VF8(h) VF8(i)
    virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3(); virtual void j4(); virtual void j5();
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
};
#define REFRVIRT(p) reinterpret_cast<RefrVirt*>(p)
// the kit's ActorState names slot 36 (+0x120) unresolved_vfunc_36 returning void; the listing reads its int
// result (+0x4e), so the slot is called through a stand-in (ActorState::DoGetSitSleepState in public layouts)
struct ActorStateVirt {
    VF32(a)
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual int DoGetSitSleepState() const; // slot 36 (+0x120)
};
// View of Actor with its ActorState base at +0x128, so the call is a member call on the actor: converting Actor*
// to the base pointer adds a null test that the listing does not have (+0x15)
struct ActorViewPad {
    virtual void pad_v0(); // keeps this base first
    char pad[0x120];
};
struct ActorView : ActorViewPad, ActorStateVirt {};

extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern void Actor_DoDeathStuff(Actor* self);
extern void AIProcess_FinishDying(AIProcess* self, Actor* apActor);
extern void PlayerCharacter_ResetPlayerGreetFlag(PlayerCharacter* self);
extern BSFaceGenAnimationData* AIProcess_GetFaceAnimationData(AIProcess* self, Actor& arActor);
extern void UpdateHeadTrackTargets(HighProcessData& arData, MiddleHighProcessData& arMHData, Actor* apForActor,
                          BSFaceGenAnimationData* apFaceAnimData);
extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR* self);
extern float Calendar_GetHour(const Calendar* self);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess* self, Actor* apActor, int ainumb);
extern bool TESPackage_GetOncePerDay(TESPackage* self);
// the PDB names 0x140d1dac0 Calendar::GetHour (medium tier, unproven) returning float; the listing takes its
// result from al (+0x182), so it is declared with a char result
extern char Calendar_GetDay(const Calendar* self);
extern void Actor_SetRunOnceExtraPackage(Actor* self, TESPackage* apPack, char acDay);
extern bool AIProcess_CheckforNewPackage(AIProcess* self, Actor* apActor, bool abFlag);
extern int TESPackage_GetInitialTargetCount(TESPackage* self);
extern bool AIProcess_CanProcessPackage(const AIProcess* self, Actor* apActor, TESPackage* apPackage);
extern int AIProcess_GetProcedureIndexRunning(const AIProcess* self);
extern bool AIProcess_ProcessActivateOneHour(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessSurfaceOneHour_High(AIProcess* self, Actor* apActor);
extern bool AIProcess_SetTargetForPackage(AIProcess* self, Actor* apActor);
extern int PlayerCharacter_GetNumberOfFollowers(PlayerCharacter* self);
extern unsigned int TESPackage_GetLocationRadius(TESPackage* self, Actor* apActor);
extern bool AIProcess_ProcessSleepOneHour_High(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessEatOneHour_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessGetUpOneHour(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessFollowOneHour_High(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern bool AIProcess_ProcessEscortOneHour_High(AIProcess* self, Actor* apActor);
extern void TESPackage_SetNeverRun(TESPackage* self, TESObjectREFR* pref, bool abVal);
extern int PackageLocation_GetLocType(const PackageLocation* self);
extern bool Actor_DidPathingFail(const Actor* self);
extern void Actor_SetHeading_float(Actor* self, float afAngle);
extern bool Actor_IsPathingComplete(const Actor* self);
extern TESObjectREFR* PackageLocation_GetLocReference(const PackageLocation* self);
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);
extern TESPackage* Actor_GetCurrentPackage(const Actor* self);
extern float TESPackage_GetPackageRadiusActorToLocation(TESPackage* self, Actor* apMobileObject, bool abSecondLoc);
extern TESWorldSpace* TESPackage_GetLocationWorld(TESPackage* self, Actor* apActor);
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage* self, Actor* apActor);
extern bool Actor_SetPathfindingGoal_NiPoint3(Actor* self, const NiPoint3& aGoalLocation, TESObjectCELL* apCell,
                          TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes);
extern int Actor_GetProcessLevel(const Actor* self);
extern void AIProcess_ProcessAvoidArea_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessRemoveWorn(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern void AIProcess_ProcessPursue_Low(AIProcess* self, Actor* apActor, int emovemode);
extern void AIProcess_ProcessAcquire_Low(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessSandman(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessCannibal(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessAmbushWait_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessLand_Low(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessCreateFollow_High(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessWanderOneHour_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessCustom(AIProcess* self, Actor* apActor, bool abNewPackage, bool abPackageDone, float afSeconds);
extern int Actor_GetCurrentProcessType(const Actor* self);
extern void AIProcess_SetCurrentActionComplete(AIProcess* self, bool abValue);
extern void AIProcess_ClearTarget(AIProcess* self);
extern void AIProcess_ClearRunOncePackage(AIProcess* self, Actor& arActor);
extern bool TESPackage_GetIsCreated(const TESPackage* self);
extern bool TESPackage_IsInterruptPackage(TESPackage* self);
extern void AIProcess_LoadPackageFromExtraData(AIProcess* self, Actor* apMob);
extern void AIProcess_ClearCurrentPackage(AIProcess* self, Actor& arActor);
extern void* ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire* self, unsigned int arg0);
extern void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>* self, ObjectstoAcquire* const& item, void* apDeallocateFn,
                          void* apArg);
extern void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* self, void* apDeallocateFn, void* apArg);
extern void AIProcess_ComputeLastTimeProcessed(AIProcess* self);
extern void Actor_RemoveExtraArrows3D(Actor* self);

extern PlayerCharacter* pPlayer_2;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
// procedure lists per package procedure type
extern int* Procedure_Action[];

static inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }
static inline void SetGreetingTimer(AIProcess* self, float afTimer) {
    if (self->pHigh)
        self->pHigh->fGreetingTimer = afTimer;
}
static inline bool GetContinuingPackageforPC(const AIProcess* self) {
    return self->pHigh && self->pHigh->bContinuingPackageforPC;
}
// faces the actor along the reference's heading, or along its own starting angle without one (+0x546, +0x6e3).
// __forceinline: this cl leaves the helper out of line otherwise; the listing has both sites inline, with the
// fallback call shared between them (+0x702 jumps to +0x56d).
static __forceinline void SetHeadingFromRef(Actor* apActor, TESObjectREFR* apRef) {
    Actor_SetHeading_float(apActor, apRef ? apRef->data.Angle.z : REFRVIRT(apActor)->GetStartingAngle().z);
}
// BSSimpleList<TESObjectREFR*>::RemoveAll(0, 0) as the listing has it inline at +0xb04 (the kit list is data only).
// __forceinline: this cl leaves the helper out of line otherwise, and the listing has the loop inline.
static __forceinline void RemoveAll(BSSimpleList<TESObjectREFR*>& arList) {
    while (arList.m_pkNext) {
        BSSimpleList<TESObjectREFR*>* pNext = arList.m_pkNext->m_pkNext;
        arList.m_pkNext->m_pkNext = 0;
        BSSimpleList<TESObjectREFR*>* pNode = arList.m_pkNext;
        if (pNode) {
            BSSimpleList_TESObjectREFR_RemoveAll(pNode, 0, 0);
            MemoryManager::Instance().Deallocate(pNode, false);
        }
        arList.m_pkNext = pNext;
    }
    arList.m_item = 0;
}

// AIProcess::UpdateHigh as a free function taking this (departs from the PDB member): the kit AIProcess declares
// no member functions; the bytes are the same.
// src: PC_PDB_2019 0x140e4ddd0
void AIProcess_UpdateHigh_float(AIProcess* self, Actor* apActor, float afTimeDelta) {
    // Q14: the listing sign-extends the state once (+0x4e), copies it to another register in front of the loop
    // (+0x20b) and tests the 64-bit copy (+0x3d0); an int local with a 64-bit conversion at each test gives that,
    // a 64-bit local or a plain int test does not
    int eSitSleepState = reinterpret_cast<ActorView*>(apActor)->DoGetSitSleepState();
    self->pHigh->fGreetingTimer = 0.0f;
    self->pHigh->fDyingTimer = 0.0f;
    self->pHigh->fDelayTimer = 0.0f;
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(self);
    if (apActor->nLifeState != 1) {
        SetGreetingTimer(self, 0.0f);
    } else {
        Actor_DoDeathStuff(apActor);
        AIProcess_FinishDying(self, apActor);
    }
    PlayerCharacter_ResetPlayerGreetFlag(pPlayer_2);
    bool bContinue = true;
    UpdateHeadTrackTargets(*self->pHigh, *self->pMiddleHigh, apActor, AIProcess_GetFaceAnimationData(self, *apActor));
    if (TESObjectREFR_GetRefPersists(apActor)) {
        if (self->pHigh->fScriptPackageEndTime != 0.0f) {
            if (fabsf(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - self->CurrentPackage.fPackageStartTime) * 100.0f >=
                self->pHigh->fScriptPackageEndTime) {
                self->pHigh->fPackageEvalTimer = 0.0f;
                AIProcess_AddToProcedureIndexRunning(self, apActor, 3);
                if (pPackage && TESPackage_GetOncePerDay(pPackage))
                    Actor_SetRunOnceExtraPackage(apActor, pPackage, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
            }
        }
        bool bNewPackage = AIProcess_CheckforNewPackage(self, apActor, true);
        pPackage = AIProcess_GetPackageThatIsRunning_2(self);
        if (pPackage) {
            if (bNewPackage)
                self->iNumberItemsActivate = TESPackage_GetInitialTargetCount(pPackage);
            if (pPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE && AIProcess_CanProcessPackage(self, apActor, pPackage)) {
                NiPointer<TESObjectREFR> spgeneric;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hGenericLocation, spgeneric);
                while (bContinue) {
                    TESPackage* pRunning = AIProcess_GetPackageThatIsRunning_2(self);
                    if (!pRunning)
                        break;
                    int eProcedureType = pRunning->ePROCEDURE_TYPE;
                    switch (Procedure_Action[eProcedureType][AIProcess_GetProcedureIndexRunning(self)]) {
                    case 2:
                        bContinue = AIProcess_ProcessActivateOneHour(self, apActor);
                        break;
                    case 30:
                        AIProcess_ProcessSurfaceOneHour_High(self, apActor);
                        break;
                    case 12: {
                        NiPointer<TESObjectREFR> sptarget;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
                        if (!sptarget) {
                            AIProcess_SetTargetForPackage(self, apActor);
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
                        }
                        if (sptarget) {
                            if (pRunning->PackData.cPackType == 1) {
                                int iMaxFollowers = iNumberActorsAllowedToFollowPlayer_uValue_str;
                                if (PlayerCharacter_GetNumberOfFollowers(pPlayer_2) < iMaxFollowers)
                                    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                else
                                    bContinue = false;
                            } else if (!IsDeleted(sptarget) && !IsDisabled(sptarget)) {
                                if (REFRVIRT(sptarget.m_pObject)->IsDead(true)) {
                                    TESPackage_SetNeverRun(pRunning, sptarget, true);
                                    return;
                                }
                                int iExtraRadius = TESPackage_GetLocationRadius(pRunning, apActor) < 1 ? 400 : 0;
                                if (pRunning->IsActorAtRefTarget(apActor, iExtraRadius))
                                    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                else
                                    bContinue = false;
                            } else {
                                if (IsDeleted(sptarget))
                                    TESPackage_SetNeverRun(pRunning, sptarget, true);
                                AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                return;
                            }
                        } else {
                            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                        }
                        break;
                    }
                    case 4:
                        bContinue = AIProcess_ProcessSleepOneHour_High(self, apActor);
                        break;
                    case 5:
                        bContinue = AIProcess_ProcessEatOneHour_High(self, apActor);
                        break;
                    case 6:
                        if (static_cast<__int64>(eSitSleepState))
                            AIProcess_ProcessGetUpOneHour(self, apActor);
                        bContinue = AIProcess_ProcessFollowOneHour_High(self, apActor, true);
                        break;
                    case 7:
                        if (static_cast<__int64>(eSitSleepState))
                            AIProcess_ProcessGetUpOneHour(self, apActor);
                        bContinue = AIProcess_ProcessEscortOneHour_High(self, apActor);
                        break;
                    case 21:
                        AIProcess_ProcessGetUpOneHour(self, apActor);
                        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                        break;
                    case 0: {
                        TESObjectREFR* pLocRef = spgeneric;
                        if (pRunning->IsActorAtLocation(apActor, false, -1.0f, false)) {
                            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                            if ((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) ||
                                (pRunning->pPackLoc && PackageLocation_GetLocType(pRunning->pPackLoc) == 3 &&
                                 !Actor_DidPathingFail(apActor))) {
                                SetHeadingFromRef(apActor, spgeneric);
                            }
                            bContinue = false;
                            break;
                        }
                        if (Actor_IsPathingComplete(apActor)) {
                            if (pRunning->pPackLoc)
                                pLocRef = PackageLocation_GetLocReference(pRunning->pPackLoc);
                            if (spgeneric && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self))
                                pLocRef = spgeneric;
                            if (static_cast<__int64>(eSitSleepState) &&
                                !Actor_GetCurrentPackage(apActor)->IsActorAtLocation(apActor, false, -1.0f, false))
                                AIProcess_ProcessGetUpOneHour(self, apActor);
                            Actor_SetPathfindingGoal_NiPoint3(apActor, pRunning->GetLocationCoord(apActor), TESPackage_GetLocationCell(pRunning, apActor),
                                          TESPackage_GetLocationWorld(pRunning, apActor), TESPackage_GetPackageRadiusActorToLocation(pRunning, apActor, false), 0);
                            if (Actor_GetProcessLevel(apActor) == 0 &&
                                pRunning->IsActorAtLocation(apActor, false, -1.0f, false)) {
                                AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                if (((pLocRef && pLocRef->data.pObjectReference->IsHeadingMarker()) ||
                                     (pRunning->pPackLoc && PackageLocation_GetLocType(pRunning->pPackLoc) == 3)) &&
                                    !Actor_DidPathingFail(apActor)) {
                                    SetHeadingFromRef(apActor, pLocRef);
                                }
                            }
                        }
                        bContinue = false;
                        break;
                    }
                    case 26:
                        AIProcess_ProcessFollowOneHour_High(self, apActor, true);
                        bContinue = false;
                        break;
                    case 38:
                        AIProcess_ProcessAvoidArea_High(self, apActor);
                        bContinue = false;
                        break;
                    case 34:
                        AIProcess_ProcessRemoveWorn(self, apActor, true);
                        bContinue = false;
                        break;
                    case 14:
                        AIProcess_ProcessPursue_Low(self, apActor, 0x41);
                        bContinue = false;
                        break;
                    case 3:
                        if (static_cast<__int64>(eSitSleepState))
                            AIProcess_ProcessGetUpOneHour(self, apActor);
                        AIProcess_ProcessAcquire_Low(self, apActor);
                        bContinue = false;
                        break;
                    case 28:
                        AIProcess_ProcessSandman(self, apActor);
                        bContinue = false;
                        break;
                    case 51:
                        AIProcess_ProcessCannibal(self, apActor);
                        bContinue = false;
                        break;
                    case 29:
                        AIProcess_ProcessAmbushWait_High(self, apActor);
                        bContinue = false;
                        break;
                    case 53:
                        AIProcess_ProcessLand_Low(self, apActor);
                        bContinue = false;
                        break;
                    case 16:
                        AIProcess_ProcessCreateFollow_High(self, apActor);
                        bContinue = false;
                        break;
                    case 13: {
                        NiPointer<TESObjectREFR> sptarget;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
                        if (!sptarget) {
                            AIProcess_SetTargetForPackage(self, apActor);
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
                            if (!sptarget) {
                                AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                Actor_IsPathingComplete(apActor);
                            }
                        }
                        AIProcess_ProcessActivateOneHour(self, apActor);
                        bContinue = false;
                        break;
                    }
                    case 1:
                        AIProcess_ProcessWanderOneHour_High(self, apActor);
                        bContinue = false;
                        break;
                    case 8:
                        if (static_cast<__int64>(eSitSleepState))
                            AIProcess_ProcessGetUpOneHour(self, apActor);
                        bContinue = false;
                        break;
                    case 52:
                        AIProcess_ProcessCustom(self, apActor, bNewPackage, false, afTimeDelta);
                        bContinue = false;
                        break;
                    case 55:
                        AIProcess_ProcessCustom(self, apActor, bNewPackage, true, afTimeDelta);
                        bContinue = false;
                        break;
                    case 11:
                    case 24:
                    case 25:
                    case 27:
                    case 32:
                    case 46:
                    case 49:
                        bContinue = false;
                        break;
                    default:
                        bContinue = false;
                        break;
                    }
                }
            }
        }
    }
    if (Actor_GetCurrentProcessType(apActor) == 0) {
        TESPackage* pDone = AIProcess_GetPackageThatIsRunning_2(self);
        if (pDone && AIProcess_CanProcessPackage(self, apActor, pDone)) {
            int eDoneType = pDone->ePROCEDURE_TYPE;
            if (Procedure_Action[eDoneType][AIProcess_GetProcedureIndexRunning(self)] == 0x37) {
                if (!AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self))
                    self->pHigh->fScriptPackageEndTime = 0.0f;
                if (pDone->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_TRAVEL) {
                    if (!pDone->IsActorAtLocation(apActor, false, -1.0f, false)) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        return;
                    }
                } else if (pDone->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE || pDone->PackData.cPackType == 3 ||
                           pDone->PackData.cPackType == 4) {
                    AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                    return;
                }
                if (self->pHigh->bContinuingPackageforPC) {
                    AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                    AIProcess_SetCurrentActionComplete(self, false);
                    return;
                }
                if (TESPackage_GetOncePerDay(pDone))
                    Actor_SetRunOnceExtraPackage(apActor, pDone, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
                if (pDone->packSched.psData.iDuration == 0) {
                    AIProcess_ClearTarget(self);
                    if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self) && !GetContinuingPackageforPC(self)) {
                        AIProcess_ClearRunOncePackage(self, *apActor);
                    } else if (TESPackage_GetIsCreated(self->CurrentPackage.pPackage)) {
                        if (TESPackage_IsInterruptPackage(self->CurrentPackage.pPackage))
                            AIProcess_LoadPackageFromExtraData(self, apActor);
                        else
                            AIProcess_ClearCurrentPackage(self, *apActor);
                        Actor_IsPathingComplete(apActor);
                    }
                    if (self->CurrentPackage.pPackage &&
                        (TESPackage_GetOncePerDay(self->CurrentPackage.pPackage) || self->CurrentPackage.pPackage->GetFlag1() ||
                         self->CurrentPackage.pPackage->GetFlag2()))
                        self->pHigh->fPackageEvalTimer = 0.0f;
                    if (self->pAcquireObject)
                        ObjectstoAcquire_scalar_deleting_dtor(self->pAcquireObject, 1);
                    self->pAcquireObject = 0;
                    self->pItemBeingUsed = 0;
                    while (self->ObjectList.m_pkNext || self->ObjectList.m_item) {
                        ObjectstoAcquire* pobj = self->ObjectList.m_item;
                        if (pobj)
                            ObjectstoAcquire_scalar_deleting_dtor(pobj, 1);
                        BSSimpleList_ObjectstoAcquire_Remove(&self->ObjectList, pobj, 0, 0);
                    }
                    self->pHigh->fDetectListTimer = 0.0f;
                    self->hGenericLocation.iBits = 0;
                    RemoveAll(self->GenericLocationsList);
                }
            }
        }
    }
    AIProcess_ComputeLastTimeProcessed(apActor->pCurrentProcess);
    Actor_RemoveExtraArrows3D(apActor);
}
