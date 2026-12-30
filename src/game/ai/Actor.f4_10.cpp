// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/MiddleLowProcessData.h"
#include "types/HighProcessData.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// @f4 0x140d81990  game/ai/Actor.cpp:12922
class TESCustomPackageData;

enum PTYPE { PTYPE_KEEP_AN_EYE_ON = 0x12 };

class TESPackage {
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    TESCustomPackageData* GetCustomPackageData() const;

    void* vtbl;                 // +0x00
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iPackFlags;        // +0x20
    uint32_t unk24;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t packConditions_pHead;
    uint64_t pCombatStyle;             // +0x68
    uint64_t pOwnerQuest;             // +0x70
    uint64_t OnBegin_pIdle;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t OnEnd_pIdle;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t OnChange_pIdle;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t ePROCEDURE_TYPE;             // +0xc0
};

void TESPackage_SetOwnerQuest(TESPackage* apPackage, uint64_t aValue);

class TESCustomPackageData {
public:
    void BuildKeepAnEyeOnProcedureTree();
    void InitKeepAnEyeOnPackageData(class Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);
};

struct ActorPackage {
    BSSpinLock PackageLock;     // +0x00
    TESPackage* pPackage;       // +0x08
};

class Actor;
class TESObjectREFR;

class MiddleHighProcessData;
class AIProcess {
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);

    MiddleLowProcessData* pMiddleLow;           // +0x00
    MiddleHighProcessData* pMiddleHigh;          // +0x08
    HighProcessData* pHigh;                // +0x10
    ActorPackage CurrentPackage; // +0x18
};

class TESObjectREFR {
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v005();
    virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v032(); virtual void v033(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v04c(); virtual void v04d();
    virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v070(); virtual void v071();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach(); virtual void v08b(); virtual void v08c(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void v0a1();
    virtual void v0a2(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta();
    virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void v0b3();
    virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper();
    virtual void v0c6(); virtual void v0c7(); virtual void v0c8(); virtual void v0c9(); virtual void v0ca(); virtual void v0cb();
    virtual void v0cc(); virtual void v0cd(); virtual void v0ce(); virtual void v0cf(); virtual void v0d0(); virtual void v0d1();
    virtual void v0d2(); virtual void v0d3(); virtual void v0d4(); virtual void v0d5(); virtual void v0d6(); virtual void v0d7();
    virtual void v0d8(); virtual void v0d9(); virtual void v0da(); virtual void v0db(); virtual void v0dc(); virtual void v0dd();
    virtual void v0de(); virtual void v0df(); virtual void v0e0(); virtual void v0e1(); virtual void v0e2(); virtual void v0e3();
    virtual void v0e4(); virtual void v0e5(); virtual void v0e6(); virtual void v0e7(); virtual void v0e8(); virtual void v0e9();
    virtual void v0ea(); virtual void v0eb(); virtual void v0ec(); virtual void v0ed(); virtual void v0ee(); virtual void v0ef();
    virtual void v0f0(); virtual void v0f1(); virtual void v0f2(); virtual void v0f3(); virtual void v0f4(); virtual void v0f5();
    virtual void v0f6(); virtual void v0f7(); virtual void v0f8(); virtual void v0f9();
};

class Actor : public TESObjectREFR {
public:
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);

    void InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);

    uint8_t unk08[0x2f8];
    AIProcess* pCurrentProcess; // +0x300
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) { uiPrevious = etMemContextS; etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140d81990
void Actor::InitiateKeepAnEyeOnPackage(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                       const IPackageDataAIWorldLocationHandle* apUntilWithinLoc)
{
    MemoryContextScope Context(0x6d);

    AIProcess* pProcess = pCurrentProcess;
    TESPackage* pCurrent = pProcess ? pProcess->CurrentPackage.pPackage : 0;

    TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_KEEP_AN_EYE_ON);
    pPackage->SetPackType(PTYPE_KEEP_AN_EYE_ON);
    pPackage->iPackFlags |= 6;
    if (pCurrent) {
        pPackage->pCombatStyle = pCurrent->pCombatStyle;
        if ((uint8_t)(pCurrent->iPackFlags >> 23) & 1)
            pPackage->iPackFlags |= 0x800000;
        else
            pPackage->iPackFlags &= ~0x800000u;
        TESPackage_SetOwnerQuest(pPackage, pCurrent->pOwnerQuest);
    }
    pPackage->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_KEEP_AN_EYE_ON;
    pPackage->GetCustomPackageData()->BuildKeepAnEyeOnProcedureTree();
    pPackage->GetCustomPackageData()->InitKeepAnEyeOnPackageData(apActorToPursue, apWhileWithinLoc, apUntilWithinLoc);
    PutCreatedPackage(pPackage, true, true, false);
    if (pProcess)
        pProcess->SetActionHeadTrackTarget(this, apActorToPursue);

}
