// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "types/BGSKeyword.h"
#include "types/BGSKeywordForm.h"
#include "types/LOADED_REF_DATA.h"

// @f4 0x1403fd7c0  shared/tesforms/world/TESObjectREFR.cpp:17352
namespace ns_TESObjectREFR_InitInventoryIfRequired {
class TESNPC;
class TBO_InstanceData;
class BGSInventoryList;
class TESBoundObject;
class TESContainer;

enum ENUM_FORM_ID {
    kFORM_ID_MISC = 0x1d
};

template <class T> class BSScrapArray;


class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:

    TESFileArray* pSourceFiles;   // +0x08
    uint32_t iFormFlags;  // +0x10
    uint32_t iFormID;     // +0x14
    uint16_t sInGameFormFlags; // +0x18
    uint8_t cFormType;    // +0x1a
};

struct ContainerObject {
    int32_t iCount;           // +0x00
    TESBoundObject* pObj;     // +0x08
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectA; // +0x08
    uint32_t uiNumContainerObjects;      // +0x10
};

// TESForm::GetFormComponent (not in the shared symbol map yet)
BaseFormComponent* TESForm_GetFormComponent_2(const TESForm* apForm, uint32_t auiComponentType);

class TESBoundObject : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    void* pTemplateData;      // +0x1f8 (weapon/armor object template)
};

struct TBO_InstanceData_Keywords {
    void* vtbl;               // +0x00
    void* pad08;              // +0x08
    uint32_t uiNumKeywords;   // +0x10
};

class TBO_InstanceData {
public:
    void* vtbl;                         // +0x00
    void* pad08;                        // +0x08
    TBO_InstanceData_Keywords* pKeywordData; // +0x10
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    class TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abAllowSelf) const;
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};
struct BSTSmartPointerIntrusiveRefCount;

enum CELL_STATE {
    CS_NOT_LOADED = 0
};

class TESObjectCELL {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    CELL_STATE GetCellState() const { return (CELL_STATE)cCellState; }

    uint8_t cCellState;   // +0x44
};

__declspec(align(16)) struct NiPoint3A { float x, y, z, w; };

struct OBJ_REFR {
    NiPoint3A Angle;               // +0x00
    NiPoint3A Location;            // +0x10
    TESBoundObject* pObjectReference; // +0x20
};

class TESObjectREFR : public TESForm {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual void Unk_8C();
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
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void ResetInventory(TESContainer* apContainer); // slot 0xa7

    bool InitInventoryIfRequired(bool abIgnoreContainerExtraData);
    void RemoveAllOutfitItems();
    void InitLeveledItems();
    void InitFromContainerExtra();
    void InitScripts();
    uint32_t GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abIncludeEquipped, BSScrapArray<TESForm*>* apList) const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;    // +0xb8
    OBJ_REFR data;                 // +0xc0
    LOADED_REF_DATA* pLoadedData;  // +0xf0
    BGSInventoryList* pInventoryList; // +0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // +0x100
    uint16_t usRefScale;  // +0x108
    uint8_t eModelState;  // +0x10a
    bool bPredestroyed;   // +0x10b
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;

    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    bool GetBoolBit12() const { return (uiBoolBits >> 12) & 1; }

    uint32_t uiBoolBits;  // +0x440
};

class TESFurniture;
class TESNPC {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pContainerObjectsA;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t pSpellData;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t AIPackList_listPackages_m_item;
    uint64_t AIPackList_listPackages_m_pkNext;
    uint64_t unk120;
    uint64_t strFullName_StringData_pData;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pData;
    uint64_t unk148;
    uint64_t pFormSkin;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pKeywordsA;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk188;
    uint64_t pPerksA;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t pProperties;
    uint64_t unk1b0;
    uint64_t pFormRace;
    uint64_t unk1c0;
    uint64_t pSpectatorOverRidePackList;
    uint64_t pObserveCorpseOverRidePackList;
    uint64_t pGuardWarnOverRidePackList;
    uint64_t pEnterCombatOverRidePackList;
    uint64_t pFollowerCommandPackList;
    uint64_t pElevatorOverRidePackList;
    uint64_t unk1f8;
    uint64_t pForcedType;
    uint64_t unk208;
    uint64_t pTerminal;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t AttachParents_pArray;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pCl;
    uint64_t pHeadRelatedData;
    uint64_t pGiftFilter;
    uint64_t pCombatStyle;
    uint64_t unk260;
    uint64_t pOriginalRace;
    uint64_t pFaceNPC;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t pCreatureSounds;
    uint64_t ShortName_StringData_pData;
    uint64_t pFarSkin;
    TESFurniture* pPowerArmorFurniture; // +0x2a8
};

// PowerArmor::GetFrameKeyword and PowerArmor::GetBatteryKeyword (not in the shared symbol map yet)
BGSKeyword* PowerArmor_GetFrameKeyword();
BGSKeyword* PowerArmor_GetLinkedFurnitureKeyword();

namespace PowerArmor {
    void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abAnimate);
}

// src: PC_PDB_2019 0x1403fd7c0
bool TESObjectREFR::InitInventoryIfRequired(bool abIgnoreContainerExtraData)
{
    bool bInit = false;
    TESContainer* pContainer = 0;
    if (data.pObjectReference)
        pContainer = (TESContainer*)TESForm_GetFormComponent_2(data.pObjectReference, 0x544e4343);
    Actor* pActor = cFormType == 0x41 ? (Actor*)this : 0;
    if (pContainer) {
        ContainerObject** pEntries = pContainer->pContainerObjectA;
        uint32_t uiCount = pContainer->uiNumContainerObjects;
        // A qualifying entry ends the scan by moving the index past the end.
        for (uint32_t i = 0; i < uiCount; ++i) {
            ContainerObject* pEntry = pEntries[i];
            if (pEntry && pEntry->pObj) {
                BGSKeywordForm* pKeywords;
                if (pEntry->pObj->cFormType == 0x38) {
                    bInit = true;
                    i = uiCount;
                } else if ((pKeywords = (BGSKeywordForm*)TESForm_GetFormComponent_2(pEntry->pObj, 0x544a424f)) != 0 && pKeywords->uiNumKeywords) {
                    bInit = true;
                    i = uiCount;
                } else if (!bInit && pEntry->pObj->cFormType == 0x2b) {
                    bInit = pEntry->pObj->pTemplateData != 0;
                }
            }
        }

        if (pActor) {
            if (!pActor->GetBoolBit12()) {
                RemoveAllOutfitItems();
                bool bAttached = false;
                if (pParentCell) {
                    switch (pParentCell->GetCellState()) {
                    case 2: case 3: case 4: case 7: case 8:
                        bAttached = true;
                        break;
                    }
                }
                if (bAttached) {
                    bInit = true;
                } else if (!bInit) {
                    TBO_InstanceData* pInstance = spExtraList->GetInstanceData();
                    if (pInstance)
                        bInit = pInstance->pKeywordData && pInstance->pKeywordData->uiNumKeywords;
                }
            }
        }

        if (bInit) {
            if (!pInventoryList && data.pObjectReference) {
                TESContainer* pBaseContainer = (TESContainer*)TESForm_GetFormComponent_2(data.pObjectReference, 0x544e4343);
                if (pBaseContainer)
                    ResetInventory(pBaseContainer);
            }
            InitLeveledItems();
            if (!abIgnoreContainerExtraData)
                InitFromContainerExtra();
            InitScripts();
        }

        if (pActor && pActor->GetNPC() && pActor->GetNPC()->pPowerArmorFurniture) {
            if (!GetKeywordItemCount(PowerArmor_GetFrameKeyword(), kFORM_ID_MISC, true, 0) &&
                !spExtraList->GetLinkedRef(PowerArmor_GetLinkedFurnitureKeyword(), true))
                PowerArmor::SwitchToPowerArmor(*pActor, 0, false);
        }
    }
    return bInit;
}
}   // namespace ns_TESObjectREFR_InitInventoryIfRequired
