// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTSingletonImplicit.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/BipedAnim.h"

// @f4 0x140dba280  game/ai/Actor.cpp:1557
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_ConstructorInitialize {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext {
    uint32_t oldCtx;
    AutoMemContext(uint32_t ctx) : oldCtx(etMemContextS) {
        etMemContextS = ctx;
    }
    ~AutoMemContext() {
        etMemContextS = oldCtx;
    }
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fUpdateDelaySecondsMin_uValue_str;
extern float fUpdateDelaySecondsMax_uValue_str;
extern NiPoint3 NiPoint3_ZERO;

namespace BSRandom {
    float Float(float afMin, float afMax);
}

class ActorValueInfo;
class ActorValue {
public:
    uint8_t pad00[0xa8];
    ActorValueInfo* pSomeAV;
};


class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& arAV);
    uint8_t pad[0x38];
};

class AIProcess {
public:
    AIProcess();
    void StartMountDismountTimer();
    void ClearMountDismountTimer();
    uint8_t pad00[0xdf];
    uint8_t ucProcessLevel;
    uint8_t padE0[0xe8 - 0xe0];
};

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    explicit BSPointerHandle(uint32_t h = 0) { this->handle = h; }
    BSPointerHandle(const BSPointerHandle& o) { this->handle = o.handle; }
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

class Actor;
class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* apActor);
    void AddReference(BSPointerHandle<Actor> aHandle, PROCESS_TYPE aeType);
};

extern BSPointerHandle<Actor> BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* apActor);

struct GlobalFlagObj1 {
    uint8_t pad[0x1010];
    bool bFlag1010;
};
extern GlobalFlagObj1* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct GlobalFlagObj2 {
    uint8_t pad[0x360];
    uint32_t uiFlags360;
    bool IsFlagBit1Set() const { return (uiFlags360 & 2) != 0; }
};
extern GlobalFlagObj2* pSaveLoadGame;

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct AITimeStamp {
    float fTimeStamp;
    AITimeStamp() {}
    explicit AITimeStamp(float f) : fTimeStamp(f) {}
};

class ActorVtable {
public:
    virtual void v0();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v5();
    virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void v50();
    virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl();
    virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode();
    virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139(); virtual void v140();
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel(); virtual void GetVisualsRace();
    virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
    virtual void v161(); virtual void v162(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon();
    virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference();
    virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void v179(); virtual void v180();
    virtual void v181(); virtual void v182(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell();
    virtual void SetParentCell(); virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading(); virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect(); virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick(); virtual void Update(); virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState(); virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime(); virtual void PayFine();
    virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal(); virtual void SetCannibal(); virtual void GetVampireFeed();
    virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage(); virtual void InitiateCannibalPackage(); virtual void GetEyeHeading(); virtual void GetEyeAngles();
    virtual void GetEyeVector(); virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject();
    virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon(); virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup(); virtual void CheckValidTarget(); virtual void InitiateDialogue();
    virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor(); virtual void InitiateFlee(); virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage();
    virtual void UpdateAlpha(); virtual void SetAlpha(); virtual void GetAlpha(); virtual void IsInCombat(); virtual void UpdateCombat();
    virtual void StopCombat(); virtual void GetUsesAttackPercents(); virtual void GetPowerAttackPercent(); virtual void WeaponSwingCallBack(); virtual void SetActorStartingPosition();
    virtual void SetLifeState(); virtual void HasBeenAttacked(); virtual void SetBeenAttacked(); virtual void UseSkill(); virtual void IsAtPoint();
    virtual void IsInFaction(); virtual void HasPerkEntries(); virtual void ForEachPerkEntry(); virtual void ApplyPerksFromBase(); virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown(); virtual void HandleHealthDamage(); virtual void QSpeakingDone();
    virtual void SetSpeakingDone(bool abFlag);
    virtual void CalculateLOSLocation(); virtual void CreateMovementController(); virtual void ShouldPivotToFaceCamera(); virtual void GetSpeakingAnimArchType(); virtual void KillImpl();
    virtual void DoReparentWeapon(); virtual void DrinkPotion(); virtual void CheckCast(); virtual void CheckTempModifiers(); virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount(); virtual void CalculateCachedOwnerIsUndead(); virtual void CalculateCachedOwnerIsNPC(); virtual void SetSneaking(); virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate(); virtual void GetAnimationCanBeInterpolated(); virtual void GetResponseString(); virtual void ModifyMovementData(); virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings(); virtual void ComputeMotionFeedbackSpeedAndDirection(); virtual void UpdateFeedbackGraphSpeedAndDirection(); virtual void UpdateActor3DPosition(); virtual void PrecacheData();
    virtual void WornArmorChanged(); virtual void ProcessTracking();
    virtual void CreateActorMover();
};

class TESForm;
class BGSLocation;
class ActorMover;
class BGSKeyword;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class Perks;
class Actor : public ActorVtable {
public:
    void SetProcessMe(bool abProcessMe, bool abFlag);
    BSPointerHandle<Actor> CreateRefHandle() {
        if ((uiRefCount & 0x3ff) == 0) {
            return BSPointerHandle<Actor>(BSUntypedPointerHandle_21_5_hNull);
        }
        return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(this);
    }
    int GetProcessLevel() const {
        return pCurrentProcess ? static_cast<int>(pCurrentProcess->ucProcessLevel) : -1;
    }
    void SetMountDismount(bool abVal) {
        if (abVal) actorFlags.uiFlags |= 8u;
        else actorFlags.uiFlags &= ~8u;
        if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0) {
            if (abVal) pCurrentProcess->StartMountDismountTimer();
            else pCurrentProcess->ClearMountDismountTimer();
        }
    }

protected:
    void ConstructorInitialize(bool abAddToProcessLists);

public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;                 // 0x010
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;                   // 0x01a
    uint8_t pad1B[0x28 - 0x1b];
    uint32_t uiRefCount;                 // 0x028
    uint8_t pad2C[0x130 - 0x2c];
    struct ActorStateData {
        uint32_t state1;
        uint32_t state2;
        void SetAllowFlying(bool b) { if (b) state2 |= 0x100; else state2 &= ~0x100; }
    } actorState;
    uint8_t pad138[0x2d0 - 0x138];
    struct NiTFlags {
        uint32_t m_uFlags;
        void ClearAll() { m_uFlags = 0; }
        void SetFlags(uint32_t f) { m_uFlags |= f; }
    } m_uFlags;
    float fUpdateTargetTimer;            // 0x2d4
    NiPoint3 EditorLocCoord;             // 0x2d8
    NiPoint3 EditorLocRot;               // 0x2e4
    TESForm* pEditorLocForm;                // 0x2f0
    BGSLocation* pEditorLocation;               // 0x2f8
    AIProcess* pCurrentProcess;          // 0x300
    ActorMover* pActorMover;                   // 0x308
    BGSKeyword* pSpeakingAnimArchType;         // 0x310
    uint8_t pad318[0x320 - 0x318];
    TESPackage* pInitialPackage;               // 0x320
    CombatController* pCombatController;             // 0x328
    TESFaction* pVendorFaction;                // 0x330
    ActorValueStorage AVStorage;         // 0x338
    BGSDialogueBranch* pExclusiveBranch;              // 0x370
    uint32_t eCriticalStage;             // 0x378
    uint32_t hDialogueItemTarget;        // 0x37c
    uint8_t pad380[0x384 - 0x380];
    uint32_t hMyKiller;                  // 0x384
    float fCheckMyDeadBodyTimer;         // 0x388
    float fVoiceTimer;                   // 0x38c
    float fVoiceLengthTotal;             // 0x390
    float fUnderWaterTimer;              // 0x394
    uint8_t pad398[0x39c - 0x398];
    int32_t iActionValue;                // 0x39c
    float fTimeronAction;                // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer; // 0x3a4
    uint32_t iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;               // 0x3ac
    uint8_t pad3B0[0x3c8 - 0x3b0];
    void* pMagicCastersA[4];             // 0x3c8
    void* pSelectedSpell[4];             // 0x3e8
    CastPowerItem* pCastPowerItems;               // 0x408
    TESForm* pSelectedPower;                // 0x410
    TESRace* pRace;                         // 0x418
    Perks* pPerks;                        // 0x420
    uint8_t pad428[0x43c - 0x428];
    struct ActorFlags {
        uint32_t uiFlags;
        uint32_t uiMoreFlags;
        void Clear() { uiFlags = 0; uiMoreFlags = 0; }
        void InitFlags() { uiFlags = (uiFlags & ~3u) | 0x104u; }
        void SetBit3(bool b) { if (b) uiFlags |= 8u; else uiFlags &= ~8u; }
    } actorFlags;
    uint8_t pad444[0x474 - 0x444];
    float fLastUpdate;                   // 0x474
    uint32_t iLastSeenTime;              // 0x478
    float fArmorRating;                  // 0x47c
    float fArmorBaseFactorSum;           // 0x480
    uint32_t nVisFlags : 4;              // 0x484
    bool bRaceSwitchPending : 1;         // 0x488
    int8_t cSoundCallBackSet;            // 0x489
};

// src: PC_PDB_2019 0x140dba280
void Actor::ConstructorInitialize(bool abAddToProcessList) {
    AutoMemContext memCtx(0x65);
    iFormFlags |= 0x200000;
    pActorMover = 0;
    pCurrentProcess = 0;
    pCastPowerItems = 0;
    cFormType = 0x41;
    pRace = 0;
    fEquippedWeight = -1.0f;
    fLastUpdate = -1.0f;
    iLastSeenTime = 0;
    eCriticalStage = 0;
    m_uFlags.ClearAll();
    actorFlags.Clear();
    SetProcessMe(true, false);
    m_uFlags.SetFlags(0x10602180);
    SetSpeakingDone(true);
    m_uFlags.SetFlags(0x20000000);
    actorState.SetAllowFlying(true);
    actorFlags.InitFlags();
    hMyKiller = BSUntypedPointerHandle_21_5_hNull;
    fUpdateTargetTimer = BSRandom::Float(fUpdateDelaySecondsMin_uValue_str, fUpdateDelaySecondsMax_uValue_str);
    nVisFlags = 0;
    pEditorLocation = 0;
    pEditorLocForm = 0;
    EditorLocCoord = NiPoint3_ZERO;
    EditorLocRot = NiPoint3_ZERO;
    fCheckMyDeadBodyTimer = 0.0f;
    CreateActorMover();
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pSomeAV);
    iActionValue = 0;
    fTimeronAction = 0.0f;
    pSpeakingAnimArchType = 0;
    pInitialPackage = 0;
    pCurrentProcess = 0;
    hDialogueItemTarget = 0;
    cSoundCallBackSet = -1;
    fVoiceTimer = -1.0f;
    fVoiceLengthTotal = -1.0f;
    pCombatController = 0;
    AIProcess* pProc = static_cast<AIProcess*>(MemoryManager::Instance().Allocate(sizeof(AIProcess), 0, false));
    pCurrentProcess = pProc ? new (pProc) AIProcess() : 0;
    if (abAddToProcessList) {
        if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bFlag1010 && !pSaveLoadGame->IsFlagBit1Set()) {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(this);
        } else {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddReference(CreateRefHandle(), PROCESS_TYPE_LOW);
        }
    }
    for (int i = 0; i < 4; ++i) {
        pMagicCastersA[i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        pSelectedSpell[i] = 0;
    }
    bRaceSwitchPending = false;
    fCalculateVendorFactionTimer = AITimeStamp(-3.402823466e+38f);
    pSelectedPower = 0;
    pExclusiveBranch = 0;
    pVendorFaction = 0;
    iIntimidateBribeDayStamp = 0x7fffffff;
    fUnderWaterTimer = 0.0f;
    SetMountDismount(false);
    pPerks = 0;
}
}   // namespace ns_Actor_ConstructorInitialize
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140dc74e0  game/ai/Actor.cpp:11525
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_lambda_31ff2ca6_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class ExtraDataList;
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; copied through a temporary, as in the game)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}

    // src: reasoned name (the object the handle stands for, or null)
    NiPointer<T> get() const
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
        return spObject;
    }
};

struct HandleEntry
{
    unsigned int iBits;             // 00
    BSHandleRefObject* pObject;     // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // 0x14000ac90 for TESObjectREFR: kept out of line
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject)
    {
        unsigned int iBits = arHandle.iBits;
        if (iBits) {
            unsigned int iIndex = iBits & 0x1fffff;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != (iBits & 0x3e00000) ||
                (arspObject->m_uiRefCount >> 11) != iIndex)
                arspObject = 0;
        } else {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;                 // 08
    unsigned int iFormFlags;            // 10
    unsigned int iFormID;               // 14
    unsigned short sInGameFormFlags;    // 18
    unsigned char cFormType;            // 1a
};

// src: reasoned layout (the weapon type byte at 2cf: 10 grenade, 11 mine)
class TESObjectWEAP : public TESForm
{
public:
    unsigned char pad020[0x2cf - 0x20];
    unsigned char eWeaponType;          // 2cf
};


// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;               // 08
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItemData;
class EquippedItem
{
public:
    BGSObjectInstance item;             // 00
    const BGSEquipSlot* pEquipSlot;     // 10
    BGSEquipIndex equipIndex;           // 18
    EquippedItemData* spData;                       // 20
};

class NiAVObject : public NiRefObject
{
};


// src: Gamebryo NiTArray layout (vtable, m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                         // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
    unsigned short m_usESize;           // 14
    unsigned short m_usGrowBy;          // 16
};

// src: reasoned layout (world rotation at 70, world translation at a0, the children at 120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    unsigned char pad010[0x70 - 0x10];
    NiMatrix3 kWorldRotate;             // 70
    NiPoint3 kWorldTranslate;           // a0
    unsigned char pad0ac[0x120 - 0xac];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;     // 120
};

class Actor;

class AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor& arActor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
                          BGSEquipIndex aEquipIndex);                                                 // 0x140e70ef0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SetDroppedItemData(TESObjectREFR* apDropper, TESObjectREFR* apDropped);              // 0x140482d70
    void DropAddOn3DReplacement(NiAVObject* apAddOn3D);                                             // 0x140401970

    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();
    virtual void UnresolvedSlot47();
    virtual void UnresolvedSlot48();
    virtual void UnresolvedSlot49();
    virtual void UnresolvedSlot50();
    virtual void UnresolvedSlot51();
    virtual void UnresolvedSlot52();
    virtual void UnresolvedSlot53();
    virtual void UnresolvedSlot54();
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    virtual void UnresolvedSlot58();
    virtual void UnresolvedSlot59();
    virtual void UnresolvedSlot60();
    virtual void UnresolvedSlot61();
    virtual void UnresolvedSlot62();
    virtual void UnresolvedSlot63();
    virtual void UnresolvedSlot64();
    virtual void UnresolvedSlot65();
    virtual void UnresolvedSlot66();
    virtual void UnresolvedSlot67();
    virtual void UnresolvedSlot68();
    virtual void UnresolvedSlot69();
    virtual void UnresolvedSlot70();
    virtual void UnresolvedSlot71();
    virtual void UnresolvedSlot72();
    virtual void UnresolvedSlot73();
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual void UnresolvedSlot140();
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;   // slot 161 (+0x508), reasoned name
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual void UnresolvedSlot192();
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();
    virtual void UnresolvedSlot198();
    virtual void UnresolvedSlot199();
    virtual void UnresolvedSlot200();
    virtual void UnresolvedSlot201();
    virtual void UnresolvedSlot202();
    virtual void UnresolvedSlot203();
    virtual void UnresolvedSlot204();
    virtual void UnresolvedSlot205();
    virtual void UnresolvedSlot206();
    virtual void UnresolvedSlot207();
    virtual void UnresolvedSlot208();
    virtual void UnresolvedSlot209();
    virtual void UnresolvedSlot210();
    virtual void UnresolvedSlot211();
    virtual void UnresolvedSlot212();
    virtual void UnresolvedSlot213();
    virtual void UnresolvedSlot214();
    virtual void UnresolvedSlot215();
    virtual void UnresolvedSlot216();
    virtual void UnresolvedSlot217();
    virtual void UnresolvedSlot218();
    virtual void UnresolvedSlot219();
    virtual void UnresolvedSlot220();
    virtual void UnresolvedSlot221();
    virtual void UnresolvedSlot222();
    virtual void UnresolvedSlot223();
    virtual void UnresolvedSlot224();
    virtual void UnresolvedSlot225();
    virtual void UnresolvedSlot226();
    virtual void UnresolvedSlot227();
    virtual void UnresolvedSlot228();
    virtual void UnresolvedSlot229();
    virtual void UnresolvedSlot230();
    virtual void UnresolvedSlot231();
    virtual void UnresolvedSlot232();
    virtual void UnresolvedSlot233();
    virtual void UnresolvedSlot234();
    virtual BSPointerHandle<TESObjectREFR> DropObject(const BGSObjectInstance& arObject, ExtraDataList* apExtra, int aiCount,
                                                      const NiPoint3* apLocation, const NiPoint3* apRotation);   // slot 235 (+0x758), reasoned name

    unsigned char pad030[0xd0 - 0x30];
    NiPoint3 kLocation;                 // d0
    unsigned char pad0dc[0xe0 - 0xdc];
};

// src: RTTI (Actor; its process at 300)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                                         // 0x140e00b50

    unsigned char pad0e0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;         // 300
};

extern const NiPoint3 NiPoint3_ZERO;    // NiPoint3::ZERO

// src: the closure of the lambda in Actor.cpp that drops each equipped weapon (captures the actor and a dropped flag)
struct lambda_31ff2ca609117dfbcd029adba8696161
{
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor* pThis;
    bool& rbDropped;
};

// src: PC_PDB_2019 0x140dc74e0
BSContainer::ForEachResult lambda_31ff2ca609117dfbcd029adba8696161::operator()(const EquippedItem& arEquippedItem) const
{
    if (arEquippedItem.item.pObject->cFormType == 0x2b) {
        const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(arEquippedItem.item.pObject);
        if ((pWeapon->eWeaponType != 10 && pWeapon->eWeaponType != 11) || pThis->IsStartingAttack(arEquippedItem.equipIndex)) {
            // Q14: the index is read into a local before the biped call (the game loads it there; written in the
            // argument list it is read after the call)
            const BGSEquipIndex equipIndex = arEquippedItem.equipIndex;
            NiNode* pBone = pThis->pCurrentProcess->GetWeaponBone(*pThis, pThis->GetBiped(false), equipIndex);
            NiPoint3 point(pBone ? pBone->kWorldTranslate : pThis->kLocation);
            NiPoint3 rotate(NiPoint3_ZERO);
            NiPointer<NiAVObject> spAddOn3D;
            if (pBone) {
                pBone->kWorldRotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
                if (pBone->GetArrayCount() > 0)
                    spAddOn3D = pBone->GetAt(0);
            }
            NiPointer<TESObjectREFR> spdropref = pThis->DropObject(arEquippedItem.item, 0, 1, &point, &rotate).get();
            if (spdropref) {
                TESObjectREFR::SetDroppedItemData(pThis, spdropref);
                spdropref->DropAddOn3DReplacement(spAddOn3D);
                rbDropped = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_lambda_31ff2ca6_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
