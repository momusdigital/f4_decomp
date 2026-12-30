// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "AITimeStamp.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "shared/BSIRagdollDriver.h"
#include "shared/IMovementPlayerControlsFilter.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "BSTSingletonImplicit.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "AIProcess.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSTArrayIterator.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "types/BGSLocation.h"
#include "types/TESClimate.h"
#include "types/BGSGrassManager.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/BGSActorCellEvent.h"
#include "types/BGSInstancedQuestObjective.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphVariableCache.h"

// @f4 0x140ea0240  game/ai/PlayerCharacter.cpp:4713
namespace ns_PlayerCharacter_SetParentCell {
class TESObjectREFR;
class Actor;
class TESObjectCELL;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};


class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void InsertChildAt();
    virtual void Unk_3c();
    virtual void DetachChild(NiAVObject* apChild);

    char pad10[0x28 - 0x10];
    NiAVObject* m_pParent;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(uint32_t auiIndex) const { return auiIndex < m_usSize ? m_pBase[auiIndex] : 0; }

    char pad30[0x128 - 0x30];
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

class TESForm
{
public:
    virtual void Unk_000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_005();
    virtual void Unk_006();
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
    virtual void Unk_032();
    virtual void Unk_033();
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
    virtual void Unk_04c();
    virtual void Unk_04d();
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
    virtual void Unk_070();
    virtual void Unk_071();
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
    virtual void Unk_08b();
    virtual void Unk_08c();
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
    virtual void Unk_0a1();
    virtual void Unk_0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void UpdateCellTransitionState(bool abForce);
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_0b3();
    virtual void Unk_0b4();
    virtual void Unk_0b5();
    virtual void Unk_0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool GetIsCommandable(bool abCheck);

    uint32_t GetFormID() const { return iFormID; }
    bool GetFormFlag4() const { return (iFormFlags >> 4) & 1; }
    int GetFormType() const { return formType; }

    char pad08[0x8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    char pad18[2];
    uint8_t formType;
    char pad1b[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESWorldSpace : public TESForm
{
public:
    TESClimate* GetClimate() const;
    bool GetHasBorderRegion() const;
    bool GetNoGrass() const;
};

class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    NiNode* Get3D() const;
    bool IsInterior() const { return cCellFlags & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char pad20[0x40 - 0x20];
    uint8_t cCellFlags;
    char pad41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;
};

class ExtraDataList
{
public:
    void SetMultiBoundRef(TESObjectREFR* apRef);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char padc0[0xd0 - 0xc0];
    float fPosX;
    float fPosY;
    float fPosZ;
    char paddc[0x100 - 0xdc];
    ExtraDataList* pExtraList;
};

namespace TESObjectREFR_Events
{
    void SendActorLocationChange(const NiPointer<TESObjectREFR>& aspRef, BGSLocation* apOldLocation, BGSLocation* apNewLocation);
}

class BGSChangeLocationEvent
{
public:
    BGSChangeLocationEvent(TESObjectREFR* apRef, BGSLocation* apOldLocation, BGSLocation* apNewLocation);

    char pad00[0x18];
};

extern uint32_t BGSChangeLocationEvent_uiIndex;

class BGSStoryEventManager
{
public:
    uint32_t AddEvent(const BGSChangeLocationEvent& arEvent) { return AddEvent(BGSChangeLocationEvent_uiIndex, &arEvent); }

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};


class TES
{
public:
    static void InitFadeOutMultipliers();
};

class Sky
{
public:
    static Sky* GetInstance();
    void SetCurrentClimate(TESClimate* apClimate, bool abForce);
};

class PlayerCamera
{
public:
    void MovePhysicsBodyToWorld(TESObjectCELL* apOldCell, TESObjectCELL* apNewCell);
};

class ModelLoader
{
public:
    void UpdateQueuedReferencePriorities(TESObjectCELL* apCell);
};


class PlayerRegionState
{
public:
    char pad00[0x61];
    bool bInRegion;
};

class MainState
{
public:
    char pad00[0xc5];
    bool bFlagC5;
    bool bFlagC6;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern MainState* tes_2;
extern SettingT<INISettingCollection> bEnableBorderRegion;
extern float HALF_CELL_WIDTH_FLOAT;

struct Vec3
{
    Vec3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    Vec3 operator-(const Vec3& arPt) const { return Vec3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float x, y, z;
};

struct BGSActorCellEvent
{
    enum CellFlag { kEnter = 0, kLeave = 1 };

    BGSActorCellEvent(BSPointerHandle<Actor> ahActor, uint32_t auiCellID, CellFlag aeFlags) : hActor(ahActor), uiCellID(auiCellID), eFlags(aeFlags) {}

    BSPointerHandle<Actor> hActor;
    uint32_t uiCellID;
    CellFlag eFlags;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);

    char pad00[0x58];
};

class Actor : public TESObjectREFR
{
public:
    virtual void SetParentCell(TESObjectCELL* apCell);

    BSPointerHandle<Actor> GetHandle()
    {
        if ((uiRefCount & 0x3ff) == 0) {
            BSPointerHandle<Actor> h;
            h.iHandle = BSUntypedPointerHandle_21_5_hNull;
            return h;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char pad108[0x4c8 - 0x108];
};

class PlayerCharacter : public Actor, public BSTEventSource<BGSActorCellEvent>
{
public:
    virtual void SetParentCell(TESObjectCELL* apCell);
    void RefreshMapMarkerArray();

    char pad520[0x700 - 0x520];
    float fLastKnownGoodX;
    float fLastKnownGoodY;
    float fLastKnownGoodZ;
    char pad70c[0xa38 - 0x70c];
    NiPointer<NiAVObject> spAutoAimDebugSphere;
    char pada40[0xc20 - 0xa40];
    TESForm* pLastKnownGoodLocation;
    char padc28[0xcc8 - 0xc28];
    BGSLocation* pCurrentLocation;
    char padcd0[0xdfe - 0xcd0];
    uint8_t cFlagsDFE;

    float GetSquaredDistanceToLastKnownGood() const
    {
        Vec3 v = Vec3(fPosX, fPosY, fPosZ) - Vec3(fLastKnownGoodX, fLastKnownGoodY, fLastKnownGoodZ);
        return v.x * v.x + v.y * v.y + v.z * v.z;

    }
    bool IsOutsideLastKnownGood(TESForm* pLast, TESObjectCELL* apCell) const
    {
        if (pLast) {
            switch (pLast->GetFormType()) {
            case 0x3f:
                if (pLast != apCell)
                    return true;
                break;
            case 0x4a:
                if (pLast != apCell->GetWorldSpace())
                    return true;
                break;
            }
        }
        return GetSquaredDistanceToLastKnownGood() > HALF_CELL_WIDTH_FLOAT * HALF_CELL_WIDTH_FLOAT;
    }
};

// src: PC_PDB_2019 0x140ea0240
void PlayerCharacter::SetParentCell(TESObjectCELL* apCell)
{
    TESObjectCELL* pOldCell = pParentCell;
    if (apCell == pOldCell)
        return;
    if (pOldCell)
        BSTEventSource<BGSActorCellEvent>::Notify(BGSActorCellEvent(GetHandle(), pOldCell->GetFormID(), BGSActorCellEvent::kLeave));
    if (apCell)
        BSTEventSource<BGSActorCellEvent>::Notify(BGSActorCellEvent(GetHandle(), apCell->GetFormID(), BGSActorCellEvent::kEnter));
    pExtraList->SetMultiBoundRef(0);
    if (apCell) {
        if (!apCell->GetFormFlag4()) {
            BGSLocation* pLocation = apCell->GetLocation();
            if (pCurrentLocation != pLocation) {
                BGSChangeLocationEvent changeLocationEvent(this, pCurrentLocation, pLocation);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(changeLocationEvent);
                TESObjectREFR_Events::SendActorLocationChange(NiPointer<TESObjectREFR>(this), pCurrentLocation, pLocation);
                pCurrentLocation = pLocation;
                TES::InitFadeOutMultipliers();
            }
        }
        if (spAutoAimDebugSphere) {
            NiNode* p3D = apCell->Get3D();
            NiAVObject* pChild = p3D ? p3D->GetAt(1) : 0;
            pChild->AttachChild(spAutoAimDebugSphere, true);
        }
    } else if (spAutoAimDebugSphere) {
        if (spAutoAimDebugSphere->m_pParent)
            spAutoAimDebugSphere->m_pParent->DetachChild(spAutoAimDebugSphere);
        spAutoAimDebugSphere = 0;
    }
    Actor::SetParentCell(apCell);
    if (apCell) {
        UpdateCellTransitionState(false);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->MovePhysicsBodyToWorld(pOldCell, apCell);
        BSTSingletonSDMBase_pinstanceS_ModelLoader->UpdateQueuedReferencePriorities(0);
        TESWorldSpace* pWorldSpace = apCell->GetWorldSpace();
        TESClimate* pClimate = pWorldSpace ? pWorldSpace->GetClimate() : 0;
        Sky::GetInstance()->SetCurrentClimate(pClimate, false);
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager->SetEnabled(pWorldSpace ? !pWorldSpace->GetNoGrass() : false);
        RefreshMapMarkerArray();
        if (bEnableBorderRegion.uValue.b && pWorldSpace && pWorldSpace->GetHasBorderRegion() && !tes_2->bFlagC5 &&
            !tes_2->bFlagC6 && !GetIsCommandable(false) && !BSTSingletonSDMBase_pinstanceS_PlayerRegionState->bInRegion) {
            TESForm* pLast = pLastKnownGoodLocation;
            if (pLast) {
                switch (pLast->GetFormType()) {
                case 0x3f:
                    if (pLast != apCell)
                        goto reset;
                    break;
                case 0x4a:
                    if (pLast == apCell->GetWorldSpace())
                        break;
                    goto reset;
                }
            }
            if (GetSquaredDistanceToLastKnownGood() > HALF_CELL_WIDTH_FLOAT * HALF_CELL_WIDTH_FLOAT)
reset:
                cFlagsDFE |= 4;
        }
    }
}
}   // namespace ns_PlayerCharacter_SetParentCell

// @f4 0x140ea0740  game/ai/PlayerCharacter.cpp:4828
namespace ns_PlayerCharacter_ReturnToLastKnownGoodPosition {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};


template <class T>
class NiPointer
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
        if (m_pObject != apObject)
        {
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
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
enum ENUM_FORM_ID
{
    CellFormType = 0x3F,   // value names reasoned: TESObjectCELL and TESWorldSpace form types
    WorldSpaceFormType = 0x4A
};

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    float x, y, z;
};


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

__declspec(align(16)) class NiPoint3A : public NiPoint3 {};
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A angle;   // +0x00 (name is a guess)
    NiPoint3A location;   // +0x10 (name is a guess)
    TESBoundObject* pUnknown20;   // +0x20 meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};
class NiAVObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR;

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the null reference handle

// Bases and members from the 2019 symbols.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    virtual NiAVObject* Get3D(bool) const;
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8();
    virtual void UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518();
    virtual void UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548();
    virtual void UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578();
    virtual void UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(), UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8();
    virtual void UnknownVirtual5E0(), UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608();
    virtual void UnknownVirtual610(), UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628(), UnknownVirtual630(), UnknownVirtual638();
    virtual void UnknownVirtual640();

    TESObjectCELL* pParentCell;   // +0xB8
    OBJ_REFR data;   // +0xC0
    LOADED_REF_DATA* pLoadedData;   // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;
    unsigned short usRefScale;   // +0x108
    unsigned char eModelState;   // +0x10A
    bool bPredestroyed;   // +0x10B
    uint32_t uiUnknown10C;
};

template<class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class TESPackage;
class CombatController;
class TESFaction;
class MagicItem;
class CastPowerItem;
class TESRace;
class Perks;
struct Modifiers { float fModifiers[3]; };

class TESWorldSpace;
class NiCamera;
class NiObjectNET;
class NiNode;

class TESFullName
{
public:
    virtual ~TESFullName();
    uint64_t uiUnknown08;   // meaning unknown
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    void AddReference(TESObjectREFR* apRef, bool abUnknown);   // second parameter: meaning unknown

    BSSpinLock GrassCreateLock;   // +0x30
    BSSpinLock GrassTaskLock;   // +0x38
    unsigned short sCellFlags;   // +0x40
};

class TESDataHandler
{
public:
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abCreate);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

// Layout not modelled before +0x30.
class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20;   // NiObjectNET part (meaning unknown)
    NiNode* m_pkParent;   // +0x28
    NiTransform m_kLocal;   // +0x30
};

class bhkPhysicsSystem;

// Layout not modelled before +0x20.
class bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionObjectBase();
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    static void ResetSim(NiAVObject* apObject, bool abUnknown);   // second parameter: meaning unknown

    NiPointer<bhkPhysicsSystem> spSystem;   // +0x20
    unsigned int uiSystemBodyIdx;   // +0x28
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {};

// 48 bytes; the constructor fills two NiPoint3 after the NiExtraData part (names unknown).
class BSBound
{
public:
    virtual ~BSBound();
    uint64_t uiUnknown08, uiUnknown10;   // NiExtraData part (meaning unknown)
    NiPoint3 kUnknown18;   // meaning unknown
    NiPoint3 kUnknown24;   // meaning unknown
};

// Layout not modelled (96 bytes, +0x2A0 to +0x300 in the controller).
class hknpCharacterContext
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;   // meaning unknown
};

// Bases from the game's RTTI; member types from the constructor's stores (names unknown).
class bhkICharOrientationController;
class bhkCharacterController : public bhkNPCollisionObjectUnlinked,
    public BSTEventSource<bhkCharacterMoveFinishEvent>, public BSTEventSource<bhkNonSupportContactEvent>,
    public BSTEventSource<bhkCharacterStateChangeEvent>
{
public:
    uint64_t uiUnknown138;
    hkVector4f kUnknown140;
    uint64_t uiUnknown150;
    uint32_t uiUnknown158;
    uint32_t uiUnknown15C;
    hkVector4f kUnknown160, kUnknown170;
    hkVector4f kVelocityModifier;   // +0x180 (name reasoned: SetVelocityModifier stores it)
    hkVector4f kUnknown190, kUnknown1A0, kUnknown1B0, kUnknown1C0, kUnknown1D0, kUnknown1E0;
    BSBound kUnknown1F0;
    BSBound kUnknown220;
    NiPoint3 kUnknown250;   // stored as three floats together by SetWorld and Move
    NiPoint3 kUnknown25C;   // type is a guess
    bhkICharOrientationController* pUnknown268;
    uint16_t usUnknown270;
    uint32_t uiUnknown274;
    uint64_t uiUnknown278;
    hkVector4f kUnknown280, kUnknown290;
    hknpCharacterContext kContext;   // +0x2A0
    unsigned int uiFlags;   // +0x300 (name is a guess)
};

// Bases and members from the 2019 symbols; members of types this file does not model are unknowns.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual648();   // placeholder for a slot this function does not use
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateCharController);   // parameter names are guesses

    bool GetMount(NiPointer<Actor>& arspMount) const;
    bhkCharacterController* GetCharController() const;
    bool IsOnMount() const;

    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;   // +0x2D4
    NiPoint3 EditorLocCoord;   // +0x2D8
    NiPoint3 EditorLocRot;   // +0x2E4
    TESForm* pEditorLocForm;   // +0x2F0
    BGSLocation* pEditorLocation;   // +0x2F8
    AIProcess* pCurrentProcess;   // +0x300
    ActorMover* pActorMover;   // +0x308
    BGSKeyword* pSpeakingAnimArchType;   // +0x310
    uint64_t uiUnknown318;
    TESPackage* pInitialPackage;   // +0x320
    CombatController* pCombatController;   // +0x328
    TESFaction* pVendorFaction;   // +0x330
    uint64_t uiUnknown338;
    uint64_t uiUnknown340;
    uint64_t uiUnknown348;
    uint64_t uiUnknown350;
    uint64_t uiUnknown358;
    uint64_t uiUnknown360;
    uint64_t uiUnknown368;
    BGSDialogueBranch* pExclusiveBranch;   // +0x370
    uint32_t uiUnknown378;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;   // +0x380
    BSPointerHandle<Actor> hMyKiller;   // +0x384
    float fCheckMyDeadBodyTimer;   // +0x388
    float fVoiceTimer;   // +0x38C
    float fVoiceLengthTotal;   // +0x390
    float fUnderWaterTimer;   // +0x394
    int iThiefCrimeStamp;   // +0x398
    int iActionValue;   // +0x39C
    float fTimeronAction;   // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer;   // +0x3A4
    unsigned int iIntimidateBribeDayStamp;   // +0x3A8
    float fEquippedWeight;   // +0x3AC
    uint64_t uiUnknown3B0;
    uint64_t uiUnknown3B8;
    uint64_t uiUnknown3C0;
    ActorMagicCaster* pMagicCastersA[4];   // +0x3C8
    MagicItem* pSelectedSpell[4];   // +0x3E8
    CastPowerItem* pCastPowerItems;   // +0x408
    TESForm* pSelectedPower;   // +0x410
    TESRace* pRace;   // +0x418
    Perks* pPerks;   // +0x420
    uint64_t uiUnknown428;
    uint64_t uiUnknown430;
    uint32_t uiUnknown438;
    unsigned int uiFlags;   // +0x43C
    unsigned int uiMoreFlags;   // +0x440
    Modifiers HealthModifiers;   // +0x444
    Modifiers ActionPointsModifiers;   // +0x450
    Modifiers StaminaModifiers;   // +0x45C
    Modifiers RadsModifiers;   // +0x468
    float fLastUpdate;   // +0x474
    unsigned int iLastSeenTime;   // +0x478
    float fArmorRating;   // +0x47C
    float fArmorBaseFactorSum;   // +0x480
    unsigned int nVisFlags : 4;   // +0x484
    bool bRaceSwitchPending : 1;   // +0x488
    char cSoundCallBackSet;   // +0x489
    bool bTrespassing;   // +0x48A
    uint8_t ucUnknown48B;
    uint32_t hUnknown48C;
};

template <class Key, class Value> class BSTDefaultScatterTable;
// Layout not modelled (48 bytes).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
// Layout not modelled (32 bytes).
template <class Key, class Value>
class NiTMap
{
public:
    virtual ~NiTMap();
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};
// Layout not modelled (24 bytes).
template <class T>
class BSTValueEventSource
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};
// Layout not modelled (44 bytes).
struct PlayerCoverData
{
    uint32_t uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14;   // meaning unknown
    uint32_t uiUnknown18, uiUnknown1C, uiUnknown20, uiUnknown24, uiUnknown28;   // meaning unknown
};
// 96 bytes. Field names are guesses from this function: a world space or an interior cell, a position and an angle.
struct PLAYER_TARGET_LOC
{
    PLAYER_TARGET_LOC()
        : pWorldSpace(0), pInteriorCell(0), uiUnknown10(0), uiUnknown30(0), uiUnknown38(0), uiUnknown40(0),
          hUnknown48(BSUntypedPointerHandle_21_5_hNull), hUnknown4C(BSUntypedPointerHandle_21_5_hNull), uiUnknown50(0),
          bUnknown54(true), bUnknown55(true), bUnknown56(false), bUnknown57(false), bUnknown58(true)
    {
    }

    TESWorldSpace* pWorldSpace;   // +0x00
    TESObjectCELL* pInteriorCell;   // +0x08
    uint64_t uiUnknown10;   // meaning unknown
    NiPoint3 location;   // +0x18
    NiPoint3 angle;   // +0x24
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hUnknown48;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hUnknown4C;   // meaning unknown
    uint32_t uiUnknown50;   // meaning unknown
    bool bUnknown54;   // meaning unknown
    bool bUnknown55;   // meaning unknown
    bool bUnknown56;   // meaning unknown
    bool bUnknown57;   // meaning unknown
    bool bUnknown58;   // meaning unknown
};
enum PLAYER_ACTION {};
enum DEFAULT_OBJECT {};
class MenuOpenCloseEvent;
struct PositionPlayerEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
class BGSActorDeathEvent;
class PickRefUpdateEvent;
class TESQuestStageItem;
class TESQuest;
class QuestTargetArray;
struct CrimeGoldStruct; struct StolenItemValueStruct; struct FriendshipFactionsStruct; struct SayOnceTimeStampStruct;
class Projectile;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class DialoguePackage;
class ImageSpaceModifierInstanceDOF;
class NiAVObject;
class BGSNote;
class NiNode;
class TeleportPath;
class TESClass;
class AlchemyItem;
class BSLight;
class NiLight;
class CombatGroup;
class EquippedItem;
class PlayerCommandTypeEvent;
class PlayerAutoAimActorEvent;

// Bases and members from the 2019 symbols up to +0xCEC; the symbols leave out the members after it.
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter,
    public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>,
    public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>
{
public:
    // 12 bytes; the player's constructor sets each entry to -1.0, the null handle and 16 (names unknown).
    struct PlayerActionObject
    {
        float fUnknown00;   // meaning unknown
        uint32_t uiUnknown04;   // meaning unknown
        uint32_t uiUnknown08;   // meaning unknown
    };
    enum GrabbingType {};

    void ReturnToLastKnownGoodPosition(bool abPositionPlayer);

    BSSpinLock ActorToDisplayOnHUDLock;   // +0x628
    BSSpinLock QuestTargetLock;   // +0x630
    BSTHashMap<const TESFaction*, CrimeGoldStruct> CrimeGoldMap;   // +0x638
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;   // +0x668
    PlayerCoverData CoverData;   // +0x698
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;   // +0x6C4
    BSTHashMap<const TESFaction*, FriendshipFactionsStruct> FactionOwnerFriendsMap;   // +0x6C8
    uint64_t uiUnknown6F8;
    NiPoint3A LastKnownGoodPosition;   // +0x700
    NiPoint3A LastKnownGoodNavmeshPosition;   // +0x710
    NiPoint3 BulletAutoAim;   // +0x720
    NiPoint3 CachedVelocity;   // +0x72C
    BSTArray<BSPointerHandle<TESObjectREFR> > CurrentMapMarkers;   // +0x738
    uint64_t uiUnknown750;
    uint64_t uiUnknown758;
    uint64_t uiUnknown760;
    BSTArray<BSPointerHandle<Projectile> > RunesCast;   // +0x768
    BSTArray<TESImageSpaceModifier*> pAnimationImageSpaceModifierA;   // +0x780
    BSTArray<ImageSpaceModifierInstanceForm*> pAnimationImageSpaceInstanceA;   // +0x798
    uint64_t uiUnknown7B0;
    uint64_t uiUnknown7B8;
    uint64_t uiUnknown7C0;
    BSSimpleList<TESQuestStageItem*> listQuestLog;   // +0x7C8
    BSTArray<BGSInstancedQuestObjective> listObjectives;   // +0x7D8
    BSTHashMap<TESQuest*, QuestTargetArray*> QuestTargets;   // +0x7F0
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSayOnceInfosMap;   // +0x820
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSpeechRepeatMap;   // +0x850
    BSSimpleList<BSPointerHandle<TESObjectREFR> > DroppedRefList;   // +0x880
    NiTMap<unsigned int, unsigned char> RandomDoorSpaceMap;   // +0x890
    TESWorldSpace* pCachedWorldspace;   // +0x8B0
    NiPoint3 ExteriorPosition;   // +0x8B8
    uint32_t uiUnknown8C4;
    uint64_t uiUnknown8C8;
    uint64_t uiUnknown8D0;
    uint64_t uiUnknown8D8;
    uint64_t uiUnknown8E0;
    PLAYER_TARGET_LOC kQueuedTargetLoc;   // +0x8E8
    PLAYER_TARGET_LOC QueuedFlightLoc;   // +0x948
    uint64_t uiUnknown9A8;
    uint64_t uiUnknown9B0;
    uint64_t uiUnknown9B8;
    BSPathingSolution* pFlightMountPathingSolution;   // +0x9C0
    const TESObjectCELL* pFlightMountPreloadCell;   // +0x9C8
    BSSoundHandle MagicFailureSound;   // +0x9D0
    BSTArray<unsigned int> RumorTopicInfoList;   // +0x9D8
    unsigned int TestChallangeInfoID;   // +0x9F0
    uint32_t uiUnknown9F4;
    DialoguePackage* pClosestConversation;   // +0x9F8
    DialoguePackage* pAIConversationRunning;   // +0xA00
    int iNumberofStealWarnings;   // +0xA08
    float fStealWarningTimer;   // +0xA0C
    int iNumberofPickpocketWarnings;   // +0xA10
    float fPickPocketWarningTimer;   // +0xA14
    AITimeStamp WarnToLeaveTimeStamp;   // +0xA18
    AITimeStamp UsingTeleportDoorTimeStamp;   // +0xA1C
    NiPointer<ImageSpaceModifierInstanceDOF> spIronsightsDOFInstance;   // +0xA20
    TESFaction* pCurrentPrisonFaction;   // +0xA28
    unsigned int iJailSentence;   // +0xA30
    uint32_t uiUnknownA34;
    NiPointer<NiAVObject> spAutoAimDebugSphere;   // +0xA38
    BGSNote* pCurrHolotape;   // +0xA40
    BSSoundHandle soundHand;   // +0xA48
    int iVampireFeedDetection;   // +0xA50
    unsigned int uiMapMarkerIterator;   // +0xA54
    BSPointerHandle<TESObjectREFR> hForceActivateRef;   // +0xA58
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;   // +0xA5C
    unsigned int uiDialogueCameraLastSceneID;   // +0xA60
    PlayerActionObject PlayerActionObjectsA[15];   // +0xA64
    PLAYER_ACTION eMostRecentAction;   // +0xB18
    BSPointerHandle<Actor> hActorDoingPlayerCommand;   // +0xB1C
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;   // +0xB20
    uint64_t uiUnknownB38;
    uint64_t uiUnknownB40;
    uint64_t uiUnknownB48;
    NiPoint3 GrabUserRotation;   // +0xB50
    BSPointerHandle<TESObjectREFR> hGrabbedObject;   // +0xB5C
    float fGrabObjectWeight;   // +0xB60
    float fGrabDistance;   // +0xB64
    unsigned int uiSecondsToSleepPerUpdate;   // +0xB68
    unsigned int uiSleepSeconds;   // +0xB6C
    uint64_t uiUnknownB70;
    NiPointer<NiNode> sp1stPerson3D;   // +0xB78
    NiAVObject* p1stPersonTorso;   // +0xB80
    NiAVObject* p1stPersonEye;   // +0xB88
    float fEyeHeight;   // +0xB90
    float fGreetTimer;   // +0xB94
    float fEncumberedTimer;   // +0xB98
    float fPowerAttackTimer;   // +0xB9C
    float fAutoReloadTimer;   // +0xBA0
    float fPivotToFaceCamera;   // +0xBA4
    int ihourstosleep;   // +0xBA8
    int iAmountStolenSold;   // +0xBAC
    unsigned int uiValueStolen;   // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;   // +0xBB4
    BSPointerHandle<Actor> hLightTarget;   // +0xBB8
    float fSortActorDistanceTimer;   // +0xBBC
    float fSitHeadingDelta;   // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;   // +0xBC4
    TeleportPath* pPlayerMarkerPath;   // +0xBC8
    unsigned int uiSkillTrainingsThisLevel;   // +0xBD0
    uint32_t uiUnknownBD4;
    TESClass* pDefaultClass;   // +0xBD8
    unsigned int pCrimeCounts[7];   // +0xBE0
    uint32_t uiUnknownBFC;
    AlchemyItem* pPendingPoison;   // +0xC00
    uint64_t iLastPlayingTimeUpdate;   // +0xC08
    uint64_t iTotalPlayingTime;   // +0xC10
    unsigned int iCharacterSeed;   // +0xC18
    uint32_t uiUnknownC1C;
    TESForm* pLastKnownGoodLocation;   // +0xC20
    NiPointer<BSLight> sp1stPersonLight;   // +0xC28
    NiPointer<BSLight> sp3rdPersonLight;   // +0xC30
    NiPointer<BSLight> spPipboyLight;   // +0xC38
    NiPointer<NiLight> spNiPipboyLight;   // +0xC40
    float fDropAngleMod;   // +0xC48
    float fLastDropAngleMod;   // +0xC4C
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;   // +0xC50
    BSPointerHandle<TESObjectREFR> hHomingTarget;   // +0xC68
    float fHomingTargetTimer;   // +0xC6C
    NiPointer<NiAVObject> spTargeted3D;   // +0xC70
    CombatGroup* pCombatGroup;   // +0xC78
    BSTArray<BSPointerHandle<Actor> > ActorsToDisplayOnTheHUDArray;   // +0xC80
    BSTArray<EquippedItem> LastOneHandItemArray;   // +0xC98
    unsigned int iTeammateCount;   // +0xCB0
    float fCombatTimer;   // +0xCB4
    float fYieldTimer;   // +0xCB8
    float fChaseTimer;   // +0xCBC
    float fDrawSheatheSafetyTimer;   // +0xCC0
    unsigned int uiActiveCombatantCount;   // +0xCC4
    BGSLocation* pCurrentLocation;   // +0xCC8
    AITimeStamp fCachedVelocityTimeStamp;   // +0xCD0
    float fTelekinesisDistance;   // +0xCD4
    float fCommandTimer;   // +0xCD8
    float fDialogueCameraChangeRate;   // +0xCDC
    float fFireWeaponEventTimer;   // +0xCE0
    DEFAULT_OBJECT aeAnimationObjectAction;   // +0xCE4
    GrabbingType eGrabType;   // +0xCE8
    BSPointerHandle<Actor> hAssumedIdentity;   // +0xCEC
    bool bIsAMurderer;   // +0xCF0 (name reasoned: SetIsAMurderer sets it)
    uint8_t ucUnknownCF1;
    uint16_t usUnknownCF2;
    uint32_t uiUnknownCF4;
    uint64_t uiUnknownCF8;
    uint64_t uiUnknownD00;
    uint64_t uiUnknownD08;
    uint64_t uiUnknownD10;
    uint64_t uiUnknownD18;
    uint64_t uiUnknownD20;
    uint64_t uiUnknownD28;
    uint64_t uiUnknownD30;
    uint64_t uiUnknownD38;
    uint64_t uiUnknownD40;
    float fVATSCriticalCharge;   // +0xD48 (name reasoned: SetVATSCriticalCharge stores it)
    unsigned int uiVATSCriticalCount;   // +0xD4C (name reasoned: SetVATSCriticalCount stores it)
    uint64_t uiUnknownD50;
    uint64_t uiUnknownD58;
    uint64_t uiUnknownD60;
    uint64_t uiUnknownD68;
    uint64_t uiUnknownD70;
    uint64_t uiUnknownD78;
    uint64_t uiUnknownD80;
    uint64_t uiUnknownD88;
    BSPointerHandle<TESObjectREFR> hLastUsedPowerArmor;   // +0xD90 (name reasoned: SetLastUsedPowerArmor and RemoveLastUsedPowerArmor store it)
    uint32_t uiUnknownD94;
    uint64_t uiUnknownD98;
    uint64_t uiUnknownDA0;
    uint64_t uiUnknownDA8;
    uint64_t uiUnknownDB0;
    uint64_t uiUnknownDB8;
    uint64_t uiUnknownDC0;
    uint64_t uiUnknownDC8;
    uint64_t uiUnknownDD0;
    uint64_t uiUnknownDD8;
    uint64_t uiUnknownDE0;
    uint64_t uiUnknownDE8;
    uint64_t uiUnknownDF0;
    uint64_t uiUnknownDF8;
    uint8_t ucUnknownE00;   // +0xE00 flag bits (meaning unknown)
};

// src: PC_PDB_2019 0x140ea0740
void PlayerCharacter::ReturnToLastKnownGoodPosition(bool abPositionPlayer)
{
    if (!pLastKnownGoodLocation)
        return;

    if (abPositionPlayer)
    {
        TESObjectCELL* pCell = 0;
        TESWorldSpace* pWorld = 0;
        ENUM_FORM_ID eLocationType = (ENUM_FORM_ID)pLastKnownGoodLocation->cFormType;
        switch (eLocationType)
        {
        case CellFormType:
            pCell = (TESObjectCELL*)pLastKnownGoodLocation;
            break;
        case WorldSpaceFormType:
            pWorld = (TESWorldSpace*)pLastKnownGoodLocation;
            break;
        }

        PLAYER_TARGET_LOC loc;
        loc.location = LastKnownGoodPosition;
        loc.angle = data.angle;
        if (pWorld)
            loc.pWorldSpace = pWorld;
        else if (pCell && pCell->IsInterior())
            loc.pInteriorCell = pCell;
        kQueuedTargetLoc = loc;
        return;
    }

    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;

    bhkCharacterController* pController = spactorToMove->GetCharController();
    if (pController && !static_cast<bool>((pController->uiFlags >> 8) & 1))
        LastKnownGoodPosition.z = spactorToMove->data.location.z;
    spactorToMove->SetPosition(LastKnownGoodPosition, true);

    TESObjectCELL* pCell = 0;
    if (pLastKnownGoodLocation)
    {
        ENUM_FORM_ID eType = (ENUM_FORM_ID)pLastKnownGoodLocation->cFormType;
        if (eType == CellFormType)
            pCell = (TESObjectCELL*)pLastKnownGoodLocation;
        else if (eType == WorldSpaceFormType)
        {
            float fFloorX = (float)(int)LastKnownGoodPosition.x;
            short sCellX = (short)((int)(LastKnownGoodPosition.x - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12);
            float fFloorY = (float)(int)LastKnownGoodPosition.y;
            short sCellY = (short)((int)(LastKnownGoodPosition.y - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12);
            pCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromCellCoord(sCellX, sCellY, (TESWorldSpace*)pLastKnownGoodLocation, false);
        }
    }
    if (pCell && pCell != spactorToMove->pParentCell)
    {
        pCell->AddReference(spactorToMove, false);
        if (spactorToMove != this)
            pCell->AddReference(this, false);
    }

    NiAVObject* p3D = spactorToMove->Get3D(false);
    p3D->m_kLocal.m_Translate = LastKnownGoodPosition;
    bhkNPCollisionObject::ResetSim(p3D, true);
    NiUpdateData updateData;
    p3D->Update(updateData);

    if (spactorToMove == this)
    {
        NiAVObject* p1st3D = Get3D(true);
        bhkNPCollisionObject::ResetSim(p1st3D, true);
        p1st3D->Update(updateData);
    }

    if (IsOnMount())
    {
        NiAVObject* p3rd3D = Get3D(false);
        NiAVObject* p1st3D = Get3D(true);
        updateData.Flags |= 1;
        p3rd3D->Update(updateData);
        p1st3D->Update(updateData);
    }
}
}   // namespace ns_PlayerCharacter_ReturnToLastKnownGoodPosition

// @f4 0x140ece840  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_CheckGetMatchesPCLevelVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};



// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned field: the "matches player level" flag.
class TESNPC {
public:
    bool MatchesPCLevel() const { return ((uiFlags >> 7) & 1) != 0; }

    uint8_t unk00[0x70];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class Actor {
public:
    virtual ~Actor();

    TESNPC* GetNPC() const;
    void HandleUpdatePlayerLevel();
    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (bound in the shared symbol map; returns the
// actor with a count taken)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor>& arHandle, Actor*& arpActor);

// Updates every actor whose level follows the player's.  src: PC_PDB_2019 (class name)
class CheckGetMatchesPCLevelVisitor {
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& arHandle) const
    {
        Actor* pLookup = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, pLookup);
        NiPointer<Actor> spActor(pLookup, NiPointer<Actor>::Adopt());
        if (spActor) {
            TESNPC* pNPC = spActor->GetNPC();
            if (pNPC && pNPC->MatchesPCLevel()) {
                spActor->HandleUpdatePlayerLevel();
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece840
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach(const CheckGetMatchesPCLevelVisitor&);
}   // namespace ns_BSTArray_ForEach_CheckGetMatchesPCLevelVisitor

// @f4 0x140ecea50  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BShkbAnimationGraph;

struct BSMovementDataChangedEvent;

// src: PC_PDB_2019 (BSTEventSource<Event>, reduced)


// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    unsigned int Add(U aItem) throw();

    uint32_t uiSize;            // 18
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 (AnimationSystemUtils::GetEventSourcePointersFunctor<Event>): collects every graph as an event source
template <class Event>
struct GetEventSourcePointersFunctor
{
    BSContainer::ForEachResult operator()(BShkbAnimationGraph* apGraph)
    {
        if (apGraph) {
            rEventSourceA.Add(apGraph);
            bSuccessful = true;
        }
        return BSContainer::kContinue;
    }

    BSScrapArray<BSTEventSource<Event>*>& rEventSourceA;   // 00
    bool bSuccessful;                                      // 08
};
}

// src: PC_PDB_2019 0x140ecea50 (BSAnimationGraphManager::ForEachAnimationGraph<GetEventSourcePointersFunctor<BSMovementDataChangedEvent> >,
// Game/AI/PlayerCharacter.cpp): hands every behaviour graph to the functor under the update lock.
class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BShkbAnimationGraph* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

template <class Functor>
void BSAnimationGraphManager::ForEachAnimationGraph(Functor& arFunctor)
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphSize && result == BSContainer::kContinue; ++i) {
        BShkbAnimationGraph* const* graphs = (spGraphCapacity & 0x80000000) ? &spGraphData : (BShkbAnimationGraph* const*)spGraphData;
        result = arFunctor(graphs[i]);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent> >(
    AnimationSystemUtils::GetEventSourcePointersFunctor<BSMovementDataChangedEvent>&);
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent

// @f4 0x140eceb50  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_eceb50 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Fn_eceb50 {
    void* outArr;
    uint8_t added;
};

struct Obj {
    uint8_t unk00[0x40];
    SmallArr_eceb50 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Fn_eceb50* fn);
};

extern "C" uint32_t BSTArray_Add_BSTransformDeltaEvent(void* arr, void* graph);

void Obj::TargetFunc(Fn_eceb50* arFunctor) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            BSTArray_Add_BSTransformDeltaEvent(arFunctor->outArr, graph);
            arFunctor->added = 1;
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent

// @f4 0x140ecec50  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetIsFirstPersonActiveVarFunctor {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? &kData : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the local element storage of the small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetData())[auiIndex]; }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class hkbFootIkDriver
{
public:
    void setDisabled(hkBool abDisabled);
};

// The Havok character embedded in each graph.  Only the field used here is known.
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    hkbFootIkDriver* pFootIkDriver;   // +0x58, name guessed from the call made on it
};



struct BSActiveGraphIfInactiveEvent;
class BSTransformDeltaEvent;

// Bases from the RTTI of the class; the character at +0x1C8 from its constructor.
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    hkbCharacter Character;   // +0x1C8, name guessed
};

// Not named in the symbols: returns the address of a global that is compared with the global itself.
void** BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);
extern void* BShkbAnimationGraph_GraphTypeName;

namespace AnimationSystemUtils
{
    // Calls the wrapped functor for each graph that passes the check below (its meaning is not known).
    template <class Functor>
    struct VisithkbGraphFunctor
    {
        BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (aspGraph && *BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr) == BShkbAnimationGraph_GraphTypeName) {
                eResult = rFunctor(*aspGraph.pPtr);
            }
            return eResult;
        }

        Functor& rFunctor;
    };
}

namespace
{
    // Disables foot IK while first person is active, on the first graph only.  Field name guessed.
    struct SetIsFirstPersonActiveVarFunctor
    {
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arGraph)
        {
            hkbFootIkDriver* pDriver = arGraph.Character.pFootIkDriver;
            if (pDriver) {
                pDriver->setDisabled(bIsFirstPersonActive);
            }
            return BSContainer::kStop;
        }

        bool bIsFirstPersonActive;
    };
}

template <class T1, class T2> struct BSTTuple;



// src: PC_PDB_2019 (layout)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    struct DependentManagerSmartPtr;

    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x140ecec50
template <class Functor>
void BSAnimationGraphManager::ForEachAnimationGraph(Functor& arFunctor)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < spGraphA.size && eResult == BSContainer::kContinue; ++i) {
        eResult = arFunctor(spGraphA[i]);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor> >(
    AnimationSystemUtils::VisithkbGraphFunctor<SetIsFirstPersonActiveVarFunctor>& arFunctor);
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetIsFirstPersonActiveVarFunctor
