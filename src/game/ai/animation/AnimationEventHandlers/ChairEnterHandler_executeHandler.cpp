#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"

class PlayerCharacter;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 3
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (SyncQueueObj)
class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long iRefCount;
    uint32_t uiPad0C;
};

// src: PC_PDB_2019 (RefrInteraction)
class RefrInteraction : public SyncQueueObj
{
public:
    static void BeginInteractionFinalize(TESObjectREFR& arRef);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    ObjectRefHandle hTargetRefr;
    bool bSynced;
};

// src: PC_PDB_2019 (BSTSmartPointer<RefrInteraction>)
template <>
class BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        RefrInteraction* pOld = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->iRefCount, -1) - 1 == 0)
            delete pOld;
    }
    RefrInteraction* operator->() const { return pObject; }

    RefrInteraction* pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            arHandle.iBits = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
    ObjectRefHandle GetOccupiedFurniture() const;
};

int Actor_GetProcessLevel(const Actor* apActor);
BGSKeyword* PowerArmor_GetFurnitureKeyword();

// src: PC_PDB_2019 (keyword interface, slot 1)
class KeywordFormInterface
{
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

namespace PowerArmor
{
ObjectRefHandle GetArmorFurnitureHandle(const Actor& arActor);
void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abQuick);
}

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    void SetAIControlledPackage(bool abControlled);
};

bool TESObjectREFR_GetInteraction(const TESObjectREFR* apRef, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arInteraction);

// Actor's virtual functions through its TESForm base, up to IsDead.  src: vtable of Actor
class ActorFormVirtuals
{
public:
    virtual void Unk000();  // 0x0
    virtual void GetFormComponentType();  // 0x8
    virtual void InitializeDataComponent();  // 0x10
    virtual void ClearDataComponent();  // 0x18
    virtual void InitComponent();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void LoadPartial();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void CreateDuplicateForm();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void RemoveChange();  // 0x70
    virtual void FindInFileFast();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void InitItemImpl();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void GetSavedFormType();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void GetKnown();  // 0xd8
    virtual void GetRandomAnim();  // 0xe0
    virtual void GetPlayable();  // 0xe8
    virtual void IsHeadingMarker();  // 0xf0
    virtual void IsHeadtrackMarker();  // 0xf8
    virtual void GetDangerous();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void QIsLODLandObject();  // 0x118
    virtual void GetOnLocalMap();  // 0x120
    virtual void GetMustUpdate();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void GetIgnoredBySandbox();  // 0x138
    virtual void SetDelete();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void SaveObjectBound();  // 0x150
    virtual void LoadObjectBound();  // 0x158
    virtual void SavePreviewTransform();  // 0x160
    virtual void LoadPreviewTransform();  // 0x168
    virtual void IsBoundObject();  // 0x170
    virtual void IsObject();  // 0x178
    virtual void IsMagicItem();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void GetRefCount();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void CreateGroupData();  // 0x1c0
    virtual void GetFormEditorIDLength();  // 0x1c8
    virtual void GetFormEditorID();  // 0x1d0
    virtual void SetFormEditorID();  // 0x1d8
    virtual void IsParentForm();  // 0x1e0
    virtual void IsParentFormTree();  // 0x1e8
    virtual void IsFormTypeChild();  // 0x1f0
    virtual void LoopingActivate();  // 0x1f8
    virtual void Activate();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void GetObjectTypeName();  // 0x210
    virtual void QAvailableInGame();  // 0x218
    virtual void GetObjectTemplate();  // 0x220
    virtual void GetPreviewTransform();  // 0x228
    virtual void GetSoundTagComponent();  // 0x230
    virtual void GetFilledSlots();  // 0x238
    virtual void GetFilledSlotsImpl();  // 0x240
    virtual void GetDesirability();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void PreModelLoaderQueueing();  // 0x258
    virtual void Unk260();  // 0x260
    virtual void GetEditorLocation();  // 0x268
    virtual void IsTalking();  // 0x270
    virtual void ForceEditorLocation();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void SetDialoguewithPlayer();  // 0x290
    virtual void AddDynamicIdleCRC();  // 0x298
    virtual void GetPreviousDynamicIdleCRCS();  // 0x2a0
    virtual void GetFullLODRef();  // 0x2a8
    virtual void SetFullLODRef();  // 0x2b0
    virtual void GetSequencer();  // 0x2b8
    virtual void QCanUpdateSync();  // 0x2c0
    virtual void GetAllowPromoteToPersistent();  // 0x2c8
    virtual void DoesFloat();  // 0x2d0
    virtual void CheckForCurrentAliasPackage();  // 0x2d8
    virtual void GetCurrentScene();  // 0x2e0
    virtual void SetCurrentScene();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void GetExclusiveBranch();  // 0x2f8
    virtual void SetExclusiveBranch();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void PauseCurrentDialogue();  // 0x318
    virtual void ResumeCurrentDialogue();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void GetActorCause();  // 0x330
    virtual void GetActorWidthOrRefDiameter();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void GetStartingAngle();  // 0x348
    virtual void CopyDword2D8To0And2DCTo4And2E0To8();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void AddWornOutfitImpl();  // 0x370
    virtual void AddWornItem();  // 0x378
    virtual void ApplyBuildData();  // 0x380
    virtual void DoTrap();  // 0x388
    virtual void SetEquipStateLocked();  // 0x390
    virtual void SendContainerChangedEvent();  // 0x398
    virtual void UnequipArmorFromSlot();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Set3DUpdateFlag();  // 0x3b8
    virtual void ClearAll3DUpdateFlags();  // 0x3c0
    virtual void AdjustItemWeight();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void GetMagicTarget();  // 0x3e8
    virtual void IsChild();  // 0x3f0
    virtual void GetTemplateActorBase();  // 0x3f8
    virtual void SetTemplateActorBase();  // 0x400
    virtual void GetFaceNodeSkinned();  // 0x408
    virtual void GetFaceNode();  // 0x410
    virtual void ClampToGround();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void IsReadyForAttach();  // 0x450
    virtual void Get3D();  // 0x458
    virtual void Unk460();  // 0x460
    virtual void GetFullyLoaded3D();  // 0x468
    virtual void Is3rdPersonVisible();  // 0x470
    virtual void PopulateGraphProjectsToLoad();  // 0x478
    virtual void GetTESModel();  // 0x480
    virtual void GetVisualsRace();  // 0x488
    virtual void GetPhysicsTransform();  // 0x490
    virtual void GetBoundMin();  // 0x498
    virtual void GetBoundMax();  // 0x4a0
    virtual void GetBehaviorRootNameOverrides();  // 0x4a8
    virtual void GetBehaviorRootNameReplacement();  // 0x4b0
    virtual void GetBehaviorRootData();  // 0x4b8
    virtual void OnHeadInitialized();  // 0x4c0
    virtual void InitNonNPCAnimation();  // 0x4c8
    virtual void CheckAndFixSkinAndBoneOrder();  // 0x4d0
    virtual void ModifyAnimationUpdateData();  // 0x4d8
    virtual void ShouldSaveAnimationOnUnloading();  // 0x4e0
    virtual void ShouldSaveAnimationOnSaving();  // 0x4e8
    virtual void ShouldPerformRevert();  // 0x4f0
    virtual void UpdateAnimation();  // 0x4f8
    virtual void CollectPickNodes();  // 0x500
    virtual void Unk508();  // 0x508
    virtual void Unk510();  // 0x510
    virtual void GetCurrentBiped();  // 0x518
    virtual void SetBiped();  // 0x520
    virtual void AttachWeapon();  // 0x528
    virtual void RemoveWeapon();  // 0x530
    virtual void CreateInventoryList();  // 0x538
    virtual void DestroyInventoryList();  // 0x540
    virtual void SetRunsInLow();  // 0x548
    virtual void SetObjectReference();  // 0x550
    virtual void MoveHavok();  // 0x558
    virtual void GetLinearVelocity();  // 0x560
    virtual void ApplyMovementDelta();  // 0x568
    virtual void SetActionComplete();  // 0x570
    virtual void SetMovementComplete();  // 0x578
    virtual void Disable();  // 0x580
    virtual void ResetInventory();  // 0x588
    virtual void GetCurrent3D();  // 0x590
    virtual void Unk598();  // 0x598
    virtual void Unk5A0();  // 0x5a0
    virtual void Unk5A8();  // 0x5a8
    virtual void Unk5B0();  // 0x5b0
    virtual void OnAddCellPerformQueueReference();  // 0x5b8
    virtual void DoMoveToHigh();  // 0x5c0
    virtual void TryMoveToMiddleLow();  // 0x5c8
    virtual void TryChangeSkyCellActorsProcessLevel();  // 0x5d0
    virtual void SetDisplayGeometry();  // 0x5d8
    virtual void TryUpdateActorLastSeenTime();  // 0x5e0
    virtual void SaveGameTest();  // 0x5e8
    virtual void GetSaveParentCell();  // 0x5f0
    virtual void SetParentCell();  // 0x5f8
    virtual bool IsDead(bool abNotEssential) const;  // 0x600
};

// Actor's virtual functions through its ActorState base, up to DoSetSitSleepState.  src: vtable of Actor
class ActorStateVirtuals
{
public:
    virtual void Unk000();  // 0x0
    virtual void DoGetNumericID();  // 0x8
    virtual void DoGetPathingLocation();  // 0x10
    virtual void CopyDwordMinus58To0AndMinus54To4AndMinus50To8();  // 0x18
    virtual void DoGetEulerAngles();  // 0x20
    virtual void DoGetMovementSpeed();  // 0x28
    virtual void DoGetAnimationSpeed();  // 0x30
    virtual void DoGetCurrentSpeed();  // 0x38
    virtual void DoGetRotationSpeed();  // 0x40
    virtual void DoGetMovementRotation();  // 0x48
    virtual void DoGetCurrentMaxSpeeds();  // 0x50
    virtual void DoGetMovementRadius();  // 0x58
    virtual void DoGetMovementWidth();  // 0x60
    virtual void DoGetMovementLength();  // 0x68
    virtual void DoGetMovementHeight();  // 0x70
    virtual void DoGetMovementPitch();  // 0x78
    virtual void DoGetLookingHeight();  // 0x80
    virtual void DoGetPathingRadius();  // 0x88
    virtual void DoMakeDefaultMovementParameters();  // 0x90
    virtual void DoGetDefaultMovementParameters();  // 0x98
    virtual void DoGetFlightAngleGain();  // 0xa0
    virtual void DoGetCharacterState();  // 0xa8
    virtual void DoGetUseVelocityObstacles();  // 0xb0
    virtual void DoGetCollisionFilter();  // 0xb8
    virtual void DoCanRotate();  // 0xc0
    virtual void DoUpdatePathingRequest();  // 0xc8
    virtual void DoGetFaceTargetSource();  // 0xd0
    virtual void DoGetFaceTargetAllowRoll();  // 0xd8
    virtual void DoShouldDecelerateToStop();  // 0xe0
    virtual void DoGetMaxAngles();  // 0xe8
    virtual void DoGetLookingLocation();  // 0xf0
    virtual void DoGetSprinting();  // 0xf8
    virtual void DoIsHovering();  // 0x100
    virtual void SetWeaponMagicDrawn();  // 0x108
    virtual void SetWeaponState();  // 0x110
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);  // 0x118
};

// src: RTTI
class IHandlerFunctor_Actor_BSFixedString
{
public:
    virtual ~IHandlerFunctor_Actor_BSFixedString();

protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arParameter) = 0;
};

// src: RTTI
class ChairEnterHandler : public IHandlerFunctor_Actor_BSFixedString
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arParameter);
};

// The chair-enter work of executeHandler: sit state, furniture handle, interaction and power armor.  src: reasoned
static __forceinline bool EnterChair(Actor& arActor)
{
    bool bResult = true;   // src: reasoned
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (pProcess && Actor_GetProcessLevel(&arActor) <= 1)
        pProcess->SetSitSleepState(&arActor, SIT_SLEEP_STATE_WANT_TO_SIT);
    else
        bResult = reinterpret_cast<ActorStateVirtuals*>(static_cast<ActorState*>(&arActor))->DoSetSitSleepState(SIT_SLEEP_STATE_WANT_TO_SIT);

    ObjectRefHandle hoccupiedFurniture = arActor.pCurrentProcess ? ObjectRefHandle(arActor.pCurrentProcess->GetOccupiedFurniture()) : BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spfurptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hoccupiedFurniture, spfurptr);

    BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spint;
    ObjectRefHandle hTarget = BSUntypedPointerHandle_21_5_hNull;   // src: reasoned
    if (TESObjectREFR_GetInteraction(&arActor, spint))
        hTarget = spint->hTargetRefr;
    if (hTarget.iBits == hoccupiedFurniture.iBits)
        RefrInteraction::BeginInteractionFinalize(arActor);

    TESObjectREFR* pFurniture = spfurptr;   // src: reasoned
    if (pFurniture)
    {
        BGSKeyword* pKeyword = PowerArmor_GetFurnitureKeyword();
        if (reinterpret_cast<KeywordFormInterface*>(static_cast<IKeywordFormBase*>(pFurniture))->HasKeyword(pKeyword, 0) &&
            PowerArmor::GetArmorFurnitureHandle(arActor).iBits == BSUntypedPointerHandle_21_5_hNull.iBits)
            PowerArmor::SwitchToPowerArmor(arActor, pFurniture, true);
    }

    if (&arActor == TESObjectREFR_pPlayerRefr)
        pPlayer_2->SetAIControlledPackage(false);
    return bResult;
}

// src: PC_PDB_2019 0x140f6b9f0
bool ChairEnterHandler::executeHandler(Actor& arActor, const BSFixedString& arParameter)
{
    bool bResult = true;   // src: reasoned
    if (arActor.nInteractingState == 1 || arActor.nFlyState)
        bResult = EnterChair(arActor);
    else if (arActor.nInteractingState == 0)
        reinterpret_cast<ActorFormVirtuals*>(&arActor)->IsDead(false);
    return bResult;
}
