#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "Setting.h"
#include "types/TESFaction.h"
#include "types/TESActorBaseData.h"
#include "types/REFR_LOCK.h"

class TESNPC;
class TESKey;

// src: PC_PDB_2019 for the component; reasoned names for the bounds of a bound object.
class TESBoundObject : public TESForm {
public:
    struct BoundPoint {
        short x;
        short y;
        short z;
    };

    BoundPoint boundMin;
    BoundPoint boundMax;
    BaseFormComponent objectTemplate;
    BSTArray<void*, BSTArrayHeapAllocator> objectTemplateItems;
    BaseFormComponent previewTransform;
    TESForm* pPreviewTransform;
    BGSSoundTagComponent* pSoundTagComponent;
};


// src: reasoned layout for the actor base's form and faction data.
class TESActorBase : public TESBoundObject, public TESActorBaseData {};

// src: PC_PDB_2019 for the class; its record is not read here.
class TESNPC : public TESActorBase {};

// src: reasoned name for the global's numeric value and editor identifier.
class TESGlobal : public TESForm {
public:
    char* pEditorID;
    unsigned short sEditorIDLength;
    unsigned short sEditorIDCapacity;
    char cValueType;
    float fValue;
};


// src: PC_PDB_2019 for the door lock layout.
class DoorLock {
public:
    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;

    bool IsAnOwner(Actor* apActor, bool abUseFaction) const;
};

// src: PC_PDB_2019 for the class and GetOwnerFactionFriendshipValue.
class PlayerCharacter : public Actor {};

// src: PC_PDB_2019 for the relationship between two actor bases.
class BGSRelationship {
public:
    static int GetRelationshipFavorPointsValue(const TESNPC* apNPC1, const TESNPC* apNPC2);
};

// The vtable of a reference as far as this function calls it: slot 127 returns the bound object the reference stands
// in for, null for a plain reference or an actor (the base object is used then). The shared headers do not list the
// virtuals of TESObjectREFR yet, so the slots before it are unnamed.
class TESObjectREFRVirtuals {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual TESBoundObject* GetLeveledBaseObject();   // slot 127 (+0x3f8)
};

// src: PC_PDB_2019 0x140da4320
TESNPC* Actor_GetNPC(const Actor* apActor);   // Actor::GetNPC
// src: PC_PDB_2019 0x14040bc80
TESBoundObject* TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR* apRef);   // TESObjectREFR::GetOriginalObjectReference

// src: PC_PDB_2019 0x140eb7540
int PlayerCharacter_GetOwnerFactionFriendshipValue(PlayerCharacter* apPlayer, TESFaction* apFaction);   // PlayerCharacter::GetOwnerFactionFriendshipValue
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> iCrimeGoldTrespass;

// src: PC_PDB_2019 0x1459d6fd0
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // TESObjectREFR::pPlayerRefr

// src: modding community form types (faction 0x0E, NPC 0x2D).
enum { kFactionFormType = 0x0E, kNPCFormType = 0x2D };

// src: PC_PDB_2019 0x14030a800
bool DoorLock::IsAnOwner(Actor* apActor, bool abUseFaction) const
{
    if (pOwnershipForm && apActor)
    {
        bool bIsOwner = true;
        // Q14: a meaning-preserving def of the flag through a merge node: it keeps the flag a value the compiler reads
        // back (dil) at every return instead of folding it to a constant true.
        bIsOwner = pDoorCell != nullptr ? true : bIsOwner;
        TESBoundObject* pBaseObject = reinterpret_cast<TESObjectREFRVirtuals*>(apActor)->GetLeveledBaseObject();
        if (!pBaseObject)
        {
            pBaseObject = apActor->data.pObjectReference;
        }
        TESActorBase* pActorBase = nullptr;
        if (pBaseObject->cFormType == kNPCFormType)
        {
            pActorBase = dynamic_cast<TESActorBase*>(pBaseObject);
        }
        if (pOwnershipForm == TESObjectREFR_GetOriginalObjectReference(apActor))
        {
            return bIsOwner;
        }
        TESFaction* pFaction = nullptr;
        if (pOwnershipForm && pOwnershipForm->cFormType == kFactionFormType)
        {
            pFaction = reinterpret_cast<TESFaction*>(pOwnershipForm);
        }
        if (!pFaction || !abUseFaction)
        {
            if (apActor == TESObjectREFR_pPlayerRefr)
            {
                int iTrespassGold = iCrimeGoldTrespass.uValue.i;
                int iFavor = BGSRelationship::GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer), static_cast<const TESNPC*>(pBaseObject));
                if (iTrespassGold > iFavor)
                {
                    bIsOwner = true;
                }
            }
            else if (!pOwnershipGlobal || pOwnershipGlobal->fValue == 0.0f)
            {
                bIsOwner = false;
            }
        }
        if (pFaction && pActorBase)
        {
            if (pActorBase->GetFactionRank(pFaction, apActor == TESObjectREFR_pPlayerRefr) < iOwnershipRank)
            {
                bIsOwner = false;
                if (apActor == TESObjectREFR_pPlayerRefr)
                {
                    int iTrespassGold = iCrimeGoldTrespass.uValue.i;
                    if (iTrespassGold <= PlayerCharacter_GetOwnerFactionFriendshipValue(pPlayer, pFaction))
                    {
                        bIsOwner = true;
                    }
                    return bIsOwner;
                }
            }
            else
            {
                return bIsOwner;
            }
        }
        return bIsOwner;
    }
    return false;
}
