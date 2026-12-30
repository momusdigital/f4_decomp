// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x140410140  shared/tesforms/world/TESObjectREFR.cpp:14512
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESBoundObject : public TESForm {};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

struct REFR_LOCK
{
    uint8_t pad0[0x8];
    TESBoundObject* key; // +0x08
    uint8_t flags;       // +0x10
};

class ExtraDataList
{
public:
    bool GetOwnedNoCrime() const;
};

class TESObjectCELL
{
public:
    uint8_t pad0[0x40];
    uint8_t m_flags40; // +0x40
    TESForm* GetOwner() const;
    bool GetPublicState();
    bool IsActorCellOwner(class TESObjectREFR* apActor);
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct OBJ_REFR
{
    TESBoundObject* objectReference; // +0x00 (at TESObjectREFR+0xE0)
    uint8_t pad08[0x18];
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v32();
    virtual void v33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v4c();
    virtual void v4d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v70();
    virtual void v71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v8b();
    virtual void v8c();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void va1();
    virtual void va2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vb3();
    virtual void vb4();
    virtual void vb5();
    virtual void vb6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(uint32_t aUnk); // +0x600

    uint8_t pad20[0xc0];
    OBJ_REFR data;              // +0xe0
    ExtraDataList* spExtraList; // +0x100

    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor* apActor, bool ab1, bool ab2) const;
    DoorTeleportData* GetTeleport() const;
    bool GetHasOwner() const;

    // src: PC_PDB_2019 0x140410140
    bool IsCrimeToActivate();
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& arOutType) const;
    bool IsSneaking() const;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
};

class TESObjectDOOR
{
public:
    static bool CanActorIgnoreLock(TESObjectREFR* apRef, Actor* apActor, bool ab1, bool ab2);
};

extern "C" PlayerCharacter* pPlayer_2;

__forceinline TESObjectREFR* AsType41(TESObjectREFR* p)
{
    return (p->formType == 0x41) ? p : 0;
}

// src: PC_PDB_2019 0x140410140
bool TESObjectREFR::IsCrimeToActivate()
{
    bool bRes = false;
    REFR_LOCK* pLock = GetLock();
    Actor* pCommandActor = pPlayer_2->GetActorDoingPlayerCommand();

    if (!spExtraList->GetOwnedNoCrime() && !AsType41(this))
    {
        uint8_t baseType = data.objectReference->formType;
        if (baseType == 0x20)
        {
            PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
            if (IsAnOwner(pPlayer_2, true, false) || (pCommandActor && IsAnOwner(pCommandActor, true, false)))
            {
                DoorTeleportData* pTeleport = GetTeleport();
                if (pTeleport)
                {
                    TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                    bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState() && !pCell->IsActorCellOwner(pPlayer_2) &&
                        (!pLock || !pLock->key || !pPlayer_2->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem));
                }
                else
                {
                    bRes = false;
                }
            }
            else
            {
                if (TESObjectDOOR::CanActorIgnoreLock(this, pPlayer_2, false, false))
                    return false;

                if (pLock && (pLock->flags & 1))
                {
                    if (!pLock->key || !pPlayer_2->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem))
                        bRes = true;
                }
                else
                {
                    DoorTeleportData* pTeleport = GetTeleport();
                    if (pTeleport)
                    {
                        TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                        bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState();
                    }
                }
            }
        }
        else if (baseType == 0x2a)
        {
            bRes = static_cast<TESFurniture*>(data.objectReference)->CanSleepOn() && !IsAnOwner(pPlayer_2, true, false);
        }
        else if (baseType == 0x37)
        {
            bRes = GetHasOwner() && !IsAnOwner(pPlayer_2, true, false);
        }
        else if (baseType == 0x2d && pPlayer_2->IsSneaking() && !IsDead(0) &&
            !IsAnOwner(pPlayer_2, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
        else if (!IsAnOwner(pPlayer_2, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
    }

    return bRes;
}
