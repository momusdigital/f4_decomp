// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/BSTIteratorBase.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSAction.h"
#include "types/MiddleLowProcessData.h"
#include "types/ActiveEffect.h"

// @f4 0x140e83a60  game/ai/AIProcess_MiddleHigh.cpp:3948
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_DoKnockExplosion {
// src: PC_PDB_2019 0x140e83a60 AIProcess::DoKnockExplosion
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class Actor;
class HitData;
class NiCamera;
class bhkCharacterController;
class bhkRagdollPenetrationUtil;
class bhkWorld;
class hknpBSWorld;

enum COL_LAYER
{
    L_BIPED = 8
};

enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_EXPLODE = 1,
    KNOCK_STATE_EXPLODE_LEAD_IN = 2
};

enum DEFAULT_OBJECT
{
    DO_ACTION_STAGGER_START = 0x3f
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct hknpMotionPropertiesId
{
    enum Preset
    {
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1
    };
};

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

struct ClearMuzzleFlashesFunctor
{
};

struct ReleaseMuzzleFlashFunctor
{
    const ClearMuzzleFlashesFunctor& arFunctor;

    ReleaseMuzzleFlashFunctor(const ClearMuzzleFlashesFunctor& arF) : arFunctor(arF) {}
};

namespace RagdollSystemUtils
{
    struct HasRagdollFunctor
    {
        bool bSuccess;

        HasRagdollFunctor() : bSuccess(false) {}
    };

    struct SetPhysicsWorldFunctor
    {
        bhkWorld* pWorld;
        bool bSuccess;

        SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bSuccess(false) {}
    };

    struct RemoveAttachmentsFromWorldFunctor
    {
        bool bSuccess;

        RemoveAttachmentsFromWorldFunctor() : bSuccess(false) {}
    };

    struct AddRagdollToWorldFunctor
    {
        bool bSuccess;

        AddRagdollToWorldFunctor() : bSuccess(false) {}
    };
}

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    template <class TFunctor>
    void ForEachAnimationGraph(TFunctor& arFunctor);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            {
                delete apObject;
            }
        }
    }
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { TRefCount<T>::Release(pObject); }

    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut) const
    {
        return GetAnimationGraphManagerImpl(arOut);
    }

    template <class TFunctor>
    void ForEachAnimationGraph(TFunctor& arFunctor) const
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;
        if (GetAnimationGraphManager(spManager))
        {
            spManager->ForEachAnimationGraph(arFunctor);
        }
    }
};

class IKeywordFormBaseStub
{
public:
    virtual ~IKeywordFormBaseStub();
};

class MagicTargetStub
{
public:
    virtual ~MagicTargetStub();
    uint8_t pad_08[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    void SetKnockState(KNOCK_STATE_ENUM aeState) { nKnockState = aeState; }
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiFlags2;
};

class CFilter
{
public:
    unsigned int uiFilter;

    CFilter(unsigned int auiFilter = 0) : uiFilter(auiFilter) {}
    unsigned int GetGroup() const { return uiFilter >> 16; }
};

class bhkCharacterController
{
public:
    void GetPosition(NiPoint3& arOut) const;
    void SetVelocityModifier(const NiPoint3A& arVelocity, float afTime);
};

class bhkRagdollPenetrationUtil
{
public:
    bool Initialize(NiAVObject* apRoot, int aiCollisionGroup);
};

class bhkWorld
{
public:
    uint8_t pad_00[0x60];
    const hknpBSWorld* spWorldNP;

    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abUpdateChildren);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESRace
{
public:
    uint8_t pad_000[0x1a0];
    uint32_t iFlags;

    bool GetNoKnockdowns() const { return ((iFlags >> 22) & 1) != 0; }
};

class TESObjectREFRBase
{
public:
    virtual void vfunc_000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vfunc_005(); virtual void vfunc_006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vfunc_050(); virtual void vfunc_051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vfunc_076(); virtual void vfunc_077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vfunc_112(); virtual void vfunc_113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vfunc_139();
    virtual void vfunc_140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void vfunc_161(); virtual void vfunc_162(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vfunc_179();
    virtual void vfunc_180(); virtual void vfunc_181(); virtual void vfunc_182(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;

    uint8_t pad_008[0x40];
};

class TESObjectREFR
    : public TESObjectREFRBase
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBaseStub
    , public ActorValueOwner
{
public:
    virtual NiAVObject* Get3D() const;

    uint8_t pad_060[0x58];
    TESObjectCELL* pParentCell;
    uint8_t pad_0c0[0x50];
};

class Actor
    : public TESObjectREFR
    , public MagicTargetStub
    , public ActorState
{
public:
    bool CanKnockDown(bool abForce);
    bhkCharacterController* GetCharController() const;
    void StopInteractingQuick(bool abImmediate, bool abForce, bool abClear);
    NiAVObject* GetRoot3D() const;
    CFilter GetCollisionFilter() const;
    bool IsImmobile() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);

    uint8_t pad_138[0x2e0];
    TESRace* pRace;
};

struct MiddleHighProcessData
{
    uint8_t pad_000[0x3e8];
    bhkRagdollPenetrationUtil* spPenetrationDetectUtil;
};

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aucFormType, const TFunctor& arFunctor) const;
    void ForEachMuzzleFlash(const ClearMuzzleFlashesFunctor& arFunctor) const
    {
        ForEachEquippedItem(0x2b, ReleaseMuzzleFlashFunctor(arFunctor));
    }
    void ClearMuzzleFlashes() const
    {
        ForEachMuzzleFlash(ClearMuzzleFlashesFunctor());
    }
    void ComputeLastTimeProcessed();

private:
    void DoKnockExplosion(Actor* apActor, const NiPoint3& arLocation, float afForce);
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    uint8_t pad_000[0x20];
    TESForm* pObjectArray[394];

    TESForm* QDefaultObject(DEFAULT_OBJECT aeObject) { return pObjectArray[aeObject]; }
};

class CombatFormulas
{
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apSource, ActorValueOwner* apTarget, int aiForce);
};

namespace bhkUtilFunctions
{
    void SetLayer(NiAVObject* apObject, COL_LAYER aeLayer);
}

namespace TESHavokUtilities
{
    void AddExplosionImpulse(NiAVObject* apObject, hkVector4f& arOrigin, float afForce, const HitData* const apHitData);
}

namespace
{
    void DoKnockAction(Actor& arActor);
}

class NiUpdateData
{
public:
    NiUpdateData()
        : fTime(0.0f)
        , pCamera(0)
        , Flags(0)
        , RenderObjects(0)
        , FadeNodeDepth(0)
    {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

void ProcessForwardableRequest(void* apObject, void* apData);

extern SettingT<GameSettingCollection> fMagicExplosionPowerMax;
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealMult;
extern SettingT<GameSettingCollection> fMagicExplosionIncorporealTime;
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern BSFixedString FixedStrings_strGetUpType;
extern float fBS2HkScaleSC_AIProcess_MiddleHigh;

void hknpBSWorld_markForWrite(const hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(const hknpBSWorld* apWorld);
void hknpBSWorld_markForRead(const hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(const hknpBSWorld* apWorld);
bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* apHolder, const BSFixedString& arVarName, int aiValue);

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    const hknpBSWorld* pWorld;
    MarkType eMark;

    bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
            {
                if (eMark == Read)
                {
                    hknpBSWorld_markForRead(pWorld);
                }
                else
                {
                    hknpBSWorld_markForWrite(pWorld);
                }
            }
        }
        else
        {
            eMark = Empty;
            pWorld = 0;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == Read)
            {
                hknpBSWorld_unmarkForRead(pWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(pWorld);
            }
        }
    }
};

void AIProcess::DoKnockExplosion(Actor* apActor, const NiPoint3& aSourceLocation, float afMagnitude)
{
    if (!pMiddleHigh)
    {
        return;
    }

    if (apActor->CanKnockDown(false))
    {
        ClearMuzzleFlashes();

        RagdollSystemUtils::HasRagdollFunctor hasRagdollFunc;
        apActor->ForEachAnimationGraph(hasRagdollFunc);
        if (!hasRagdollFunc.bSuccess)
        {
            bhkCharacterController* pCharController = apActor->GetCharController();
            if (pCharController)
            {
                NiPoint3 targetLocation;
                pCharController->GetPosition(targetLocation);
                NiPoint3 dir = targetLocation - aSourceLocation;
                dir.z = 0.0f;
                dir.Unitize();
                float fScale = afMagnitude / fMagicExplosionPowerMax.Float();
                dir *= fMagicExplosionIncorporealMult.Float() * fScale;
                NiPoint3A vel(dir);
                pCharController->SetVelocityModifier(vel, fMagicExplosionIncorporealTime.Float() * fScale);
            }
            return;
        }

        apActor->SetKnockState(KNOCK_STATE_EXPLODE_LEAD_IN);
        if (apActor->GetSitSleepState() != SIT_SLEEP_NORMAL)
        {
            apActor->StopInteractingQuick(true, true, true);
        }

        ComputeLastTimeProcessed();
        NiAVObject* pRoot3D = apActor->GetRoot3D();
        if (!pRoot3D)
        {
            return;
        }

        if (pMiddleHigh->spPenetrationDetectUtil)
        {
            pMiddleHigh->spPenetrationDetectUtil->Initialize(pRoot3D, apActor->GetCollisionFilter().GetGroup());
        }

        bhkWorld* pWorld = apActor->pParentCell ? apActor->pParentCell->GetHavokWorld() : 0;
        bhkAutoWorldMark worldMark(pWorld, bhkAutoWorldMark::Write);

        if (hasRagdollFunc.bSuccess)
        {
            bhkUtilFunctions::SetLayer(apActor->TESObjectREFR::Get3D(), L_BIPED);

            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc(pWorld);
            apActor->ForEachAnimationGraph(setWorldFunc);

            RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunc;
            apActor->ForEachAnimationGraph(removeAttachmentsFunc);

            RagdollSystemUtils::AddRagdollToWorldFunctor addRagdollFunc;
            apActor->ForEachAnimationGraph(addRagdollFunc);

            IAnimationGraphManagerHolder_SetGraphVariable_int(apActor, FixedStrings_strGetUpType, 1);
            DoKnockAction(*apActor);
        }
        else
        {
            bhkWorld::SetMotion(pRoot3D, hknpMotionPropertiesId::PRESET_DYNAMIC, true, false, true);
        }

        NiUpdateData UpdateData;
        ProcessForwardableRequest(pRoot3D, &UpdateData);

        hkVector4f loc;
        loc.m_quad.m128_f32[0] = fBS2HkScaleSC_AIProcess_MiddleHigh * aSourceLocation.x;
        loc.m_quad.m128_f32[1] = fBS2HkScaleSC_AIProcess_MiddleHigh * aSourceLocation.y;
        loc.m_quad.m128_f32[2] = fBS2HkScaleSC_AIProcess_MiddleHigh * aSourceLocation.z;
        loc.m_quad.m128_f32[3] = 0.0f;

        if (afMagnitude > 0.0f)
        {
            TESHavokUtilities::AddExplosionImpulse(pRoot3D, loc, afMagnitude, 0);
        }
    }
    else if (apActor->pRace && apActor->pRace->GetNoKnockdowns() && !apActor->IsDead(true) && !apActor->IsImmobile())
    {
        apActor->Stagger(
            CombatFormulas::CalcStagger(0, apActor, static_cast<int>(afMagnitude)),
            reinterpret_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().QDefaultObject(DO_ACTION_STAGGER_START)),
            0);
    }
}
}   // namespace ns_AIProcess_DoKnockExplosion
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e89d40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CommandedActorData {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the actor's handle, then its state)
struct CommandedActorData
{
    unsigned int hCommandedActor;      // 0x00 BSPointerHandle<Actor>
    ActiveEffect* pState;       // 0x08
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};
namespace
{
// Finds the commanded actor entry that matches the query (and stops there), else keeps the one with the highest priority.
// src: PC_PDB_2019 (`anonymous namespace'::SearchCommandedActorsFunctor)
class SearchCommandedActorsFunctor
{
public:
    BSContainer::ForEachResult operator()(CommandedActorData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arData.hCommandedActor == pQuery->hCommandedActor && arData.pState == pQuery->pState)
        {
            bFound = true;
            pBest = 0;
            eResult = BSContainer::kStop;
        }
        else if (!pBest || !arData.pState || (pBest->pState && arData.pState->fElapsedSeconds > pBest->pState->fElapsedSeconds))
        {
            pBest = &arData;
        }
        return eResult;
    }

    CommandedActorData* pBest;           // 0x00
    const CommandedActorData* pQuery;    // 0x08
    bool bFound;                         // 0x10
};
}

// src: PC_PDB_2019 0x140e89d40
template BSContainer::ForEachResult BSTArray<CommandedActorData, BSTArrayHeapAllocator>::ForEach<SearchCommandedActorsFunctor>(SearchCommandedActorsFunctor& arFunctor);
}   // namespace ns_BSTArray_ForEach_CommandedActorData
