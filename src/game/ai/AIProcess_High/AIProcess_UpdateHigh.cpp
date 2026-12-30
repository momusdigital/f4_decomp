#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "NiPointer.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "BSFaceGenAnimationData.h"
#include "NiAVObject.h"
#include "shared/TESPackageData.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BGSKeyword.h"
#include "enums/COMBAT_WEAPON_TYPE.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
#include "enums/WEAPON_TYPE.h"

class BGSScene;
class BGSSoundOutput;
class Calendar;
class DialogueResponse;
class ModelLoader;
class PackageLocation;
class PackageTarget;
class TES;
class TESTopic;
class TESWorldSpace;

// Stand-ins for types the kit does not carry: PDB names and offsets, only the fields the listing touches.
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};
class TESTopicInfo : public TESForm {
public:
    bool QHasCustomOutputModel() const;                  // TESTopicInfo::QHasCustomOutputModel
    BGSSoundOutput* GetSoundOutputModel() const;       // TESTopicInfo::GetSoundOutputModel
};
class TESFurniture : public TESBoundObject {
public:
    char pad020[0x15c];
    unsigned int iFurnFlags; // 0x17c
};
class TESObjectCELL : public TESForm {
public:
    char pad020[0x24];
    unsigned char cCellState; // 0x44
};
class BSFaceGenNiNode {
public:
    char pad000[0x17c];
    unsigned short usFlags; // 0x17c
};
class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* pObjectArray[394]; // 0x20
};
class MenuTopicManager {
public:
    char pad000[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastSpeaker; // 0x18
    char pad01c[0x30];
    bool bMenuOpen; // 0x4c
};
class DialogueItem {
public:
    char pad000[0x18];
    TESTopicInfo* pInfo; // 0x18
};
class PlayerCharacter : public Actor {
public:
    char pad490[0x96d];
    bool bForceQuestTargetRepath : 1; // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
};
struct PACKAGE_DATA {
    unsigned int iPackFlags;              // 0x0
    char cPackType;                       // 0x4
    char cInterruptOverrideType;          // 0x5
    unsigned char ucMaxSpeed;             // 0x6
    unsigned short iFOBehaviorFlags;      // 0x8
    unsigned short iPackageSpecificFlags; // 0xa
};
struct PACK_SCHED_DATA {
    char eMonth;     // 0x0
    char eDayOfWeek; // 0x1
    char cDate;      // 0x2
    char cHour;      // 0x3
    char cMin;       // 0x4
    int iDuration;   // 0x8
};
class PackageSchedule {
public:
    PACK_SCHED_DATA PSData;
};
class TESFollowPackageData : public TESPackageData {
public:
    PackageLocation* pStartLocation; // 0x8
    float fTriggerRadius;            // 0x10
};
class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;          // 0x8
    bool bStartAtNearestPoint; // 0x9
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture); // +0x250
    PACKAGE_DATA PackData;     // 0x20
    TESPackageData* pPackData; // 0x30
    PackageLocation* pPackLoc; // 0x38
    PackageTarget* pPackTarg;  // 0x40
    char pad48[0x8];
    PackageSchedule packSched; // 0x50
    char pad5c[0x64];
    int ePROCEDURE_TYPE;       // 0xc0
    unsigned int uiRefCount;   // 0xc4
};
struct MiddleHighProcessData {
    char pad000[0x4b2];
    bool bStopIdleFailed; // 0x4b2
};
class IAIWorldLocation;
struct HighProcessData {
    char pad000[0x70];
    const IAIWorldLocation* pSandBoxLocation; // 0x70
    char pad078[0x1a8];
    int eFadeState;   // 0x220
    float fFadeAlpha; // 0x224
    char pad228[0xc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > HeadTrackingTargets[6]; // 0x234
    bool HeadTrackingTargetFlags[6];                                                       // 0x24c
    char pad252[0x1a];
    unsigned int uiEyeTrackHandle; // 0x26c
    char pad270[0x4];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPathLookAtTarget; // 0x274
    char pad278[0xc8];
    unsigned int uiActivateTopicID; // 0x340
    float fDistanceSqFromPlayer;    // 0x344
    char pad348[0x20];
    float fDetectListTimer; // 0x368
    char pad36c[0xc];
    float fPackageEvalTimer; // 0x378
    char pad37c[0x8];
    float fCheckToTalkTimer;     // 0x384
    unsigned int uiRandomEventID; // 0x388
    char pad38c[0x50];
    float fGreetingTimer;  // 0x3dc
    float fExclusiveTimer; // 0x3e0
    float fIdleTimer;      // 0x3e4
    char pad3e8[0xc];
    float fDyingTimer;       // 0x3f4
    float fAwarePlayerTimer; // 0x3f8
    char pad3fc[0x34];
    TESPackage* pCommandPackage; // 0x430
    char pad438[0x18];
    float fScriptPackageEndTime; // 0x450
    char pad454[0x34];
    float fDetectionModifier;      // 0x488
    float fDetectionModifierTimer; // 0x48c
    char pad490[0x8];
    float fPCapVoiceFailsafeTimer; // 0x498
    char pad49c[0x10];
    float fActivateDoorFailedTimer; // 0x4ac
    char pad4b0[0x18];
    AITimer UpdateDetectionTimer; // 0x4c8
    char pad4d0[0x78];
    float fTryTalkIdleTimer; // 0x548
    char pad54c[0x14];
    TESForm* pRetrieveTarget;                                                 // 0x560
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hQueuedDialogueTarget; // 0x568
    char pad56c[0x2];
    bool bSkippedUpdate; // 0x56e
    char pad56f;
    bool bGreetingFlag;     // 0x570
    bool bPickNewIdle;      // 0x571
    char pad572;
    bool bWeaponAlertDrawn;  // 0x573
    bool bDialoguewithPlayer; // 0x574
    char pad575[0x2];
    bool bContinuingPackageforPC; // 0x577
    char pad578[0xa];
    bool bForceGreeting;    // 0x582
    bool bQueuedActivation; // 0x583
    char pad584[0x4];
    bool bProcedureDoesEquip; // 0x588
    char pad589[0x2];
    bool bFistsDrawn; // 0x58b
    char pad58c[0x4];
    bool bActivateDoor; // 0x590
    char pad591[0x5];
    bool bpCapLineFired; // 0x596
    char pad597[0x7];
    bool bpCapLineFailed; // 0x59e
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull; // the null handle

// BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer is a template member in the PDB; the three
// instantiations are given as free functions because the listing keeps the target pointers in registers across calls
// and releases them without a reload (+0x2c2..+0x384, +0x71a..+0x7d0), which this cl only does when it sees the
// callee bodies. Same bodies as the proven ones in big/submitted/0x1403fbb00, 0x140e4ddd0 and 0x1409b9ac0.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                   NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// bsmain/bspointerhandlesmartpointer.h:57 (PDB layout: NiPointer<TESObjectREFR> base, size 8). Stand-in for the PDB
// class with its const-handle constructor (out-of-line copy at 0x14000a0b0, inlined here): the handle argument is
// evaluated first, then the null store and the GetSmartPointer call, which is the listing's order at +0x2a3 and +0xd9b.
template <class Interface> class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, *this);
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};
template <> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer() {
        TBO_InstanceData* pInstance = pPtr;
        if (pInstance && _InterlockedDecrement(&pInstance->uiRefCount) == 0)
            delete pInstance;
    }
    TBO_InstanceData* pPtr;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class EquippedItemData : public NiRefObject {};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned int EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void DestructItems(unsigned startIndex, unsigned count) {
        T* item = static_cast<T*>(data) + startIndex;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};
class ActorEquipManager;

// vftable stand-ins: the kit's Actor and TESObjectREFR carry no virtual list (slot names from public layouts)
#define VF1(p) virtual void p();
#define VF2(p) VF1(p##0) VF1(p##1)
#define VF4(p) VF2(p##0) VF2(p##1)
#define VF8(p) VF4(p##0) VF4(p##1)
#define VF16(p) VF8(p##0) VF8(p##1)
#define VF32(p) VF16(p##0) VF16(p##1)
#define VF64(p) VF32(p##0) VF32(p##1)
struct RefrVirt {
    VF64(a) VF8(b) VF4(c) VF2(d)
    virtual bool IsTalking() const; // slot 78 (+0x270)
    VF2(e) VF1(f)
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForceGreet, TESTopicInfo* apTopicInfo); // slot 82 (+0x290)
    VF8(g) VF1(h)
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    VF32(i) VF4(j)
    virtual BSFaceGenNiNode* GetFaceNodeSkinned(); // slot 129 (+0x408)
    VF4(k) VF2(l)
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks); // slot 136 (+0x440)
    VF2(m) VF1(n)
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)
    VF32(o) VF16(p) VF2(q) VF1(r)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
    VF8(s)
    virtual void DrawWeaponMagicHands(bool abDraw);                         // slot 201 (+0x648)
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController); // slot 202 (+0x650)
    VF1(t)
    virtual void Resurrect(bool abResetInventory, bool abAttach3D); // slot 204 (+0x660)
    VF32(u) VF8(v)
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc); // slot 245 (+0x7a8)
    VF4(w)
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsACreatedPackage,
                                   bool abAllowFromFurniture); // slot 250 (+0x7d0)
};
#define REFRVIRT(p) reinterpret_cast<RefrVirt*>(p)
// the kit's ActorState names slot 36 (+0x120) unresolved_vfunc_36 returning void; the listing reads its int result
struct ActorStateVirt {
    VF32(a) VF4(c)
    virtual int DoGetSitSleepState() const; // slot 36 (+0x120)
};
// the kit's IKeywordFormBase names slot 1 (+0x8) unresolved_vfunc_1; the listing passes a keyword and reads a bool
struct KeywordFormVirt {
    virtual ~KeywordFormVirt();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const; // slot 1 (+0x8)
};

// Methods that return a handle or an object instance by value: the listing passes this in rcx and the result address
// in rdx, which is the member-call order (a free function takes the result address first). The kit classes declare
// no methods, so these views of the same objects declare them by address.
class ActorCalls : public Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor_GetActorHandle();         // Actor::GetActorHandle
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Actor_GetCurrentTarget(); // Actor::GetCurrentTarget
    BGSObjectInstanceT<TESObjectWEAP> TESObjectREFR_GetBestWeapon(int aeType, int aeWeaponType, bool abUseCanNotWear,
                                                    float* apfScore) const; // TESObjectREFR::GetBestWeapon
    bool Actor_StartGreetingPlayer(TESTopicInfo* apTopicInfo, bool abActivated); // Actor::StartGreetingPlayer
};
#define ACTORCALLS(p) static_cast<ActorCalls*>(p)
class AIProcessCalls : public AIProcess {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > AIProcess_GetCurrentFurniture() const; // AIProcess::GetOccupiedFurniture
};

// Engine inlines (no out-of-line copy is called in the listing), written as static inline free functions.
static inline void SetQueuedDialogueTarget(AIProcess* apProcess,
                                           const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahTarget) {
    if (apProcess->pHigh)
        apProcess->pHigh->hQueuedDialogueTarget = ahTarget;
}
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID); // TESForm::GetFormByNumericID
// TESForm::GetFormByNumericID cast to TESTopicInfo, inline
static inline TESTopicInfo* GetTopicInfo(unsigned int auiFormID) {
    return static_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(auiFormID));
}
// Engine inline (no PDB copy): the target is a handle object initialised from the null handle object, as the PDB
// member types give them; written with unsigned ints the allocator puts the loop in REX registers (+0x116..+0x151).
static inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHeadTrackTarget(const AIProcess* apProcess) {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > target = BSUntypedPointerHandle_21_5_hNull;
    if (apProcess->pHigh) {
        for (int i = 5; i >= 0 && target.iBits == BSUntypedPointerHandle_21_5_hNull.iBits; --i) {
            if (apProcess->pHigh->HeadTrackingTargetFlags[i])
                target = apProcess->pHigh->HeadTrackingTargets[i];
        }
    }
    return target;
}
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
static inline ModelLoader* GetModelLoader() { return BSTSingletonSDMBase_pinstanceS_ModelLoader; }
static inline AIProcess* GetCurrentProcess(const Actor* apActor) { return apActor->pCurrentProcess; }
static inline float GetDyingTimer(const AIProcess* apProcess) {
    return apProcess->pHigh ? apProcess->pHigh->fDyingTimer : 0.0f;
}
extern float AITimer_fTimer; // current game time
// AITimer::Start, inline
static inline void StartTimer(AITimer& arTimer, float afDuration) {
    arTimer.fStartTime = AITimer_fTimer;
    arTimer.fTargetTime = afDuration;
}
static inline float GetGreetingTimer(const AIProcess* apProcess) {
    return apProcess->pHigh ? apProcess->pHigh->fGreetingTimer : 0.0f;
}
static inline unsigned int GetLastSpeakerBits(const MenuTopicManager* apManager) { return apManager->hLastSpeaker.iBits; }
static inline TESObjectCELL* GetParentCell(const TESObjectREFR* apRef) { return apRef->pParentCell; }
static inline bool IsHeadTracking(const Actor* apActor) { return apActor->bHeadTracking; }
static inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
static inline bool IsMount(const Actor* apActor) { return (apActor->uiFlags >> 1) & 1; }
static inline bool IsActorFlagSet(const Actor* apActor, int aiBit) {
    return (*reinterpret_cast<const unsigned int*>(apActor->m_uFlags) >> aiBit) & 1;
}
static inline bool IsModifiedFlagSet(const ActorPackage* apPackage, int aiBit) {
    return (apPackage->iModifiedPackageFlag >> aiBit) & 1;
}
static inline bool IsPackFlagSet(const TESPackage* apPackage, int aiBit) { return (apPackage->PackData.iPackFlags >> aiBit) & 1; }
// Actor::GetWeaponState, inline
static inline int GetWeaponState(const Actor* apActor) { return apActor->nWeaponState; }
static inline bool IsFurnFlagSet(const TESFurniture* apFurn, int aiBit) { return (apFurn->iFurnFlags >> aiBit) & 1; }
static inline bool IsActorStateFlagSet(const Actor* apActor, int aiBit) { return (apActor->uiFlags >> aiBit) & 1; }
static inline int GetIntSetting(const int& arValue) { return arValue; }
static inline int GetProcedureType(const TESPackage* apPackage) { return apPackage->ePROCEDURE_TYPE; }
static inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }

// TESObjectREFR::HasKeyword, inline: asks the keyword form base (+0x50) with no instance data
static inline bool HasKeyword(Actor* apActor, const BGSKeyword* apKeyword) {
    return reinterpret_cast<KeywordFormVirt&>(static_cast<IKeywordFormBase&>(*apActor)).HasKeyword(apKeyword, 0);
}

// AIProcess_ForEachEquippedItem_lambda_953a2414 is not in the PDB mapping: the listing passes the address of a stack slot holding &weaponArray (a
// lambda capturing weaponArray by reference); declared as taking that pointer by const reference, so no closure type
extern void AIProcess_ForEachEquippedItem_lambda_953a2414(AIProcess* self, unsigned char aeFormType, BSScrapArray<EquippedItem>* const& arpWeaponArray);

// the PDB names 0x140e2a1d0 AIProcess::SetEssentialDownTimer(float); the listing reads its float result (+0x38)
extern float AIProcess_GetEssentialDownTimer(AIProcess* self);
extern void AIProcess_ModEssentialDownTimer(AIProcess* self);
extern bool Actor_GetCanDoFavor(const Actor* self, bool abWhileDown);
extern void AIProcess_SetAlert(AIProcess* self, bool abFlag);
extern bool AIProcess_StopCurrentIdle(AIProcess* self, Actor& arActor, bool abInstant, bool abKillFlavor);
extern void AIProcess_UpdateHoldFaceTimer(AIProcess* self, Actor* apActor);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* self, const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace,
                           bool abDiffZHeight); // TESObjectREFR::GetDistanceSquared
static inline bool IsCloserThan(const TESObjectREFR* apRef, const TESObjectREFR* apOther, float afDistance) {
    return TESObjectREFR_GetDistanceSqFromReference(apRef, apOther, false, false, true) < afDistance * afDistance;
}
static inline bool IsFartherThan(const TESObjectREFR* apRef, const TESObjectREFR* apOther, float afDistance) {
    return TESObjectREFR_GetDistanceSqFromReference(apRef, apOther, false, false, true) > afDistance * afDistance;
}
// false for a mount, or furniture without iFurnFlags bit 23, within afDistance of apActor
static inline bool IsFurnitureFree(TESObjectREFR* apFurniture, Actor* apActor, bool abMount, float afDistance) {
    if ((abMount || !IsFurnFlagSet(static_cast<TESFurniture*>(apFurniture->data.pObjectReference), 23)) &&
        TESObjectREFR_GetDistanceSqFromReference(apFurniture, apActor, false, false, true) < afDistance * afDistance)
        return false;
    return true;
}
extern void DialogueMenuUtils_CloseMenu();
extern void Actor_SetCurrentTarget(Actor* self, TESObjectREFR* apRef);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);
extern void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld);
extern void AIProcess_ClearAll3DUpdateFlags(AIProcess* self);
extern bool TES_IsCellLoaded(TES* self, TESObjectCELL* apCell, bool abIgnorebuffered);
extern int TES_GetCellPriority(TES* self, const TESObjectCELL* apCell, NiPoint3* apPos);
extern void ModelLoader_QueueReference(ModelLoader* self, TESObjectREFR* apRef, int aePriority, bool abAllowQueueReferenceQueuing);
extern bool Actor_IsPathing(const Actor* self);
extern void Actor_ClearPath(Actor* self);
extern void AIProcess_ReactToCrime(AIProcess* self, Actor* apActor);
extern DialogueItem* AIProcess_GetGreetingInfo(AIProcess* self);
extern DialogueResponse* DialogueItem_GetCurrentResponse(const DialogueItem* self);
extern void AIProcess_PlayVoiceFile(AIProcess* self, DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel,
                          bool abPCapcall);
extern int Actor_RequestDetectionLevel(Actor* self, Actor* apTarget, int aePriority);
extern BSFaceGenAnimationData* AIProcess_GetFaceAnimationData(AIProcess* self, Actor& arActor);
extern void UpdateHeadTrackTargets(HighProcessData& arData, MiddleHighProcessData& arMHData, Actor* apForActor,
                          BSFaceGenAnimationData* apFaceAnimData);
extern void EyeTrackingService_ReleaseAtExtents(unsigned int auiHandleC);
extern void EyeTrackingService_MaintainAtExtents(unsigned int auiHandleC);
extern void AIProcess_UpdateAnimGraphEventTimeout(AIProcess* self, Actor& arActor, float afDeltaTime);
extern void AIProcess_UpdateTimers(AIProcess* self, Actor& arActor, float afDelta);
extern void AIProcess_AddToCurrentProcedureIndex(AIProcess* self, int aiOffset);
// the PDB passes ahActor by value; the listing passes the address of the returned handle (+0x7b3), so it is taken
// by const reference
extern void AIProcess_AddSpokenToActor(AIProcess* self, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor);
extern void AIProcess_CheckForGreetingIdleChatter(AIProcess* self, Actor* apActor);
extern void Actor_DoDeathStuff(Actor* self);
extern bool Actor_MoveToSafePoint(Actor* self, bool abForceMove);
extern bool AIProcess_ShouldPickPackIdle(AIProcess* self, Actor* apActor);
extern void AIProcess_PickPackageIdles(AIProcess* self, Actor* apActor);
extern void AIProcess_ComputeLastTimeProcessed(AIProcess* self);
extern void AIProcess_RandomlyPlaySpecialIdles(AIProcess* self, Actor* apActor);
extern bool BGSAIOperationsMeter_CheckPermissionForUpdateDetection(BGSAIOperationsMeter* self);
extern void AIProcess_UpdateDetection_AIProcess_High(AIProcess* self, Actor* apOwner);
extern float BSRandom_Float(float aMin, float aMax);
extern void Actor_SetLookAtTarget_NiPoint3(Actor* self, const NiPoint3& arPoint, float afAngleTolerance, float afNormalizedRotationSpeed,
                          float afNormalizedRotationAcceleration);
extern bool Actor_IsInActiveCombat(const Actor* self);
extern void AIProcess_SetIsAggressor(AIProcess* self, bool abFlag);
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern bool ActorState_DoGetMoveModeBits(const ActorState* self, unsigned short asBits);
extern bool PlayerCharacter_IsImportantConversationRunning(PlayerCharacter* self);
extern bool AIProcess_CheckIfThereSomeoneTalkWith(AIProcess* self, Actor* apActor);
extern void AIProcess_ComputeShouldUseTorch(AIProcess* self, Actor* apActor);
extern void AIProcess_ComputeIsAggroRadiusViolated(AIProcess* self, Actor* apActor);
extern float Calendar_GetHour(const Calendar* self);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess* self, Actor* apActor, int ainumb);
extern bool TESPackage_GetOncePerDay(TESPackage* self);
// the PDB names 0x140d1dac0 Calendar::GetHour (medium tier, unproven) returning float; the listing takes its result
// from al (+0xb91), so it is declared with a char result
extern char Calendar_GetDay(const Calendar* self);
extern void Actor_SetRunOnceExtraPackage(Actor* self, TESPackage* apPack, char acDay);
extern bool TESPackage_IsNeverToRun(TESPackage* self);
extern bool TESPackage_IsInterruptPackage(TESPackage* self);
extern bool AIProcess_CheckforNewPackage(AIProcess* self, Actor* apActor, bool abFlag);
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);
extern bool Actor_IsPathingComplete(const Actor* self);
extern void AIProcess_ClearCurrentDataforProcess(AIProcess* self, Actor* apActor);
extern int PackageTarget_GetTargType(const PackageTarget* self);
extern int TESPackage_GetInitialTargetCount(TESPackage* self);
extern void Actor_AlertAccompanyToPackageChange(Actor* self);
extern TESObjectREFR* AIProcess_SetLocationForPackage(AIProcess* self, Actor* apActor, bool abSecondLoc);
extern void AIProcess_ClearRunOncePackage(AIProcess* self, Actor& arActor);
extern void AIProcess_ClearActionHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault);
extern void AIProcess_ClearTarget(AIProcess* self);
extern bool AIProcess_IsRunningRunOnce(const AIProcess* self);
extern bool TESObjectREFR_IsFurniture(const TESObjectREFR* self);
extern void TESPackage_SetWaiting(TESPackage* self, bool abVal);
extern bool Actor_IsEquipReady(const Actor* self);
extern BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern bool AIProcess_GetAlert(const AIProcess* self);
extern void ActorEquipManager_UnequipItems(ActorEquipManager* self, Actor* apActor, const BSScrapArray<EquippedItem>& arEquippedItemArray,
                          bool abQueueEquip);
extern bool TESObjectREFR_WearingObject(const TESObjectREFR* self, TESBoundObject* apObject, unsigned int* apuiStackIndex);
extern bool ActorEquipManager_EquipObject(ActorEquipManager* self, Actor* apActor, const BGSObjectInstance& arObject,
                          unsigned int auiStackID, unsigned int auiNumber, const BGSEquipSlot* apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
extern bool TESFurniture_CanUseForCombat(const TESObjectREFR& arRefrC);
extern bool Actor_IsOnMount(const Actor* self);
extern const BGSKeyword* InteractionUtils_GetGunnerSeatKeyword();
extern bool PackageLocation_IsLocationGeneric(PackageLocation* self);
extern int AIProcess_GetProcedureIndexRunning(const AIProcess* self);
extern void AIProcess_SetProcedureIndexRunning(AIProcess* self, int ainumb);
extern TESObjectREFR* PackageLocation_GetLocReference(const PackageLocation* self);
extern int PackageLocation_GetLocType(const PackageLocation* self);
extern bool Actor_DidPathingFail(const Actor* self);
extern bool Actor_RequestRotate(Actor* self, float afTargetAngle, float afAngleTolerance);
extern bool AIProcess_CanProcessPackage(const AIProcess* self, Actor* apActor, TESPackage* apPackage);
extern bool Actor_GetInjured(const Actor* self);
extern TESObjectREFR* Actor_FindClosestLandingZone(Actor* self, const NiPoint3& arLocation, bool abLand, bool abCrash);
extern void Actor_InitiateLandingPackage(Actor* self, TESObjectREFR* apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest,
                          bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
extern void AIProcess_ProcessTravel(AIProcess* self, Actor* apActor, bool abNewpackage, bool abIterateindex, int aeMoveMode,
                          bool abSecondLoc);
extern bool AIProcess_ProcessUseItemAt_High(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessDialogueActivate_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessSurface_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessRemoveWorn(AIProcess* self, Actor* apActor, bool abInterateIndex);
extern void AIProcess_ProcessClearMountPosition_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessAvoidArea_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessBumpReaction_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessUseIdleMarker_High(AIProcess* self, Actor* apActor, TESObjectREFR* apRef);
extern bool AIProcess_ProcessActivate_High(AIProcess* self, Actor* apActor, bool abInterateindex);
extern bool AIProcess_ActivateLastDoor(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessGreetDead_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessNotify(AIProcess* self, Actor* apActor);
extern void AIProcess_ResetTarget(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessMountHorse_High(AIProcess* self, Actor* apActor, TESObjectREFR* apTarget);
extern void AIProcess_ProcessDismountHorse_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessAcquire_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessFleeNonCombat_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessAccompany_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessSandman(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessCannibal(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessAmbushWait_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessTakeBackItem_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessMovementBlocked(AIProcess* self, Actor* apActor);
extern bool AIProcess_SetTargetForPackage(AIProcess* self, Actor* apActor);
// the PDB names 0x14071b690 TESPackage::GetGuardPackageData (a folded body); the listing reads a float at +0x10
// (+0x187e), TESFollowPackageData::fTriggerRadius
extern const TESFollowPackageData* TESPackage_GetFollowPackageData(const TESPackage* self);
extern PackageLocation* TESPackage_GetPackageSecondLocation(TESPackage* self);
extern bool TESPackage_IsTargetAtSecondLocation(TESPackage* self, Actor* apActor, float afRadius);
extern int PlayerCharacter_GetNumberOfFollowers(PlayerCharacter* self);
extern void TESPackage_SetNeverRun(TESPackage* self, TESObjectREFR* pref, bool abVal);
extern TESPackage* Actor_GetCurrentPackage(const Actor* self);
extern int PackageTarget_GetTargValue(const PackageTarget* self);
extern void Actor_StopMoving(Actor* self, float afDecelerationMult);
extern void AIProcess_ProcessDialogue_MiddleHigh(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
extern void AIProcess_ProcessWarning_High(AIProcess* self, Actor* apActor);
extern bool AIProcess_ProcessGetUp(AIProcess* self, Actor* apActor);
extern void AIProcess_SetAnimActionSuccess(AIProcess* self, short aivalue);
extern void AIProcess_ProcessCreateFollow_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessWander_High(AIProcess* self, Actor* apActor, const NiPoint3* apCenter, float afRadius);
extern void AIProcess_ProcessSleep_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessObserveCombat(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessEat_High(AIProcess* self, Actor* apActor, TESObjectREFR* apLocRef);
extern void AIProcess_ProcessFollow(AIProcess* self, Actor* apActor, bool abFlag, int aeMovemode, bool abPursuit);
extern void AIProcess_ProcessAlarm_High(AIProcess* self, Actor* apActor);
extern bool Actor_IsProcessingTresPassAlarm(Actor* self);
extern TESObjectREFR* MenuTopicManager_GetActorIsInDialogue(MenuTopicManager* self);
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess* self, Actor* apActor, int aeType, int aeSubtype, TESObjectREFR* apTarget,
                          BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
extern void AIProcess_ProcessPursue(AIProcess* self, Actor* apActor, int aeMoveMode);
extern void AIProcess_ProcessFlee(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessGuard(AIProcess* self, Actor* apActor);
extern bool Actor_IsBeingRidden(const Actor* self);
extern void AIProcess_ProcessCustom(AIProcess* self, Actor* apActor, bool abNewPackage, bool abPackageDone, float afSeconds);
extern void AIProcess_ProcessLand_High(AIProcess* self, Actor* apActor);
extern void AIProcess_ProcessClearPowerArmorExit_High(AIProcess* self, Actor* apActor);
extern void Actor_SetAlert(Actor* self, bool abflag);
extern bool AIProcess_IsPackageDoneOnce(const AIProcess* self);
extern bool TESPackage_GetIsCreated(const TESPackage* self);
extern void AIProcess_PackageDone(AIProcess* self, Actor* apActor, TESPackage* apPack);
extern void AIProcess_SetPackageDoneOnce(AIProcess* self, bool abFlag);
extern const TESPatrolPackageData* TESPackage_GetPatrolPackageData(const TESPackage* self);
extern void AIProcess_SetCurrentActionComplete(AIProcess* self, bool abValue);
extern void AIProcess_ClearCurrentPackage(AIProcess* self, Actor& arActor);
extern void AIProcess_LoadPackageFromExtraData(AIProcess* self, Actor* apMob);
extern void* ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire* self, unsigned int arg0);
extern void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>* self, ObjectstoAcquire* const& item, void* apDeallocateFn,
                          void* apArg);
extern void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* self, void* apDeallocateFn, void* apArg);
extern bool AIProcess_GetCurrentActionComplete(const AIProcess* self);
extern void AIProcess_SetCurrentRetrieveTarget(AIProcess* self, TESForm* apTarget, Actor* apActor);
extern void AIProcess_HandleExtraArrow3DUpdate(AIProcess* self, Actor* apActor, bool abFade);

extern float fSpecialIdleTime;   // fSpecialIdleTime
extern float fSpecialIdlePickTime_uValue_str;
extern int Main_iSceneIsComplex;
extern PlayerCharacter* pPlayer_2;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern float fAIActivateReach_uValue_str;
extern float appTimer_fDelta;
extern TES* tes_2;
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern float fDetectionUpdateTimeMin_uValue_str;
extern float fDetectionUpdateTimeMax_uValue_str;
extern float fDetectionUpdateTimeMinComplex_uValue_str;
extern float fDetectionUpdateTimeMaxComplex_uValue_str;
extern float fDistancetoPlayerforConversations_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float fFurnitureEntryHolsterDistance_uValue_str;
extern float fAIDistanceTeammateDrawWeapon_uValue_str;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern float DEG_1_AIProcess_High; // DEG_1
extern float fHeadingMarkerAngleTolerance_uValue_str;
extern float DEG_TO_RAD_AIProcess_High;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIConversationExploreTime_uValue_str;
extern float fAIForceGreetingTimer_uValue_str;
extern TESPackage* CommandModeTravelPackageDO_SC_pForm;
// procedure lists per package procedure type
extern int* Procedure_Action[];
// literal-pool constants the listing loads, bound at their addresses
// (FLT_MAX, 1.0f, -1.0f and the fabsf mask are written as literals: the listing keeps them in xmm6, xmm10, xmm7 and
// xmm8 across the function, which a load from a named global cannot give)
extern const float real_00800000; // FLT_MIN
extern const float real_42c80000; // 100.0f

// AIProcess::UpdateHigh as a free function taking this (departs from the PDB member): the kit AIProcess declares
// no member functions; the bytes are the same.
// src: PC_PDB_2019 0x140e4bab0
void AIProcess_UpdateHigh_AIProcess_High(AIProcess* self, Actor* apActor) {
    fSpecialIdleTime = fSpecialIdlePickTime_uValue_str;
    if (AIProcess_GetEssentialDownTimer(self) > 0.0f && apActor->nLifeState != 7) {
        AIProcess_ModEssentialDownTimer(self);
        if (Actor_GetCanDoFavor(apActor, true) && AIProcess_GetEssentialDownTimer(self) < 0.0f)
            AIProcess_SetAlert(self, false);
    }
    if (self->pMiddleHigh->bStopIdleFailed)
        AIProcess_StopCurrentIdle(self, *apActor, true, true);
    if (!apActor || !REFRVIRT(apActor)->Get3D() || IsDeleted(apActor) || IsDisabled(apActor))
        return;
    bool bGlobalFlag = Main_iSceneIsComplex != 0;
    BSFaceGenNiNode* pFaceNode = REFRVIRT(apActor)->GetFaceNodeSkinned();
    if (pFaceNode) {
        if (GetHeadTrackTarget(self).iBits != BSUntypedPointerHandle_21_5_hNull.iBits)
            pFaceNode->usFlags |= 0x400;
        else
            pFaceNode->usFlags &= ~0x400;
        AIProcess_UpdateHoldFaceTimer(self, apActor);
    }
    self->pHigh->fDistanceSqFromPlayer = TESObjectREFR_GetDistanceSqFromReference(apActor, pPlayer_2, false, false, true);
    if (self->pHigh->bQueuedActivation) {
        if (GetLastSpeakerBits(BSTSingletonSDMBase_pinstanceS_MenuTopicManager) != ACTORCALLS(apActor)->Actor_GetActorHandle().iBits) {
            if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && !(fAIActivateReach_uValue_str * fAIActivateReach_uValue_str > self->pHigh->fDistanceSqFromPlayer)) {
                DialogueMenuUtils_CloseMenu();
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen = false;
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            } else if (REFRVIRT(apActor)->GetCurrentScene()) {
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            } else if (ACTORCALLS(apActor)->Actor_StartGreetingPlayer(GetTopicInfo(self->pHigh->uiActivateTopicID),
                                                          self->pHigh->bForceGreeting == false)) {
                self->pHigh->bQueuedActivation = false;
                self->pHigh->uiActivateTopicID = 0;
            }
        } else {
            if (!REFRVIRT(apActor)->IsTalking()) {
                self->pHigh->fAwarePlayerTimer -= appTimer_fDelta;
                if (self->pHigh->fAwarePlayerTimer < 0.0f) {
                    TESForm* pTopicInfo = TESForm_GetFormByNumericID(self->pHigh->uiActivateTopicID);
                    if (REFRVIRT(apActor)->SetDialoguewithPlayer(true, self->pHigh->bForceGreeting,
                                                                 static_cast<TESTopicInfo*>(pTopicInfo))) {
                        self->pHigh->bQueuedActivation = false;
                        self->pHigh->uiActivateTopicID = 0;
                    }
                }
                return;
            }
            if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen) {
                if (Actor_IsPathing(apActor))
                    Actor_ClearPath(apActor);
                return;
            }
        }
    } else {
        self->pHigh->bQueuedActivation = false;
        self->pHigh->uiActivateTopicID = 0;
    }
    TESObjectCELL* pParentCell = apActor->pParentCell;
    int eSitSleepState = reinterpret_cast<ActorStateVirt&>(static_cast<ActorState&>(*apActor)).DoGetSitSleepState();
    if (!pParentCell || pParentCell->cCellState != 8 || static_cast<unsigned int>(self->pHigh->eFadeState - 3) <= 1)
        return;
    if (apActor->nLifeState == 5) {
        if (self->pHigh->fFadeAlpha > 0.0f)
            return;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(
            ACTORCALLS(apActor)->Actor_GetCurrentTarget());
        Actor_SetCurrentTarget(apActor, 0);
        if (sptargetRef) {
            REFRVIRT(apActor)->SetPosition(sptargetRef->data.Location, true);
            TESObjectREFR_MoveRefToNewSpace(apActor, GetParentCell(sptargetRef), TESObjectREFR_GetWorldSpace(sptargetRef));
        }
        self->pHigh->eFadeState = AIProcess::FADE_IN;
        REFRVIRT(apActor)->Resurrect(true, true);
        AIProcess_ClearAll3DUpdateFlags(self);
        TESObjectCELL* pCell = apActor->pParentCell;
        if (pCell && TES_IsCellLoaded(tes_2, pCell, false)) {
            REFRVIRT(apActor)->Set3D(0, true);
            ModelLoader_QueueReference(GetModelLoader(), apActor, TES_GetCellPriority(tes_2, pCell, 0), false);
        }
        return;
    }
    if (!bGlobalFlag)
        AIProcess_ReactToCrime(self, apActor);
    if (!self->pHigh->bpCapLineFailed && !self->pHigh->bpCapLineFired) {
        if (self->pHigh->fPCapVoiceFailsafeTimer == FLT_MAX)
            self->pHigh->fPCapVoiceFailsafeTimer = 0.0f;
        self->pHigh->fPCapVoiceFailsafeTimer += appTimer_fDelta;
        if (self->pHigh->fPCapVoiceFailsafeTimer >= 1.0f) {
            if (!REFRVIRT(apActor)->IsTalking()) {
                DialogueItem* pGreeting = AIProcess_GetGreetingInfo(self);
                if (pGreeting) {
                    DialogueResponse* pResponse = DialogueItem_GetCurrentResponse(pGreeting);
                    if (pResponse) {
                        BGSSoundOutput* pOutputModel = 0;
                        TESTopicInfo* pInfo = pGreeting->pInfo;
                        if (pInfo->QHasCustomOutputModel())
                            pOutputModel = pInfo->GetSoundOutputModel();
                        AIProcess_PlayVoiceFile(self, pResponse, apActor, pOutputModel, true);
                    }
                }
            }
            self->pHigh->bpCapLineFired = true;
            self->pHigh->fPCapVoiceFailsafeTimer = FLT_MAX;
            self->pHigh->bpCapLineFailed = false;
        }
    }
    if (!self->pHigh->bGreetingFlag && Actor_RequestDetectionLevel(apActor, pPlayer_2, DETECTION_PRIORITY_NORMAL) > 0) {
        self->pHigh->fGreetingTimer -= appTimer_fDelta;
        self->pHigh->fExclusiveTimer -= appTimer_fDelta;
    }
    if (apActor->nLifeState == 1 && REFRVIRT(apActor)->Get3D())
        self->pHigh->fDyingTimer -= appTimer_fDelta;
    bool bSkippedUpdate = self->pHigh->bSkippedUpdate;
    self->pHigh->bSkippedUpdate = false;
    UpdateHeadTrackTargets(*self->pHigh, *self->pMiddleHigh, apActor, AIProcess_GetFaceAnimationData(self, *apActor));
    if (!IsHeadTracking(apActor))
        EyeTrackingService_ReleaseAtExtents(self->pHigh->uiEyeTrackHandle);
    else
        EyeTrackingService_MaintainAtExtents(self->pHigh->uiEyeTrackHandle);
    AIProcess_UpdateAnimGraphEventTimeout(self, *apActor, appTimer_fDelta);
    AIProcess_UpdateTimers(self, *apActor, appTimer_fDelta);
    if (self->pHigh->hQueuedDialogueTarget.iBits != BSUntypedPointerHandle_21_5_hNull.iBits) {
        NiPointer<Actor> spact;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(self->pHigh->hQueuedDialogueTarget, spact);
        if (spact && spact->pCurrentProcess) {
            TESPackage* pTargetPackage = spact->pCurrentProcess->CurrentPackage.pPackage;
            if (pTargetPackage && pTargetPackage->PackData.cPackType == 0x1c) {
                REFRVIRT(apActor)->PutCreatedPackage(pTargetPackage, false, true, false);
                AIProcess_AddToCurrentProcedureIndex(self, 2);
            } else {
                REFRVIRT(apActor)->InitiateDialogue(spact, 0, 0);
                SetQueuedDialogueTarget(GetCurrentProcess(spact), ACTORCALLS(apActor)->Actor_GetActorHandle());
            }
            AIProcess_AddSpokenToActor(self, ACTORCALLS(static_cast<Actor*>(spact))->Actor_GetActorHandle());
        }
        self->pHigh->hQueuedDialogueTarget.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    }
    if (!REFRVIRT(apActor)->GetCurrentScene() && self->pHigh->uiRandomEventID == 0xffffffff)
        self->pHigh->fCheckToTalkTimer -= appTimer_fDelta;
    if (apActor->nLifeState == 1) {
        if (!bGlobalFlag || (self->pHigh && self->pHigh->bGreetingFlag))
            AIProcess_CheckForGreetingIdleChatter(self, apActor);
        if (!(GetDyingTimer(self) != FLT_MAX && GetDyingTimer(self) > 0.0f))
            Actor_DoDeathStuff(apActor);
        return;
    }
    if (bSkippedUpdate)
        Actor_MoveToSafePoint(apActor, false);
    if (apActor->nLifeState == 3) {
        if (AIProcess_ShouldPickPackIdle(self, apActor))
            AIProcess_PickPackageIdles(self, apActor);
        else if (self->pHigh->bPickNewIdle)
            AIProcess_RandomlyPlaySpecialIdles(self, apActor);
        AIProcess_ComputeLastTimeProcessed(apActor->pCurrentProcess);
        return;
    }
    if (AITimer_fTimer - self->pHigh->UpdateDetectionTimer.fStartTime >= self->pHigh->UpdateDetectionTimer.fTargetTime &&
        BGSAIOperationsMeter_CheckPermissionForUpdateDetection(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)) {
        AIProcess_UpdateDetection_AIProcess_High(self, apActor);
        StartTimer(self->pHigh->UpdateDetectionTimer, Main_iSceneIsComplex ? BSRandom_Float(fDetectionUpdateTimeMinComplex_uValue_str, fDetectionUpdateTimeMaxComplex_uValue_str)
                                                                    : BSRandom_Float(fDetectionUpdateTimeMin_uValue_str, fDetectionUpdateTimeMax_uValue_str));
    }
    if (self->pHigh->fDetectionModifierTimer > 0.0f)
        self->pHigh->fDetectionModifierTimer -= appTimer_fDelta;
    else
        self->pHigh->fDetectionModifier = 0.0f;
    {
        NiPointer<TESObjectREFR> sppathlookattarg;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pHigh->hPathLookAtTarget, sppathlookattarg);
        if (sppathlookattarg)
            Actor_SetLookAtTarget_NiPoint3(apActor, sppathlookattarg->data.Location, real_00800000, 1.0f, 1.0f);
        bool bInCombat = Actor_IsInActiveCombat(apActor);
        if (!apActor->pCombatController)
            AIProcess_SetIsAggressor(self, false);
        TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(self);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
        if (apActor != TESObjectREFR_pPlayerRefr) {
            if (!bInCombat && !ActorState_DoGetMoveModeBits(&(*apActor), 0x400)) {
                AIProcess_CheckForGreetingIdleChatter(self, apActor);
                if (!bGlobalFlag) {
                    if (!REFRVIRT(apActor)->GetCurrentScene() && !PlayerCharacter_IsImportantConversationRunning(pPlayer_2) &&
                        !IsFartherThan(pPlayer_2, apActor, fDistancetoPlayerforConversations_uValue_str))
                        AIProcess_CheckIfThereSomeoneTalkWith(self, apActor);
                    AIProcess_ComputeShouldUseTorch(self, apActor);
                }
            }
            AIProcess_ComputeIsAggroRadiusViolated(self, apActor);
        }
        if (self->pHigh)
            self->pHigh->pSandBoxLocation = 0;
        bool bNewPackage = false;
        bool bForceNewPackage = false;
        pPackage = AIProcess_GetPackageThatIsRunning_2(self);
        if (self->pHigh->fScriptPackageEndTime != 0.0f &&
            fabsf(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - self->CurrentPackage.fPackageStartTime) * real_42c80000 >=
                self->pHigh->fScriptPackageEndTime) {
            self->pHigh->fPackageEvalTimer = 0.0f;
            bForceNewPackage = true;
            AIProcess_AddToProcedureIndexRunning(self, apActor, 3);
            if (pPackage && TESPackage_GetOncePerDay(pPackage))
                Actor_SetRunOnceExtraPackage(apActor, pPackage, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
        }
        if (self->CurrentPackage.pPackage)
            bForceNewPackage = TESPackage_IsNeverToRun(self->CurrentPackage.pPackage);
        if (!(self->pHigh && self->pHigh->pCommandPackage) &&
            !(self->CurrentPackage.pPackage && TESPackage_IsInterruptPackage(self->CurrentPackage.pPackage))) {
            bNewPackage = AIProcess_CheckforNewPackage(self, apActor, bForceNewPackage);
            if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self))
                bNewPackage = false;
        }
        pPackage = AIProcess_GetPackageThatIsRunning_2(self);
        if (apActor != pPlayer_2 && !bInCombat && (bNewPackage || (!pPackage && !Actor_IsPathingComplete(apActor)))) {
            AIProcess_ClearCurrentDataforProcess(self, apActor);
            TESPackage* pNewPackage = AIProcess_GetPackageThatIsRunning_2(self);
            if (pNewPackage) {
                PackageTarget* pPackTarget = pNewPackage->pPackTarg;
                if (pPackTarget && PackageTarget_GetTargType(pPackTarget) != 0 && PackageTarget_GetTargType(pPackTarget) != 3)
                    self->iNumberItemsActivate = TESPackage_GetInitialTargetCount(pNewPackage);
            }
        }
        pPackage = AIProcess_GetPackageThatIsRunning_2(self);
        if (bNewPackage) {
            Actor_AlertAccompanyToPackageChange(apActor);
            AIProcess_SetLocationForPackage(self, apActor, false);
        }
        if (!(self->pHigh && self->pHigh->pCommandPackage)) {
            if (self->pHigh->fAwarePlayerTimer >= 0.0f ||
                (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self) && AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self)->PackData.cPackType == 1)) {
                if (self->pHigh->fAwarePlayerTimer <= 0.0f && !REFRVIRT(pPlayer_2)->IsTalking() &&
                    !(self->pHigh && self->pHigh->bDialoguewithPlayer) && AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self) &&
                    AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self)->PackData.cPackType == 1) {
                    self->pHigh->fAwarePlayerTimer = 0.0f;
                    AIProcess_ClearRunOncePackage(self, *apActor);
                    AIProcess_ClearActionHeadTrackTarget(self, apActor, true);
                    AIProcess_ClearTarget(self);
                    pPackage = AIProcess_GetPackageThatIsRunning_2(self);
                } else {
                    self->pHigh->fAwarePlayerTimer -= appTimer_fDelta;
                }
            }
        }
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurn(
            static_cast<AIProcessCalls*>(self)->AIProcess_GetCurrentFurniture());
        TESPackage* pRunningPackage = pPackage;
        ActorPackage* pActorPackage = self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
        if (AIProcess_IsRunningRunOnce(self))
            pRunningPackage = self->CurrentPackage.pPackage;
        bool bFurnitureFree = true;
        if (spfurn) {
            bool bMount = AsActor(spfurn) && IsMount(AsActor(spfurn));
            if (TESObjectREFR_IsFurniture(spfurn) || bMount)
                bFurnitureFree = IsFurnitureFree(spfurn, apActor, bMount, fFurnitureEntryHolsterDistance_uValue_str);
        }
        if (pRunningPackage && ((pRunningPackage->PackData.iPackFlags >> 16) & 1))
            TESPackage_SetWaiting(pRunningPackage, false);
        if (apActor->nLifeState != 7 && Actor_IsEquipReady(apActor)) {
            if (!bInCombat &&
                ((bFurnitureFree &&
                  ((IsActorFlagSet(apActor, 26) &&
                    HasKeyword(apActor, static_cast<BGSKeyword*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pObjectArray[250])) &&
                    GetWeaponState(pPlayer_2) >= 3 &&
                    IsCloserThan(apActor, pPlayer_2, fAIDistanceTeammateDrawWeapon_uValue_str)) ||
                   (pActorPackage && IsModifiedFlagSet(pActorPackage, 23)))) ||
                 AIProcess_GetAlert(self) || self->pHigh->bWeaponAlertDrawn || self->pHigh->bFistsDrawn)) {
                if (eSitSleepState == 0) {
                    if (pRunningPackage && pRunningPackage->PackData.cPackType == 0x1c && apActor == sptarget) {
                        if (pActorPackage && IsModifiedFlagSet(pActorPackage, 23)) {
                            BSScrapArray<EquippedItem> weaponArray;
                            AIProcess_ForEachEquippedItem_lambda_953a2414(self, 0x2b, &weaponArray);
                            if (self->pHigh->bFistsDrawn && !self->pHigh->bProcedureDoesEquip && weaponArray.size) {
                                ActorEquipManager_UnequipItems(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, weaponArray, true);
                            } else if (!weaponArray.size && !self->pHigh->bProcedureDoesEquip) {
                                TESForm* pBestWeapon = ACTORCALLS(apActor)->TESObjectREFR_GetBestWeapon(COMBAT_WEAPON_NONE, WEAPON_NONE, false, 0).pObject;
                                if (pBestWeapon && !TESObjectREFR_WearingObject(apActor, static_cast<TESBoundObject*>(pBestWeapon), 0)) {
                                    BGSObjectInstance BestWeapon(pBestWeapon, 0);
                                    ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, BestWeapon, 0, 1, 0, true, false, true, false,
                                                  false);
                                }
                            }
                            REFRVIRT(apActor)->DrawWeaponMagicHands(true);
                        } else {
                            REFRVIRT(apActor)->DrawWeaponMagicHands(false);
                        }
                    } else if (GetWeaponState(apActor) < 3) {
                        BSScrapArray<EquippedItem> weaponArray;
                        AIProcess_ForEachEquippedItem_lambda_953a2414(self, 0x2b, &weaponArray);
                        if (self->pHigh->bFistsDrawn && !self->pHigh->bProcedureDoesEquip && weaponArray.size) {
                            ActorEquipManager_UnequipItems(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, weaponArray, true);
                        } else if (!weaponArray.size && !self->pHigh->bProcedureDoesEquip) {
                            TESForm* pBestWeapon = ACTORCALLS(apActor)->TESObjectREFR_GetBestWeapon(COMBAT_WEAPON_NONE, WEAPON_NONE, false, 0).pObject;
                            if (pBestWeapon && !TESObjectREFR_WearingObject(apActor, static_cast<TESBoundObject*>(pBestWeapon), 0)) {
                                BGSObjectInstance BestWeapon(pBestWeapon, 0);
                                ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, BestWeapon, 0, 1, 0, true, false, true, false,
                                              false);
                            }
                        }
                        REFRVIRT(apActor)->DrawWeaponMagicHands(true);
                    }
                }
            } else if (apActor != pPlayer_2 && !AIProcess_GetAlert(self) && !bInCombat) {
                if ((!spfurn || !TESFurniture_CanUseForCombat(*spfurn) ||
                     (Actor_IsOnMount(apActor) &&
                      !HasKeyword(apActor, InteractionUtils_GetGunnerSeatKeyword()))) &&
                    GetWeaponState(apActor) >= 3)
                    REFRVIRT(apActor)->DrawWeaponMagicHands(false);
            }
        }
        if (pPackage && pPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE) {
            if (!REFRVIRT(apActor)->IsDead(true)) {
                NiPointer<TESObjectREFR> sploc;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hGenericLocation, sploc);
                if (pPackage->pPackLoc && PackageLocation_IsLocationGeneric(pPackage->pPackLoc) &&
                    Procedure_Action[GetProcedureType(pPackage)][AIProcess_GetProcedureIndexRunning(self)] != 0x37) {
                    if (!sploc) {
                        AIProcess_SetLocationForPackage(self, apActor, false);
                        AIProcess_SetProcedureIndexRunning(self, 0);
                    } else if (TESObjectREFR_IsFurniture(sploc) && eSitSleepState == 0) {
                        AIProcess_SetProcedureIndexRunning(self, 0);
                    }
                }
                if (!bInCombat && Actor_IsPathingComplete(apActor) && pPackage->pPackLoc &&
                    pPackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
                    char cPackType = pPackage->PackData.cPackType;
                    if (cPackType != 12 && cPackType != 14 && cPackType != 16 && cPackType != 36 &&
                        !(self->pHigh && self->pHigh->bGreetingFlag)) {
                        TESObjectREFR* pLocRef = PackageLocation_GetLocReference(pPackage->pPackLoc);
                        if (sploc)
                            pLocRef = sploc;
                        if (pLocRef &&
                            (pLocRef->data.pObjectReference->IsHeadingMarker() ||
                             PackageLocation_GetLocType(pPackage->pPackLoc) == 3) &&
                            !Actor_DidPathingFail(apActor) && eSitSleepState == 0 &&
                            fabsf(pLocRef->data.Angle.z - apActor->data.Angle.z) > DEG_1_AIProcess_High)
                            Actor_RequestRotate(apActor, pLocRef->data.Angle.z, DEG_TO_RAD_AIProcess_High * fHeadingMarkerAngleTolerance_uValue_str);
                    }
                }
                int eProcedure = Procedure_Action[GetProcedureType(pPackage)][AIProcess_GetProcedureIndexRunning(self)];
                if (!AIProcess_CanProcessPackage(self, apActor, pPackage))
                    eProcedure = -1;
                if (apActor->nFlyState != 0 && apActor->nFlyState != 5 && eProcedure != -1 && Actor_GetInjured(apActor) &&
                    eProcedure != 0x35) {
                    TESObjectREFR* pLandingZone = Actor_FindClosestLandingZone(apActor, pPlayer_2->data.Location, true, true);
                    if (pLandingZone) {
                        Actor_InitiateLandingPackage(apActor, pLandingZone, false, false, false, false);
                        return;
                    }
                }
                switch (eProcedure) {
                case 0:
                    AIProcess_ProcessTravel(self, apActor, bNewPackage, true, -1, false);
                    break;
                case 27:
                    AIProcess_ProcessUseItemAt_High(self, apActor);
                    break;
                case 48:
                    AIProcess_ProcessDialogueActivate_High(self, apActor);
                    break;
                case 30:
                    AIProcess_ProcessSurface_High(self, apActor);
                    break;
                case 34:
                    AIProcess_ProcessRemoveWorn(self, apActor, true);
                    break;
                case 36:
                    AIProcess_ProcessClearMountPosition_High(self, apActor);
                    break;
                case 38:
                    AIProcess_ProcessAvoidArea_High(self, apActor);
                    break;
                case 44:
                    AIProcess_ProcessBumpReaction_High(self, apActor);
                    break;
                case 42:
                    AIProcess_ProcessUseIdleMarker_High(self, apActor, sptarget);
                    break;
                case 2:
                    AIProcess_ProcessActivate_High(self, apActor, true);
                    break;
                case 19:
                    AIProcess_ProcessGreetDead_High(self, apActor);
                    break;
                case 25:
                    AIProcess_ProcessNotify(self, apActor);
                    break;
                case 22:
                    AIProcess_ResetTarget(self, apActor);
                    AIProcess_ProcessMountHorse_High(self, apActor, sptarget);
                    break;
                case 23:
                    AIProcess_ProcessDismountHorse_High(self, apActor);
                    break;
                case 3:
                    AIProcess_ProcessAcquire_High(self, apActor);
                    break;
                case 33:
                    AIProcess_ProcessFleeNonCombat_High(self, apActor);
                    break;
                case 26:
                    AIProcess_ProcessAccompany_High(self, apActor);
                    break;
                case 28:
                    AIProcess_ProcessSandman(self, apActor);
                    break;
                case 51:
                    AIProcess_ProcessCannibal(self, apActor);
                    break;
                case 29:
                    AIProcess_ProcessAmbushWait_High(self, apActor);
                    break;
                case 40:
                    AIProcess_ProcessTakeBackItem_High(self, apActor);
                    break;
                case 50:
                    AIProcess_ProcessMovementBlocked(self, apActor);
                    break;
                case 12:
                    if (bInCombat) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                    } else {
                        if (!sptarget) {
                            AIProcess_SetTargetForPackage(self, apActor);
                            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                        } else if (pPackage->PackData.cPackType == 1) {
                            const TESFollowPackageData* pFollowData = TESPackage_GetFollowPackageData(pPackage);
                            if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_AMBUSH_FOLLOW && TESPackage_GetPackageSecondLocation(pPackage)) {
                                if (TESPackage_IsTargetAtSecondLocation(pPackage, apActor, pFollowData->fTriggerRadius))
                                    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                            } else {
                                if (PlayerCharacter_GetNumberOfFollowers(pPlayer_2) < GetIntSetting(iNumberActorsAllowedToFollowPlayer_uValue_str))
                                    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                            }
                        } else if (!IsDeleted(sptarget) && !IsDisabled(sptarget)) {
                            if (REFRVIRT(static_cast<TESObjectREFR*>(sptarget))->IsDead(true)) {
                                TESPackage_SetNeverRun(pPackage, sptarget, true);
                                return;
                            }
                            if (pPackage->PackData.cPackType == 0xf) {
                                AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                                return;
                            }
                            if (pPackage->PackData.cPackType != 0x1c && !((pPackage->PackData.iPackFlags >> 16) & 1)) {
                                if (Actor_GetCurrentPackage(apActor)->PackData.cPackType == 1) {
                                    if (IsFartherThan(apActor, sptarget,
                                                      static_cast<float>(PackageTarget_GetTargValue(pPackage->pPackTarg))))
                                        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                                } else if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_NPC) {
                                    float fHour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
                                    if (fHour >= self->pHigh->fDetectListTimer + fAIConversationExploreTime_uValue_str) {
                                        self->pHigh->fDetectListTimer = fHour;
                                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                                    }
                                }
                            }
                        } else {
                            if (IsDeleted(sptarget))
                                TESPackage_SetNeverRun(pPackage, sptarget, true);
                            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                        }
                        Actor_StopMoving(apActor, 1.0f);
                    }
                    break;
                case 11:
                    AIProcess_ProcessDialogue_MiddleHigh(self, apActor);
                    break;
                case 15:
                    AIProcess_ProcessGreet_TESTopic(self, apActor, 0, 0, false, false, true, false);
                    break;
                case 20:
                    AIProcess_ProcessWarning_High(self, apActor);
                    break;
                case 21:
                    if (!AIProcess_ProcessGetUp(self, apActor))
                        AIProcess_SetAnimActionSuccess(self, 0);
                    break;
                case 16:
                    AIProcess_ProcessCreateFollow_High(self, apActor);
                    break;
                case 13:
                    AIProcess_ProcessActivate_High(self, apActor, false);
                    break;
                case 1:
                    AIProcess_ProcessWander_High(self, apActor, 0, -1.0f);
                    break;
                case 4:
                    AIProcess_ProcessSleep_High(self, apActor);
                    break;
                case 17:
                    AIProcess_ProcessObserveCombat(self, apActor);
                    break;
                case 5:
                    AIProcess_ProcessEat_High(self, apActor, 0);
                    break;
                case 6:
                    AIProcess_ProcessFollow(self, apActor, true, -1, false);
                    break;
                case 8:
                    AIProcess_ProcessAlarm_High(self, apActor);
                    break;
                case 14:
                    if (!Actor_IsProcessingTresPassAlarm(apActor) && GetGreetingTimer(self) < 0.0f) {
                        if (!pPlayer_2->bGreetingPlayer && !MenuTopicManager_GetActorIsInDialogue(BSTSingletonSDMBase_pinstanceS_MenuTopicManager)) {
                            NiPointer<TESObjectREFR> sptarget2;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget2);
                            if (sptarget2)
                                AIProcess_ProcessGreet_DIALOGUE_TYPE(self, apActor, DT_MISCELLANEOUS, DST_MISC_PURSUE_IDLE, sptarget2, 0, true, false, false, false);
                        }
                        if (self->pHigh)
                            self->pHigh->fGreetingTimer = fAIForceGreetingTimer_uValue_str;
                    }
                    AIProcess_ProcessPursue(self, apActor, 0);
                    break;
                case 9:
                    AIProcess_ProcessFlee(self, apActor);
                    break;
                case 46:
                    AIProcess_ProcessGuard(self, apActor);
                    break;
                case 24:
                    if (IsMount(apActor) && !Actor_IsBeingRidden(apActor) && !IsActorStateFlagSet(apActor, 3))
                        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                    break;
                case 31:
                case 45:
                    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
                    break;
                case 52:
                    AIProcess_ProcessCustom(self, apActor, bNewPackage, false, appTimer_fDelta);
                    break;
                case 53:
                    AIProcess_ProcessLand_High(self, apActor);
                    break;
                case 54:
                    AIProcess_ProcessClearPowerArmorExit_High(self, apActor);
                    break;
                case 55: {
                    ActorPackage* pDoneActorPackage = self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
                    if (pDoneActorPackage && IsModifiedFlagSet(pDoneActorPackage, 23))
                        Actor_SetAlert(apActor, false);
                    if (!AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self))
                        self->pHigh->fScriptPackageEndTime = 0.0f;
                    if (!AIProcess_IsPackageDoneOnce(self) && !TESPackage_GetIsCreated(pPackage) && !TESPackage_IsInterruptPackage(pPackage)) {
                        AIProcess_PackageDone(self, apActor, pPackage);
                        AIProcess_SetPackageDoneOnce(self, true);
                    }
                    int eType = pPackage->ePROCEDURE_TYPE;
                    if (eType == 1 || eType == 4 || eType == 5 || eType == 39 || eType == 43) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        return;
                    }
                    if (eType == 33 || eType == 46 || eType == 48 || eType == 49)
                        AIProcess_ProcessCustom(self, apActor, bNewPackage, true, appTimer_fDelta);
                    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_PATROL) {
                        const TESPatrolPackageData* pPatrolData = TESPackage_GetPatrolPackageData(pPackage);
                        bool bRepeatable = pPatrolData && pPatrolData->bRepeatable;
                        const PackageSchedule* pSchedule = &pPackage->packSched;
                        if ((pSchedule && static_cast<float>(pSchedule->PSData.iDuration) > 0.0f) || bRepeatable) {
                            if (bRepeatable)
                                AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        } else {
                            AIProcess_SetCurrentActionComplete(self, true);
                            AIProcess_ClearCurrentDataforProcess(self, apActor);
                            AIProcess_ClearCurrentPackage(self, *apActor);
                            AIProcess_CheckforNewPackage(self, apActor, true);
                        }
                        return;
                    }
                    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_USEITEMAT && pPackage->pPackTarg && TESPackage_GetInitialTargetCount(pPackage) == 0) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -3);
                        return;
                    }
                    if (pPackage->PackData.cPackType == 3 || pPackage->PackData.cPackType == 4) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        return;
                    }
                    if (self->pHigh->bContinuingPackageforPC) {
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        AIProcess_SetCurrentActionComplete(self, false);
                        return;
                    }
                    if (TESPackage_GetOncePerDay(pPackage))
                        Actor_SetRunOnceExtraPackage(apActor, pPackage, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
                    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACTIVATE || pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC) {
                        if (AIProcess_GetCurrentActionComplete(self)) {
                            if (!sptarget) {
                                AIProcess_SetTargetForPackage(self, apActor);
                                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
                                if (!sptarget)
                                    return;
                            }
                            if (!TESObjectREFR_IsFurniture(sptarget) || eSitSleepState != 0)
                                return;
                        }
                        AIProcess_AddToProcedureIndexRunning(self, apActor, -1);
                        return;
                    }
                    if (pPackage->packSched.PSData.iDuration != 0)
                        break;
                    if (!(self->pHigh && self->pHigh->bContinuingPackageforPC)) {
                        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self) && pPackage == AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self)) {
                            AIProcess_ClearRunOncePackage(self, *apActor);
                            pPackage = AIProcess_GetPackageThatIsRunning_2(self);
                        } else if (TESPackage_GetIsCreated(pPackage)) {
                            if (TESPackage_IsInterruptPackage(pPackage)) {
                                AIProcess_ClearCurrentPackage(self, *apActor);
                                AIProcess_LoadPackageFromExtraData(self, apActor);
                                pPackage = AIProcess_GetPackageThatIsRunning_2(self);
                            }
                            Actor_IsPathingComplete(apActor);
                        }
                    }
                    if (pPackage && (TESPackage_GetOncePerDay(pPackage) || IsPackFlagSet(pPackage, 1) || IsPackFlagSet(pPackage, 2)))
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
                    BSSimpleList_TESObjectREFR_RemoveAll(&self->GenericLocationsList, 0, 0);
                    break;
                }
                }
                if (pPackage == AIProcess_GetPackageThatIsRunning_2(self)) {
                    if (AIProcess_ShouldPickPackIdle(self, apActor))
                        AIProcess_PickPackageIdles(self, apActor);
                    if (self->pHigh->bPickNewIdle &&
                        (!self->pHigh || self->pHigh->fTryTalkIdleTimer == -1.0f ||
                         self->pHigh->fTryTalkIdleTimer > 1.0f)) {
                        if (!AIProcess_ActivateLastDoor(self, apActor)) {
                            if (Main_iSceneIsComplex && self->pHigh->fIdleTimer > 0.0f)
                                self->pHigh->fIdleTimer -= appTimer_fDelta;
                            else
                                AIProcess_RandomlyPlaySpecialIdles(self, apActor);
                        }
                    } else if (self->pHigh->bActivateDoor) {
                        AIProcess_ActivateLastDoor(self, apActor);
                    }
                    if (self->pHigh->fActivateDoorFailedTimer > 0.0f) {
                        self->pHigh->fActivateDoorFailedTimer -= appTimer_fDelta;
                        if (self->pHigh->fActivateDoorFailedTimer <= 0.0f)
                            AIProcess_ActivateLastDoor(self, apActor);
                    }
                }
            }
            if (apActor->pCurrentProcess && pPackage && self->pHigh->pRetrieveTarget && pPackage != CommandModeTravelPackageDO_SC_pForm)
                AIProcess_SetCurrentRetrieveTarget(apActor->pCurrentProcess, 0, apActor);
        }
    }
    AIProcess_ComputeLastTimeProcessed(apActor->pCurrentProcess);
    AIProcess_HandleExtraArrow3DUpdate(self, apActor, true);
}
