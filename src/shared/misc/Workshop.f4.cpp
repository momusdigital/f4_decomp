// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "NiExtraData.h"
#include "shared/Visitor.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSTSingletonImplicit.h"
#include "NiAVObject.h"
#include "OBJ_REFR.h"
#include "NiPoint3A.h"
#include "shared/HandleRefObject.h"
#include "NiPointer.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BaseFormComponent.h"
#include "BSTArray_inst.h"
#include "shared/BSTArrayIterator.h"
#include "hknpCollisionTypes.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BGSKeyword.h"
#include "types/BGSConstructibleObject.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/bhkPhysicsSystem.h"
#include "types/Projectile.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "types/TaskQueueInterface.h"
#include "types/TBO_InstanceData.h"
#include "types/TESConditionItem.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"
#include "havok_base.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLocation.h"
#include "types/BGSLocationRefType.h"
#include "types/GridCell.h"
#include "types/BGSListForm.h"
#include "types/INSTANCE_FILTER.h"
#include "enums/BSContainer.h"
#include "enums/ITEM_REMOVE_REASON.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1401ee170  shared/misc/Workshop.cpp:15401
namespace ns_Workshop_ScrapAll {
class TESObjectCELL;
class TESWorldSpace;
class PlayerCharacter;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        const unsigned long remaining = static_cast<unsigned long>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Vf008(); virtual void Vf010(); virtual void Vf018();
    virtual void Vf020(); virtual void Vf028(); virtual void Vf030(); virtual void Vf038();
    virtual void Vf040(); virtual void Vf048(); virtual void Vf050(); virtual void Vf058();
    virtual void Vf060(); virtual void Vf068(); virtual void Vf070(); virtual void Vf078();
    virtual void Vf080(); virtual void Vf088(); virtual void Vf090(); virtual void Vf098();
    virtual void Vf0a0(); virtual void Vf0a8(); virtual void Vf0b0(); virtual void Vf0b8();
    virtual void Vf0c0(); virtual void Vf0c8(); virtual void Vf0d0(); virtual void Vf0d8();
    virtual void Vf0e0(); virtual void Vf0e8(); virtual void Vf0f0(); virtual void Vf0f8();
    virtual void Vf100(); virtual void Vf108(); virtual void Vf110(); virtual void Vf118();
    virtual void Vf120(); virtual void Vf128(); virtual void Vf130(); virtual void Vf138();
    virtual void Vf140(); virtual void Vf148(); virtual void Vf150(); virtual void Vf158();
    virtual void Vf160(); virtual void Vf168(); virtual void Vf170(); virtual void Vf178();
    virtual void Vf180(); virtual void Vf188(); virtual void Vf190(); virtual void Vf198();
    virtual void Vf1a0(); virtual void Vf1a8(); virtual void Vf1b0(); virtual void Vf1b8();
    virtual void Vf1c0(); virtual void Vf1c8(); virtual void Vf1d0(); virtual void Vf1d8();
    virtual void Vf1e0(); virtual void Vf1e8(); virtual void Vf1f0(); virtual void Vf1f8();
    virtual void Vf200(); virtual void Vf208(); virtual void Vf210(); virtual void Vf218();
    virtual void Vf220(); virtual void Vf228(); virtual void Vf230(); virtual void Vf238();
    virtual void Vf240(); virtual void Vf248(); virtual void Vf250(); virtual void Vf258();
    virtual void Vf260(); virtual void Vf268(); virtual void Vf270(); virtual void Vf278();
    virtual void Vf280(); virtual void Vf288(); virtual void Vf290(); virtual void Vf298();
    virtual void Vf2a0(); virtual void Vf2a8(); virtual void Vf2b0(); virtual void Vf2b8();
    virtual void Vf2c0(); virtual void Vf2c8(); virtual void Vf2d0(); virtual void Vf2d8();
    virtual void Vf2e0(); virtual void Vf2e8(); virtual void Vf2f0(); virtual void Vf2f8();
    virtual void Vf300(); virtual void Vf308(); virtual void Vf310(); virtual void Vf318();
    virtual void Vf320(); virtual void Vf328(); virtual void Vf330(); virtual void Vf338();
    virtual void Vf340(); virtual void Vf348(); virtual void Vf350(); virtual void Vf358();
    virtual void Vf360(); virtual void Vf368(); virtual void Vf370(); virtual void Vf378();
    virtual void Vf380(); virtual void Vf388(); virtual void Vf390(); virtual void Vf398();
    virtual void Vf3a0(); virtual void Vf3a8(); virtual void Vf3b0(); virtual void Vf3b8();
    virtual void Vf3c0(); virtual void Vf3c8(); virtual void Vf3d0(); virtual void Vf3d8();
    virtual void Vf3e0(); virtual void Vf3e8(); virtual void Vf3f0(); virtual void Vf3f8();
    virtual void Vf400(); virtual void Vf408(); virtual void Vf410(); virtual void Vf418();
    virtual void Vf420(); virtual void Vf428(); virtual void Vf430(); virtual void Vf438();
    virtual void Vf440(); virtual void Vf448(); virtual void Vf450(); virtual void Vf458();
    virtual void Vf460(); virtual void Vf468(); virtual void Vf470(); virtual void Vf478();
    virtual void Vf480(); virtual void Vf488(); virtual void Vf490(); virtual void Vf498();
    virtual void Vf4a0(); virtual void Vf4a8(); virtual void Vf4b0(); virtual void Vf4b8();
    virtual void Vf4c0(); virtual void Vf4c8(); virtual void Vf4d0(); virtual void Vf4d8();
    virtual void Vf4e0(); virtual void Vf4e8(); virtual void Vf4f0(); virtual void Vf4f8();
    virtual void Vf500(); virtual void Vf508(); virtual void Vf510(); virtual void Vf518();
    virtual void Vf520(); virtual void Vf528(); virtual void Vf530(); virtual void Vf538();
    virtual void Vf540(); virtual void Vf548(); virtual void Vf550(); virtual void Vf558();
    virtual void Vf560(); virtual void Vf568(); virtual void Vf570(); virtual void Vf578();
    virtual void Vf580(); virtual void Vf588(); virtual void Vf590(); virtual void Vf598();
    virtual void Vf5a0(); virtual void Vf5a8(); virtual void Vf5b0(); virtual void Vf5b8();
    virtual void Vf5c0(); virtual void Vf5c8(); virtual void Vf5d0(); virtual void Vf5d8();
    virtual void Vf5e0(); virtual void Vf5e8(); virtual void Vf5f0(); virtual void Vf5f8();
    virtual void Vf600(); virtual void Vf608(); virtual void Vf610(); virtual void Vf618();
    virtual void Vf620(); virtual void Vf628(); virtual void Vf630(); virtual void Vf638();
    virtual void Vf640(); virtual void Vf648(); virtual void Vf650(); virtual void Vf658();
    virtual void Vf660(); virtual void Vf668(); virtual void Vf670(); virtual void Vf678();
    virtual void Vf680(); virtual void Vf688(); virtual void Vf690(); virtual void Vf698();
    virtual void Vf6a0(); virtual void Vf6a8(); virtual void Vf6b0(); virtual void Vf6b8();
    virtual void Vf6c0(); virtual void Vf6c8(); virtual void Vf6d0(); virtual void Vf6d8();
    virtual void Vf6e0(); virtual void Vf6e8(); virtual void Vf6f0(); virtual void Vf6f8();
    virtual void Vf700(); virtual void Vf708(); virtual void Vf710(); virtual void Vf718();
    virtual void Vf720(); virtual void Vf728(); virtual void Vf730();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCamOffset) const;

    bool IsActivationBlocked() const;
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESWorldSpace* GetWorldspace();

    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x8];
    float fAngleZ;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    static bool IsGodMode();
};

class TESObjectCELL
{
public:
    template <class F> int ForEachReference(F& arFunctor) const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiDimension;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

namespace Workshop
{
    struct ScrapContext
    {
        NiPoint3 kOrigin;
        NiPoint3 kDirection;
        float fAngle;
        TESObjectCELL* pCell;
        TESWorldSpace* pWorldSpace;
    };

    struct ScrapFunctor
    {
        NiPointer<TESObjectREFR>* pspworkshop;
        ScrapContext* pcontext;
        unsigned int* parScrapped;
        unsigned int* parStored;
    };

    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void ScrapAll(unsigned int& arScrapped, unsigned int& arStored);
}

extern bool Workshop_bEnabled;
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern PlayerCharacter* pPlayer_2;
extern TES* tes_2;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiPoint3_UNIT_Y;
extern float NiPoint3_UNIT_Y_y;
extern float NiPoint3_UNIT_Y_z;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arResult);
int TESObjectCELL_ForEachReference_lambda_0d86108d(TESObjectCELL* apCell, Workshop::ScrapFunctor& arFunctor);

void Workshop::ScrapAll(unsigned int& arScrapped, unsigned int& arStored)
{
    arScrapped = 0;
    arStored = 0;
    bool bworkshopMode = Workshop_bEnabled;
    if (!bworkshopMode)
    {
        TESObjectREFR* pworkshop = FindNearestValidWorkshop(*pPlayer_2);
        if (pworkshop)
        {
            if (!Workshop_bEnabled && pworkshop->IsActivationBlocked())
                PlayerCharacter::IsGodMode();
            Workshop_hCurrentWorkshop = pworkshop->GetHandle();
        }
    }
    PlayerCharacter* pplayer = pPlayer_2;
    ScrapContext context;
    context.kOrigin.x = NiPoint3_ZERO;
    context.kOrigin.y = NiPoint3_ZERO_y;
    context.kOrigin.z = NiPoint3_ZERO_z;
    context.kDirection.x = NiPoint3_UNIT_Y;
    context.kDirection.y = NiPoint3_UNIT_Y_y;
    context.kDirection.z = NiPoint3_UNIT_Y_z;
    context.fAngle = pplayer->fAngleZ;
    context.pCell = pplayer->pParentCell;
    context.pWorldSpace = pplayer->GetWorldspace();
    pplayer->GetEyeVector(context.kOrigin, context.kDirection, false);
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    TES* ptes = tes_2;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    ScrapFunctor functor;
    functor.parScrapped = &arScrapped;
    functor.pspworkshop = &spworkshop;
    functor.parStored = &arStored;
    functor.pcontext = &context;
    if (pinterior)
    {
        TESObjectCELL_ForEachReference_lambda_0d86108d(pinterior, functor);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        int iresult = 1;
        for (uint32_t x = 0; x < pgrid->uiDimension && iresult == 1; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiDimension && iresult == 1; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    iresult = TESObjectCELL_ForEachReference_lambda_0d86108d(pcell, functor);
            }
        }
        if (iresult == 1)
        {
            TESObjectCELL* psky = ptes->GetSkyCell();
            if (psky && psky->cCellState == 8)
                TESObjectCELL_ForEachReference_lambda_0d86108d(psky, functor);
        }
    }
    if (!bworkshopMode)
        Workshop_hCurrentWorkshop = BSPointerHandle<TESObjectREFR>();
}
}   // namespace ns_Workshop_ScrapAll

// @f4 0x1401ee3e0  shared/misc/Workshop.cpp:15350
namespace ns_Workshop_GetLoadedCounts {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence


// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;




extern const NiPoint3 NiPoint3_ZERO;  // a zero point
extern const NiPoint3 NiPoint3_UNIT_Y;  // a zero angle

class TESWorldSpace;

// The position the player's query is built from.  Reasoned layout.
struct PositionQuery {
    PositionQuery(const NiPoint3& arPos, const NiPoint3& arAngle) : kPos(arPos), kAngle(arAngle) {}

    NiPoint3 kPos;           // 00
    NiPoint3 kAngle;         // 0C
    float fRadius;           // 18
    TESObjectCELL* pCell;    // 20
    TESWorldSpace* pWorld;   // 28
};

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual slot.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual005();
    virtual void Virtual006();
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
    virtual void Virtual050();
    virtual void Virtual051();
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
    virtual void Virtual076();
    virtual void Virtual077();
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
    virtual void Virtual112();
    virtual void Virtual113();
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
    virtual void Virtual139();
    virtual void Virtual140();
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
    virtual void Virtual161();
    virtual void Virtual162();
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
    virtual void Virtual179();
    virtual void Virtual180();
    virtual void Virtual181();
    virtual void Virtual182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void QueryPosition(struct PositionQuery& arQuery, NiPoint3* apAngle, void* apUnused);

    void IncRefCount() { kHandleRef.IncRefCount(); }
    void DecRefCount() { kHandleRef.DecRefCount(); }

    ObjectRefHandle GetHandle();
    bool IsActivationBlocked() const;
    TESWorldSpace* GetWorldspace();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;  // 20
    uint8_t unk30[0xB8 - 0x30];
    TESObjectCELL* pParentCell;    // B8
    uint8_t unkC0[0xC8 - 0xC0];
    float fRadius;                 // C8
};

// src: PC_PDB_2019 (class and member names)
class PlayerCharacter : public TESObjectREFR {
public:
    static bool IsGodMode();
};

extern PlayerCharacter* pPlayer_2;   // the player
extern bool Workshop_bEnabled;               // workshop mode forced off
extern ObjectRefHandle Workshop_hCurrentWorkshop;    // the current workshop
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;  // the invalid handle
extern void* Main_pObjectLOD;              // the manager the loaded workshop items are walked through


// src: PC_PDB_2019 (class and member names)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

// Adds up the draw calls and triangles of a workshop's loaded items.  Reasoned.
struct LoadedCountsFunctor {
    NiPointer<TESObjectREFR>* pspWorkshop;
    unsigned int* puiDrawCount;
    unsigned int* puiTriangleCount;
};

// Walks the loaded items with a functor (unnamed in the shared symbol map)
void BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(void* apManager, LoadedCountsFunctor& arFunctor);

namespace Workshop {
    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
    void GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount);
}

// src: PC_PDB_2019 0x1401ee3e0
void Workshop::GetLoadedCounts(unsigned int& arDrawCount, unsigned int& arTriangleCount)
{
    arDrawCount = 0;
    arTriangleCount = 0;
    const bool bForcedOff = Workshop_bEnabled;
    if (!bForcedOff) {
        TESObjectREFR* pWorkshop = FindNearestValidWorkshop(*pPlayer_2);
        if (pWorkshop) {
            const bool bBlocked = !Workshop_bEnabled && pWorkshop->IsActivationBlocked() && !PlayerCharacter::IsGodMode();
            (void)bBlocked;
            Workshop_hCurrentWorkshop = pWorkshop->GetHandle();
        }
    }
    PlayerCharacter* pPlayer = pPlayer_2;
    PositionQuery context(NiPoint3_ZERO, NiPoint3_UNIT_Y);
    context.fRadius = pPlayer->fRadius;
    context.pCell = pPlayer->pParentCell;
    context.pWorld = pPlayer->GetWorldspace();
    pPlayer->QueryPosition(context, &context.kAngle, nullptr);
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    if (spworkshop) {
        LoadedCountsFunctor kFunctor = {&spworkshop, &arDrawCount, &arTriangleCount};
        BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(Main_pObjectLOD, kFunctor);
    }
    if (!bForcedOff) {
        Workshop_hCurrentWorkshop = BSUntypedPointerHandle_21_5_hNull;
    }
}
}   // namespace ns_Workshop_GetLoadedCounts

// @f4 0x1401ee5a0  shared/misc/Workshop.cpp:11573
namespace ns_Workshop_GetAssignmentCategoryForActor {
class ActorValueInfo;
class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR;
class BSActiveGraphIfInactiveEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}



template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};




class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
    virtual float GetValue(const ActorValueInfo& arInfo) const;
};




struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};



class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abIncludeLinked) const;
    BSExtraData* GetByType(uint8_t acType) const {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

extern ActorValueInfo* Workshop_WorkshopResourceProvisionerAVObject_pForm;
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {
    enum AssignmentCategory : uint8_t {
        kAssignmentNone = 0,
        kAssignmentArtillery = 3
    };

    struct AssignmentCategoryFinder {
        TESObjectREFR* pActor;
        AssignmentCategory* pCategory;
    };

    AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR& arActor);
}

class WorkshopExtraData : public BSExtraData {
public:
    BSTArray<void*> kWorkshopData;
};

extern "C" void BSTArray_ForEach_lambda_a51ed7bf(BSTArray<void*>* apArray, Workshop::AssignmentCategoryFinder* apFinder);

// src: PC_PDB_2019 0x1401ee5a0
Workshop::AssignmentCategory Workshop::GetAssignmentCategoryForActor(TESObjectREFR& arActor)
{
    AssignmentCategory category = kAssignmentNone;
    if (Workshop_WorkshopResourceProvisionerAVObject_pForm && arActor.GetValue(*Workshop_WorkshopResourceProvisionerAVObject_pForm) > 0.0f) {
        category = kAssignmentArtillery;
    } else if (TESObjectREFR* pLinkedRef = arActor.spExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true)) {
        if (WorkshopExtraData* pWorkshopExtra = static_cast<WorkshopExtraData*>(pLinkedRef->spExtraList->GetByType(0x51))) {
            AssignmentCategoryFinder finder = { &arActor, &category };
            BSTArray_ForEach_lambda_a51ed7bf(&pWorkshopExtra->kWorkshopData, &finder);
        }
    }
    return category;
}
}   // namespace ns_Workshop_GetAssignmentCategoryForActor

// @f4 0x1401eeab0  shared/misc/Workshop.cpp:14254
namespace ns_Workshop_GetPowerRating {


class BSExtraData
{
public:
    unsigned char m_pad_0000[0x50];                         // +0x00
    int m_iValue;                                           // +0x50
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;

    unsigned char m_pad_0000[24];
};

class ExtraDataList
{
public:
    unsigned char m_pad_0000[8];                            // +0x00
    BaseExtraList m_extraList;                              // +0x08
    BSReadWriteLock Lock;                                   // +0x20
};

class TESObjectREFR
{
public:
    unsigned char m_pad_0000[0x100];                        // +0x000
    ExtraDataList* spExtraList;                             // +0x100
};

class Workshop
{
public:
    static int GetPowerRating(TESObjectREFR const& arWorkshop);
};

// src: PC_PDB_2019 0x1401eeab0
int Workshop::GetPowerRating(TESObjectREFR const& arWorkshop)
{
    ExtraDataList* pExtraList = arWorkshop.spExtraList;
    BSExtraData* pExtra = 0;

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pExtraList->Lock);

        pExtra = pExtraList->m_extraList.GetExtraData(0xBF);
    }

    return pExtra ? pExtra->m_iValue : 0;
}
}   // namespace ns_Workshop_GetPowerRating

// @f4 0x1401eef80  shared/misc/Workshop.cpp:325
namespace ns_Workshop_UpdateItemPositions {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeUpdate3DPosition[80];
        void (*Update3DPosition)(TESObjectREFR*, bool);
    };
    void Update3DPosition(bool abWarp) { (*reinterpret_cast<Methods**>(this))->Update3DPosition(this, abWarp); }
};



// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        T* p;
        Iterator(T* v) : p(v) {}
        T& operator*() const { return *p; }
        bool operator!=(const Iterator& v) const { return p != v.p; }
        void operator++() { ++p; }
    };
    Iterator begin() { return !size ? 0 : static_cast<T*>(this->data); }
    Iterator end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class TaskQueueInterface {
public:
    void QueueUpdate3D(TESObjectREFR* apRef, unsigned int aiFlags);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionItemsA;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionAndMakeStaticItemsA;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
void MakeReferenceStatic(TESObjectREFR& arRef);

// src: PC_PDB_2019 0x1401eef80
void UpdateItemPositions()
{
    for (auto& handle : Workshop_UpdatePositionItemsA) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            TaskQueueInterface_pInstance->QueueUpdate3D(spitem, 0);
        }
    }
    Workshop_UpdatePositionItemsA.Clear();
    for (auto& handle : Workshop_UpdatePositionAndMakeStaticItemsA) {
        NiPointer<TESObjectREFR> spitem;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
        if (spitem) {
            spitem->Update3DPosition(true);
            UpdateAttachRefChildrenTransform(spitem);
            MakeReferenceStatic(*spitem);
        }
    }
    Workshop_UpdatePositionAndMakeStaticItemsA.Clear();
}
} // namespace Workshop
}   // namespace ns_Workshop_UpdateItemPositions

// @f4 0x1401f2d20  shared/misc/Workshop.cpp:15172
namespace ns_Workshop_CopyLinkedContainerContents {
class ExtraDataList;



class TESObjectREFR;

class ObjectRefHandle {
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

struct OBJ_REFR {
    float fAngle[3];          // 00
    float fLocation[3];       // 0c
    void* pPad18;             // 18
    TESForm* pObjectReference;  // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();              // GetHandle
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);  // GetLinkedRef

    char unk30[0xc0 - 0x30];
    OBJ_REFR data;                 // c0
    char unkE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;    // 100
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);  // GetSmartPointer

struct CopyLinkedContainerFunctor {
    NiPointer<TESObjectREFR>* pContainer;
};

class ExtraDataList {
public:
    void ForEachLinkedRefChild(const CopyLinkedContainerFunctor& arFunctor, BGSKeyword* apKeyword);  // ForEachLinkedRefChild
};

extern BGSKeyword* Workshop_WorkshopContainerLinkKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {
void CopyLinkedContainerContents(TESObjectREFR& arRefr);
}

// src: PC_PDB_2019 0x1401f2d20
void Workshop::CopyLinkedContainerContents(TESObjectREFR& arRefr)
{
    NiPointer<TESObjectREFR> spcont;
    if (arRefr.data.pObjectReference->cFormType == 0x1f)
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arRefr.GetHandle(), spcont);
    else
        spcont = arRefr.GetLinkedRef(Workshop_WorkshopContainerLinkKeyword_pForm);

    CopyLinkedContainerFunctor functor = { &spcont };
    arRefr.spExtraList->ForEachLinkedRefChild(functor, Workshop_WorkshopItemKeyword_pForm);
}
}   // namespace ns_Workshop_CopyLinkedContainerContents

// @f4 0x1401f2f60  shared/misc/Workshop.cpp:16478
namespace ns_Workshop_IsPowered {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct TESObjectREFR {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

extern void* Workshop_WorkshopItemKeyword_pForm;
extern TESObjectREFR* ExtraDataList_GetLinkedRef(ExtraDataList* inner, void* key, uint8_t flag);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern bool Workshop_ExtraData_IsPowered(void* e, TESObjectREFR* self);

// src: PC_PDB_2019 0x1401f2f60
bool LocalFn(TESObjectREFR* arRefr) {
    TESObjectREFR* other = ExtraDataList_GetLinkedRef(arRefr->spExtraList, Workshop_WorkshopItemKeyword_pForm, 1);
    if (other) {
        ExtraDataList* inner = other->spExtraList;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = BaseExtraList_GetExtraData(inner->sub8, 0xbf);
        }
        if (e && Workshop_ExtraData_IsPowered(e, arRefr)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsPowered

// @f4 0x1401f3b70  shared/misc/Workshop.cpp:5322
namespace ns_Workshop_IsValidMultiSelectPlacementItem {
// addr: 0x1401f3b70
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x1401f3b70 (Workshop::IsValidMultiSelectPlacementItem); Gamebryo (NiPointer<T>)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    NiRefObject handleRef;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, TESObjectREFR*& out);
// Workshop::IsValidMultiSelectItem
bool Workshop_IsValidMultiSelectItem(TESObjectREFR* pRef);

bool Workshop_IsValidMultiSelectPlacementItem() {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hPlacementItem, raw);
    LocalNiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    return Workshop_IsValidMultiSelectItem(spref.m_pObject);
}
}   // namespace ns_Workshop_IsValidMultiSelectPlacementItem

// @f4 0x1401f3c00  shared/misc/Workshop.cpp:5649
namespace ns_Workshop_FreeBuild {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};


class TBO_InstanceData;

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

namespace Workshop {
bool FreeBuild();
}

// The current workshop's handle.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;
// The keyword that marks a workshop where building is free.
extern BGSKeyword* Workshop_WorkshopAllowFreeBuild_DO_pForm;

// Whether the current workshop has the free build keyword.
// src: PC_PDB_2019 0x1401f3c00
bool Workshop::FreeBuild()
{
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    return Workshop_WorkshopAllowFreeBuild_DO_pForm && spworkshop && spworkshop->HasKeyword(Workshop_WorkshopAllowFreeBuild_DO_pForm, nullptr);
}
}   // namespace ns_Workshop_FreeBuild

// @f4 0x1401f3ca0  shared/misc/Workshop.cpp:16495
namespace ns_Workshop_HaveSharedPowerGrid {
class TESObjectREFR;





namespace PowerUtils { class PowerGrid; }

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    enum { kType = 0xbf };
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& reference);
};
}

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword, bool searchNonPersistent) const;
    unsigned char intrusiveRefCount[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class TESObjectREFR {
public:
    ExtraDataList* GetExtraList() const { return spExtraList; }

private:
    unsigned char referenceData[0x100];
    ExtraDataList* spExtraList;
};

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {
inline TESObjectREFR* GetWorkshop(TESObjectREFR& reference) {
    return reference.GetExtraList()->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
}

inline ExtraData* GetWorkshopExtraData(TESObjectREFR& workshop) {
    const ExtraDataList& list = *workshop.GetExtraList();
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list.extraDataLock);
    return static_cast<ExtraData*>(list.extraData.GetExtraData(ExtraData::kType));
}

// src: PC_PDB_2019 0x1401f3ca0
bool HaveSharedPowerGrid(TESObjectREFR& arRefr1, TESObjectREFR& arRefr2) {
    TESObjectREFR* workshop = GetWorkshop(arRefr1);
    ExtraData* firstExtra = workshop ? GetWorkshopExtraData(*workshop) : nullptr;
    PowerUtils::PowerGrid* firstGrid = firstExtra ? firstExtra->GetPowerGrid(arRefr1) : nullptr;
    TESObjectREFR* otherWorkshop = firstGrid ? GetWorkshop(arRefr2) : nullptr;
    ExtraData* secondExtra = otherWorkshop && otherWorkshop != workshop
        ? GetWorkshopExtraData(*otherWorkshop) : firstExtra;
    PowerUtils::PowerGrid* secondGrid = secondExtra ? secondExtra->GetPowerGrid(arRefr2) : nullptr;
    return firstGrid && firstGrid == secondGrid;
}
}
}   // namespace ns_Workshop_HaveSharedPowerGrid

// @f4 0x1401f4250  shared/misc/Workshop.cpp:16883
namespace ns_Workshop_HandleLoad3DForSpline {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    NiPoint3 v = {x + rhs.x, y + rhs.y, z + rhs.z};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  NiPoint3 operator*(float s) const {
    NiPoint3 v = {x * s, y * s, z * s};
    return v;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();

  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }

  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0];
  ExtraDataList *extraList;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
    if (m_pObject) {
      m_pObject->IncRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }

  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }

  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}

  unsigned int iBits;
};


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    SplineHandle;
struct SplineLinks {
  SplineHandle &endpoint1;
  unsigned &linkType1;
  SplineHandle &endpoint2;
  unsigned &linkType2;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList *, SplineLinks &);
extern void TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface *, TESObjectREFR &, bool,
                          NiAVObject *);
extern bool ExtraDataList_GetBendableSplineInfo(ExtraDataList const *self, float *apfThickness,
                          float *apfSlack, class NiPoint3 *apHalfExtents,
                          bool *apDetachedEnd);

extern void SplineUtils_GetSplineSnapPointLocation(class TESObjectREFR const &arRefr,
                          unsigned int aLinkType,
                          class NiPoint3 &arSnapLocationWS);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, class NiPoint3 const &arPoint);
extern float SplineUtils_GetSplineSlack(float afLengthSquared);
extern void ExtraDataList_SetBendableSplineInfo(ExtraDataList *self, float const *apThickness,
                          float const *apSlack,
                          class NiPoint3 const *apHalfExtents,
                          bool const *apDetachedEnd);
namespace Workshop {
void HandleLoad3DForSpline(TESObjectREFR &, NiAVObject *);
}
// src: PC_PDB_2019 0x1401f4250
void Workshop::HandleLoad3DForSpline(TESObjectREFR &arSpline,
                                     NiAVObject *ap3D) {
  bool hasInfo = ExtraDataList_GetBendableSplineInfo(arSpline.extraList, 0, 0, 0, 0);
  if (!hasInfo) {
    SplineHandle hendpoint2, hendpoint1;
    unsigned linkType1 = 0, linkType2 = 0;
    SplineLinks links = {hendpoint1, linkType1, hendpoint2, linkType2};
    ExtraDataList_ForEachPowerLink_lambda_f072903c(arSpline.extraList, links);
    NiPointer<TESObjectREFR> spendPoint1;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint1, spendPoint1);
    NiPointer<TESObjectREFR> spendPoint2;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint2, spendPoint2);
    if (spendPoint1.m_pObject && spendPoint2.m_pObject) {
      NiPoint3 endPos0, endPos1;
      SplineUtils_GetSplineSnapPointLocation(*spendPoint1.m_pObject, linkType1, endPos0);
      SplineUtils_GetSplineSnapPointLocation(*spendPoint2.m_pObject, linkType2, endPos1);
      NiPoint3 splineLoc = (endPos1 + endPos0) * 0.5f;
      TESObjectREFR_SetLocationOnReference(&arSpline, splineLoc);
      NiPoint3 halfExtents3 = (endPos1 - endPos0) * 0.5f;
      float fslack = SplineUtils_GetSplineSlack((endPos1 - endPos0).SqrLength());
      float fthickness = 1.5f;
      ExtraDataList_SetBendableSplineInfo(arSpline.extraList, &fthickness, &fslack, &halfExtents3, 0);
      hasInfo = true;
    }
  }
  if (hasInfo)
    TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, arSpline, true, ap3D);
}
}   // namespace ns_Workshop_HandleLoad3DForSpline

// @f4 0x1401f47c0  shared/misc/Workshop.cpp:11412
namespace ns_Workshop_IsLocationWithinBuildableArea {


class ExtraDataList {
public:
    template <class Visitor> void ForEachLinkedRefChild(Visitor&, BGSKeyword*);
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
private:
    char referenceData[0xa0];
public:
    NiPoint3 position;
private:
    char loadedData[0x24];
public:
    ExtraDataList* extraList;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { uint32_t bits; };
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    ~NiPointer() { if (pointer) pointer->DecRefCount(); }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class BGSLocation : public TESForm {
private:
    char locationData[0x50];
public:
    ObjectRefHandle worldLocationMarker;
    float worldLocationRadius;
};

extern BGSKeyword* Workshop_WorkshopLinkedPrimitiveKeyword_pForm;
extern float Workshop_fItemPlacementRadius_uValue_str;

namespace Workshop {
struct IsLocationValidPrimitiveVisitor {
    NiPoint3 position;
    uint32_t primitiveCount;
    bool valid;
};

const BGSLocation* FindLocation();

// src: PC_PDB_2019 0x1401f47c0
bool IsLocationWithinBuildableArea(const TESObjectREFR& arWorkshop, const NiPoint3& arLocation)
{
    bool valid = false;
    if (Workshop_WorkshopLinkedPrimitiveKeyword_pForm) {
        IsLocationValidPrimitiveVisitor visitor = {{arLocation.x, arLocation.y, arLocation.z + 3.0f}, 0, valid};
        arWorkshop.extraList->ForEachLinkedRefChild(visitor, Workshop_WorkshopLinkedPrimitiveKeyword_pForm);
        valid = visitor.valid;
        if (valid || visitor.primitiveCount != 0)
            return valid;
    }

    NiPoint3 center = arWorkshop.position;
    float radius = Workshop_fItemPlacementRadius_uValue_str;
    if (const BGSLocation* area = FindLocation()) {
        radius = area->worldLocationRadius;
        const ObjectRefHandle markerHandle = area->worldLocationMarker;
        NiPointer<TESObjectREFR> spmarker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(markerHandle, spmarker);
        if (spmarker.get())
            center = spmarker->position;
    }

    const float x = center.x - arLocation.x;
    const float y = center.y - arLocation.y;
    const float z = center.z - arLocation.z;
    if (radius * radius >= y * y + x * x + z * z)
        valid = true;
    return valid;
}
}
}   // namespace ns_Workshop_IsLocationWithinBuildableArea

// @f4 0x1401f4d50  shared/misc/Workshop.cpp:8387
namespace ns_Workshop_CanStorePlacementItem {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    NiRefObject handleRef;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, TESObjectREFR*& out);
bool Workshop_CanStoreRef(TESObjectREFR& ref);

bool Workshop_CanStorePlacementItem() {
    TESObjectREFR* spitem = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hPlacementItem, spitem);
    LocalNiPointer<TESObjectREFR> spItem;
    spItem.m_pObject = spitem;
    return spItem.m_pObject && Workshop_CanStoreRef(*spItem.m_pObject);
}
}   // namespace ns_Workshop_CanStorePlacementItem

// @f4 0x1401f53c0  shared/misc/Workshop.cpp:8453
namespace ns_Workshop_RequestStorePlacementItem {
// A reference-counted object.  src: PC_PDB_2019 (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESWorldSpace;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f4070
    bool IsSpline() const;
    // src: PC_PDB_2019 0x14040b760
    const char* GetDisplayFullName();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The engine heap.  src: PC_PDB_2019 MemoryManager
class MemoryManager;

// The heap and its init fence.  src: PC_PDB_2019 (cbuffer, uiinitFence)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    // Returns the heap, setting it up on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitFence);
};

namespace Workshop {
    // src: PC_PDB_2019 Workshop::ContextData
    struct ContextData {
        NiPoint3 LookPos;
        NiPoint3 LookDir;
        float fZAngle;
        TESObjectCELL* pParentCell;
        TESWorldSpace* pWorldSpace;
    };

    // src: PC_PDB_2019 0x140213720
    bool CanStoreRef(TESObjectREFR& arRef);

    void RequestStorePlacementItem(const ContextData& arContext);
}

// A message box answer handler.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

namespace Workshop {
    // Stores the placed item when the player answers yes.  src: PC_PDB_2019 Workshop::RequestStoreCallback
    class RequestStoreCallback : public IMessageBoxCallback {
    public:
        // src: PC_PDB_2019 0x1402366d0
        RequestStoreCallback(TESObjectREFR& arRef, const ContextData& arContext);

        static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMem);

        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
}

enum WARNING_TYPES {
    WARNING_TYPE_26 = 0x1a,
};

// src: PC_PDB_2019 MessageMenuManager
class MessageMenuManager {
public:
    // src: PC_PDB_2019 0x1412ada60
    void CreateYesNoMessage(const char* apTitle, const char* apText, IMessageBoxCallback* apCallback,
                            WARNING_TYPES aeWarning, bool abShowWarningOnlyOnce, bool abForceToTop);
};

// src: PC_PDB_2019 MessageMenuManager::pinstanceS
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// The handle of the item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;
// The store prompt and the name shown for splines (game settings).
extern SettingT<GameSettingCollection> Workshop_sWorkshopStoreItemPrompt;
extern SettingT<GameSettingCollection> Workshop_sWorkshopWire;
// The empty title.
extern const char str_empty[];

// Asks the player whether to store the item being placed.
// src: PC_PDB_2019 0x1401f53c0
void Workshop::RequestStorePlacementItem(const ContextData& arContext)
{
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spitem);
    if (spitem && CanStoreRef(*spitem)) {
        char cmessage[256];
        BSsprintf(cmessage, sizeof(cmessage), Workshop_sWorkshopStoreItemPrompt.uValue.str,
                  spitem->IsSpline() ? Workshop_sWorkshopWire.uValue.str : spitem->GetDisplayFullName());
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage(str_empty, cmessage, new RequestStoreCallback(*spitem, arContext),
                                          WARNING_TYPE_26, false, false);
    }
}
}   // namespace ns_Workshop_RequestStorePlacementItem

// @f4 0x1401f5a40  shared/misc/Workshop.cpp:7480
namespace ns_Workshop_WorkshopCanShowRecipe {
class TESObjectREFR;

class TESFile;

enum FormType : uint8_t { kFormList = 0x5e };

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void UnmodeledVirtual01();
    virtual void UnmodeledVirtual02();
    virtual void UnmodeledVirtual03();
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnmodeledVirtual10();
    virtual bool LoadEdit(TESFile* file);
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void InitItemImpl();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual void UnmodeledVirtual26();
    virtual void UnmodeledVirtual27();
    virtual void UnmodeledVirtual28();
    virtual void UnmodeledVirtual29();
    virtual void UnmodeledVirtual30();
    virtual void UnmodeledVirtual31();
    virtual void UnmodeledVirtual32();
    virtual void UnmodeledVirtual33();
    virtual void UnmodeledVirtual34();
    virtual void UnmodeledVirtual35();
    virtual void UnmodeledVirtual36();
    virtual void UnmodeledVirtual37();
    virtual void UnmodeledVirtual38();
    virtual void UnmodeledVirtual39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnmodeledVirtual42();
    virtual void UnmodeledVirtual43();
    virtual void UnmodeledVirtual44();
    virtual void UnmodeledVirtual45();
    virtual bool IsBoundObject() const;

    TESFileArray* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const;
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}


class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase {};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class RetainedRef {
public:
    explicit RetainedRef(T* ptr) : ptr(ptr) {}
    ~RetainedRef() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* const ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {};


template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* actionRef, TESObjectREFR* targetRef, const TESForm* sourceForm);

private:
    void* referencesAndData[12];
    uint32_t flags;
    bool useAliases;
};

class TESCondition {
public:
    bool IsTrueForAllButFunction(ConditionCheckParams& params, unsigned int function) const;

private:
    TESConditionItem* head;
};

template <int Type> class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* keyword) const;

    uint16_t* indices;
    uint32_t size;
};

template <class First, class Second> struct BSTTuple;
class BGSTypedFormValuePair {
public:
    union SharedVal;
};



class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    struct ConstructibleObjectData {
        uint32_t countsAndFlags;
    };

    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    ConstructibleObjectData Data;
    BGSTypedKeywordValueArray<9> FilterKeywordA;
};

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern TESObjectREFR* pPlayer_2;
extern BGSKeyword* WorkshopAlwaysShowIcon_pForm;

namespace Workshop {
unsigned int GetStoredItemCount(const TESForm& item);

enum { kHasPerkCondition = 0x11c0 };

// src: PC_PDB_2019 0x1401f5a40
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter) {
    bool canShow = false;
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    TESForm* createdItem = 0;
    if (apRecipe) {
        createdItem = apRecipe->pCreatedItem;
    }
    ConditionCheckParams params(pPlayer_2, pPlayer_2, 0);
    const RetainedRef<TESObjectREFR> workshop(spworkshop.get());
    if (createdItem && (createdItem->IsBoundObject() || createdItem->formType == kFormList) &&
        (GetStoredItemCount(*createdItem) != 0 ||
         apRecipe->Conditions.IsTrueForAllButFunction(params, kHasPerkCondition) ||
         apRecipe->FilterKeywordA.HasKeyword(WorkshopAlwaysShowIcon_pForm)) &&
        workshop.ptr && workshop.ptr->HasKeyword(apRecipe->pBenchKeyword, 0) &&
        ((!apFilter && apRecipe->FilterKeywordA.size == 0) || (apFilter && apRecipe->FilterKeywordA.HasKeyword(apFilter)))) {
        canShow = true;
    }
    return canShow;
}
}
}   // namespace ns_Workshop_WorkshopCanShowRecipe

// @f4 0x1401f8550  shared/misc/Workshop.cpp:17135
namespace ns_Workshop_ExtraData_CleanUpEmptyPowerGrids {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : Allocator::data + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

namespace PowerUtils
{
    // src: PC_PDB_2019 (PowerGrid: starts with its node table; the table's capacity at 0xc and free count at 0x10)
    class PowerGrid
    {
    public:
        ~PowerGrid();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        bool IsEmpty() const { return uiCapacity - uiFree == 0; }

        char cData00[0xc];
        unsigned int uiCapacity;   // 0x0c
        unsigned int uiFree;       // 0x10
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData: its power grids at 0x20)
    class ExtraData
    {
    public:
        void CleanUpEmptyPowerGrids();

        char cData00[0x20];
        BSTArray<PowerUtils::PowerGrid*> PowerGrids;   // 0x20
    };

    // Deletes the power grids that have no nodes left.
    // src: PC_PDB_2019 0x1401f8550
    void ExtraData::CleanUpEmptyPowerGrids()
    {
        BSTArrayIterator<PowerUtils::PowerGrid*> it = PowerGrids.begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != PowerGrids.end() && eResult == BSContainer::Continue)
        {
            const bool bRemove = (*it)->IsEmpty();
            if (bRemove)
                delete *it;
            if (bRemove)
                it = PowerGrids.RemoveAt(it);
            else
                ++it;
        }
    }
}
}   // namespace ns_Workshop_ExtraData_CleanUpEmptyPowerGrids

// @f4 0x1401f9090  shared/misc/Workshop.cpp:18097
namespace ns_Workshop_AddOtherContainers {
class BGSKeyword;
class TESObjectREFR;
class PlayerCharacter;

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSScrapArrayAllocator_Deallocate(void* self);

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator(0), data(0), capacity(0) { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

class BGSLocation {
public:
    static void CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray);
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void Destroy();
    long refCount;
};

class TESObjectREFR {
public:
    __forceinline void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    __forceinline void DecRef() { BSHandleRefObject* h = &handleRef; if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0) h->Destroy(); }
    BGSLocation* GetCurrentLocation() const;
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

class PlayerCharacter {
public:
    char pad00[0x28];
    long refCount;
    void DecRef();
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(T* p)
    {
        if (p)
            p->IncRef();
        ptr = p;
    }
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        if (ptr) {
            ptr->IncRef();
            ptr = other.ptr;
        }
    }
    __forceinline ~NiPointer() { T* p = ptr; if (p) p->DecRef(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};


extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const void* aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern __declspec(noalias) void Workshop_GetWorkshopContainer(TESObjectREFR& arWorkShop, NiPointer<TESObjectREFR>& arspOutWorkshopCont);
extern unsigned int BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(BSScrapArray<NiPointer<TESObjectREFR> >* self, NiPointer<PlayerCharacter> aP0);

extern BGSKeyword* Workshop_WorkshopLocationShareResourcesKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopLocationLinkKeyword_pForm;
extern BSTArrayHeapAllocator AllWorkshopsA;
extern BSTArrayBase AllWorkshopsA_iSize;
extern PlayerCharacter* pPlayer_2;

namespace Workshop {
// src: PC_PDB_2019 0x1401f9090
void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arOutContainersA, const BGSLocation* apCurrLoc, bool aSkipPlayer)
{
    if (apCurrLoc && Workshop_WorkshopLocationShareResourcesKeyword_pForm) {
        BSScrapArray<BGSLocation*> linkedlocA;
        BGSLocation::CollectLinkedLocations(*apCurrLoc, *Workshop_WorkshopLocationShareResourcesKeyword_pForm, linkedlocA);
        if (linkedlocA.base.size) {
            unsigned* data = static_cast<unsigned*>(AllWorkshopsA.data);
            unsigned size = AllWorkshopsA_iSize.size;
            unsigned* it = !size ? 0 : data;
            unsigned* end = 0;
            if (size)
                end = data + size;
            for (; it != end; ++it) {
                NiPointer<TESObjectREFR> spworkshop;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(it, spworkshop);
                if (spworkshop) {
                    if (spworkshop->GetCurrentLocation()) {
                        BGSLocation* found = spworkshop->GetCurrentLocation()->FindLocationWithKeyword(Workshop_WorkshopLocationLinkKeyword_pForm);
                        if (found) {
                            uint32_t idx = 0xffffffff;
                            uint32_t n = linkedlocA.base.size;
                            for (uint32_t i = 0; i < n && idx == 0xffffffff; ++i) {
                                if (linkedlocA.data[i] == found)
                                    idx = i;
                            }
                            if (idx != 0xffffffff) {
                                NiPointer<TESObjectREFR> spcont;
                                Workshop_GetWorkshopContainer(*spworkshop, spcont);
                                if (spcont) {
                                    uint32_t capacity = arOutContainersA.capacity;
                                    ScrapFunctor functor;
                                    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                                    functor.allocator = &arOutContainersA;
                                    uint32_t index = arOutContainersA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                                    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                                    if (index != 0xffffffff) {
                                        NiPointer<TESObjectREFR>* slot = &arOutContainersA.data[index];
                                        if (slot)
                                            new (slot) NiPointer<TESObjectREFR>(spcont);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!aSkipPlayer)
        BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(&arOutContainersA, NiPointer<PlayerCharacter>(pPlayer_2));
}
}
}   // namespace ns_Workshop_AddOtherContainers

// @f4 0x1401fb0f0  shared/misc/Workshop.cpp:235
namespace ns_Workshop_GetAshpileActor {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class Actor;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::IsAshPile)
    static bool IsAshPile(const TESForm& arForm);

    Actor* AsActor();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// The extra data of a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::GetAshPileRef)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAshPileRef();
};

namespace Workshop {
Actor* GetAshpileActor(TESObjectREFR* apItem);
}

// The actor an ash pile was left by, if the item is an ash pile.
// src: PC_PDB_2019 0x1401fb0f0
Actor* Workshop::GetAshpileActor(TESObjectREFR* apItem)
{
    Actor* pActor = nullptr;
    if (apItem && TESObjectREFR::IsAshPile(*apItem)) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ashpileRefHandle = apItem->spExtraList->GetAshPileRef();
        NiPointer<TESObjectREFR> spashpileRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ashpileRefHandle, spashpileRef);
        pActor = spashpileRef ? spashpileRef->AsActor() : nullptr;
    }
    return pActor;
}
}   // namespace ns_Workshop_GetAshpileActor

// @f4 0x1401fb7d0  shared/misc/Workshop.cpp:377
namespace ns_Workshop_IsOnPowerGrid {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct TESObjectREFR {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

extern void* Workshop_WorkshopItemKeyword_pForm;
extern TESObjectREFR* ExtraDataList_GetLinkedRef(ExtraDataList* inner, void* key, uint8_t flag);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void* Workshop_ExtraData_GetPowerGrid(void* e, TESObjectREFR* self);

// src: PC_PDB_2019 0x1401fb7d0
bool LocalFn(TESObjectREFR* arRefr) {
    TESObjectREFR* other = ExtraDataList_GetLinkedRef(arRefr->spExtraList, Workshop_WorkshopItemKeyword_pForm, 1);
    if (other) {
        ExtraDataList* inner = other->spExtraList;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = BaseExtraList_GetExtraData(inner->sub8, 0xbf);
        }
        if (e && Workshop_ExtraData_GetPowerGrid(e, arRefr)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsOnPowerGrid

// @f4 0x1401fbf00  shared/misc/Workshop.cpp:8815
namespace ns_Workshop_IsSplineValid {
class NiPoint3 {
public:
  float x, y, z;
  float SquaredLength() const { return x * x + y * y + z * z; }
};
class ExtraDataList {
public:
  bool GetBendableSplineInfo(float *, float *, NiPoint3 *, bool *) const;
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void Release() {
    long count = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handle;
  char referenceState[0xd0];
  ExtraDataList *spExtraList;
  bool IsSpline() const;
};
struct ReferenceHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle &, TESObjectREFR *&);
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(T *retained) : ptr(retained) {}
  NiPointer(const NiPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->handle.m_uiRefCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->handle.Release();
  }
};
struct ReferenceHandle {
  unsigned value;
  ReferenceHandle(const ReferenceHandle &other) : value(other.value) {}
};
inline NiPointer<TESObjectREFR> Resolve(ReferenceHandle &h) {
  TESObjectREFR *result = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(h, result);
  return NiPointer<TESObjectREFR>(result);
}
extern bool SplineUtils_HasSplineBetweenReferences(ReferenceHandle, ReferenceHandle, unsigned);
extern bool Workshop_bSplineIntersecting;
extern unsigned char Workshop_InternalPlacementStatus;
extern unsigned Workshop_CurrentPowerConnectionType;
extern ReferenceHandle Workshop_hPlacementItem, Workshop_hCurrentPowerConnection, Workshop_hFirstPowerConnection;
extern float fWorkshopWireMaxLength_uValue_str;
namespace Workshop {
// src: PC_PDB_2019 0x1401fbf00
bool IsSplineValid(const TESObjectREFR *apRefr) {
  Workshop_InternalPlacementStatus = Workshop_bSplineIntersecting ? 3 : 1;
  if (apRefr && apRefr->IsSpline() && !Workshop_bSplineIntersecting) {
    const NiPointer<TESObjectREFR> &spcurrentItem = Resolve(Workshop_hPlacementItem);
    bool current = spcurrentItem.ptr && spcurrentItem.ptr == apRefr &&
                   spcurrentItem.ptr->IsSpline();
    if (current && SplineUtils_HasSplineBetweenReferences(Workshop_hCurrentPowerConnection, Workshop_hFirstPowerConnection, Workshop_CurrentPowerConnectionType)) {
      Workshop_InternalPlacementStatus = 8;
    } else {
      NiPoint3 pthalfExtents;
      apRefr->spExtraList->GetBendableSplineInfo(0, 0, &pthalfExtents, 0);
      float squaredLength = pthalfExtents.SquaredLength();
      if (4.0f * squaredLength > fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str) {
        Workshop_InternalPlacementStatus = 6;
      } else if (current) {
        NiPointer<TESObjectREFR> spfirstWireTarget = Resolve(Workshop_hCurrentPowerConnection);
        NiPointer<TESObjectREFR> spwireTarget = Resolve(Workshop_hFirstPowerConnection);
        if (!spfirstWireTarget.ptr || spfirstWireTarget.ptr == spwireTarget.ptr)
          Workshop_InternalPlacementStatus = 2;
      }
    }
  }
  return Workshop_InternalPlacementStatus == 1;
}
} // namespace Workshop
}   // namespace ns_Workshop_IsSplineValid

// @f4 0x1401ff400  shared/misc/Workshop.cpp:1204
namespace ns_HasSnapPoints {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

class NiObjectNET;
class NiExtraData;

// What a ForEach call tells its array: go on or stop.
enum ForEachResult
{
};

// src: PDB 1.10.155
// The filter a ForEachParent call applies: the keyword a parent must carry (none when empty), and where the answer goes.
struct ForEachParentFilterFunctor
{
    ForEachParentFilterFunctor(const BSFixedString* a_pName, bool** a_ppResult)
        : pName(a_pName), ppResult(a_ppResult)
    {
    }

    const BSFixedString* pName;     // 0x00
    bool** ppResult;                // 0x08
};

// src: PDB 1.10.155
// The parent links of a workshop object.
class ConnectPointArray
{
public:
    ForEachResult ForEachParent(const ForEachParentFilterFunctor& a_functor) const;
};

// Extra data that hangs on a scene graph object.
class NiExtraData
{
public:
    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    void* m_kName_pData;                    // 0x10
    ConnectPointArray unk18;        // 0x18
};

// A scene graph object with a name; extra data hangs on it.
class NiObjectNET
{
public:
    // src: PC_PDB_2019 0x141b97a10
    NiExtraData* GetExtraData(const BSFixedString& a_name) const;
};

// src: PC_PDB_2019 0x1401ff400 (class name and bases; the virtuals before the one called here are not named yet)
class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot032();
    virtual void Slot033();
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
    virtual void Slot04C();
    virtual void Slot04D();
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
    virtual void Slot070();
    virtual void Slot071();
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
    virtual void Slot08B();
    virtual NiObjectNET* Slot08C() const;
};

extern BSFixedString BSConnectPoint_Parents_TagS;        // name of the extra data that holds the parent links
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a;         // guard of parentNameStr
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;        // parentNameStr
extern void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_4b299c8a();               // destructor of parentNameStr

namespace
{
    // src: PC_PDB_2019 0x1401ff400
    bool HasSnapPoints(const TESObjectREFR* apRefr)
    {
        bool bresult = false;
        BSFixedString parentKeyword;
        bool* pbresult = &bresult;

        if (apRefr)
        {
            NiObjectNET* pObject = apRefr->Slot08C();
            if (pObject)
            {
                NiExtraData* pExtra = pObject->GetExtraData(BSConnectPoint_Parents_TagS);
                if (!pExtra)
                    return bresult;

                // Q14: initialisation of the local static parentNameStr, written out.
                unsigned int flags = anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a;
                if ((flags & 1) == 0)
                {
                    flags |= 1;
                    anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a = flags;
                    new (&anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr) BSFixedString("WorkshopConnectPoints");
                    atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_4b299c8a);
                }

                ForEachParentFilterFunctor functor(&parentKeyword, &pbresult);
                pExtra->unk18.ForEachParent(functor);
                return bresult;
            }
            else
            {
                return bresult;
            }
        }
        return false;
    }
}
}   // namespace ns_HasSnapPoints

// @f4 0x1402007d0  shared/misc/Workshop.cpp:1668
namespace ns_SplineUtils_GetLinkTypes {
// src: PC_PDB_2019 0x1402007d0


template <int ID, int Version>
class BSUntypedPointerHandle {
public:
    uint32_t m_value;
};

class TESObjectREFR;

template <class T, class U>
class BSPointerHandle : public U {
public:
    BSPointerHandle(const BSPointerHandle& other);
};


class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    uint8_t m_unk008[0x18];
    BSHandleRefObject m_refObject;
    uint8_t m_unk030[0x100 - 0x30];
    ExtraDataList* m_pExtraDataList;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahRefr, NiPointer<T>& aspSmartPointer);
};

void ExtraDataList_ForEachPowerLink_lambda_086cbaef(ExtraDataList* apList, void* apFunctor);

class RefReleaser {
public:
    RefReleaser(TESObjectREFR* apRefr) : m_pRefr(apRefr) {}
    ~RefReleaser() {
        if (m_pRefr)
            m_pRefr->m_refObject.DecRefHandle();
    }

    TESObjectREFR* m_pRefr;
};

namespace SplineUtils {

struct FindOtherEndpointFunc {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrB;
    unsigned int& arLinkTypeA;
    unsigned int& arLinkTypeB;
    bool& connected;

    FindOtherEndpointFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrA,
                          BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrB,
                          unsigned int& aLinkTypeA, unsigned int& aLinkTypeB, bool& aConnected)
        : ahRefrA(aRefrA), ahRefrB(aRefrB), arLinkTypeA(aLinkTypeA), arLinkTypeB(aLinkTypeB), connected(aConnected) {}
};

bool GetLinkTypes(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrA,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrB,
                  unsigned int& arLinkTypeA, unsigned int& arLinkTypeB)
{
    bool connected = false;
    NiPointer<TESObjectREFR> sprefrA;
    sprefrA.m_pObject = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefrA, sprefrA);
    TESObjectREFR* pRefr = sprefrA.m_pObject;
    RefReleaser release(pRefr);
    if (pRefr) {
        ExtraDataList* pExtraDataList = pRefr->m_pExtraDataList;
        FindOtherEndpointFunc func(ahRefrA, ahRefrB, arLinkTypeA, arLinkTypeB, connected);
        ExtraDataList_ForEachPowerLink_lambda_086cbaef(pExtraDataList, &func);
    }
    return connected;
}

}
}   // namespace ns_SplineUtils_GetLinkTypes

// @f4 0x1402008c0  shared/misc/Workshop.cpp:1674
namespace ns_Workshop_lambda_086cbaef_operator_call {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESFileArray;

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == BSUntypedPointerHandle_21_5_hNull) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}


// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};




// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_21_5_hNull, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

// The captures of a lambda in Workshop.cpp (its own name is compiler-made): for a power link that is a spline, finds the
// spline's other end and, when that is the wanted end point, records the link and stops.
struct FindSplineLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const;

    BSPointerHandle<TESObjectREFR>& rhStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiValue;
    unsigned int& ruiLinkValue;
    bool& rbFound;
};

// src: PC_PDB_2019 0x1402008c0
BSContainer::ForEachResult FindSplineLambda::operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const
{
    NiPointer<TESObjectREFR> splinkRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahLink, splinkRef);
    if (splinkRef && splinkRef->IsSpline())
    {
        SplineUtils::FindOtherEndpointFunc wireEndFunc = { rhStart, BSUntypedPointerHandle_21_5_hNull, 0 };
        splinkRef->pExtraList->ForEachPowerLink(wireEndFunc);
        if (wireEndFunc.hOtherEndpoint == rhEnd)
        {
            ruiValue = aLinkType;
            ruiLinkValue = wireEndFunc.uiValue;
            rbFound = true;
        }
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_086cbaef_operator_call

// @f4 0x140200d30  shared/misc/Workshop.cpp:1779
namespace ns_SplineUtils_UpdateSpline_Workshop {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESFileArray;

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == BSUntypedPointerHandle_21_5_hNull) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}


// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};




// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_21_5_hNull, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

namespace Workshop
{
struct ContextData;
}

// The captures of the lambda UpdateSpline hands to ForEachPowerLink (the shared map names its type
// lambda_f072903c9f43c7a96682e3ea14407c08): the first two linked references and their link values.
struct lambda_f072903c9f43c7a96682e3ea14407c08
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue) const
    {
        if (rhStart == BSUntypedPointerHandle_21_5_hNull)
        {
            rhStart = ahLink;
            ruiStart = auiValue;
        }
        else if (rhEnd == BSUntypedPointerHandle_21_5_hNull)
        {
            rhEnd = ahLink;
            ruiEnd = auiValue;
        }
        return BSContainer::kContinue;
    }

    BSPointerHandle<TESObjectREFR>& rhStart;
    unsigned int& ruiStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiEnd;
};

namespace SplineUtils
{
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline, TESObjectREFR& arStart,
                  unsigned int auiStartLink, TESObjectREFR& arEnd, unsigned int auiEndLink);
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline);
}

// src: PC_PDB_2019 0x140200d30
// Updates a spline from the two references its power links connect.
bool SplineUtils::UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline)
{
    bool bUpdated = false;
    BSPointerHandle<TESObjectREFR> hendpoint2 = BSUntypedPointerHandle_21_5_hNull;
    BSPointerHandle<TESObjectREFR> hendpoint1 = BSUntypedPointerHandle_21_5_hNull;
    unsigned int linkType1 = 0;
    unsigned int linkType2 = 0;
    lambda_f072903c9f43c7a96682e3ea14407c08 kFindEnds = { hendpoint1, linkType1, hendpoint2, linkType2 };
    arSpline.pExtraList->ForEachPowerLink(kFindEnds);
    NiPointer<TESObjectREFR> spendPoint1;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint1, spendPoint1);
    NiPointer<TESObjectREFR> spendPoint2;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint2, spendPoint2);
    if (spendPoint1 && spendPoint2)
        bUpdated = UpdateSpline(apContext, arSpline, *spendPoint1, linkType1, *spendPoint2, linkType2);
    return bUpdated;
}
}   // namespace ns_SplineUtils_UpdateSpline_Workshop

// @f4 0x140201f70  shared/misc/Workshop.cpp:2224
namespace ns_Workshop_lambda_5d31bc06_operator_call {
// addr: 0x140201f70
// src: public symbol PC_PDB_2019 0x140201f70

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const void* const std_Func_impl_vftable_lambda_99b9e662;

void MemoryManager_UpdateInitState(char* apHeap, unsigned int* apInitFlag);
void* MemoryManager_Allocate(char* apHeap, size_t aSize, unsigned int aAlign, bool aAligned);

struct GridScatterTable;
struct GridSetShimFunctor;
void BSTScatterTableBase_ForEachImpl_lambda_0befc65d(const GridScatterTable* apTable, const GridSetShimFunctor& arFunctor);

struct FuncBaseBase
{
    const void* pVtbl;
    FuncBaseBase(const void* apVtbl) : pVtbl(apVtbl) {}
};

struct Callee
{
    const void* pCaptured0;
    const void* pCaptured1;
    Callee(const void* ap0, const void* ap1) : pCaptured0(ap0), pCaptured1(ap1) {}
};

struct FuncImpl : public FuncBaseBase
{
    Callee kCallee;
    void* pPad18;

    FuncImpl(const void* ap0, const void* ap1)
        : FuncBaseBase(&std_Func_impl_vftable_lambda_99b9e662)
        , kCallee(ap0, ap1)
    {}
};

struct FuncBase
{
    void* aStorage[3];
    FuncImpl* pImpl;

    FuncBase(const void* ap0, const void* ap1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* pMem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FuncImpl), 0, false);
        if (!pMem)
            std::_Xbad_alloc();
        pImpl = ::new (pMem) FuncImpl(ap0, ap1);
    }

    ~FuncBase()
    {
        if (pImpl)
        {
            typedef void (__fastcall *DeleteFn)(FuncImpl*, bool);
            DeleteFn fn = reinterpret_cast<DeleteFn>((*reinterpret_cast<void* const**>(pImpl))[4]);
            fn(pImpl, pImpl != static_cast<void*>(&aStorage[0]));
        }
    }
};

struct GridSetShimFunctor
{
    const void* pFunctor;
    GridSetShimFunctor(const void* apFunctor) : pFunctor(apFunctor) {}
};

struct GridScatterTable
{
    void* pUnknown;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        GridSetShimFunctor kShim(&arFunctor);
        BSTScatterTableBase_ForEachImpl_lambda_0befc65d(this, kShim);
    }
};

struct FuncRefWrapper
{
    const FuncBase* pFunc;
    FuncRefWrapper(const FuncBase& arFunc) : pFunc(&arFunc) {}
};

struct Grid
{
    void* pUnknown00;
    GridScatterTable kTable;

    void ForEach(const FuncBase& arFunc) const
    {
        FuncRefWrapper kWrapper(arFunc);
        kTable.ForEach(kWrapper);
    }
};

struct GridNode
{
    void* pNode;
    Grid* pGrid;
};

enum ForEachResult
{
    kContinue = 1
};

class Lambda
{
public:
    ForEachResult Workshop_lambda_5d31bc06_operator_call(const GridNode& arNode) const;
};

ForEachResult Lambda::Workshop_lambda_5d31bc06_operator_call(const GridNode& arNode) const
{
    Callee kCallee(&arNode, this);
    FuncBase kFunc(kCallee.pCaptured0, kCallee.pCaptured1);
    if (arNode.pGrid)
        arNode.pGrid->ForEach(kFunc);
    return kContinue;
}
}   // namespace ns_Workshop_lambda_5d31bc06_operator_call

// @f4 0x1402027b0  shared/misc/Workshop.cpp:2891
namespace ns_Workshop_lambda_37f697e8_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;              // the null handle value

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
int PowerUtils_GetLogicOperation(TESObjectREFR* reference);

// Captures of the visitor passed to ExtraDataList_ForEachPowerLink_lambda_f072903c.
struct Visitor
{
    Visitor(ObjectRefHandle& h1, uint32_t& l1, ObjectRefHandle& h2, uint32_t& l2) : hendpoint1(h1), linkType1(l1), hendpoint2(h2), linkType2(l2) {}
    ObjectRefHandle& hendpoint1;
    uint32_t& linkType1;
    ObjectRefHandle& hendpoint2;
    uint32_t& linkType2;
};
void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList* list, Visitor& visitor);

struct Owner
{
    ObjectRefHandle TESObjectREFR_GetHandle();
};

struct Target;
void AddUnique_TESObjectREFR_BSScrapArrayAllocator(Target& target, TESObjectREFR* const& reference);

// One node of the reference set (a free-list recycled scatter table).
struct SetNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SetNode* pNodes[7];           // 0x30
    int32_t used;                           // 0x68
};

struct NoOp
{
};

struct RefSet
{
    uint64_t unk00;
    uint32_t count;                         // 0x08
    uint32_t unk0C;
    SetNode* root;                // 0x10
    SetNode* freeList;            // 0x18

    bool BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet_BSTObjectArenaScrapAlloc_uint(SetNode* node, uint32_t& found, TESObjectREFR* const& key, NoOp& functor);

    void Free(SetNode* node)
    {
        node->pNodes[0] = freeList;
        node->used = 0;
        freeList = node;
    }

    void Remove(TESObjectREFR* const& key)
    {
        SetNode*& rootSlot = root;
        SetNode* node = rootSlot;
        if (node)
        {
            uint32_t found = 0;
            NoOp functor;
            bool removed = BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet_BSTObjectArenaScrapAlloc_uint(node, found, key, functor);
            if (found && node->used == 0 && node->pNodes[0])
            {
                rootSlot = node->pNodes[0];
                Free(node);
            }
            count -= removed;
        }
    }
};

struct Context
{
    Context(Owner*& o, int32_t& f, Target& t, RefSet& s) : owner(o), force(f), target(t), set(s) {}
    Owner*& owner;                // 0x00
    int32_t& force;                         // 0x08
    Target& target;               // 0x10
    RefSet& set;                  // 0x18

    uint32_t Workshop_lambda_37f697e8_operator_call(ObjectRefHandle ahChild, int aLinkType);
};


// The PDB names this <lambda_37f697e82a4d7a17db64f1eab3aa5d4f>::operator() (Workshop.cpp); a lambda cannot be named here.
uint32_t Context::Workshop_lambda_37f697e8_operator_call(ObjectRefHandle ahChild, int aLinkType)
{
    if (aLinkType == 2)
    {
        NiPointer<TESObjectREFR> spconnector;
        RefHandleManager::GetSmartPointer(ahChild, spconnector);
        TESObjectREFR* connector = spconnector.m_pObject;
        if (connector)
        {
            if (TESObjectREFR_IsSpline(connector))
            {
                uint32_t linkType1 = 0;
                ObjectRefHandle hendpoint2;
                uint32_t linkType2 = 0;
                ObjectRefHandle hendpoint1;
                ExtraDataList* list = spconnector.m_pObject->spExtraList.pPtr;
                Visitor visitor(hendpoint1, linkType1, hendpoint2, linkType2);
                ExtraDataList_ForEachPowerLink_lambda_f072903c(list, visitor);
                ObjectRefHandle& hendpoint = hendpoint1 == owner->TESObjectREFR_GetHandle() ? hendpoint2 : hendpoint1;
                NiPointer<TESObjectREFR> spoutputItem;
                RefHandleManager::GetSmartPointer(hendpoint, spoutputItem);
                TESObjectREFR* outputItem = spoutputItem;
                if (outputItem)
                {
                    int value = PowerUtils_GetLogicOperation(outputItem);
                    if (force || value)
                    {
                        TESObjectREFR* item = outputItem;
                        AddUnique_TESObjectREFR_BSScrapArrayAllocator(target, item);
                        TESObjectREFR* key = outputItem;
                        RefSet& tree = set;
                        SetNode*& rootSlot = tree.root;
                        SetNode* node = rootSlot;
                        if (node)
                        {
                            uint32_t found = 0;
                            NoOp functor;
                            bool removed = tree.BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet_BSTObjectArenaScrapAlloc_uint(node, found, key, functor);
                            if (found && node->used == 0 && node->pNodes[0])
                            {
                                rootSlot = node->pNodes[0];
                                node->pNodes[0] = tree.freeList;
                                node->used = 0;
                                tree.freeList = node;
                            }
                            tree.count -= removed;
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_37f697e8_operator_call

// @f4 0x1402050f0  shared/misc/Workshop.cpp:5162
namespace ns_Workshop_Budget_AddObject {
class NiAVObject;
class ActorValueInfo;

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};


template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class ActorValueOwner {
public:
    virtual void VFunc0();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void VFunc4();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class TESForm {
public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint16_t m_field18;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t m_sink30;
    uint64_t m_sink38;
    uint64_t m_sink40;
    uint64_t m_animHolder48;
    uint64_t m_keywordForm50;
    ActorValueOwner m_avOwner;

    NiAVObject* Get3D() {
        typedef NiAVObject* (*Get3DProc)(TESObjectREFR*);
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Get3DProc>(vtable[0x460 / 8])(this);
    }
};

class Actor : public TESObjectREFR {
public:
    bool IsImmobile() const;
};

struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};

class ActorValue {
public:
    uint64_t m_entries[123];
    const ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;
    const ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;
};


struct GeomVisitor {
    float* m_drawCount;
    uint32_t* m_triangleCount;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* apObject, GeomVisitor* apVisitor);

extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_TriangleCount;
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;

namespace Workshop {

bool IsMannequin(const TESObjectREFR* apObject);

namespace Budget {

// src: PC_PDB_2019 0x1402050f0
void AddObject(TESObjectREFR& arObject) {
    Actor* actor = (arObject.cFormType == 0x41) ? static_cast<Actor*>(&arObject) : 0;
    if (!actor || (actor->IsImmobile() && !IsMannequin(&arObject))) {
        uint32_t triangles = 0;
        NiAVObject* p3D = arObject.Get3D();

        float drawCount = 0.0f;
        GeomVisitor visitor;
        visitor.m_drawCount = &drawCount;
        visitor.m_triangleCount = &triangles;
        BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(p3D, &visitor);

        float rounded = static_cast<float>(static_cast<int32_t>(drawCount));
        if (!(rounded - drawCount >= 0.0f)) {
            rounded += 1.0f;
        }
        float clamped = 0.0f;
        if (rounded >= clamped) {
            clamped = rounded;
        }
        Workshop_Budget_DrawCount += static_cast<uint32_t>(static_cast<int64_t>(clamped));
        Workshop_Budget_TriangleCount += triangles;

        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (spworkshop) {
            const ActorValueInfo* triAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_TRIANGLES;
            spworkshop->m_avOwner.SetBaseActorValue(*triAV, static_cast<float>(Workshop_Budget_TriangleCount));
            const ActorValueInfo* drawAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_DRAWS;
            spworkshop->m_avOwner.SetBaseActorValue(*drawAV, static_cast<float>(Workshop_Budget_DrawCount));
        }
    }
}

} // namespace Budget
} // namespace Workshop
}   // namespace ns_Workshop_Budget_AddObject

// @f4 0x1402077d0  shared/misc/Workshop.cpp:9634
namespace ns_Workshop_SetSelectedEditItem {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class Actor;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    unsigned char pad_000c[4];
    void Set(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeGet3D[140];
        NiAVObject* (*Get3D)(TESObjectREFR*);
        void* beforeIsDead[51];
        bool (*IsDead)(Actor*,bool);
    };
    const Methods* methods() const { return *reinterpret_cast<const Methods* const*>(this); }
    NiAVObject* Get3D() { return methods()->Get3D(this); }
    char referenceComponents[0x90];
    OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
    bool IsDead(bool abNotEssential) { return methods()->IsDead(this,abNotEssential); }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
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
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
extern ObjectHandle Workshop_hPlacementItem, Workshop_hCurrentWorkshop;
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3A Workshop_EditItemLoc, Workshop_EditItemRot;
class VatsEffectControl { public: static void Disable(bool abClearTargets); };
extern void SetHightlightedItem(NiAVObject*);
extern void SetVATShaderColor(unsigned);
struct PickRefUpdateEvent {
    ObjectHandle Handle;
    bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
template<class T> class BSTEventSource { public: void Notify(const T&); };
namespace Workshop {
    bool IsReferenceWithinBuildableArea(const TESObjectREFR&,const TESObjectREFR&);
    bool WorkshopCanScrapRef(const TESObjectREFR&,bool);
    bool WorkshopCanSelectRef(const TESObjectREFR&);
    void HighlightAssignedReferences(Actor&);
    template<class T> BSTEventSource<T>& QSource();

// src: PC_PDB_2019 0x1402077d0
void SetSelectedEditItem(ObjectHandle ahRef) {
    if (ahRef.iBits == Workshop_hPlacementItem.iBits)
        return;
    Workshop_hPlacementItem = ahRef;
    NiPointer<TESObjectREFR> spref;
    ReferenceHandles::GetSmartPointer(Workshop_hPlacementItem, spref);
    VatsEffectControl::Disable(true);
    const NiPoint3 origin = NiPoint3_ZERO;
    Workshop_EditItemLoc.Set(origin);
    Workshop_EditItemRot.Set(origin);
    unsigned highlight = 0;
    if (spref.m_pObject && spref.m_pObject->Get3D()) {
        SetHightlightedItem(spref.m_pObject->Get3D());
        Workshop_EditItemLoc.Set(spref.m_pObject->data.Location);
        Workshop_EditItemRot.Set(spref.m_pObject->data.Angle);
        NiPointer<TESObjectREFR> spworkshop;
        ReferenceHandles::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (IsReferenceWithinBuildableArea(*spworkshop.m_pObject,*spref.m_pObject) &&
            WorkshopCanScrapRef(*spref.m_pObject,false) && !WorkshopCanSelectRef(*spref.m_pObject))
            highlight = 5;
    }
    SetVATShaderColor(highlight);
    if (spref.m_pObject) {
        const unsigned actorCharacter = 0x41;
        Actor* actor = spref.m_pObject->cFormType == actorCharacter ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (actor && !actor->IsDead(true))
            HighlightAssignedReferences(*actor);
    }
    PickRefUpdateEvent tempEvent;
    tempEvent.Handle = Workshop_hPlacementItem;
    tempEvent.ActivateDistChange = false;
    tempEvent.ConnectionTypeChange = false;
    tempEvent.HasChanged = true;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
}
}
}   // namespace ns_Workshop_SetSelectedEditItem

// @f4 0x140208430  shared/misc/Workshop.cpp:10262
namespace ns_Workshop_FindLocation {
struct TESObjectREFR;


struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
    NiPointer(T* p) : object(p) {}
    ~NiPointer() {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }
    operator T*() const { return object; }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern const BGSKeyword* Workshop_WorkshopLocationLinkKeyword_pForm;

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& outRef);
extern BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* ref);
extern BGSLocation* BGSLocation_FindLocationWithKeyword(BGSLocation* loc, const BGSKeyword* keyword);

static inline NiPointer<TESObjectREFR> GetWorkshopRef() {
    TESObjectREFR* ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, ptr);
    return NiPointer<TESObjectREFR>(ptr);
}

namespace Workshop {
    const BGSLocation* FindLocation();
}

// src: PC_PDB_2019 0x140208430
const BGSLocation* Workshop::FindLocation()
{
    NiPointer<TESObjectREFR> ref = GetWorkshopRef(); if (ref && TESObjectREFR_GetCurrentLocation(ref)) { return BGSLocation_FindLocationWithKeyword(TESObjectREFR_GetCurrentLocation(ref), Workshop_WorkshopLocationLinkKeyword_pForm); } return 0;
}
}   // namespace ns_Workshop_FindLocation

// @f4 0x1402084c0  shared/misc/Workshop.cpp:8075
namespace ns_Workshop_ScrapReference {
class ActorValueInfo;
class TESObjectREFR;
class ActorValue {
public:
  char entries[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation, *powerRequired;
};
class TESBoundObject {
public:
  char header[0x1a];
  unsigned char cFormType;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(unsigned v = BSUntypedPointerHandle_21_5_hNull) : value(v) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis() throw();
  long m_uiRefCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 1023))
      DeleteThis();
  }
};
class KeywordBase {
public:
  virtual ~KeywordBase();
  virtual bool HasKeyword(BGSKeyword *, void *) const throw();
};
class ValueOwner {
public:
  virtual ~ValueOwner();
  virtual float GetValue(ActorValueInfo *) const throw();
  virtual void Other();
  virtual float GetBaseValue(ActorValueInfo *) const throw();
};
class TESObjectREFR : public TESForm, public NiRefObject {
public:
  struct Methods {
    void *beforeDisable[0xb0];
    void (*Disable)(TESObjectREFR *);
    void *beforeDead[15];
    bool (*IsDead)(TESObjectREFR *, bool);
  };
  Methods *MethodsTable() { return *reinterpret_cast<Methods **>(this); }
  char animation[0x50 - 0x30];
  KeywordBase keywords;
  ValueOwner values;
  char reference[0xe0 - 0x60];
  TESBoundObject *baseObject;
  char loaded[0x18];
  ExtraDataList *spExtraList;
  float GetValue(ActorValueInfo *v) const { return values.GetValue(v); }
  float GetBaseValue(ActorValueInfo *v) const { return values.GetBaseValue(v); }
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *p;
  NiPointer() : p(0) {}
  NiPointer(T *ref) : p(ref) {
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
  }
  NiPointer(const NiPointer &other) : p(other.p) {
    if (p)
      _InterlockedIncrement(&p->m_uiRefCount);
  }
  void Set(T *v) {
    T *old = p;
    if (old != v) {
      if (v)
        _InterlockedIncrement(&v->m_uiRefCount);
      p = v;
      if (old)
        old->Release();
    }
  }
  ~NiPointer() {
    if (p)
      p->Release();
  }
};
struct HandleEntry {
  unsigned state;
  NiRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->m_uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.p->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.p != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    HandleInterface;
template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};
typedef BSPointerHandleSmartPointer<
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
    RefrPtr;
template <class T, class V> struct BSTTuple {
  T first;
  V second;
};
typedef BSTTuple<TESBoundObject *, unsigned> Reward;
class ExtraPtr {
public:
  ExtraDataList *p;
  ExtraPtr() : p(0) {}
  ExtraPtr(const ExtraPtr &v) : p(v.p) {}
};
extern Handle Workshop_hCurrentWorkshop;
extern BGSKeyword *Workshop_WorkshopContainerLinkKeyword_pForm, *Workshop_WorkshopItemKeyword_pForm, *Workshop_WorkshopKeyword_pForm;
extern const char *Workshop_sWorkshopContainerContentsTransferred_uValue_str;
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR *, TESBoundObject *, ExtraPtr, unsigned,
                          TESObjectREFR *, const INSTANCE_FILTER *,
                          const TESObjectREFR *) throw();
extern void ExtraDataList_SetItemDropper(ExtraDataList *, Handle) throw();
extern BSSimpleList<Handle> *ExtraDataList_GetDroppedItemList(ExtraDataList *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern class TESObjectREFR *TESObjectREFR_GetLinkedRef(TESObjectREFR const *self,
                                          class BGSKeyword *apKeyword) throw();
extern bool Workshop_IsMannequin(class TESObjectREFR const *apItem) throw();
extern bool Workshop_IsDeadActor(class TESObjectREFR const *apItem) throw();
extern int TESObjectREFR_GetInventoryCount(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount) throw();
extern class Actor *Workshop_GetAshpileActor(class TESObjectREFR *apItem) throw();
extern void ExtraDataList_RemoveDroppedItemList(ExtraDataList *self) throw();
extern void TESObjectREFR_RemoveAllItems(TESObjectREFR *self,
                          class TESObjectREFR *apOtherContainer,
                          int aeReason) throw();
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern void *Workshop_QSource_Workshop_ItemScrappedEvent() throw();
extern void BSTEventSource_Workshop_ItemScrappedEvent_Notify(void *self, void *arEvent) throw();
extern void Workshop_FinishDestroyItem(void *arContext, void *arspRefr,
                          bool aRemovingAttachedWire) throw();
extern bool Workshop_FreeBuild() throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();
extern void Workshop_FindAndRemoveHolotapeFromTerminal(class TESObjectREFR &arRef) throw();
extern class TESObjectREFR *ExtraDataList_GetLinkedRef(ExtraDataList const *self,
                                          class BGSKeyword *apKeyword,
                                          bool abWarn) throw();
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, class TESObjectREFR *apRef,
                          class BGSKeyword *apKeyword) throw();
extern class BGSLocationRefType *
TESObjectREFR_GetBaseLocationRefType(TESObjectREFR const *self) throw();
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self) throw();
extern void BGSLocation_AddNewSpecialRef(BGSLocation *self, class TESObjectREFR *apRef,
                          class BGSLocationRefType *apLRT) throw();
extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self) throw();
extern class ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();
extern void Workshop_CalculatePowerRating(class TESObjectREFR const &arWorkshop) throw();
extern void Workshop_RecalculateResources(class TESObjectREFR &arWorkshop) throw();
extern void Workshop_Budget_RemoveObject(class TESObjectREFR &arObject) throw();
extern void *Workshop_QSource_Workshop_ItemDestroyedEvent() throw();
extern void BSTEventSource_Workshop_ItemDestroyedEvent_Notify(void *self, void *arEvent) throw();
extern void Workshop_DeleteWorkshopItem(class TESObjectREFR *apRefr) throw();
extern void VatsEffectControl_Disable(bool abClearTargets) throw();
extern void Workshop_RefillSharedWorkshopContainer() throw();
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *p;
    Iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &v) const { return p != v.p; }
    void operator++() { ++p; }
  };
  Iterator begin() { return !size ? 0 : static_cast<T *>(data); }
  Iterator end() { return !size ? 0 : static_cast<T *>(data) + size; }
};
typedef BSTArray<Reward, BSTArrayHeapAllocator> Rewards;
class ScrapRewards : public BSTArray<Reward, BSScrapArrayAllocator> {
public:
  ScrapRewards() { BSTArrayBase_ctor(this); }
  ~ScrapRewards() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct CollectRewards {
  ScrapRewards &rewards;
};
extern void Workshop_ForEachScrapRewardItem_lambda_36dd993d(TESObjectREFR *, unsigned, CollectRewards &) throw();
static inline float GetRequiredPower(TESObjectREFR *ref) {
  return ref->GetValue(BSTSingletonImplicit_ActorValue_QInstance().powerRequired);
}
static inline float GetRadiatedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(BSTSingletonImplicit_ActorValue_QInstance().powerRadiation);
}
static inline float GetGeneratedPower(TESObjectREFR *ref) {
  return ref->GetBaseValue(BSTSingletonImplicit_ActorValue_QInstance().powerGenerated);
}
namespace Workshop {
struct ContextData;
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemDestroyedEvent(TESObjectREFR *w, TESObjectREFR *i)
      : workshop(w), item(i) {}
};
struct ItemScrappedEvent {};
// src: PC_PDB_2019 0x1402084c0
void ScrapReference(const ContextData &arContext, RefrPtr &arspScrapRef,
                    Rewards *apRewardsA) {
  NiPointer<TESObjectREFR> spworkshop;
  HandleInterface::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
  NiPointer<TESObjectREFR> spworkshopContainer;

  if (spworkshop.p) {
    if (spworkshop.p->baseObject->cFormType == 0x1f) {
      HandleInterface::GetSmartPointer(spworkshop.p->GetHandle(),
                                       spworkshopContainer);
    } else {
      TESObjectREFR *linked = TESObjectREFR_GetLinkedRef(spworkshop.p, Workshop_WorkshopContainerLinkKeyword_pForm);
      spworkshopContainer.Set(linked);
    }
    if (spworkshopContainer.p &&
        (Workshop_IsMannequin(arspScrapRef.p) || Workshop_IsDeadActor(arspScrapRef.p) ||
         arspScrapRef.p->baseObject->cFormType == 0x1f) &&
        TESObjectREFR_GetInventoryCount(arspScrapRef.p, true, false)) {
      TESObjectREFR *item = arspScrapRef.p;
      Actor *ash = Workshop_GetAshpileActor(item);
      if (ash)
        item = ash;
      BSSimpleList<Handle> *list = ExtraDataList_GetDroppedItemList(item->spExtraList);
      if (list) {
        auto node = list;
        while (node && (node->m_pkNext || node->m_item.value)) {
          NiPointer<TESObjectREFR> spdropref;
          HandleInterface::GetSmartPointer(
              static_cast<const Handle &>(node->m_item), spdropref);
          if (spdropref.p)
            ExtraDataList_SetItemDropper(spdropref.p->spExtraList, Handle());
          node = node->m_pkNext;
        }
        ExtraDataList_RemoveDroppedItemList(item->spExtraList);
      }
      TESObjectREFR_RemoveAllItems(item, spworkshopContainer.p, IRR_NONE);
      if (Workshop_sWorkshopContainerContentsTransferred_uValue_str && *Workshop_sWorkshopContainerContentsTransferred_uValue_str)
        SendHUDMessage_ShowHUDMessage(Workshop_sWorkshopContainerContentsTransferred_uValue_str, 0, true, true);
    }
  }
  arspScrapRef.p->MethodsTable()->Disable(arspScrapRef.p);
  ItemScrappedEvent scrapped;
  BSTEventSource_Workshop_ItemScrappedEvent_Notify(Workshop_QSource_Workshop_ItemScrappedEvent(), &scrapped);
  Workshop_FinishDestroyItem((void *)&arContext, &arspScrapRef, false);
  if (spworkshopContainer.p) {
    if (!Workshop_FreeBuild()) {
      if (apRewardsA) {
        for (const auto &entry : *apRewardsA)
          TESObjectREFR_AddInventoryItem(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      } else {
        ScrapRewards rewardsA;
        TESObjectREFR *item = arspScrapRef.p;
        if (!Workshop_FreeBuild()) {
          CollectRewards collect = {rewardsA};
          Workshop_ForEachScrapRewardItem_lambda_36dd993d(item, 0, collect);
        }
        for (const auto &entry : rewardsA)
          TESObjectREFR_AddInventoryItem(spworkshopContainer.p, entry.first, ExtraPtr(),
                        entry.second, 0, 0, 0);
      }
    }
    Workshop_FindAndRemoveHolotapeFromTerminal(*arspScrapRef.p);
  }
  TESObjectREFR *item = arspScrapRef.p;
  Actor *actor = item->cFormType == 0x41 ? static_cast<Actor *>(item) : 0;
  bool canUnlink = true;
  if (actor)
    canUnlink = !item->MethodsTable()->IsDead(item, true);
  if (canUnlink) {
    TESObjectREFR *linked =
        ExtraDataList_GetLinkedRef(item->spExtraList, Workshop_WorkshopItemKeyword_pForm, true);
    if (linked && Workshop_WorkshopKeyword_pForm &&
        linked->keywords.HasKeyword(Workshop_WorkshopKeyword_pForm, 0)) {
      item = arspScrapRef.p;
      TESObjectREFR_SetLinkedRef(item, 0, Workshop_WorkshopItemKeyword_pForm);
      if (spworkshop.p && TESObjectREFR_GetBaseLocationRefType(item))
        BGSLocation_AddNewSpecialRef(TESObjectREFR_GetCurrentLocation(spworkshop.p), item, 0);
    }
  }
  if (spworkshop.p &&
      (TESObjectREFR_IsSpline(arspScrapRef.p) || GetRequiredPower(arspScrapRef.p) > 0 ||
       GetRadiatedPower(arspScrapRef.p) > 0 ||
       GetGeneratedPower(arspScrapRef.p) > 0)) {
    Workshop_CalculatePowerRating(*spworkshop.p);
    Workshop_RecalculateResources(*spworkshop.p);
  }
  Workshop_Budget_RemoveObject(*arspScrapRef.p);
  {
    ItemDestroyedEvent event(spworkshop.p, arspScrapRef.p);
    BSTEventSource_Workshop_ItemDestroyedEvent_Notify(Workshop_QSource_Workshop_ItemDestroyedEvent(), &event);
  }
  Workshop_DeleteWorkshopItem(arspScrapRef.p);
  VatsEffectControl_Disable(true);
  Workshop_RefillSharedWorkshopContainer();
}
} // namespace Workshop
}   // namespace ns_Workshop_ScrapReference

// @f4 0x140208ab0  shared/misc/Workshop.cpp:9920
namespace ns_Workshop_ToggleDropMode {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESBoundObject;
class BGSInventoryList;



// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown_SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceX)
    void SetAngleOnReferenceX(float afAngle);
    // src: f4decomp_symbols.json (TESObjectREFR::SetAngleOnReferenceY)
    void SetAngleOnReferenceY(float afAngle);

    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown_SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Whether workshop items are dropped instead of placed.
extern bool Workshop_bDropMode;

// The workshop item being placed.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;

namespace Workshop {
void ToggleDropMode();
}

// Switches drop mode and levels the item being placed.
// src: PC_PDB_2019 0x140208ab0
void Workshop::ToggleDropMode()
{
    Workshop_bDropMode = !Workshop_bDropMode;
    NiPointer<TESObjectREFR> spworkshopItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spworkshopItem);
    if (spworkshopItem) {
        spworkshopItem->SetAngleOnReferenceX(0.0f);
        spworkshopItem->SetAngleOnReferenceY(0.0f);
    }
}
}   // namespace ns_Workshop_ToggleDropMode

// @f4 0x140208b30  shared/misc/Workshop.cpp:9951
namespace ns_Workshop_HighlightPowerConnections {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle { public: uint32_t m_uiHandleValue; };






template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};



class GridCellArray
{
public:
    GridCell* Get(uint32_t x, uint32_t y) const;
    char pad[0x10];
    uint32_t length;            // 0x10
};

struct TES
{
    char pad[0x18];
    GridCellArray* gridCells;   // 0x18
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hFirstPowerConnection;
extern TES* tes_2;

struct HighlightConnectionsFunc
{
    NiPointer<TESObjectREFR>* sproot;
};

void TESObjectCELL_ForEachReference_lambda_d1f6400f(TESObjectCELL* cell, HighlightConnectionsFunc* func);

namespace Workshop { void HighlightPowerConnections(TESObjectCELL* apCell); }

// src: PC_PDB_2019 0x140208b30
void Workshop::HighlightPowerConnections(TESObjectCELL* apCell)
{
    NiPointer<TESObjectREFR> sproot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hFirstPowerConnection, sproot);
    HighlightConnectionsFunc highlightConnectionsFunc = { &sproot };
    if (apCell && (apCell->sCellFlags & 1))
    {
        TESObjectCELL_ForEachReference_lambda_d1f6400f(apCell, &highlightConnectionsFunc);
    }
    else
    {
        GridCellArray* grid = tes_2->gridCells;
        for (uint32_t x = 0; x < grid->length; ++x)
        {
            for (uint32_t y = 0; y < grid->length; ++y)
            {
                TESObjectCELL* cell = grid->Get(x, y)->pCell;
                if (cell && cell->cCellState == 8)
                    TESObjectCELL_ForEachReference_lambda_d1f6400f(cell, &highlightConnectionsFunc);
            }
        }
    }
}
}   // namespace ns_Workshop_HighlightPowerConnections

// @f4 0x14020b6e0  shared/misc/Workshop.cpp:13568
namespace ns_Workshop_CancelActiveEdit {

class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};




extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int INDEX_BITS, int AGE_SHIFT> class BSUntypedPointerHandle {};

template <class T, class T_Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle() : m_handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t m_handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;


template <class T, class T_Manager> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;


template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item);


template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }
    operator T*() const { return m_ptr; }

    T* m_ptr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    void SetAngleOnReference(const NiPoint3& angle);
    void SetLocationOnReference(const NiPoint3& location);
    void SetAngleOnReferenceZ(float angleZ);
    ObjectRefHandle GetHandle();
    void GetTransform(NiTransform& transform) const;

    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> extraList;
};

class DynamicNavmesh;
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;

class DynamicNavmesh {
public:
    static DynamicNavmesh* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_DynamicNavmesh; }
    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const ref, const NiTransform& transform, uint8_t layer);
};

class VatsEffectControl {
public:
    static void Disable(bool instant);
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

struct RefFoundFunctor {
    bool* found;
    uint32_t* count;
};

void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(ExtraDataList* list, RefFoundFunctor& functor, TESForm* form);

namespace Workshop {
struct ContextData;

struct PlacementItemData {
    void Clear();
};

struct ItemMovedEvent {
    ItemMovedEvent(TESObjectREFR* workshop, TESObjectREFR* item) : workshopRef(workshop), itemRef(item) {}

    NiPointer<TESObjectREFR> workshopRef;
    NiPointer<TESObjectREFR> itemRef;
};

template <class Event> BSTEventSource<Event>& QSource();

bool UpdateAttachedSplines(const ContextData& context, TESObjectREFR* ref);
void CheckSnappedPowerConnections(const ContextData& context, TESObjectREFR& ref, const PlacementItemData& item);
bool PlaceCurrentReference(const ContextData& context);
void RevertMovingStackedItems();
uint8_t GetNavmeshLayer(TESObjectREFR* const ref);
void SetFurnitureUsed(TESObjectREFR& ref, bool used);
void CancelActiveEdit(const ContextData& context);
}  // namespace Workshop

extern bool Workshop_bSplineIntersecting;
extern bool Workshop_InternalPlacementStatus;
extern bool Workshop_bActiveEdit;
extern bool Workshop_MultiSelect;
extern uint32_t Workshop_LastPlacedSplineConnectionType;
extern uint32_t Workshop_EditSplineConnectionType;
extern uint32_t Workshop_CurrentPowerConnectionType;
extern uint32_t Workshop_FirstPowerConnectionType;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionAndMakeStaticItemsA;
extern TESForm* WorkshopStackedItemParentObject_pForm;
extern ObjectRefHandle Workshop_hPlacementItem;
extern uint32_t Workshop_hLastPlacedSplineMarker;
extern uint32_t Workshop_hEditSplineConnection;
extern uint32_t Workshop_hCurrentPowerConnection;
extern uint32_t Workshop_hFirstPowerConnection;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern NiPoint3 Workshop_EditItemLoc;
extern NiPoint3 Workshop_EditItemRot;
extern NiPoint3 Workshop_PlacementItemTranslLS;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14020b6e0
void Workshop::CancelActiveEdit(const ContextData& arContext)
{
    Workshop_InternalPlacementStatus = false;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(Workshop_hPlacementItem, spref);
    if (spref && Workshop_hPlacementItem.m_handle != BSUntypedPointerHandle_21_5_hNull && Workshop_bActiveEdit) {
        if (!Workshop_MultiSelect) {
            if (!spref->IsSpline()) {
                spref->SetAngleOnReference(Workshop_EditItemRot);
                float angleZ = Workshop_EditItemRot.z;
                spref->SetLocationOnReference(Workshop_EditItemLoc);
                spref->SetAngleOnReferenceZ(angleZ);
                AddUnique(Workshop_UpdatePositionAndMakeStaticItemsA, spref->GetHandle());
                UpdateAttachedSplines(arContext, spref);
                CheckSnappedPowerConnections(arContext, *spref, Workshop_CurrentPlacementItemData);
            } else {
                Workshop_bSplineIntersecting = false;
                Workshop_hCurrentPowerConnection = Workshop_hEditSplineConnection;
                Workshop_CurrentPowerConnectionType = Workshop_EditSplineConnectionType;
                Workshop_hFirstPowerConnection = Workshop_hLastPlacedSplineMarker;
                Workshop_FirstPowerConnectionType = Workshop_LastPlacedSplineConnectionType;
                PlaceCurrentReference(arContext);
            }
        }
        bool found;
        memset(&found, 0, sizeof(found));
        uint32_t count = 0;
        if (WorkshopStackedItemParentObject_pForm) {
            ExtraDataList* list = spref->extraList;
            RefFoundFunctor functor = {&found, &count};
            ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(list, functor, WorkshopStackedItemParentObject_pForm);
        }
        RevertMovingStackedItems();
        Workshop_MultiSelect = false;
        NiTransform parentXF;
        spref->GetTransform(parentXF);
        DynamicNavmesh::GetSingleton()->UpdateNavmeshTransformsForObject(spref, parentXF, GetNavmeshLayer(spref));
        SetFurnitureUsed(*spref, false);
        Workshop_hPlacementItem.m_handle = BSUntypedPointerHandle_21_5_hNull;
        NiPointer<TESObjectREFR> spworkshop;
        RefHandleManager::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (spworkshop) {
            ItemMovedEvent event(spworkshop, spref);
            QSource<ItemMovedEvent>().Notify(event);
        }
    }
    Workshop_PlacementItemTranslLS.x = NiPoint3_ZERO.x;
    Workshop_PlacementItemTranslLS.z = NiPoint3_ZERO.z;
    Workshop_PlacementItemTranslLS.y = 300.0f;
    VatsEffectControl::Disable(true);
    Workshop_CurrentPlacementItemData.Clear();
    Workshop_bActiveEdit = false;
}
}   // namespace ns_Workshop_CancelActiveEdit

// @f4 0x14020e1f0  shared/misc/Workshop.cpp:5715
namespace ns_Workshop_DestroySharedWorkshopContainer {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESBoundObject;
class BGSInventoryList;



// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown_SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown_SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The container that workshop items share.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hSharedWorkshopContainer;

// src: f4decomp_symbols.json (SetReferenceWantsDelete)
void SetReferenceWantsDelete(TESObjectREFR* apRef, bool abWantsDelete);

// Deletes objects when it is safe to.  src: f4decomp_symbols.json (DeferredDeleter::Add)
namespace DeferredDeleter {
void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef);
}

namespace Workshop {
void DestroySharedWorkshopContainer();
}

// Marks the shared workshop container for deletion and queues it for the deferred deleter.
// src: PC_PDB_2019 0x14020e1f0
void Workshop::DestroySharedWorkshopContainer()
{
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hSharedWorkshopContainer, spcontainer);
    if (spcontainer) {
        SetReferenceWantsDelete(spcontainer, true);
        DeferredDeleter::Add(Workshop_hSharedWorkshopContainer);
    }
}
}   // namespace ns_Workshop_DestroySharedWorkshopContainer

// @f4 0x14020e390  shared/misc/Workshop.cpp:5811
namespace ns_Workshop_ProcessResourceRecalculations {

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator : BSTArrayIteratorBase {
    iterator(T *apCurrent) : pCurrent(apCurrent) {}
    T &operator*() const { return *pCurrent; }
    iterator &operator++() {
      ++pCurrent;
      return *this;
    }
    bool operator!=(const iterator &arRhs) const { return pCurrent != arRhs.pCurrent; }
    T *pCurrent;
  };
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return iterator(last);
  }
  void Clear() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
};


extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern BSTArray<ObjectRefHandle> Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float appTimer_fDelta;
extern ObjectRefHandle Workshop_RecalculateResourcesCurrentlyProcessing;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

namespace Workshop {
void RecalculateResources(TESObjectREFR &arWorkshop);

// src: PC_PDB_2019 0x14020e390
void ProcessResourceRecalculations() {
  Workshop_RecalculateResourcesALock.LockForWrite();
  if (Workshop_RecalculateResourcesA.size) {
    if (Workshop_RecalculateResourcesTimer > 0.0f) {
      Workshop_RecalculateResourcesTimer -= appTimer_fDelta;
      Workshop_RecalculateResourcesALock.UnlockWrite();
      return;
    }
    for (ObjectRefHandle &rHandle : Workshop_RecalculateResourcesA) {
      NiPointer<TESObjectREFR> spworkshop;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle, spworkshop);
      if (spworkshop) {
        Workshop_RecalculateResourcesCurrentlyProcessing = rHandle;
        RecalculateResources(*spworkshop);
        Workshop_RecalculateResourcesCurrentlyProcessing = BSUntypedPointerHandle_21_5_hNull;
      }
    }
    Workshop_RecalculateResourcesA.Clear();
    Workshop_RecalculateResourcesTimer = 0.0f;
  }
  Workshop_RecalculateResourcesALock.UnlockWrite();
}
} // namespace Workshop
}   // namespace ns_Workshop_ProcessResourceRecalculations

// @f4 0x14020e5d0  shared/misc/Workshop.cpp:5862
namespace ns_Workshop_QueueDropUnsupportedItem {
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    RefHandle GetHandle() throw();
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
};
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> >&, NiPointer<T>&) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5>>& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *p;
  BSTArrayIterator(T *a) throw() : p(a) {}
  bool operator!=(const BSTArrayIterator &o) const throw() { return p != o.p; }
  BSTArrayIterator &operator++() throw() {
    ++p;
    return *this;
  }
  T &operator*() const throw() { return *p; }
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(this->data); }
    BSTArrayIterator<T> begin() const { T* p = buffer(); if (!size) p = 0; return p; }
    BSTArrayIterator<T> end() const { T* p = 0; if (size) p = buffer() + size; return p; }
    unsigned Find(const T& value) const {
        unsigned found = ~0u;
        unsigned i = 0;
        if (size) {
            const T* cursor = buffer();
            do {
                if (found != ~0u) break;
                if (cursor->handle == value.handle) found = i;
                ++cursor;
            } while (++i < size);
        }
        return found;
    }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        unsigned index = AddUninitialized(alloc, this->capacity, sizeof(T));
        new (buffer() + index) T(value);
    }
    void Insert(unsigned index, const T& value) {
        BSTArrayAllocatorFunctor<A> alloc(this);
        if (InsertUninitialized(alloc, buffer(), this->capacity, index, sizeof(T)))
            new (buffer() + index) T(value);
    }
};
extern BSSpinLock Workshop_UnsupportedItemsALock;
extern BSTArray<RefHandle,BSTArrayHeapAllocator> Workshop_DropUnsupportedItemsA;
namespace Workshop {
// src: PC_PDB_2019 0x14020e5d0
void QueueDropUnsupportedItem(TESObjectREFR& arChild) {
    BSAutoLock<BSSpinLock> guard(Workshop_UnsupportedItemsALock);
    if (Workshop_DropUnsupportedItemsA.size && Workshop_DropUnsupportedItemsA.Find(arChild.GetHandle()) == -1) {
        float height = arChild.location.z;
        unsigned index = 0;
        for (RefHandle& item : Workshop_DropUnsupportedItemsA) {
            NiPointer<TESObjectREFR> spitem;
            BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(item, spitem);
            if (spitem.ptr && !(height > spitem.ptr->location.z)) {
                Workshop_DropUnsupportedItemsA.Insert(index, arChild.GetHandle());
                return;
            }
            ++index;
        }
    }
    Workshop_DropUnsupportedItemsA.Add(arChild.GetHandle());
}
}
}   // namespace ns_Workshop_QueueDropUnsupportedItem

// @f4 0x14020eb30  shared/misc/Workshop.cpp:5978
namespace ns_Workshop_RevertMovingStackedItems {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetAngleOnReference(const NiPoint3 &arPoint);
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReferenceZ(float afz);
  BSPointerHandle<TESObjectREFR> GetHandle();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  char itemData[0x48];
  RefHandle hItem;
  char pad[0xc];
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern HeapArray<RefHandle> Workshop_MovingStackedWiresA;
extern HeapArray<RefHandle> Workshop_UpdatePositionAndMakeStaticItemsA;
extern unsigned AddUnique_BSPointerHandle_TESObjectREFR(HeapArray<RefHandle> &arArray, const RefHandle &arValue);

namespace Workshop {
void SetFurnitureUsed(TESObjectREFR &arFurniture, bool aUsed);
void RevertMovingStackedItems();
}

// src: PC_PDB_2019 0x14020eb30
void Workshop::RevertMovingStackedItems() {
  for (MovingStackedItem &item : Workshop_MovingStackedItemsA) {
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      spitemRef->SetAngleOnReference(item.angle);
      float fz = item.angle.z;
      spitemRef->SetLocationOnReference(item.location);
      spitemRef->SetAngleOnReferenceZ(fz);
      AddUnique_BSPointerHandle_TESObjectREFR(Workshop_UpdatePositionAndMakeStaticItemsA, spitemRef->GetHandle());
      SetFurnitureUsed(*spitemRef, false);
    }
  }
  Workshop_MovingStackedItemsA.Clear();
  for (RefHandle &handle : Workshop_MovingStackedWiresA) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    if (spitem)
      spitem->Enable(true);
  }
  Workshop_MovingStackedWiresA.Clear();
}
}   // namespace ns_Workshop_RevertMovingStackedItems

// @f4 0x140210480  shared/misc/Workshop.cpp:6398
namespace ns_Workshop_lambda_9dd53f43_operator_call {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x47];
    uint32_t* m50;
    uint8_t pad58[0x8];
    uint32_t m60;
    uint8_t pad64[0x4];
    float fCapacity;
    float fLoad;

    bool empty() const { return m60 == 0; }
    uint32_t* begin() const { return empty() ? 0 : m50; }
    uint32_t* end() const { return empty() ? 0 : m50 + m60; }
};

struct Object4
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this(bool);
};

extern unsigned char std_Func_impl_vftable_lambda_8ecb0e8b[];
void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(void*);
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(void*, void*, void*);
void* TESForm_GetFormByNumericID(int);
void BSTScatterTableBase_ForEachImpl_BSTSet(void*, void*);
void BSTBTreePolicy_IterateNode_lambda_7d192be0(void*, void*);
void BSTBTreePolicy_IterateNode_lambda_da5f5823(void*, void*);
void PowerUtils_PowerGrid_GatherAndCachePowered(void*, void*);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

struct SetT
{
    void* m0;
    int m8;
    int mc;
    void* m10;
    void* m18;

    SetT()
    {
        BSTObjectArenaScrapAllocBase_ctor(this);
        m8 = 0;
        mc = 6;
        m10 = 0;
        m18 = 0;
        Object* entry = (Object*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
        entry->m68 = 0;
        entry->m30 = 0;
        m10 = entry;
    }

    ~SetT()
    {
        BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(this);
    }
};

struct FnObj
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

struct Lambda
{
    void* m0;

    int Workshop_lambda_9dd53f43_operator_call(Object2* apGrid) const;
};

int Lambda::Workshop_lambda_9dd53f43_operator_call(Object2* apGrid) const
{
    if (apGrid != 0)
    {
        SetT poweredBeforeSet;
        FnObj functor;
        void* form;
        void* func;
        for (uint32_t id : *apGrid)
        {
            form = TESForm_GetFormByNumericID(id);
            if (form != 0)
            {
                BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&poweredBeforeSet, &form, &form);
            }
        }
        functor.m0 = std_Func_impl_vftable_lambda_8ecb0e8b;
        apGrid->fCapacity = 0.0f;
        apGrid->fLoad = 0.0f;
        functor.m8 = apGrid;
        functor.m18 = &functor;
        form = &functor;
        BSTScatterTableBase_ForEachImpl_BSTSet(&apGrid->m8, &form);
        if (functor.m18 != 0)
        {
            ((Object4*)functor.m18)->_Delete_this(functor.m18 != (void*)&functor);
        }
        SetT poweredAfterSet;
        PowerUtils_PowerGrid_GatherAndCachePowered(apGrid, &poweredAfterSet);
        form = m0;
        void* node = poweredBeforeSet.m10;
        functor.m0 = &poweredAfterSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            BSTBTreePolicy_IterateNode_lambda_da5f5823(node, &func);
        }
        node = poweredAfterSet.m10;
        functor.m0 = &poweredBeforeSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            BSTBTreePolicy_IterateNode_lambda_7d192be0(node, &func);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_9dd53f43_operator_call

// @f4 0x1402118e0  shared/misc/Workshop.cpp:7057
namespace ns_Workshop_lambda_73129c84_operator_call {
// src: modding community, form type IDs
enum WorkshopFormType {
    Keyword = 4,
    FormList = 0x5e,
    ConstructibleObject = 0x8f
};

namespace BSContainer {
// src: PC_PDB_2019, container callback result
enum ForEachResult { Stop, Continue };
}



// src: RTTI and shared array layout
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }

    // src: PC_PDB_2019, visit the elements until the callback stops
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor) const
    {
        for (auto current = begin(), last = end(); current != last; ++current) {
            if (visitor(*current) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    // src: reasoned name, append an element to the heap array
    void Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* slot = static_cast<T*>(data) + index;
            if (slot)
                *slot = item;
        }
    }
};

struct BGSHotloadCompletedEvent;
class TESObjectList;


// src: modding community, partial layout through the constructible object array
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[ConstructibleObject + 1];
};

namespace Workshop {
// src: PC_PDB_2019 class name, members named for their use in the menu tree
class WorkshopMenuNode {
public:
    WorkshopMenuNode();
    ~WorkshopMenuNode();
    bool CheckForValidChildren(BGSListForm* list);

    // src: reasoned names, node allocation and destruction use the default heap
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* storage)
    {
        MemoryManager::Instance().Deallocate(storage, false);
    }

    TESForm* keyword;
    WorkshopMenuNode* parent;
    BSTArray<WorkshopMenuNode*> children;
    BGSConstructibleObject* recipe;
    BGSConstructibleObject* sourceRecipe;
    TESForm* object;
    unsigned int uniqueID;
    unsigned short depth;
    unsigned short childIndex;
    bool selected;
};
}

using Workshop::WorkshopMenuNode;

// src: reasoned names for the menu-building captures

struct RecipeVisitor {
    RecipeVisitor(TESForm*& keyword, bool& show, WorkshopMenuNode*& child, unsigned short& depth)
        : keyword(keyword), show(show), child(child), depth(depth) {}

    // the inner lambda's out-of-line body (no decorated name in the map)
    BSContainer::ForEachResult Workshop_lambda_5fc654ea_operator_call(TESForm* recipe) const;

    BSContainer::ForEachResult operator()(TESForm* recipe) const
    {
        return recipe ? Workshop_lambda_5fc654ea_operator_call(recipe) : BSContainer::Continue;
    }

    TESForm*& keyword;
    bool& show;
    WorkshopMenuNode*& child;
    unsigned short& depth;
};

struct FormListVisitor {
    FormListVisitor(WorkshopMenuNode* parent, unsigned short& depth) : parent(parent), depth(depth) {}

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019
void* AllocateDefaultAlignedBytes(size_t size);
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // pinstanceS
extern unsigned int uiUniqueID_Workshop; // uiUniqueID
void BGSListForm_ForEachInList_lambda_73129c84(BGSListForm* list, const FormListVisitor& visitor);


class lambda_73129c84541bfde391f8dbef643cbd40 {
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    WorkshopMenuNode* parent;
    unsigned short& depth;
};

// src: PC_PDB_2019 0x1402118e0
BSContainer::ForEachResult lambda_73129c84541bfde391f8dbef643cbd40::operator()(TESForm* apForm) const
{
    if (apForm) {
        const unsigned int formType = apForm->cFormType;
        if (formType != Keyword) {
            if (formType == FormList) {
                BGSListForm* list = static_cast<BGSListForm*>(apForm);
                if (list->QSizeOfArray() && parent->CheckForValidChildren(list)) {
                    TESForm* keyword = list->GetItemAtIndex(0);
                    if (keyword && keyword->cFormType == Keyword) {
                        WorkshopMenuNode* child = ::new (AllocateDefaultAlignedBytes(sizeof(WorkshopMenuNode))) WorkshopMenuNode;
                        const unsigned int uniqueID = uiUniqueID_Workshop + 1;
                        child->keyword = keyword;
                        child->uniqueID = uniqueID;
                        uiUniqueID_Workshop = uniqueID;
                        child->parent = parent;
                        child->depth = depth;
                        child->childIndex = static_cast<unsigned short>(parent->children.size);
                        parent->children.Add(child);

                        unsigned short nextDepth = static_cast<unsigned short>(depth + 1);
                        BGSListForm_ForEachInList_lambda_73129c84(list, FormListVisitor(child, nextDepth));
                    }
                }
            }
        } else {
            if (apForm != parent->keyword) {
                bool bshow = false;
                WorkshopMenuNode* pchild = new WorkshopMenuNode;
                const unsigned int uniqueID = uiUniqueID_Workshop + 1;
                pchild->uniqueID = uniqueID;
                uiUniqueID_Workshop = uniqueID;

                BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[ConstructibleObject].ForEach(RecipeVisitor(apForm, bshow, pchild, depth));

                if (bshow) {
                    pchild->keyword = apForm;
                    pchild->parent = parent;
                    pchild->depth = depth;
                    pchild->childIndex = static_cast<unsigned short>(parent->children.size);
                    parent->children.Add(pchild);
                } else {
                    delete pchild;
                }
            }

        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_73129c84_operator_call

// @f4 0x1402122e0  shared/misc/Workshop.cpp:7408
namespace ns_Workshop_BuildWorkShopMenuNodeTree {
// Workshop::BuildWorkShopMenuNodeTree (0x1402122e0): rebuilds the workshop menu tree from the workshop menu form
// list, keeping the selected node (by the crc of its row) when the menu is rebuilt for the same workshop.



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& arArray, bool abFreeMemory);

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> arrayOfForms;   // 20
};


// src: PC_PDB_2019 (TESDataHandler, reduced: the constructible object form array)
class TESDataHandler
{
public:
    char cPad000[0xdd0];
    BSTArray<TESForm*, BSTArrayHeapAllocator> ConstructibleObjectA;   // dd0
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject kHandleRefObject;     // 20
    char cPad30[0x50 - 0x30];
    IKeywordFormBase kKeywordFormBase;      // 50
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRefObject.DecRefCount();
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, reduced)
    class WorkshopMenuNode
    {
    public:
        void RenumberWorkshopNodes(unsigned short ausStart);
        bool FindAndSetSelectedNode(unsigned short ausDepth, unsigned int auiCRC, unsigned short& arusSelected);

        TESForm* pForm;                                                 // 00
        void* pParent;                                                  // 08
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> Children;    // 10
        void* pRecipe;                                                  // 28
        char cPad30[0x38 - 0x30];
        TESForm* pRowForm;                                              // 38
        char cPad40[0x44 - 0x40];
        unsigned short usRow;                                           // 44
        unsigned short usColumn;                                        // 46
        bool bSelected;                                                 // 48
    };

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
    void BuildWorkShopMenuNodeTree();
}

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;    // the current workshop
extern BSPointerHandle<TESObjectREFR> Workshop_hLastWorkshop;    // the workshop the tree was built for
extern unsigned short Workshop_uiCurrentRow;                    // the selected row
extern __declspec(align(16)) Workshop::WorkshopMenuNode Workshop_RootNode;        // the menu tree root
extern BGSListForm* Workshop_WorkshopMenuRootFormList_pForm;                      // the workshop menu form list
extern TESForm* pSplineEndpointMarker;
extern BGSConstructibleObject* Workshop_WireNode_pRecipe;
extern TESForm* Workshop_WireNode_pForm;

// The lambda of BuildWorkShopMenuNodeTree: adds the menu nodes of one form.
struct AddMenuNodesLambda
{
    Workshop::WorkshopMenuNode& rRoot;
    unsigned short& rusDepth;

    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return Workshop_lambda_73129c84_operator_call(apForm); }
    BSContainer::ForEachResult Workshop_lambda_73129c84_operator_call(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x1402122e0
void Workshop::BuildWorkShopMenuNodeTree()
{
    unsigned int uicrc = 0;
    if (Workshop_hCurrentWorkshop.kHandle.uiBits == Workshop_hLastWorkshop.kHandle.uiBits)
    {
        unsigned int uicolumn = 0;
        WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
        BSCRC32::GenerateCRC(uicrc, pNode->usRow + (pNode->pRowForm ? pNode->pRowForm->GetFormID() : 0) + (pNode->pForm ? pNode->pForm->GetFormID() : 0), 0);
    }

    Workshop_uiCurrentRow = 0;
    Workshop_RootNode.pRecipe = 0;
    Workshop_RootNode.usRow = 0;
    Workshop_RootNode.usColumn = 0;
    Workshop_RootNode.bSelected = false;
    Workshop_RootNode.pForm = 0;
    Workshop_RootNode.pParent = 0;
    if (Workshop_RootNode.Children.size > 0)
        ClearArray(Workshop_RootNode.Children, true);

    const BSTArray<TESForm*, BSTArrayHeapAllocator>& kObjects = BSTSingletonSDMBase_pinstanceS_TESDataHandler->ConstructibleObjectA;
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = kObjects.begin(), itEnd = kObjects.end();
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator* pIt = &it;
    for (; *pIt != itEnd; ++*pIt)
    {
        BGSConstructibleObject* pObject = static_cast<BGSConstructibleObject*>(**pIt);
        if (pObject)
        {
            NiPointer<TESObjectREFR> spWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spWorkshop);
            if (spWorkshop->kKeywordFormBase.HasKeyword(pObject->pBenchKeyword, 0) && pObject->pCreatedItem && pObject->pCreatedItem == pSplineEndpointMarker)
            {
                Workshop_WireNode_pRecipe = pObject;
                Workshop_WireNode_pForm = pObject->pCreatedItem;
                break;
            }
        }
    }

    if (Workshop_WorkshopMenuRootFormList_pForm)
    {
        unsigned short usDepth = 0;
        AddMenuNodesLambda kLambda = { Workshop_RootNode, usDepth };
        Workshop_WorkshopMenuRootFormList_pForm->arrayOfForms.ForEach(kLambda);
        Workshop_RootNode.RenumberWorkshopNodes(0);
    }

    if (uicrc)
        Workshop_RootNode.FindAndSetSelectedNode(0, uicrc, Workshop_uiCurrentRow);
}
}   // namespace ns_Workshop_BuildWorkShopMenuNodeTree

// @f4 0x140212540  shared/misc/Workshop.cpp:7425
namespace ns_Workshop_lambda_a75a944e_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long val = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((val & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

    long m_uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const void* apKeyword, const void* apData) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    IKeywordFormBase keywordForm;
};

class WorkshopRecipeForm : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pOwner;
    void* pKeyword;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern void* pSplineEndpointMarker;
extern WorkshopRecipeForm* Workshop_WireNode_pRecipe;
extern void* Workshop_WireNode_pForm;

struct WorkshopFindLambda {
    BSContainer::ForEachResult operator()(WorkshopRecipeForm* apForm) const;
};

// src: PC_PDB_2019 0x140212540
BSContainer::ForEachResult WorkshopFindLambda::operator()(WorkshopRecipeForm* apForm) const {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    if (spworkshop->keywordForm.HasKeyword(apForm->pKeyword, 0) && apForm->pOwner && apForm->pOwner == pSplineEndpointMarker) {
        Workshop_WireNode_pRecipe = apForm;
        Workshop_WireNode_pForm = apForm->pOwner;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_a75a944e_operator_call

// @f4 0x1402126e0  shared/misc/Workshop.cpp:7503
namespace ns_Workshop_InitItemRecipeMaps {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};


class TESDataHandler
{
public:
    char cPad00[0xdd0];
    BSTArray<BGSConstructibleObject*> kConstructibleObjects;   // dd0
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler
extern BGSKeyword* WorkshopScrappableKeyword_pForm;       // the scrappable keyword

namespace Workshop
{
    void InitItemRecipeMaps();
}

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_ScrappableItemsMap;   // recipe map
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap;   // recipe map

// The lambda in InitItemRecipeMaps: records one recipe in the maps.
struct AddRecipeToMaps
{
    AddRecipeToMaps(BGSKeyword*& arpScrappableKeyword) : rpScrappableKeyword(arpScrappableKeyword) {}
    BSContainer::ForEachResult Workshop_lambda_9f4fa36a_operator_call(BGSConstructibleObject* apRecipe) const;
    __forceinline BSContainer::ForEachResult operator()(BGSConstructibleObject* apRecipe) const { return Workshop_lambda_9f4fa36a_operator_call(apRecipe); }
    BGSKeyword*& rpScrappableKeyword;
};

// src: PC_PDB_2019 0x1402126e0
void Workshop::InitItemRecipeMaps()
{
    MemoryContextScope kScope(0x57);
    Workshop_ScrappableItemsMap.Clear();
    Workshop_BuildableItemsMap.Clear();
    BGSKeyword* pscrappableKeyword = WorkshopScrappableKeyword_pForm;
    AddRecipeToMaps kAdd(pscrappableKeyword);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->kConstructibleObjects.ForEach(kAdd);
}
}   // namespace ns_Workshop_InitItemRecipeMaps

// @f4 0x140213170  shared/misc/Workshop.cpp:7963
namespace ns_Workshop_CanScrapPlacementRef {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> Workshop_hPlacementItem; // the reference being placed
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop; // the current workshop

namespace Workshop
{
    bool CanScrapPlacementRef(bool aExcludeSelectableItems);
    bool CanScrapPlacementRef(TESObjectREFR* apWorkshop, TESObjectREFR* apRef, bool aExcludeSelectableItems);
}

// src: PC_PDB_2019 0x140213170
bool Workshop::CanScrapPlacementRef(bool aExcludeSelectableItems)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spref);
    if (spref)
    {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        bResult = CanScrapPlacementRef(spworkshop, spref, aExcludeSelectableItems);
    }
    return bResult;
}
}   // namespace ns_Workshop_CanScrapPlacementRef

// @f4 0x140213350  shared/misc/Workshop.cpp:8288
namespace ns_Workshop_RequestScrapRef {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, unsigned int auiCount,
                   unsigned int auiItemSize);

// The memory manager's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESFileArray;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    unsigned int GetFormID() const { return iFormID; }

    void* pVTable;
    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;

namespace TESFullName {
const char* GetFullName(const TESForm* apForm);
}

class TESObjectREFR : public TESForm
{
public:
    const char* GetDisplayFullName();
    TESForm* GetOriginalObjectReference() const;
    TESForm* GetObjectReference() const
    {
        const TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
        if (pActor)
            return GetOriginalObjectReference();
        return pObjectReference;
    }

    unsigned char pad20[0xc0];
    TESForm* pObjectReference;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<TESBoundObject*, unsigned int> ScrapItem;

class HeapScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    __forceinline explicit HeapScrapArray(unsigned int auiReserve)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(ScrapItem));
    }
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* data;
    unsigned int capacity;
};

class ScrapResults : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapResults()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~ScrapResults()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool BSTArray_CopyTo_Workshop(HeapScrapArray& arDest) const;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

struct FormMapEntry
{
    unsigned int uiKey;
    unsigned int uiValue;
    FormMapEntry* pNext;
};

struct FormMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        FormMapEntry* pFound = 0;
        if (pEntries) {
            FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->uiValue;
        return bFound;
    }

    __forceinline FormMapEntry* Find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        if (!pEntries)
            return 0;
        FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        FormMapEntry* pFound = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
            if (!pEntry)
                return 0;
        } while (pEntry != pSentinel);
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    FormMapEntry* pSentinel;
    void* pAllocatorPad;
    FormMapEntry* pEntries;
};
extern FormMap Workshop_ScrappableItemsMap_at_8;
extern FormMap Workshop_BuildableItemsMap_at_8;

// Message formats and fallback names.
extern const char* Workshop_sWorkshopScrapItemPrompt_uValue_str;
extern const char* Workshop_sWorkshopScrapPrompt_uValue_str;
extern const char* sWireDisplayName_uValue_str;
extern TESForm* pSplineEndpointMarker;


namespace InterfaceStrings {
const BSFixedString& QExamineConfirmMenu();
}

namespace BSUIMessageData {
void SendUIPtrMessage(const BSFixedString& arMenu, int aeType, void* apData);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace Workshop {
bool FreeBuild();

struct ContextData
{
    float LookPos[3];
    float LookDir[3];
    float fZAngle;
    void* pParentCell;
    void* pWorldSpace;
};

class RequestScrapCallback;
RequestScrapCallback* Workshop_RequestScrapCallback_ctor(void* apMemory, TESObjectREFR& arRef, const ContextData& arContext,
                                    HeapScrapArray* apItems);

struct ScrapCollector
{
    ScrapResults* pResults;
};

void ForEachScrapRewardItem(TESObjectREFR& arRef, bool abFlag, ScrapCollector& arFunctor);

void RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext);
}

namespace ExamineConfirmMenu {
class InitDataScrap;
InitDataScrap* ExamineConfirmMenu_InitDataScrap_ctor(void* apMemory, const char* apMessage, const char* apButton, const char* apName,
                             const HeapScrapArray& arItems);

void SetConfirmCallback(Workshop::RequestScrapCallback* apCallback);
}

// src: PC_PDB_2019 0x140213350
void Workshop::RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext)
{
    ScrapResults volatileScrapResultsA;
    if (!FreeBuild()) {
        ScrapCollector collector = { &volatileScrapResultsA };
        ForEachScrapRewardItem(arRef, false, collector);
    }
    HeapScrapArray* pItems = new HeapScrapArray(volatileScrapResultsA.size);
    volatileScrapResultsA.BSTArray_CopyTo_Workshop(*pItems);

    char message[260];
    const char* pName = arRef.GetDisplayFullName();
    if (pName && *pName) {
        FormatTextBuffer(message, 260, Workshop_sWorkshopScrapItemPrompt_uValue_str, pName);
    } else {
        bool bNamed = false;
        TESForm* pBase = arRef.GetObjectReference();
        unsigned int uiBaseID = pBase ? pBase->GetFormID() : 0;
        if (uiBaseID != 0) {
          if (arRef.GetObjectReference()->sInGameFormFlags & 1) {
            unsigned int uiOriginalID = 0;
            bool bFound = Workshop_ScrappableItemsMap_at_8.GetAt(uiBaseID, uiOriginalID);
            if (!bFound) {
                FormMapEntry* pEntry = Workshop_BuildableItemsMap_at_8.Find(uiBaseID);
                if (pEntry) {
                    uiOriginalID = pEntry->uiValue;
                    bFound = true;
                }
            }
            if (bFound) {
                if (uiOriginalID) {
                    TESForm* pOriginal = TESForm::GetFormByNumericID(uiOriginalID);
                    if (pOriginal && pOriginal->cFormType == 0x8f) {
                        TESForm* pNamed = *(TESForm**)((char*)pOriginal + 0x60);
                        const char* pOriginalName =
                            pSplineEndpointMarker != pNamed ? TESFullName::GetFullName(pNamed) : sWireDisplayName_uValue_str;
                        FormatTextBuffer(message, 260, Workshop_sWorkshopScrapItemPrompt_uValue_str, pOriginalName);
                        bNamed = true;
                    }
                }
            }
        }
        }
        if (!bNamed)
            strcpy_s(message, 260, Workshop_sWorkshopScrapPrompt_uValue_str);
    }

    void* pCallbackMemory = MemoryManager::GetSingleton().Allocate(0x50, 0, false);
    ExamineConfirmMenu::SetConfirmCallback(pCallbackMemory ? Workshop_RequestScrapCallback_ctor(pCallbackMemory, arRef, arContext, pItems) : 0);
    void* pDataMemory = MemoryManager::GetSingleton().Allocate(0x40, 0, false);
    ExamineConfirmMenu::InitDataScrap* pData =
        pDataMemory ? ExamineConfirmMenu::ExamineConfirmMenu_InitDataScrap_ctor(pDataMemory, message, "$SCRAP", pName, *pItems) : 0;
    BSUIMessageData::SendUIPtrMessage(InterfaceStrings::QExamineConfirmMenu(), UIMT_SHOW, pData);
}
}   // namespace ns_Workshop_RequestScrapRef

// @f4 0x140217720  shared/misc/Workshop.cpp:12049
namespace ns_Workshop_lambda_e6d372fb_operator_call {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const;   // hkReferencedObject::removeReference

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReferenceInline()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T>
struct hkRefPtr {
    __forceinline hkRefPtr(T* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReferenceInline();
    }
    __forceinline void setAndDontIncrementRefCount(T* p)
    {
        if (m_pntr && m_pntr != p)
            m_pntr->removeReferenceInline();
        m_pntr = p;
    }
    T* m_pntr;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    __forceinline void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hkVector4f;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hknpShape : public hkReferencedObject {
};
class hknpSphereShape : public hknpShape {
};
hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f& center, float radius);   // hknpSphereShape::createSphereShape

struct hkStringPtr {
    void* m_stringAndFlag;
};

void hknpBodyCinfo_ctor(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { hknpBodyCinfo_ctor(this); }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void hknpMaterial_ctor(hknpMaterial* self);         // hknpMaterial::hknpMaterial
void hknpMaterial_synchronizeFlags(hknpMaterial* self);         // hknpMaterial::synchronizeFlags

struct hknpMaterial {
    hknpMaterial() { hknpMaterial_ctor(this); }

    unsigned long long m_fields[10];
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_CellHfCollision(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkRefPtr<hkReferencedObject> > m_referencedObjects;
    void* m_name;
};

extern hkRefPtr<hknpPhysicsSystemData> Workshop_spSharedScrappableNPSystemData;
extern float fBS2HkScaleSC_Workshop;
extern const float fCreatedScrapplePhysicsRadius_uValue_str;

// ---------------------------------------------------------------------------------------------------------------
// Scene graph and physics objects

class bhkWorld;

class bhkNPCollisionObject {
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void vfunc003(); virtual void vfunc004(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem();
    virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(NiAVObject* sceneObject);   // 0x28
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance(bhkWorld* world);
    virtual void AddToWorld(bhkWorld* world);
};


class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    unsigned handle;
};

class TESForm {
public:
    virtual ~TESForm();

    char pad08[8];
    unsigned formFlags;
    char pad14[0xc];

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc001(); virtual void vfunc002(); virtual void vfunc003(); virtual void vfunc004(); virtual void vfunc005(); virtual void vfunc006();
    virtual void vfunc007(); virtual void vfunc008(); virtual void vfunc009(); virtual void vfunc010(); virtual void vfunc011(); virtual void vfunc012();
    virtual void vfunc013(); virtual void vfunc014(); virtual void vfunc015(); virtual void vfunc016(); virtual void vfunc017(); virtual void vfunc018();
    virtual void vfunc019(); virtual void vfunc020(); virtual void vfunc021(); virtual void vfunc022(); virtual void vfunc023(); virtual void vfunc024();
    virtual void vfunc025(); virtual void vfunc026(); virtual void vfunc027(); virtual void vfunc028(); virtual void vfunc029(); virtual void vfunc030();
    virtual void vfunc031(); virtual void vfunc032(); virtual void vfunc033(); virtual void vfunc034(); virtual void vfunc035(); virtual void vfunc036();
    virtual void vfunc037(); virtual void vfunc038(); virtual void vfunc039(); virtual void vfunc040(); virtual void vfunc041(); virtual void vfunc042();
    virtual void vfunc043(); virtual void vfunc044(); virtual void vfunc045(); virtual void vfunc046(); virtual void vfunc047(); virtual void vfunc048();
    virtual void vfunc049(); virtual void vfunc050(); virtual void vfunc051(); virtual void vfunc052(); virtual void vfunc053(); virtual void vfunc054();
    virtual void vfunc055(); virtual void vfunc056(); virtual void vfunc057(); virtual void vfunc058(); virtual void vfunc059(); virtual void vfunc060();
    virtual void vfunc061(); virtual void vfunc062(); virtual void vfunc063(); virtual void vfunc064(); virtual void vfunc065(); virtual void vfunc066();
    virtual void vfunc067(); virtual void vfunc068(); virtual void vfunc069(); virtual void vfunc070(); virtual void vfunc071(); virtual void vfunc072();
    virtual void vfunc073(); virtual void vfunc074(); virtual void vfunc075(); virtual void vfunc076(); virtual void vfunc077(); virtual void vfunc078();
    virtual void vfunc079(); virtual void vfunc080(); virtual void vfunc081(); virtual void vfunc082(); virtual void vfunc083(); virtual void vfunc084();
    virtual void vfunc085(); virtual void vfunc086(); virtual void vfunc087(); virtual void vfunc088(); virtual void vfunc089(); virtual void vfunc090();
    virtual void vfunc091(); virtual void vfunc092(); virtual void vfunc093(); virtual void vfunc094(); virtual void vfunc095(); virtual void vfunc096();
    virtual void vfunc097(); virtual void vfunc098(); virtual void vfunc099(); virtual void vfunc100(); virtual void vfunc101(); virtual void vfunc102();
    virtual void vfunc103(); virtual void vfunc104(); virtual void vfunc105(); virtual void vfunc106(); virtual void vfunc107(); virtual void vfunc108();
    virtual void vfunc109(); virtual void vfunc110(); virtual void vfunc111(); virtual void vfunc112(); virtual void vfunc113(); virtual void vfunc114();
    virtual void vfunc115(); virtual void vfunc116(); virtual void vfunc117(); virtual void vfunc118(); virtual void vfunc119(); virtual void vfunc120();
    virtual void vfunc121(); virtual void vfunc122(); virtual void vfunc123(); virtual void vfunc124(); virtual void vfunc125(); virtual void vfunc126();
    virtual void vfunc127(); virtual void vfunc128(); virtual void vfunc129(); virtual void vfunc130(); virtual void vfunc131(); virtual void vfunc132();
    virtual void vfunc133(); virtual void vfunc134(); virtual void vfunc135(); virtual void vfunc136(); virtual void vfunc137(); virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D() const;   // 0x8c
    virtual void vfunc141(); virtual void vfunc142(); virtual void vfunc143(); virtual void vfunc144(); virtual void vfunc145(); virtual void vfunc146();
    virtual void vfunc147(); virtual void vfunc148(); virtual void vfunc149(); virtual void vfunc150(); virtual void vfunc151(); virtual void vfunc152();
    virtual void vfunc153(); virtual void vfunc154(); virtual void vfunc155(); virtual void vfunc156(); virtual void vfunc157(); virtual void vfunc158();
    virtual void vfunc159(); virtual void vfunc160(); virtual void vfunc161(); virtual void vfunc162(); virtual void vfunc163(); virtual void vfunc164();
    virtual void vfunc165(); virtual void vfunc166(); virtual void vfunc167(); virtual void vfunc168(); virtual void vfunc169(); virtual void vfunc170();
    virtual void vfunc171(); virtual void vfunc172(); virtual void vfunc173(); virtual void vfunc174(); virtual void vfunc175(); virtual void vfunc176();
    virtual void vfunc177(); virtual void vfunc178(); virtual void vfunc179(); virtual void vfunc180();
    virtual const Projectile* IsProjectile() const;   // 0xb5

    BSPointerHandle GetHandle();   // TESObjectREFR::GetHandle

    char pad30[0x88];
    TESObjectCELL* parentCell;
    char padC0[0x20];
    TESForm* objectReference;
};

template <class T>
class NiPointer;
extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(const BSPointerHandle& handle) : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};

// ---------------------------------------------------------------------------------------------------------------
// Callees

extern bool TESContainer_ContainerCanHoldForm(const TESForm* apForm);                                // TESContainer::ContainerCanHoldForm
extern bool Workshop_WorkshopCanScrapRef(const TESObjectREFR& arRef, bool aIgnoreInventory);   // Workshop::WorkshopCanScrapRef
extern bool Workshop_IsReferenceWithinBuildableArea(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef);   // Workshop::IsReferenceWithinBuildableArea
extern bhkNPCollisionObject* bhkUtilFunctions_FindFirstCollisionObject(NiAVObject* apObject);                // bhkUtilFunctions::FindFirstCollisionObject
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL* self);                       // TESObjectCELL::GetbhkWorld
extern void* operator_new(unsigned __int64 aSize);                              // operator new
extern void bhkUtilFunctions_SyncInstanceTo3d(NiAVObject& ar3d, bhkWorld* apWorld);                  // bhkUtilFunctions::SyncInstanceTo3d
extern bhkPhysicsSystem* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(void* mem, hknpPhysicsSystemData* data);
extern bhkNPCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned flags, bhkPhysicsSystem* system);

struct CollisionObjectArray;
extern CollisionObjectArray Workshop_CreatedPhysicsA;
extern unsigned BSTArray_Add_NiPointer_bhkNPCollisionObject(void* self, bhkNPCollisionObject* aP0);

struct WorkshopLambda {
    TESObjectREFR** workshop;
};

// src: PC_PDB_2019 0x140217720
int Workshop_lambda_e6d372fb_operator_call(WorkshopLambda* self, TESObjectREFR* apRef)
{
    if (apRef && !apRef->IsDeleted()) {
        const bool bNotProjectile = apRef->IsProjectile() == 0;
        if (!(TESContainer_ContainerCanHoldForm(apRef->objectReference) && bNotProjectile) && Workshop_WorkshopCanScrapRef(*apRef, false)) {
            NiPointer<TESObjectREFR> spref(apRef->GetHandle());
            if (*self->workshop && Workshop_IsReferenceWithinBuildableArea(**self->workshop, *apRef)) {
                if (spref && !bhkUtilFunctions_FindFirstCollisionObject(spref->Get3D())) {
                    MemoryContext scope(0x57);
                    TESObjectCELL* cell = spref->parentCell;
                    bhkWorld* world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                    NiAVObject* p3d = spref->Get3D();
                    if (world && p3d) {
                        if (!Workshop_spSharedScrappableNPSystemData.m_pntr) {
                            hknpSphereShape* sphere = hknpSphereShape_createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_Workshop * fCreatedScrapplePhysicsRadius_uValue_str);
                            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
                            hknpPhysicsSystemData* data = dataMemory ? hknpPhysicsSystemData_ctor_CellHfCollision(dataMemory) : 0;

                            hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
                            body.m_collisionFilterInfo = 0x3000f;
                            body.m_motionId = 0x7fffffff;
                            body.m_shape = sphere;
                            body.m_materialId = static_cast<unsigned short>(data->m_materials.m_size);
                            hknpMaterial_synchronizeFlags(&data->m_materials.expandOne());
                            data->m_referencedObjects.pushBack(sphere);
                            sphere->removeReference();
                            Workshop_spSharedScrappableNPSystemData.setAndDontIncrementRefCount(data);
                        }

                        void* systemMemory = operator_new(0x28);
                        bhkPhysicsSystem* system = systemMemory ? bhkPhysicsSystem_ctor_hknpPhysicsSystemData(systemMemory, Workshop_spSharedScrappableNPSystemData.m_pntr) : 0;
                        void* collisionMemory = operator_new(0x30);
                        bhkNPCollisionObject* collision = collisionMemory ? bhkNPCollisionObject_ctor(collisionMemory, 0, system) : 0;
                        collision->SetSceneGraphObject(p3d);
                        collision->CreateInstance(world);
                        bhkUtilFunctions_SyncInstanceTo3d(*p3d, world);
                        collision->AddToWorld(world);
                        BSTArray_Add_NiPointer_bhkNPCollisionObject(&Workshop_CreatedPhysicsA, collision);
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e6d372fb_operator_call

// @f4 0x14021b010  shared/misc/Workshop.cpp:14141
namespace ns_Workshop_IsPlacementItemWire {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    NiRefObject handleRef;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t Workshop_hPlacementItem;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, TESObjectREFR*& out);
bool TESObjectREFR_IsSpline(TESObjectREFR& ref);

bool Workshop_IsPlacementItemWire() {
    TESObjectREFR* spcurrentItem = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hPlacementItem, spcurrentItem);
    LocalNiPointer<TESObjectREFR> spItem;
    spItem.m_pObject = spcurrentItem;
    return spItem.m_pObject && TESObjectREFR_IsSpline(*spItem.m_pObject);
}
}   // namespace ns_Workshop_IsPlacementItemWire

// @f4 0x14021b2a0  shared/misc/Workshop.cpp:15420
namespace ns_Workshop_lambda_0d86108d_operator_call {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR
{
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr
{
    TESObjectREFR* ptr;

    SmartPtr() : ptr(0) {}
    ~SmartPtr()
    {
        if (ptr) {
            ptr->handleRefObject.DecRefHandle();
        }
    }
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

struct ObjectRefHandle
{
    uint32_t handle;
};

struct TESForm
{
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;

    bool Workshop_WorkshopCanScrapRef(bool unk);
    bool Workshop_CanStoreRef();
    ObjectRefHandle TESObjectREFR_GetHandle();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

inline SmartPtr LookupReferenceByHandle(const ObjectRefHandle& handle)
{
    SmartPtr ref;
    ResolveHandle(&handle.handle, ref);
    return ref;
}

struct Unk_Owner
{
    bool Workshop_IsReferenceWithinBuildableArea(TESForm* form);
};

struct Unk_Target
{
    void Workshop_ScrapReference(SmartPtr& ref, bool unk);
    void Workshop_DestroyItem(SmartPtr& ref, bool unk1, bool unk2, bool unk3);
};

struct Unk_Functor
{
    Unk_Owner** owner;
    Unk_Target* target;
    int* firstCount;
    int* secondCount;
};

int Workshop_lambda_0d86108d_operator_call(Unk_Functor* self, TESForm* apRef)
{
    if (apRef && !apRef->IsDeleted()) {
        if (apRef->Workshop_WorkshopCanScrapRef(false)) {
            Unk_Owner* owner = *self->owner;
            if (owner && owner->Workshop_IsReferenceWithinBuildableArea(apRef)) {
                SmartPtr spref = LookupReferenceByHandle(apRef->TESObjectREFR_GetHandle());
                self->target->Workshop_ScrapReference(spref, false);
                ++*self->firstCount;
            }
        } else if (apRef->Workshop_CanStoreRef()) {
            SmartPtr spref = LookupReferenceByHandle(apRef->TESObjectREFR_GetHandle());
            self->target->Workshop_DestroyItem(spref, true, false, false);
            ++*self->secondCount;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_0d86108d_operator_call

// @f4 0x14021eaa0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_TESObjectREFR {





template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) throw() : NiPointer<TESObjectREFR>(o) {}
    ~BSPointerHandleSmartPointer() throw() {}
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    uint32_t Add(U item);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x14021eaa0
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U aP0)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPointer<TESObjectREFR> tmp(aP0);
        new (static_cast<T*>(this->data) + index) T(tmp);
    }
    return index;
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPtr;
template uint32_t BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::Add<RefSmartPtr>(RefSmartPtr);
}   // namespace ns_BSTArray_Add_TESObjectREFR

// @f4 0x14021f760  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_PowerUtils {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace PowerUtils
{
    // src: PC_PDB_2019 (PowerGrid: starts with its node table; the table's capacity at 0xc and free count at 0x10)
    class PowerGrid
    {
    public:
        ~PowerGrid();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        bool IsEmpty() const { return uiCapacity - uiFree == 0; }

        char cData00[0xc];
        unsigned int uiCapacity;   // 0x0c
        unsigned int uiFree;       // 0x10
    };
}

// The lambda in Workshop.cpp that deletes and marks the power grids with no nodes.
class lambda_7a77919173cc3a47f183223ea843cbb3
{
public:
    BSContainer::ForEachResult operator()(PowerUtils::PowerGrid* const& arpGrid, bool& rbRemove) const
    {
        rbRemove = arpGrid->IsEmpty();
        if (rbRemove)
            delete arpGrid;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x14021f760
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<PowerUtils::PowerGrid*>::ConditionalRemove<lambda_7a77919173cc3a47f183223ea843cbb3>(
    const lambda_7a77919173cc3a47f183223ea843cbb3& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_PowerUtils

// @f4 0x140221ad0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_WorkshopMenuNode {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The child nodes.  src: modding community (Buffout 4 PDB, name); layout src: shared header
    struct ChildArray {
        ~ChildArray() { BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor(); }

        // BSTArray<Workshop::WorkshopMenuNode*,BSTArrayHeapAllocator>::~BSTArray  // src: modding community (Buffout 4 PDB)
        void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor();

        uint8_t storage[0x18];
    };

    ~WorkshopMenuNode() { Clear(); }

    // Workshop::WorkshopMenuNode::Clear  // src: modding community (Buffout 4 PDB)
    void Clear();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x10];
    ChildArray children;  // src: reasoned (+0x10)
};
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode> >(
    BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>& functor)
{
    for (Workshop::WorkshopMenuNode*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_WorkshopMenuNode

// @f4 0x1402230e0  bscore/BSTArray.h:700
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_BSTArray_ForEach_lambda_b5da8133 {
class bhkWorld;


#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
    void ReleaseSystemInstance();                 // 0x141d81840
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct Lambda
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        arspObject->ReleaseSystemInstance();
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
        {
            pSceneObject->SetCollisionObject(0);
            arspObject->SetSceneGraphObject(0);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_b5da8133(CollisionArray& arArray, const Lambda& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray::iterator itBegin = arArray.begin();
    CollisionArray::iterator& it = itBegin;
    for (CollisionArray::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_b5da8133
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x140224130  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_9dace970 {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_9dace970();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_a3ebd9f7(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_9dace970_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_9dace970(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_9dace970_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970 & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970 |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_9dace970);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_a3ebd9f7(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_9dace970

// @f4 0x140224240  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_711f7a2c {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_711f7a2c();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_303ce1ae(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_711f7a2c_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_711f7a2c(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_711f7a2c_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_711f7a2c);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_303ce1ae(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_711f7a2c

// @f4 0x140224350  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_7cb17451 {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_7cb17451();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_09da1860(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_7cb17451_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_7cb17451(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_7cb17451_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451 & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451 |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_7cb17451);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_09da1860(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_7cb17451

// @f4 0x140224460  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_251b328c {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_251b328c();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_aad38bcc(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_251b328c_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_251b328c(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_251b328c_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_251b328c);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_aad38bcc(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_251b328c

// @f4 0x140224570  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_5a6045c1 {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_5a6045c1();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_6406f82a(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_5a6045c1_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_5a6045c1(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_5a6045c1_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1 & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_5a6045c1 |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_5a6045c1);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_6406f82a(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_5a6045c1

// @f4 0x140224680  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_e75324c6 {
class TESObjectREFR;

struct RefVTable
{
    char pad0000[0x460];
    void* (*get3D)(const TESObjectREFR*);
};

class TESObjectREFR
{
public:
    RefVTable* vtable;
};

extern "C" BSFixedString BSConnectPoint_Parents_TagS;
extern "C" BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;
extern "C" unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6;
extern "C" void* FixedStrings_strWorkshopSnapPointString;

extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_e75324c6();
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" NiExtraData* NiObjectNET_GetExtraData(void* object, const BSFixedString* name);

struct ConnectPoint
{
    char pad0000[0x10];
    void* type;                 // +0x10
};


struct ConnectPointParents
{
    char pad0000[0x18];
    ConnectPoint** items;       // +0x18
    char pad0020[0x08];
    unsigned int count;         // +0x28

    class iterator
    {
    public:
        iterator(ConnectPoint** apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        ConnectPoint* operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        ConnectPoint** pItem;
    };

    iterator begin() const { return iterator(count == 0 ? 0 : items); }
    iterator end() const { return iterator(count == 0 ? 0 : items + count); }
};

struct ParentVisitor
{
    const BSFixedString** filter;
    const Visitor* visitor;
};

extern "C" void BSTArray_ForEach_lambda_a0bd3c64(void* parents, ParentVisitor* visitor);
extern "C" int Workshop_lambda_e75324c6_operator_call(const Visitor& visitor, ConnectPoint** point);

void ForEachConnectPoint_lambda_e75324c6(const TESObjectREFR* apReference, const Visitor& arVisitor, bool abParents,
                   const BSFixedString* apParentNameFilter)
{
    if (!apReference)
        return;

    void* node = apReference->vtable->get3D(apReference);
    if (!node)
        return;

    if (!abParents)
    {
        ConnectPointParents* nonParentData =
            reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
        if (!nonParentData)
            return;

        for (ConnectPointParents::iterator it = nonParentData->begin(), itEnd = nonParentData->end();
             it != itEnd; ++it)
        {
            ConnectPoint* point = *it;
            if (point->type == FixedStrings_strWorkshopSnapPointString)
            {
                if (Workshop_lambda_e75324c6_operator_call(arVisitor, it.pItem) != 1)
                    break;
            }
        }
        return;
    }

    ConnectPointParents* parentData =
        reinterpret_cast<ConnectPointParents*>(NiObjectNET_GetExtraData(node, &BSConnectPoint_Parents_TagS));
    if (!parentData)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6 & 1) == 0)
    {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6 |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_e75324c6);
    }

    ParentVisitor parentVisitor = { &apParentNameFilter, &arVisitor };
    BSTArray_ForEach_lambda_a0bd3c64(reinterpret_cast<char*>(parentData) + 0x18, &parentVisitor);
}
}   // namespace ns_ForEachConnectPoint_lambda_e75324c6

// @f4 0x140225a00  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b936e10c {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

struct BGSInventoryList
{
    uint8_t unknown000[0x58];
    uint8_t list;
    uint8_t unknown059[0x1f];
    BSReadWriteLock lock;
};

struct TESObjectREFR
{
    uint8_t unknown000[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* item, bool deferred);
};

struct Request
{
    void* source;
    void* item;
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(void* list, void* item);
void* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8b423114(void* manager, Request* request);

void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* entries = pInventoryList;
    if (entries)
    {
        BSAutoReadLock guard(&entries->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(&entries->list, arFunctor);
    }
    else if (!abSkipIfOriginalContainer)
    {
        void* manager = TESObjectREFR_HasContainer();
        if (manager)
        {
            Request request = { BGSInventoryItem_GetScratchItem(), arFunctor };
            TESContainer_ForEachContainerObject_lambda_8b423114(manager, &request);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b936e10c

// @f4 0x140225a90  shared/extradata/ExtraDataList.h:1193
namespace ns_ExtraDataList_ForEachLinkedRefChild_IsLocationValidPrimitiveVisitor {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_IsLocationValidPrimitiveVisitor_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_IsLocationValidPrimitiveVisitor_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_IsLocationValidPrimitiveVisitor

// @f4 0x140225d00  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_1e128cbe_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_1e128cbe_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe

// @f4 0x140225dd0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_2babbac5_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_2babbac5_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5

// @f4 0x140225ea0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_3425b214 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_3425b214_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_3425b214_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_3425b214

// @f4 0x140225f70  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_62556a53 {
struct Object
{
    uint64_t key;
    uint64_t value;
};

struct SmallArray
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        void* heapEntries;
        uint64_t inlineStorage[2];
    };
    uint32_t count;

    Object* begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (Object*)inlineStorage;
        return (Object*)heapEntries;
    }

    Object* end()
    {
        if (!count)
            return 0;
        Object* entries;
        if (capacityAndStorage & 0x80000000)
            entries = (Object*)inlineStorage;
        else
            entries = (Object*)heapEntries;
        return entries + count;
    }
};

struct FoundObject
{
    uint8_t unk00[0x18];
    SmallArray entries;
};

struct ExtraDataList
{
    uint64_t unk00;
    uint8_t unk08[0x18];
    uint8_t lock[8];
    void ForEachLinkedRefChild(void* context, uint64_t key);
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
FoundObject* BaseExtraList_GetExtraData(void* source, uint8_t id);
int Workshop_lambda_62556a53_operator_call(void* context, uint64_t* value);

struct Guard
{
    void* lock;
    explicit Guard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~Guard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    FoundObject* found;
    {
        Guard guard(&lock);
        found = BaseExtraList_GetExtraData(unk08, 0x51);
    }

    if (!found)
        return;

    Object* it = found->entries.begin();
    Object* last = found->entries.end();
    for (; it != last; ++it)
    {
        if (it->key == apKeyword && Workshop_lambda_62556a53_operator_call(arFunc, &it->value) != 1)
            break;
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_62556a53

// @f4 0x140226040  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_6cf27b34_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(ExtraDataList* container, void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&container->lock);
        record = BaseExtraList_GetExtraData(&container->field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_6cf27b34_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34

// @f4 0x140226110  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_7de2ebf9_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_7de2ebf9_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9

// @f4 0x1402262b0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_9b3c5070 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_9b3c5070_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_9b3c5070_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_9b3c5070

// @f4 0x140226380  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_c37305b3_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_c37305b3_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3

// @f4 0x140226450  shared/extradata/ExtraDataList.h:1193
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_cd295c8a {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_cd295c8a_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_cd295c8a_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_cd295c8a

// @f4 0x140226520  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_e4fa9703_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_e4fa9703_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703

// @f4 0x1402265f0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_f54552cd {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_f54552cd_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_f54552cd_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_f54552cd

// @f4 0x1402266c0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_f7600202 {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_lambda_f7600202_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_lambda_f7600202_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_f7600202

// @f4 0x140226790  shared/extradata/ExtraDataList.h:1193
namespace ns_ExtraDataList_ForEachLinkedRefChild_RecalculateResourcesLinkedRefChildVisitor {
struct Entry
{
    uint64_t key;
    uint32_t value;
    uint32_t field_0c;
};

struct EntryList
{
    uint32_t flags;
    uint32_t field_04;
    union
    {
        Entry* heapData;
        Entry inlineData;
    };
    uint32_t size;
    uint32_t field_1c;

    Entry* data()
    {
        if (flags & 0x80000000) {
            return &inlineData;
        }
        return heapData;
    }
    Entry* begin()
    {
        if (size == 0) {
            return 0;
        }
        return data();
    }
    Entry* end()
    {
        if (size == 0) {
            return 0;
        }
        return data() + size;
    }
};

struct Record
{
    uint8_t field_00[0x18];
    EntryList list;
};

struct ExtraDataList
{
    uint8_t field_00[8];
    uint8_t field_08[0x18];
    BSSpinLock lock;
    void ForEachLinkedRefChild(void* target, uint64_t key);
};

extern void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern Record* BaseExtraList_GetExtraData(void* container, uint8_t kind);
extern int Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(void* target, uint32_t* value);

struct LockScope
{
    BSSpinLock* lock;
    LockScope(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockScope() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up a record, then calls a function on the value of each of its entries whose key matches, until one returns something other than 1.
void ExtraDataList::ForEachLinkedRefChild(void* arFunc, uint64_t apKeyword)
{
    Record* record;
    {
        LockScope scope(&lock);
        record = BaseExtraList_GetExtraData(&field_08, 0x51);
    }
    if (record) {
        for (Entry* entry = record->list.begin(), *last = record->list.end(); entry != last; ++entry) {
            if (entry->key == apKeyword) {
                uint32_t value = entry->value;
                if (Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(arFunc, &value) != 1) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_RecalculateResourcesLinkedRefChildVisitor

// @f4 0x140226860  shared/extradata/ExtraDataList.h:1193
namespace ns_ExtraDataList_ForEachLinkedRefChild_RunBedChecksLinkedRefChildVisitor {

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};


template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};



struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};


class BSAutoReadLock {
public:
    BSReadWriteLock* m_lock;

    BSAutoReadLock(BSReadWriteLock& arLock) : m_lock(&arLock) {
        m_lock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (m_lock) {
            m_lock->UnlockRead();
        }
    }
};


struct LinkedRefChild {
    BGSKeyword* m_keyword;
    BSPointerHandle<TESObjectREFR> m_ref;
    uint32_t m_pad;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    uint32_t m_capacity;
    uint32_t m_pad1c;
    union {
        LinkedRefChild* m_heap;
        LinkedRefChild m_local[1];
    };
    uint32_t m_size;

    struct iterator {
        LinkedRefChild* m_ptr;
        iterator(LinkedRefChild* apPtr) : m_ptr(apPtr) {}
        LinkedRefChild& operator*() const { return *m_ptr; }
        LinkedRefChild* operator->() const { return m_ptr; }
        iterator& operator++() { ++m_ptr; return *this; }
        bool operator!=(const iterator& arRhs) const { return m_ptr != arRhs.m_ptr; }
    };

    LinkedRefChild* GetData() {
        return (m_capacity & 0x80000000u) ? m_local : m_heap;
    }

    iterator begin() {
        return iterator(m_size == 0 ? 0 : GetData());
    }

    iterator end() {
        return iterator(m_size == 0 ? 0 : GetData() + m_size);
    }
};


namespace Workshop {

void CheckBed(TESObjectREFR& arBed);

class RunBedChecksLinkedRefChildVisitor {
public:
    void operator()(TESObjectREFR& arRef) {
        CheckBed(arRef);
    }
};

} // namespace Workshop

class ExtraDataList {
public:
    uint64_t m_refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;

    template <class TFunc>
    void ForEachLinkedRefChild(TFunc& arFunc, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x140226860
template <>
void ExtraDataList::ForEachLinkedRefChild<Workshop::RunBedChecksLinkedRefChildVisitor>(
    Workshop::RunBedChecksLinkedRefChildVisitor& arFunc,
    BGSKeyword* apKeyword)
{
    ExtraLinkedRefChildren* pExtra;
    {
        BSAutoReadLock lock(ExtraRWLock);
        pExtra = static_cast<ExtraLinkedRefChildren*>(ExtraData.GetExtraData(0x51));
    }
    if (pExtra) {
        ExtraLinkedRefChildren::iterator it = pExtra->begin();
        ExtraLinkedRefChildren::iterator last = pExtra->end();
        for (ExtraLinkedRefChildren::iterator& cursor = it; cursor != last; ++cursor) {
            if (cursor->m_keyword == apKeyword) {
                BSPointerHandle<TESObjectREFR> handle = cursor->m_ref;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);
                if (spRef) {
                    arFunc(*spRef);
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_RunBedChecksLinkedRefChildVisitor

// @f4 0x1402276a0  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_086cbaef {
// ExtraDataList_ForEachPowerLink_lambda_086cbaef: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// Workshop_lambda_086cbaef_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};


struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct ExtraDataList
{
    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(BaseExtraList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t Workshop_lambda_086cbaef_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_lambda_086cbaef(ExtraDataList* owner, Visitor* arFunc)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->ExtraData, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (Workshop_lambda_086cbaef_operator_call(arFunc, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_086cbaef

// @f4 0x140227770  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_29e03b88 {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const Handle& arHandle) : m_handle(arHandle) {}

    Handle m_handle;
};

class TESObjectREFR;

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;



// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};




// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        T* pFirst = 0;
        if (size)
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry> kLinks;    // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008e630
    void RemovePowerLink(TESObjectREFR& arRef);

    template <class F>
    void ForEachPowerLink(const F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; AddChange in virtual slot 0d)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t auiChangeFlags);   // 0d

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: PC_PDB_2019 (the extra data list at 100)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR> GetHandle();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data)
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef() { this->m_pObject->DecRefCount(); }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (<lambda_29e03b8854a5590ee1e24692737b2f74>, the lambda of Workshop.cpp handed to ForEachPowerLink)
// src: reasoned name (the member: the reference whose links are being removed)
namespace
{
struct lambda_29e03b8854a5590ee1e24692737b2f74
{
    TESObjectREFR* pRef;    // 00

    // Removes the reference from the power links of the linked reference.
    void operator()(TESObjectREFR& arLinked) const
    {
        arLinked.spExtraList->RemovePowerLink(*pRef);
        arLinked.AddChange(0x200);
    }
};
}

// src: PC_PDB_2019 0x140227770
// Hands the reference behind every power link of the list to the function; the list's read lock is held only
// for the search, and a link whose reference no longer exists is skipped.
template <>
void ExtraDataList::ForEachPowerLink<lambda_29e03b8854a5590ee1e24692737b2f74>(
    const lambda_29e03b8854a5590ee1e24692737b2f74& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks)
    {
        BSTArray<PowerLinkEntry>::iterator it = pLinks->kLinks.ElementsBegin();
        BSTArray<PowerLinkEntry>::iterator itEnd = pLinks->kLinks.ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the link is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const BSTArray<PowerLinkEntry>::iterator& itCurrent = it;

            // Find the linked reference by its form id and take its handle, or the empty handle.
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((*itCurrent).uiFormID));
            // Q14: the choice is made between the untyped handles inside the two handles and turned back into a
            // handle; choosing between the handles themselves writes the looked-up handle straight into the chosen
            // one and drops a copy the game makes.
            NiPointer<TESObjectREFR> splinked =
                LookupRefByHandle(pLinked ? pLinked->GetHandle().m_handle : BSUntypedPointerHandle_21_5_hNull.m_handle);

            // Hand the reference to the function while holding it.
            // Q14: the looked-up pointer is tested first and copied into the owning holder inside the test; one
            // holder taking the lookup's result tests the pointer again before the release.
            if (splinked)
            {
                BSScopedHandleRef<TESObjectREFR> spref(splinked);
                arFunc(*spref);
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_29e03b88

// @f4 0x1402278c0  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_37f697e8 {
// ExtraDataList_ForEachPowerLink_lambda_37f697e8: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// Workshop_lambda_37f697e8_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};


struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct ExtraDataList
{
    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock lock;
    void ForEachPowerLink(Visitor* visitor);
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(BaseExtraList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t Workshop_lambda_37f697e8_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList::ForEachPowerLink(Visitor* arFunc)
{
    Item* item;
    {
        ReadLock guard(&lock);
        item = BaseExtraList_GetExtraData(&ExtraData, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (Workshop_lambda_37f697e8_operator_call(arFunc, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_37f697e8

// @f4 0x140227a60  shared/extradata/ExtraDataList.h:1251
namespace ns_ExtraDataList_ForEachPowerLink_lambda_f072903c {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

// The empty handle (placeholder name: not in the symbols).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR;
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};




typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }
};


class ExtraPowerLinks : public BSExtraData {
public:
    // Field names reasoned from the traversal: a form id and a value.
    struct Element {
        uint32_t uiFormID;
        uint32_t uiValue;
    };

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};



// Capture names inferred from their use: fills the first two free slots.
struct lambda_f072903c9f43c7a96682e3ea14407c08 {
    BSPointerHandle<TESObjectREFR>& rhFirst;
    uint32_t& ruiFirst;
    BSPointerHandle<TESObjectREFR>& rhSecond;
    uint32_t& ruiSecond;

    void operator()(const BSPointerHandle<TESObjectREFR>& ahHandle, uint32_t auiValue) const
    {
        if (rhFirst.uiHandle == BSUntypedPointerHandle_21_5_hNull.uiHandle) {
            rhFirst = ahHandle;
            ruiFirst = auiValue;
        } else if (rhSecond.uiHandle == BSUntypedPointerHandle_21_5_hNull.uiHandle) {
            rhSecond = ahHandle;
            ruiSecond = auiValue;
        }
    }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140227a60
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks;
    {
        ReadGuard kGuard(ExtraRWLock);
        pLinks = static_cast<ExtraPowerLinks*>(ExtraData.GetExtraData(0xD0));
    }
    if (pLinks) {
        for (BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::iterator kIt = pLinks->PowerLinksA.begin(), kEnd = pLinks->PowerLinksA.end(); kIt != kEnd; ++kIt) {
            ExtraPowerLinks::Element* pLink = &*kIt;
            TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
            BSPointerHandle<TESObjectREFR> hRef = pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : BSUntypedPointerHandle_21_5_hNull;
            arFunc(hRef, pLink->uiValue);
        }
    }
}

template void ExtraDataList::ForEachPowerLink(lambda_f072903c9f43c7a96682e3ea14407c08&);
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_f072903c

// @f4 0x140227ca0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_lambda_3f2169cc {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int Workshop_lambda_3f2169cc_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = Workshop_lambda_3f2169cc_operator_call(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_3f2169cc

// @f4 0x140227d40  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_e6d372fb {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int Workshop_lambda_e6d372fb_operator_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = Workshop_lambda_e6d372fb_operator_call(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_e6d372fb

// @f4 0x14023a900  shared/misc/Workshop.cpp:2236
namespace ns_PowerUtils_PowerGrid_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTScatterTableBaseStub;
void BSTScatterTableBase_dtor_PowerUtils_GridConnection(BSTScatterTableBaseStub* apTable);
void BSTScatterTableBase_dtor_BSTSet(BSTScatterTableBaseStub* apTable);

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiA;
        unsigned int uiB;
    };
}

template <class Key>
class BSTSet
{
public:
    ~BSTSet() { BSTScatterTableBase_dtor_PowerUtils_GridConnection((BSTScatterTableBaseStub*)&uiPad08); }

    void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    char pad0c[0x24];
};

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor_BSTSet((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        char pad00[0x10];
    };

    class PowerGrid
    {
    public:
        ~PowerGrid();

        BSTHashMap<unsigned int, BSTSet<GridConnection>*> AdjacencyMap;  // 00
        BSTArray<GridSaveLoadData> LoadGameDataA;                       // 30
        unsigned int LoadElement;                                       // 48
        BSTArray<unsigned int> CurrentlyPoweredA;                       // 50
        float fCapacity;                                                // 68
        float fLoad;                                                    // 6c
    };
}

// src: PC_PDB_2019 0x14023a900
PowerUtils::PowerGrid::~PowerGrid()
{
    CurrentlyPoweredA.Free();
    AdjacencyMap.ClearAndDelete();
}
}   // namespace ns_PowerUtils_PowerGrid_dtor

// @f4 0x14023af30
namespace ns_Workshop_hknpCountIntersectingRefsCollector_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// The engine's heap.  src: modding community (MemoryManager::GetSingleton)
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A shared pair of names.
struct Parent {
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    volatile long refCount;
    BSFixedString ParentName;
    BSFixedString Name;
};

struct hknpCountIntersectingRefsCollector {
    uint8_t unk00[0x408];
    uint8_t members[0x28];
    Parent* spSnappedToPoint;
};

void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(void* members);
void hknpUniqueBodyIdHitCollector_dtor(hknpCountIntersectingRefsCollector* object);

// Destroys the object: releases the shared names, the member block, then the base part.
void Workshop_hknpCountIntersectingRefsCollector_dtor(hknpCountIntersectingRefsCollector* object) {
    Parent* names = object->spSnappedToPoint;
    if (names && _InterlockedDecrement(&names->refCount) == 0) {
        delete names;
    }
    BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(object->members);
    hknpUniqueBodyIdHitCollector_dtor(object);
}
}   // namespace ns_Workshop_hknpCountIntersectingRefsCollector_dtor

// @f4 0x14023c8e0  shared/misc/Workshop.cpp:8766
namespace ns_Workshop_FindCurrentPowerGenerator_operator_call {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}


extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

namespace SplineUtils
{
bool GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arPoint, unsigned int auiMask, unsigned int& aruiType,
                              bool& arbBlocked);
}

struct PickRefUpdateEvent
{
    PickRefUpdateEvent(const BSPointerHandle<TESObjectREFR>& ahRef, bool abFlag0, bool abFlag1, bool abFlag2)
        : hRef(ahRef), bFlag0(abFlag0), bFlag1(abFlag1), bFlag2(abFlag2)
    {
    }

    BSPointerHandle<TESObjectREFR> hRef;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace Workshop
{
template <class Event>
BSTEventSource<Event>& QSource();
}

extern unsigned int Workshop_LastPlacedSplineConnectionType;                   // the connection types looked for
extern unsigned int Workshop_CurrentPowerConnectionType;                   // the connection type found last
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentPowerConnection; // the reference picked last

namespace Workshop
{
// Remembers the power generator the player points at while placing a wire.
struct FindCurrentPowerGenerator
{
    void operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint);
};
}

// src: PC_PDB_2019 0x14023c8e0
void Workshop::FindCurrentPowerGenerator::operator()(BSPointerHandle<TESObjectREFR> ahRef, const NiPoint3& arContactPoint)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    unsigned int linkType = 0;
    bool hasLinks = false;
    if (SplineUtils::GetClosestConnectionType(spref, arContactPoint, Workshop_LastPlacedSplineConnectionType, linkType, hasLinks))
    {
        unsigned int uiOldType = Workshop_CurrentPowerConnectionType;
        Workshop_CurrentPowerConnectionType = linkType;
        if (linkType != uiOldType)
        {
            PickRefUpdateEvent kEvent(BSUntypedPointerHandle_21_5_hNull, false, false, true);
            QSource<PickRefUpdateEvent>().Notify(kEvent);
        }
        Workshop_hCurrentPowerConnection = ahRef;
    }
    else if (!hasLinks)
    {
        Workshop_hCurrentPowerConnection = ahRef;
    }
}
}   // namespace ns_Workshop_FindCurrentPowerGenerator_operator_call

// @f4 0x14023cb70  shared/misc/Workshop.cpp:10944
namespace ns_Workshop_IsLocationValidPrimitiveVisitor_operator_call {
// addr: 0x14023cb70
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x14023cb70 (Workshop::IsLocationValidPrimitiveVisitor call operator)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};


struct TESObjectREFR {
    char pad00[0x10];
    uint32_t iFormFlags;
    char pad14[0x20 - 0x14];
    NiRefObject handleRef;
    char pad30[0x100 - 0x30];
    ExtraDataList* spExtraList;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct LocalIsLocationValidPrimitiveVisitor {
    NiPoint3 kLocation;
    uint32_t uiPrimitiveCount;
    bool bValid;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR*& out);
// ExtraDataList::GetPrimitive
void* ExtraDataList_GetPrimitive(void* list);
// TESObjectREFR::IsLocationInsidePrimitive
bool TESObjectREFR_IsLocationInsidePrimitive(TESObjectREFR* ref, const NiPoint3& loc);

int Workshop_IsLocationValidPrimitiveVisitor_operator_call(LocalIsLocationValidPrimitiveVisitor* self, uint32_t& ahPrimitiveRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahPrimitiveRef, raw);
    NiPointer<TESObjectREFR> spprimitiveRef;
    spprimitiveRef.m_pObject = raw;
    if (spprimitiveRef.m_pObject && ExtraDataList_GetPrimitive(spprimitiveRef.m_pObject->spExtraList)) {
        ++self->uiPrimitiveCount;
        if (!((uint8_t)(spprimitiveRef.m_pObject->iFormFlags >> 11) & 1)) {
            self->bValid = TESObjectREFR_IsLocationInsidePrimitive(spprimitiveRef.m_pObject, self->kLocation);
        }
    }
    return self->bValid ? 0 : 1;
}
}   // namespace ns_Workshop_IsLocationValidPrimitiveVisitor_operator_call

// @f4 0x14023d2f0  shared/misc/Workshop.cpp:8862
namespace ns_Workshop_UpdateAllSplinesFunc_operator_call {
class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;

// src: PC_PDB_2019 (reference handle layout)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: reasoned name (the invalid reference handle)
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// src: RTTI (reference handle base); modding community (packed count)
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t QHandleIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (form layout)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: RTTI (reference event sink bases)
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }







// src: RTTI (base classes); modding community (reference data layout)
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    ObjectRefHandle GetHandle(); // src: PC_PDB_2019 0x140411410

    TESObjectCELL* parentCell;
    NiPoint3 angle;
    NiPoint3 location;
    uint64_t unresolvedReferenceData;
    TESBoundObject* objectReference;
    uint16_t refScale;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};


// src: modding community (handle table entry layout)
struct BSPointerHandleManagerEntry
{
    uint32_t handle;
    BSHandleRefObject* object;
};

// src: reasoned name (the table indexed by reference handles)
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (reference handle lookup)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result)
    {
        uint32_t value = handle.handle;
        if (value) {
            uint32_t index = value & 0x1fffff;
            uint32_t age = value & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            result = static_cast<T*>(entry.object);
            if (!(entry.handle & 0x4000000) || (entry.handle & 0x3e00000) != age ||
                result->QHandleIndex() != index) {
                handle.handle = 0;
                result = nullptr;
            }
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
};


// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};



// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry, BSTArrayHeapAllocator> kLinks;     // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x14021f080
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& value);

// src: reasoned name (splines recorded after the update attempt)
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionItemsA;

namespace BSContainer
{
    // src: PC_PDB_2019 (callback return type)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    struct ContextData;

    // src: PC_PDB_2019 0x14023d2f0 (class layout)
    struct UpdateAllSplinesFunc
    {
        BSContainer::ForEachResult operator()(ObjectRefHandle ahSplineRef, unsigned int aLinkType);

        const ContextData& rContext;
        ObjectRefHandle hRef;
        bool bAllSplinesValid;
    };
}

namespace SplineUtils
{
    // src: PC_PDB_2019 (callback type); reasoned names (known and discovered endpoints)
    struct FindOtherEndpointFunc
    {
        explicit FindOtherEndpointFunc(const ObjectRefHandle& endpoint) :
            hEndpoint(endpoint), hOtherEnd(BSUntypedPointerHandle_21_5_hNull), uiOtherLinkType(0)
        {
        }

        BSContainer::ForEachResult operator()(ObjectRefHandle reference, unsigned int linkType)
        {
            if (reference.handle != hEndpoint.handle) {
                hOtherEnd = reference;
                uiOtherLinkType = linkType;
            }
            return hOtherEnd.handle != BSUntypedPointerHandle_21_5_hNull.handle ? BSContainer::kStop : BSContainer::kContinue;
        }

        ObjectRefHandle hEndpoint;
        ObjectRefHandle hOtherEnd;
        unsigned int uiOtherLinkType;
    };

    // src: PC_PDB_2019 0x140200b50
    bool UpdateSpline(const Workshop::ContextData* context, TESObjectREFR& spline,
                      TESObjectREFR& firstEnd, unsigned int firstLinkType,
                      TESObjectREFR& otherEnd, unsigned int otherLinkType);
}

// src: PC_PDB_2019 0x140227430 (ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>)
// Hands the handle and link index of every power link of the list to the function until it answers stop; the
// list's read lock is held only for the search.
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks) {
        PowerLinkEntry* pIt = pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) : 0;
        PowerLinkEntry* pEnd =
            pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) + pLinks->kLinks.size : 0;
        for (; pIt != pEnd; ++pIt) {
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pIt->uiFormID));
            BSPointerHandle<TESObjectREFR> hLinked(pLinked ? pLinked->GetHandle() : BSUntypedPointerHandle_21_5_hNull);
            if (arFunc(hLinked, pIt->uiIndex) == BSContainer::kStop)
                break;
        }
    }
}

// src: PC_PDB_2019 0x14023d2f0
BSContainer::ForEachResult Workshop::UpdateAllSplinesFunc::operator()(ObjectRefHandle ahSplineRef,
                                                                     unsigned int aLinkType)
{
    NiPointer<TESObjectREFR> spupdateRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spupdateRef);
    NiPointer<TESObjectREFR> spwireSpline;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahSplineRef, spwireSpline);

    if (spwireSpline && spupdateRef) {
        SplineUtils::FindOtherEndpointFunc wireEndFunc(hRef);
        spwireSpline->extraList->ForEachPowerLink(wireEndFunc);

        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(wireEndFunc.hOtherEnd, spotherEnd);
        if (spotherEnd) {
            bool updated = SplineUtils::UpdateSpline(&rContext, *spwireSpline, *spupdateRef, aLinkType,
                                                     *spotherEnd, wireEndFunc.uiOtherLinkType);
            bAllSplinesValid = bAllSplinesValid && updated;
        }

        AddUnique(Workshop_UpdatePositionItemsA, spwireSpline->GetHandle());
    }

    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_UpdateAllSplinesFunc_operator_call

// @f4 0x14023e5a0
namespace ns_Workshop_hknpWorkshopIntersectCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};


class hknpCollector : public hkBaseObject {
public:
    char m_collector[0x18];
};

class hknpAnyHitCollector : public hknpCollector {
public:
    char m_hit[0x70];
};



template <class T, class Allocator, uint32_t N>
class BSTObjectArena {
public:
    BSTObjectArena();
    ~BSTObjectArena();

    char m_arena[0x40];
};

class hknpBSWorld;

namespace Workshop {

    // src: PC_PDB_2019 (layout from pack)
    class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
    public:
        void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }

        BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;
        const hknpBSWorld* pPhysicsWorld;
        bool bSinkable;
        bool IgnoreSplineIntersections;
    };

}

template <class T>
T* Create() { return new T; }

template Workshop::hknpWorkshopIntersectCollector* Create<Workshop::hknpWorkshopIntersectCollector>();
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_scalar_deleting_dtor

// @f4 0x14023f150  shared/misc/Workshop.cpp:3578
namespace ns_PowerUtils_PowerGrid_AddEdgeToNode {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// shared end-of-chain marker of the scatter tables
extern char BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection[];

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                --lastFree;
                lastFree &= size - 1;
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14022a800
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->SetValue(value);
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    void Insert(const K& key) { table.SetAt(key, key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};



namespace PowerUtils {

// one edge of the power grid: the node it leads to and the connection that carries it
struct GridConnection {
    GridConnection(unsigned int aNode, unsigned int aConnection) : uiNode(aNode), uiConnection(aConnection) {}
    bool operator==(const GridConnection& other) const { return uiNode == other.uiNode && uiConnection == other.uiConnection; }

    unsigned int uiNode;
    unsigned int uiConnection;
};

struct GridSaveLoadData;

class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> AdjacencySet;

private:
    void AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection);

public:
    BSTHashMap<unsigned int, AdjacencySet*, BSTDefaultScatterTable> AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    unsigned int LoadElement;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

// edges are hashed by their eight bytes
template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    static bool Equal(const PowerUtils::GridConnection& left, const PowerUtils::GridConnection& right) { return left == right; }
    static unsigned int Hash(const PowerUtils::GridConnection& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
        return hash;
    }
};

// src: PC_PDB_2019 0x14023f150
// Adds an edge from one node to another, creating the node's edge set on first use.
void PowerUtils::PowerGrid::AddEdgeToNode(unsigned int aFromNode, unsigned int aToNode, unsigned int aConnection)
{
    AdjacencySet* padjacencySet = 0;
    if (!AdjacencyMap.GetAt(aFromNode, padjacencySet)) {
        padjacencySet = new AdjacencySet;
        AdjacencyMap.SetAt(aFromNode, padjacencySet);
    }
    if (padjacencySet)
        padjacencySet->Insert(GridConnection(aToNode, aConnection));
}
}   // namespace ns_PowerUtils_PowerGrid_AddEdgeToNode

// @f4 0x140240160  shared/misc/Workshop.cpp:3206
namespace ns_PowerUtils_PowerGrid_CalculateCapacityAndLoad {
// PowerUtils_PowerGrid_CalculateCapacityAndLoad: 89 bytes.
// Real name (PC_PDB_2019): PowerUtils::PowerGrid::CalculateCapacityAndLoad
// Declaration: void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
// Decorated: ?CalculateCapacityAndLoad@PowerGrid@PowerUtils@@QEAAXXZ
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x140240160

namespace PowerUtils
{
    struct GridAdjacencyMapNode;

    class PowerGrid
    {
    public:
        void CalculateCapacityAndLoad();

        uint64_t adjacencyMapHeader;    // 0x0
        char adjacencyTable[0x60];      // 0x8
        float fCapacity;                // 0x68
        float fLoad;                    // 0x6c
    };
}

// std::_Func_base<ForEachResult, GridAdjacencyMapNode&>: the callable held by the std::function.
class NodeFunctionImpl
{
public:
    virtual NodeFunctionImpl* _Copy(void* apWhere) const;
    virtual NodeFunctionImpl* _Move(void* apWhere);
    virtual int _Do_call(PowerUtils::GridAdjacencyMapNode& arNode);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDealloc);
};

// std::_Func_impl<_Callable_obj<lambda>>'s vtable for the lambda that sums each node's capacity and load.
extern const void* std_Func_impl_vftable_lambda_8ecb0e8b;

// std::function<ForEachResult(GridAdjacencyMapNode&)> holding the lambda (capturing the grid) in its small buffer.
struct NodeFunction
{
    __forceinline ~NodeFunction()
    {
        if (pImpl)
            pImpl->_Delete_this(pImpl != (NodeFunctionImpl*)this);
    }

    const void* pVtable;
    PowerUtils::PowerGrid* pGrid;
    void* pSpare;
    NodeFunctionImpl* pImpl;
};

// BSTScatterTableBase<...>::ForEachImpl<lambda>: the hash map's ForEach, given a wrapper holding the functor by reference.
struct NodeFunctionRef
{
    NodeFunction* pFunction;
};
void BSTScatterTableBase_ForEachImpl_BSTSet(void* apTable, NodeFunctionRef& arFunctor);

void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
{
    fCapacity = 0.0f;
    fLoad = 0.0f;
    NodeFunction kFunction;
    kFunction.pVtable = &std_Func_impl_vftable_lambda_8ecb0e8b;
    kFunction.pGrid = this;
    kFunction.pImpl = (NodeFunctionImpl*)&kFunction;
    NodeFunctionRef kRef = { &kFunction };
    BSTScatterTableBase_ForEachImpl_BSTSet(adjacencyTable, kRef);
}
}   // namespace ns_PowerUtils_PowerGrid_CalculateCapacityAndLoad

// @f4 0x140244c30  shared/misc/Workshop.cpp:8790
namespace ns_Workshop_FindMagnetismRefrenceAlongLook_IsValid {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern BSPointerHandle<TESObjectREFR> Workshop_hPlacementItem; // the reference being placed
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop; // the current workshop

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef);

    class FindMagnetismRefrenceAlongLook
    {
    public:
        bool IsValid(TESObjectREFR& arRef) const;
    };
}

// src: PC_PDB_2019 0x140244c30
bool Workshop::FindMagnetismRefrenceAlongLook::IsValid(TESObjectREFR& arRefr) const
{
    bool bValid = false;
    if (!(arRefr.GetHandle() == Workshop_hPlacementItem))
    {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        bValid = IsWorkshopItem(arRefr) || WorkshopCanCreateRef(spworkshop, arRefr);
    }
    return bValid;
}
}   // namespace ns_Workshop_FindMagnetismRefrenceAlongLook_IsValid

// @f4 0x140248020  shared/misc/Workshop.cpp:11989
namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESDestructionStageChangedEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};


// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESFileArray;
class TESObjectCELL;
class BGSInventoryList;
class TESObjectREFR {
public:
    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference's destruction stage changes.  src: PC_PDB_2019 (TESDestructionStageChangedEvent)
struct TESDestructionStageChangedEvent {
    NiPointer<TESObjectREFR> hObject;
    uint32_t uiStartingStage;
    uint32_t uiEndingStage;
};

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent;
struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arItem, bool abNeedsRepair, bool abDestroyed);
};

// The task queue singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*);
};

// Queues a destruction event for the workshop when a linked item is destroyed or needs repair.
// src: PC_PDB_2019 0x140248020
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.hObject);
    if (spRef) {
        TESObjectREFR* pWorkshop = spRef->pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
        if (pWorkshop) {
            bool bNeedsRepair = ItemNeedsRepair(spRef);
            bool bDestroyed = arEvt.uiEndingStage == 0 && arEvt.uiStartingStage > 0;
            if (bNeedsRepair || bDestroyed) {
                TaskQueueInterface_pInstance->QueueProcessWorkshopDestructionEvent(*pWorkshop, *spRef, bNeedsRepair, bDestroyed);
            }
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESDestructionStageChangedEvent

// @f4 0x1402480d0  shared/misc/Workshop.cpp:11952
namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESOpenCloseEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};


// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESFileArray;
class TESObjectCELL;
class BGSInventoryList;
class TESObjectREFR {
public:
    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct TESDestructionStageChangedEvent;

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent {
    NiPointer<TESObjectREFR> pRef;
    NiPointer<TESObjectREFR> pActiveRef;
    bool bOpened;
};

struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// An activator form.  src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI {
public:
    static bool IsSwitch(const TESForm* apForm);
};

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arSwitch, bool abOpened);
};

// The task queue singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*);
};

// Queues a switch event for the workshop when a linked switch that needs no repair is opened or closed.
// src: PC_PDB_2019 0x1402480d0
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.pRef);
    if (arEvt.pRef) {
        TESObjectREFR* pWorkshop = arEvt.pRef->pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
        if (pWorkshop && TESObjectACTI::IsSwitch(arEvt.pRef->pObjectReference) && !ItemNeedsRepair(arEvt.pRef)) {
            TaskQueueInterface_pInstance->QueueProcessWorkshopSwitchEvent(*pWorkshop, *spRef, arEvt.bOpened);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESOpenCloseEvent

// @f4 0x14024b620  shared/misc/Workshop.cpp:3269
namespace ns_PowerUtils_PowerGrid_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *, const void *, unsigned, unsigned,
                          unsigned);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, unsigned, unsigned);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  void *methods;
  char *buffer;
  unsigned capacity, position;
  template <class T> void write(T const *source, unsigned bytes = sizeof(T)) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), 0);
      return;
    }
    T value = *source;
    unsigned end = position + sizeof(T);
    if (end > capacity)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(buffer + position) = value;
    position = end;
  }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
namespace PowerUtils {
struct GridSaveLoadData {
  unsigned from, to, connection;
};
} // namespace PowerUtils
class ChunkQueue : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ChunkQueue()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~ChunkQueue();
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods std_Func_impl_vftable_lambda_a3113fde;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue &edges) {
    storage.methods = &std_Func_impl_vftable_lambda_a3113fde;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void BSTScatterTableBase_ForEachImpl_BSTSet(const void *, CollectEdges *const &);
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned &operator[](unsigned i) { return static_cast<unsigned *>(data)[i]; }
};
namespace PowerUtils {
class PowerGrid {
  GridAdjacencyMap AdjacencyMap;
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;
  float fCapacity, fLoad;

public:
  void SaveGame(BGSSaveFormBuffer *);
};

// src: PC_PDB_2019 0x14024b620
void PowerGrid::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  ChunkQueue EdgeAndConnectionSaveA;
  {
    CollectEdges visitor(EdgeAndConnectionSaveA);
    BSTScatterTableBase_ForEachImpl_BSTSet(AdjacencyMap.table, &visitor);
  }
  unsigned uiedgeASize = EdgeAndConnectionSaveA.size;
  apSaveGameBuffer->write<unsigned>(&uiedgeASize);
  ChunkQueue::Iterator it = EdgeAndConnectionSaveA.begin();
  ChunkQueue::Iterator end = EdgeAndConnectionSaveA.end();
  for (; it.value != end.value; it.advance()) {
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->from, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->to, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, it.value->connection, 0);
  }
  apSaveGameBuffer->write<float>(&fCapacity);
  apSaveGameBuffer->write<float>(&fLoad);
  FormArray *powered = &CurrentlyPoweredA;
  unsigned count = powered ? CurrentlyPoweredA.size : 0;
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, CurrentlyPoweredA[i], 0);
}
} // namespace PowerUtils
}   // namespace ns_PowerUtils_PowerGrid_SaveGame

// @f4 0x1429bad30  shared/misc/Workshop.cpp:15485
namespace ns_init_bWorkshopEnableGridBasedSnapping {
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
}   // namespace ns_init_bWorkshopEnableGridBasedSnapping

// @f4 0x1429badf0  shared/misc/Workshop.cpp:15484
namespace ns_init_bWorkshopItemCastSphere {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace ns_init_bWorkshopItemCastSphere

// @f4 0x1429bbf00  shared/misc/Workshop.cpp:15548
namespace ns_init_fWorkshopSnapIntersectAdjust {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace ns_init_fWorkshopSnapIntersectAdjust

// @f4 0x1429bc050  shared/misc/Workshop.cpp:1404
namespace ns_init_fWorkshopSplineMaxSlack {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace ns_init_fWorkshopSplineMaxSlack

// @f4 0x1429bc0c0  shared/misc/Workshop.cpp:1403
namespace ns_init_fWorkshopSplineMinSlack {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace ns_init_fWorkshopSplineMinSlack

// @f4 0x1429bc530  shared/misc/Workshop.cpp:145
namespace ns_init_sIn {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace ns_init_sIn

// @f4 0x1429bc590  shared/misc/Workshop.cpp:146
namespace ns_init_sOut {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace ns_init_sOut

// @f4 0x1429bc5f0  shared/misc/Workshop.cpp:4238
namespace ns_init_sTerminalLinkKeywordPrefix {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace ns_init_sTerminalLinkKeywordPrefix

// @f4 0x1429bc650  shared/misc/Workshop.cpp:144
namespace ns_init_sWireDisplayName {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace ns_init_sWireDisplayName

// @f4 0x1429bc830  shared/misc/Workshop.cpp:139
namespace ns_init_sWorkshopMenuBuildText {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace ns_init_sWorkshopMenuBuildText

// @f4 0x1429bc890  shared/misc/Workshop.cpp:141
namespace ns_init_sWorkshopMenuComponentsText {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace ns_init_sWorkshopMenuComponentsText

// @f4 0x1429bc8f0  shared/misc/Workshop.cpp:143
namespace ns_init_sWorkshopMenuLogicText {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace ns_init_sWorkshopMenuLogicText

// @f4 0x1429bc950  shared/misc/Workshop.cpp:140
namespace ns_init_sWorkshopMenuRepairText {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace ns_init_sWorkshopMenuRepairText

// @f4 0x1429bd030  shared/misc/Workshop.cpp:151
namespace ns_init_uWorkshopLogicGateLoopFailsafe {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace ns_init_uWorkshopLogicGateLoopFailsafe

// @f4 0x1429bd090  shared/misc/Workshop.cpp:154
namespace ns_init_uWorkshopSnapTargetOnlyThreshold {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace ns_init_uWorkshopSnapTargetOnlyThreshold

// @f4 0x142b5f430
// src: PC_PDB_2019 0x1429bad30: bWorkshopEnableGridBasedSnapping. One definition, two functions: its dynamic initializer 0x1429bad30 and its atexit
// destructor 0x142b5f430.
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);

// @f4 0x142b5f4b0
namespace ns_atexit_bWorkshopItemCastSphere {
// src: PC_PDB_2019 0x1429badf0: bWorkshopItemCastSphere. One definition, two functions: its dynamic initializer 0x1429badf0 and its atexit
// destructor 0x142b5f4b0.
SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
}   // namespace ns_atexit_bWorkshopItemCastSphere

// @f4 0x142b5fef0
namespace ns_atexit_fWorkshopSnapIntersectAdjust {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace ns_atexit_fWorkshopSnapIntersectAdjust

// @f4 0x142b5ffb0
namespace ns_atexit_fWorkshopSplineMaxSlack {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace ns_atexit_fWorkshopSplineMaxSlack

// @f4 0x142b5fff0
namespace ns_atexit_fWorkshopSplineMinSlack {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace ns_atexit_fWorkshopSplineMinSlack

// @f4 0x142b60130
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);

// @f4 0x142b60300
namespace ns_atexit_sIn {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace ns_atexit_sIn

// @f4 0x142b60340
namespace ns_atexit_sOut {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace ns_atexit_sOut

// @f4 0x142b60380
namespace ns_atexit_sTerminalLinkKeywordPrefix {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace ns_atexit_sTerminalLinkKeywordPrefix

// @f4 0x142b603c0
namespace ns_atexit_sWireDisplayName {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace ns_atexit_sWireDisplayName

// @f4 0x142b60500
namespace ns_atexit_sWorkshopMenuBuildText {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace ns_atexit_sWorkshopMenuBuildText

// @f4 0x142b60540
namespace ns_atexit_sWorkshopMenuComponentsText {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace ns_atexit_sWorkshopMenuComponentsText

// @f4 0x142b60580
namespace ns_atexit_sWorkshopMenuLogicText {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace ns_atexit_sWorkshopMenuLogicText

// @f4 0x142b605c0
namespace ns_atexit_sWorkshopMenuRepairText {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace ns_atexit_sWorkshopMenuRepairText

// @f4 0x142b60b00
namespace ns_atexit_uWorkshopLogicGateLoopFailsafe {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace ns_atexit_uWorkshopLogicGateLoopFailsafe

// @f4 0x142b60b40
namespace ns_atexit_uWorkshopSnapTargetOnlyThreshold {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace ns_atexit_uWorkshopSnapTargetOnlyThreshold
