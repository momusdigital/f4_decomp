#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor   // this unit's float mask table
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiMatrix3.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <DirectXMath.h>
#include "NiAVObject.h"
#include "types/BGSAction.h"
#include "enums/COL_LAYER.h"
#include "enums/GamePlayFormulas.h"
#include "enums/MagicSystem.h"
#include "hknpCollisionTypes.h"
#include "types/SpecialRefMetaData.h"

class Actor;
class TESObjectREFR;
class bhkCharacterController;

template<class T> inline T& Member(void* owner, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(owner) + offset);
}
class AIProcess {
public:
    void SetKillQueued(bool queued);
    bhkCharacterController* GetCharController();
    unsigned GetProcessLevel() const { return Member<unsigned char>(const_cast<AIProcess*>(this), 0xdf); }
};
inline bool HasBit(unsigned flags, unsigned mask) {
    return (flags & mask) != 0;
}

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() {
        if (!((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};

struct Counted {
    virtual ~Counted();
    volatile long count;
    static void Release(Counted* object) {
        if (object && !_InterlockedDecrement(&object->count))
            delete object;
    }
};

class CountedOwner {
public:
    CountedOwner() : pointer(0) {}
    ~CountedOwner() { Counted::Release(pointer); }
    operator Counted*() const { return pointer; }
    Counted** Receive() { return &pointer; }

private:
    CountedOwner(const CountedOwner&);
    CountedOwner& operator=(const CountedOwner&);
    Counted* pointer;
};

struct IAnimationGraphManagerHolder {
    virtual void vf00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(Counted**);
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void vf80();
    virtual bool GetGraphVariableBool(unsigned, bool*);
};

struct IKeywordFormBase {
    virtual void vf00();
    virtual bool HasKeyword(void*, bool);
};

struct ActorValueOwner {
    virtual void vf00();
    virtual float GetValue(void*);
    virtual void GetPermanentActorValue();
    virtual float GetPermanentValue(void*);
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModValue(unsigned, void*, float);
};

struct ActorState {
    virtual void vf00(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation();
    virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter();
    virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetMode(unsigned);
    virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual unsigned ReadState();
    unsigned int uiStateFlags1;
    unsigned int uiStateFlags2;
};

struct ActionObject {
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf18();
    virtual void vf20(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld();
    virtual void Stop();
};

class CFilter {
public:
    CFilter() : flags(0) {}
    union {
        unsigned flags;
        struct { unsigned short layerAndFlags; unsigned short group; };
    };
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController {
public:
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf18();
    virtual void vf20(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl(); virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl();
    virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl(hkVector4f& velocity);
    virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl(); virtual void IntegrateStepImpl(); virtual void FinishMoveImpl();
    virtual void CheckSupportImpl(); virtual void SetWorldImpl(); virtual void GetWorldImpl(); virtual void GetBodyIdImpl();
    virtual void GetBodyImpl(); virtual void SetShapeImpl(); virtual void GetVDBAlpha(); virtual void GetCurrentCollisionsImpl();
    virtual void HasPhysicsStepSubscriptionsImpl(); virtual void AddPhysicsStepSubscriptionsImpl(); virtual void RemovePhysicsStepSubscriptionsImpl(); virtual void RotateImpl();
    virtual void SetPosition(void*, bool);
};

class Actor {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void MarkChanged(unsigned);
    virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert();
    virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents();
    virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate();
    virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void vf190(); virtual void vf198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree();
    virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability();
    virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260(); virtual void vf268();
    virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void* GetObject();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void SetState(bool);
    virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380(); virtual void vf388();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual bool CheckActor();
    virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode();
    virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void* Get3D();
    virtual void GetFullyLoaded3D();
    virtual bool CheckPlayer();
    virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform();
    virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert();
    virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void vf508(); virtual void vf510();
    virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon();
    virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference();
    virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete();
    virtual void SetMovementComplete(); virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D();
    virtual void vf598(); virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool);
    virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper(); virtual void PlayPickUpSound();
    virtual float GetHeading();
    virtual void SetAvoidanceDisabled(); virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying();
    virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void vf678();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime();
    virtual void PayFine(); virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal();
    virtual void SetCannibal(); virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage(); virtual void GetEyeHeading(); virtual void GetEyeAngles(); virtual void GetEyeVector();
    virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject();
    virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon();
    virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void* GetHandler();
    virtual void SetCombatGroup(); virtual void CheckValidTarget(); virtual void InitiateDialogue(); virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor(); virtual void InitiateFlee(); virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage();
    virtual void UpdateAlpha(); virtual void SetAlpha(); virtual void GetAlpha(); virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void Update();
    virtual void GetUsesAttackPercents(); virtual void GetPowerAttackPercent(); virtual void WeaponSwingCallBack(); virtual void SetActorStartingPosition();
    virtual void SetLife(unsigned);
    virtual void HasBeenAttacked(); virtual void SetBeenAttacked(); virtual void UseSkill(); virtual void IsAtPoint();
    virtual void IsInFaction(); virtual void HasPerkEntries(); virtual void ForEachPerkEntry(); virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown(); virtual void IsPowerAttackCoolingDown(); virtual void HandleHealthDamage(); virtual void QSpeakingDone();
    virtual void SetSpeakingDone(); virtual void CalculateLOSLocation(); virtual void CreateMovementController(); virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
protected:
    virtual void KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant); // src: PC_PDB_2019 0x140db27b0
public:
    bool IsDeferredKill();
    bool InitiateProceduralFlightCrashLanding();
    void CalculateEssentialProtected();
    void SetCommandState(bool commanded, bool update);
    bool IsSneaking() const;
    char pad08[0x18];
    BSHandleRefObject refObj;
    char pad30[0x2d0];
    AIProcess* pCurrentProcess;
    char pad308[0x134];
    unsigned uiFlags;
    AIProcess*& CurrentProcess() { return pCurrentProcess; }
    int GetProcessLevel() { return CurrentProcess() ? CurrentProcess()->GetProcessLevel() : 4; }
    unsigned& State() { return Member<unsigned>(this, 0x130); }
    unsigned& Flags() { return Member<unsigned>(this, 0x2d0); }
    IAnimationGraphManagerHolder* GraphHolder() { return &Member<IAnimationGraphManagerHolder>(this, 0x48); }
    IKeywordFormBase* KeywordBase() { return &Member<IKeywordFormBase>(this, 0x50); }
    ActorValueOwner* AVOwner() { return &Member<ActorValueOwner>(this, 0x58); }
    ActorState* GetActorState() { return &Member<ActorState>(this, 0x128); }
    void IncRefCount() {
        _InterlockedIncrement(&refObj.m_uiRefCount);
    }
    void DecRefCount() {
        refObj.DecRefCount();
    }
    void ReleaseHandle() {
        refObj.DecRefCount();
    }
};

extern Actor* pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern void Actor_AddDeferredKill(Actor*);
extern unsigned* TESObjectREFR_GetHandle(Actor*, unsigned*);
struct ActorHandle {
    unsigned value;
    explicit ActorHandle(unsigned id) : value(id) {}
};
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned*, NiPointer<Actor>*), TESObjectREFR_Events_SendDeferredKill(const NiPointer<Actor>*, const NiPointer<Actor>*);
extern void* TESObjectREFR_GetWorldSpace(Actor*);
extern void TESWorldSpace_RemoveFromSky(void*, Actor*);
namespace ActorSounds { void ReleaseLivingSounds(Actor& actor); }
struct UnequipFunctor {};
struct EquippedItemVisitor {
    explicit EquippedItemVisitor(const UnequipFunctor& aFunctor) : pFunctor(&aFunctor) {}
    const UnequipFunctor* pFunctor;
};
extern void AIProcess_ForEachEquippedItem_lambda_db9b5a7e(AIProcess*, unsigned char, const EquippedItemVisitor&);
extern void CombatManager_ForEachCombatant_lambda_c1df2447(void*, Actor**);
extern bool AIProcess_GetIsAggressor(AIProcess*);
extern void Actor_EndInterruptPackage(Actor*, bool), AIProcess_ClearQueueofGreetings(AIProcess*), AIProcess_SetCrimeReaction(AIProcess*, bool);
extern void AIProcess_ClearMuzzleFlashes(AIProcess*), AIProcess_RemoveAllQueuedItems(AIProcess*), AIProcess_ClearDetection(AIProcess*);
extern void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(Counted*, bool*);
extern void* TESObjectCELL_GetbhkWorld(void*);
extern void hknpBSWorld_markForWrite(void*), hknpBSWorld_unmarkForWrite(void*), bhkUtilFunctions_DetachCollisionObjects(void*, bool);
extern void hknpBSWorld_unmarkForRead(void*);
struct WorldLock {
    enum Mode { Read, Write, Disabled };
    Mode mode;
    void* lock;
    explicit WorldLock(void* world) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                lock = Member<void*>(world, 0x60);
                if (lock) hknpBSWorld_markForWrite(lock);
            } else {
                lock = 0;
            }
        } else {
            mode = Disabled;
            lock = 0;
        }
    }
    void Release() {
        if (lock) {
            if (mode == Read) hknpBSWorld_unmarkForRead(lock);
            else hknpBSWorld_unmarkForWrite(lock);
        }
    }
};
extern bool TESObjectREFR_HasInteraction(Actor*), TESObjectREFR_GetInteraction(Actor*, Counted**), RefrInteraction_IsInteractionTarget(Counted*, Actor*);
extern void* InteractionUtils_GetStayInFurnitureOnDeathKeyword();
extern void* TESWorldSpace_GetCellFromWorldCoord(void*, NiPoint3*);
extern void AIProcess_KnockExplosion(AIProcess*, Actor*, NiPoint3*, float), Actor_StopInteractingQuick(Actor*, bool, bool, bool);
struct __declspec(align(16)) ActorVisitor {
    void* allocator;
    void* first;
    void** cursor;
    size_t count;
    __m128i elements01;
    void* element2;
    unsigned capacity;
};
extern void BSTObjectArenaScrapAllocBase_ctor(ActorVisitor*), TESObjectREFR_ForEachInteraction_lambda_0b4ea719(Actor*, ActorVisitor*), BSTObjectArena_ForEach_Actor(ActorVisitor*, void*), BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor(ActorVisitor*);
extern bool AIProcess_GetRagdollPenetrationUtil(AIProcess*, Counted**);
extern void bhkRagdollPenetrationUtil_Initialize(Counted*, void*, unsigned);
extern void Actor_InterruptCast(Actor*, bool), Actor_SetSelectedSpell(Actor*, unsigned, bool), Actor_SetSelectedPower(Actor*, bool);

extern Actor* TESObjectREFR_pPlayerRefr;
extern void *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern bool bEssentialTakeNoDamage_uValue_str;
extern SettingT<GameSettingCollection> fEssentialHealthPercentReGain;
extern float real_41a00000;
extern bool Actor_CanKillMe(Actor*, Actor*), ActorState_DoGetMoveModeBits(void*, unsigned);
extern void* BSTSingletonImplicit_ActorValue_QInstance();
extern void* Actor_GetCurrentEditorPackage(Actor*);
extern void ExtraDataList_RemovePlayerCrimeListExtra(void*, Actor*);
extern void AIProcess_SetBreathTimer(AIProcess*, float), Actor_SetEssentialDown(Actor*, bool);
extern unsigned* AIProcess_GetCurrentFurniture(AIProcess*, unsigned*);
extern unsigned AIProcess_GetFurnitureIndex(AIProcess*);
extern void TESObjectREFR_SetMarkerUsed(Actor*, unsigned, Actor*, void*, bool);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned*, Actor**);
extern ActionObject* AIProcess_GetPoseBound(AIProcess*);
extern void TESNPC_MakeFriendIntoEnemyofPlayer(void*), TESObjectREFR_SetSceneDialogueActionsComplete(Actor*), BGSScene_EvaluateOutsideActorAction(void*, Actor*, void*, void*);
struct Item { void* base; Counted* instance; };
extern void BGSObjectInstance_ctor_TESForm(Item*, Actor*, void*), BGSEntryPoint_HandleEntryPoint(unsigned, Actor*, Item*, void*);
extern bool CombatController_IsActoraCombatTarget(void*, Actor*), Actor_ShouldAttackWithoutCrime(Actor*, Actor*);
extern void* Actor_GetCrimeTrackingFaction(Actor*);
extern unsigned Actor_GetFactionFightReaction(Actor*, Actor*);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned*, Actor*), ProcessLists_RemoveAliveActor(void*, unsigned*), AIProcess_SetGreetingFlag(AIProcess*, bool);
extern unsigned* AIProcess_GetCommandingActor(AIProcess*, unsigned*);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(unsigned*, NiPointer<Actor>*);
struct ActorPair { Actor* attacker; Actor* victim; };
extern void* ActorKill_QEventSource();
extern void BSTEventSource_ActorKill_Event_Notify(void*, ActorPair*), PlayerCharacter_SetIsAMurderer(Actor*);
extern bool BGSSynchronizedAnimationManager_AreReferencesInSameScene(void*, unsigned*, unsigned*), GamePlayFormulas_ShouldRewardExperienceForKill(float, float);
extern void* ExtraDataList_GetInstanceData(void*);
extern short TESNPC_GetXPValue(void*, void*);
extern unsigned PlayerCharacter_GetDifficultyLevel(Actor*);
extern float GamePlayFormulas_GetExperienceReward(unsigned, unsigned, float);
extern unsigned BGSEquipIndex_DEFAULT;
extern void Actor_GetCurrentWeapon(Actor*, Item*, unsigned), Actor_RewardExperience(Actor*, float, unsigned, Actor*, void*);
extern void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(Counted*, bool*);
extern void BGSSynchronizedAnimationManager_RemoveScenesContainingReference(void*, unsigned*), Actor_ClearFurnitureReservation(Actor*);
extern void* Actor_GetBodyPartData(Actor*);
extern void BGSBodyPart_RemoveOnCrippleArtObject(void*, Actor*);
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
private:
    BSReadWriteLock* pLock;
};
extern bool BaseExtraList_HasExtra(void*, unsigned char);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned*, Actor**);
struct ActionTarget { Actor* target; bool secondary, queued, force; };
extern void Actor_RagdollInstant(Actor*, ActionTarget*);
extern void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class TESIdleForm;
class TESActionData {
public:
    const void* dispatch;
    TESObjectREFR* actorRef;
    TESObjectREFR* targetRef;
    BGSAction* definition;
    unsigned priority;
    unsigned inputFlags;
    BSFixedString start, end;
    unsigned phase;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned result;
    unsigned actionFlags;
    unsigned context;
    struct Data {
        float f[1];
        Data() { f[0] = 0.0f; }
    };
    TESActionData(Actor* actor, void* definition, Actor* target);
    ~TESActionData();
};

static_assert(sizeof(TESActionData) == 96, "Animation action data layout");

typedef TESActionData::Data ActionFlags;
extern const char TESActionData_vftable, BGSActionData_vftable;
extern void ActionInput_ctor(TESActionData*, unsigned, Actor*, void*, Actor*, ActionFlags);
extern void BSFixedString_ctor(BSFixedString*), BSFixedString_dtor(BSFixedString*), ActionInput_dtor(TESActionData*);
inline TESActionData::TESActionData(Actor* actor, void* type, Actor* target) {
    Data fl;
    ActionInput_ctor(this, 2, actor, type, target, fl);
    BSFixedString_ctor(&start);
    BSFixedString_ctor(&end);
    phase = 0;
    pSequence = 0;
    pAnimObjIdle = 0;
    result = 0;
    context = 0;
    dispatch = &TESActionData_vftable;
}
inline TESActionData::~TESActionData() {
    dispatch = &BGSActionData_vftable;
    BSFixedString_dtor(&end);
    BSFixedString_dtor(&start);
    ActionInput_dtor(this);
}
extern bool BGSAnimationSystemUtils_RunActionOnActor_bool(Actor*, TESActionData*, bool), TESActionData_DoIt(TESActionData*);
namespace AnimationSystemUtils { float GetAnimationMaxDuration(const TESObjectREFR& actor); }
extern void AIProcess_ClearAllHeadTrackTargets(AIProcess*, Actor*), AIProcess_QueueDeathDialogue(AIProcess*, Actor*), AIProcess_SetEyeTrackingState(AIProcess*, bool, bool);
extern unsigned Main_iSceneIsComplex;
extern float fDeathSoundMaxDistance_uValue_str;
extern float TESObjectREFR_GetDistanceSqFromReference(Actor*, Actor*, bool, bool, bool);
extern void TESObjectREFR_Events_SendDying(const NiPointer<Actor>*, const NiPointer<Actor>*);
struct DeathEvent { unsigned victim, killer; void* location; unsigned flags, relationship; };
extern int BGSRelationship_GetRelationshipLevel_TESNPC(void*, void*);
extern unsigned BGSRelationship_iNumericValueForRelationShip[], BGSKillActorEvent_uiIndex;
extern void* TESObjectREFR_GetCurrentLocation(Actor*), *BSTSingletonImplicit_BGSStoryEventManager_QInstance(), *PowerArmor_GetLinkedFurnitureKeyword();
extern void BGSKillActorEvent_ctor(DeathEvent*, Actor*, Actor*, void*, unsigned, unsigned), BGSStoryEventManager_AddEvent(void*, unsigned, DeathEvent*);
extern void AIProcess_SetDyingFromBleedout(AIProcess*, bool), AIProcess_ClearKnockState(AIProcess*, Actor*, bool);
extern bool PowerArmor_QActorInPowerArmor(Actor*);
extern void PowerArmor_HandleKill(Actor*), TESObjectREFR_SetLinkedRef(Actor*, void*, void*);
extern NiAVObject* TESObjectREFR_Get3D(Actor*);
extern void *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, *BSTSingletonSDMBase_pinstanceS_PlayerCamera, *BSTSingletonSDMBase_pinstanceS_ActorEquipManager, *BSTSingletonSDMBase_pinstanceS_Calendar, *tes_2;
extern bool bVATSPlayerDeath_uValue_str;
extern float fActorAlertSoundTimer_uValue_str, fDyingTimer_uValue_str;
extern unsigned iDeathDropWeaponChance_uValue_str;
extern void UI_CloseAllMenus(void*), bhkNPCollisionObject_ResetSim(void*, bool), VATS_InitPlayerDeath(void*), BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*), PlayerCamera_StartBleedoutMode(void*);
extern bool VATS_GetCurrentAction(void*, void**), Actor_CanBeDisarmed(Actor*);
struct StopCollisionVelocityFunctor {};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d(void*, const StopCollisionVelocityFunctor&);
enum SOUND_LEVEL { SOUND_LEVEL_SNEAK_KILL = 2, SOUND_LEVEL_KILL = 4 };
class AiFormulas {
public:
    static int GetSoundLevelValue(SOUND_LEVEL level, float multiplier);
};
extern const float real_3f800000;
extern unsigned BSRandom_UnsignedInt_uint(unsigned);
extern void CombatGroup_NotifyMemberKilled(void*, Actor*, Actor*), Actor_AddDeathItems(Actor*), Actor_DropAddOnObjects(Actor*);
extern void* Actor_GetMagicEquipSlot(Actor*, unsigned);
extern void ActorEquipManager_UnequipSpell_BGSEquipSlot(void*, Actor*, void*, void*), Actor_ClearCachedFactionFightReaction_bool(Actor*, bool);
extern void AIProcess_CloseEyes(AIProcess*, Actor*), AIProcess_ComputeLastTimeProcessed(AIProcess*), AIProcess_SetDeathTime(AIProcess*, float);
extern float Calendar_GetHoursPassedExact(void*);
extern void* ExtraDataList_GetLevCreaOriginalBase(void*);
extern void TES_AddDeadCount(void*, void*, unsigned), BGSLocation_SetRefMetaDataFlag(unsigned, unsigned, bool), BGSLocation_CheckLocationCleared(void*, bool, bool);
extern bool TESObjectREFR_HasLocationRefType(Actor*, bool), BGSLocation_IsBoss(Actor*);
extern void ExtraDataList_RemoveTrespassPackage(void*), AIProcess_SetDyingTimer(AIProcess*, float), Actor_DoDeathStuff(Actor*);
struct GraphWorld { void* world; bool enabled; GraphWorld(void* apWorld, bool abEnabled) : world(apWorld), enabled(abEnabled) {} };
struct GraphMode { unsigned mode; bool immediate; };
struct GraphBlend { bool blendIn, blendOut; };
struct RagdollSetup { unsigned mode; void* skeleton; void* pose; unsigned short f0, f1; RagdollSetup() : mode(0), skeleton(0), pose(0), f0(0), f1(0) {} };
extern void bhkUtilFunctions_SetLayer(void*, unsigned), TESHavokUtilities_NotifyReferenceOfDynamicMovement(Actor*, bool);
extern void BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(Counted*, bool*), BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments(Counted*, GraphMode*), BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(Counted*, GraphBlend*);
extern void NiAVObject_Update(void*, RagdollSetup*), bhkWorld_SetMotion(void*, unsigned, bool, bool, bool);
extern bool AIProcess_GetAllowDeathForce(AIProcess*);
extern void AIProcess_ClearDeathForce(AIProcess*);
extern float AIProcess_GetDeathForce(AIProcess*);
extern void* AIProcess_GetDeathForceDirection(AIProcess*);
extern void Actor_DoWeaponKillForce_float(Actor*, Actor*, float, float, void*, NiPoint3*, bool, void*);
namespace bhkUtilFunctions {
    void AddVelocity(NiAVObject* object, const hkVector4f& velocity, bool update);
    void AddVelocity(NiAVObject* object, const NiPoint3& velocity, bool update);
}
extern hkVector4f MinDynamicMotionLinVel;
extern float fDeathForceCleared_uValue_str, fDeathForceSpellImpactMult_uValue_str, fHk2BSScaleSC_Actor, fDeathForceForceMin_uValue_str;
extern NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Y;

void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}


extern void BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(Counted*, GraphWorld*), IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(void*, GraphWorld*), Actor_DetachCharController(Actor*), AIProcess_SetSitSleepState(AIProcess*, Actor*, bool);

inline void ConvertVel(const hkVector4f& v, NiPoint3& d) {
    float vx = v.getComponent(0).getReal(); d.x = fHk2BSScaleSC_Actor * vx;
    float vy = v.getComponent(1).getReal(); d.y = fHk2BSScaleSC_Actor * vy;
    float vz = v.getComponent(2).getReal(); d.z = fHk2BSScaleSC_Actor * vz;
}
inline void NotifyProcessTarget(Actor* actor) {
    unsigned handle;
    const unsigned* furnitureHandle = AIProcess_GetCurrentFurniture(actor->CurrentProcess(), &handle);
    Actor* target = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(furnitureHandle, &target);
    Actor* furniture = target;
    if (furniture) {
        TESObjectREFR_SetMarkerUsed(furniture, AIProcess_GetFurnitureIndex(actor->CurrentProcess()), actor, 0, true);
        furniture->ReleaseHandle();
    }
}

// src: PC_PDB_2019 0x140db27b0
void Actor::KillImpl(Actor* apAttacker, float, bool abSendEvent, bool abRagdollInstant) {
    if (CurrentProcess()) CurrentProcess()->SetKillQueued(false);
    if (IsDeferredKill()) {
        unsigned state = (State() >> 14) & 7;
        void* combat = Member<void*>(this, 0x418);
        if (state && state != 5 && combat && HasBit(Member<unsigned>(combat, 0x1d8), 0x8000u))
            InitiateProceduralFlightCrashLanding();
        Actor_AddDeferredKill(this);
        unsigned handle;
        const ActorHandle& sourceHandle = apAttacker ? ActorHandle(*TESObjectREFR_GetHandle(apAttacker, &handle)) : ActorHandle(BSUntypedPointerHandle_21_5_hNull);
        unsigned source = sourceHandle.value;
        NiPointer<Actor> sourceRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&source, &sourceRef);
        unsigned victimHandle;
        unsigned* victimId = TESObjectREFR_GetHandle(this, &victimHandle);
        NiPointer<Actor> victimRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(victimId, &victimRef);
        TESObjectREFR_Events_SendDeferredKill(&victimRef, &sourceRef);
        return;
    }
    if (IsDead(false)) return;
    if (CheckActor() && this != pPlayer_2) return;
    if (TESObjectREFR_GetWorldSpace(this) && Member<void*>(this, 0xb8) &&
        HasBit(Member<unsigned>(Member<void*>(this, 0xb8), 0x10), 0x2000u)) {
        TESWorldSpace_RemoveFromSky(TESObjectREFR_GetWorldSpace(this), this);
    }
    CalculateEssentialProtected();
    uiFlags &= ~0x4000u;
    ActorState* pState = GetActorState();
    pState->uiStateFlags2 &= ~0x3a00u;
    Actor* originalAttacker = apAttacker;
    bool proxy = apAttacker && apAttacker == Member<Actor*>(BSTSingletonSDMBase_pinstanceS_VATS, 0xa0);
    if (apAttacker && (HasBit(apAttacker->Flags(), 1u << 26) || proxy)) apAttacker = pPlayer_2;
    SetCommandState(false, false);
    if (CurrentProcess()) {
        AIProcess_ForEachEquippedItem_lambda_db9b5a7e(CurrentProcess(), 0x2b, EquippedItemVisitor(UnequipFunctor()));
    }
    ActorSounds::ReleaseLivingSounds(*this);
    Flags() &= ~4u;
    Actor* eventActor = this;
    CombatManager_ForEachCombatant_lambda_c1df2447(BSTSingletonSDMBase_pinstanceS_CombatManager, &eventActor);
    bool active = false;
    if (CurrentProcess() && AIProcess_GetIsAggressor(CurrentProcess())) active = true;
    SetState(false);
    Actor_EndInterruptPackage(this, false);
    if (CurrentProcess()) {
        AIProcess_ClearQueueofGreetings(CurrentProcess());
        AIProcess_SetCrimeReaction(CurrentProcess(), false);
        AIProcess_ClearMuzzleFlashes(CurrentProcess());
        AIProcess_RemoveAllQueuedItems(CurrentProcess());
        AIProcess_ClearDetection(CurrentProcess());
    }
    if (HasBit(Flags(), 0x80000000u)) {
        bool enabled = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(graph, &enabled);
        Counted::Release(graph);
        void* cell = Member<void*>(this, 0xb8);
        void* setWorldFunc = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
        WorldLock worldLock(setWorldFunc);
        bhkUtilFunctions_DetachCollisionObjects(Get3D(), false);
        worldLock.Release();
    }
    unsigned hdeathAnimTarget = 0;
    CountedOwner spinteraction;
    if (TESObjectREFR_HasInteraction(this) && TESObjectREFR_GetInteraction(this, spinteraction.Receive())) {
        if (RefrInteraction_IsInteractionTarget(spinteraction, this)) {
            ActorVisitor riderA;
            BSTObjectArenaScrapAllocBase_ctor(&riderA);
            riderA.first = 0;
            riderA.cursor = &riderA.first;
            riderA.count = 0;
            riderA.elements01 = _mm_setzero_si128();
            riderA.element2 = 0;
            riderA.capacity = 0;
            TESObjectREFR_ForEachInteraction_lambda_0b4ea719(this, &riderA);
            struct CanRagdollFunctor {} canRagdollAtCurrentLocation;
            CanRagdollFunctor* output = &canRagdollAtCurrentLocation;
            BSTObjectArena_ForEach_Actor(&riderA, &output);
            hdeathAnimTarget = Member<unsigned>(spinteraction, 0x10);
            BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor(&riderA);
        } else {
            if (!KeywordBase()->HasKeyword(InteractionUtils_GetStayInFurnitureOnDeathKeyword(), false)) {
                NiPoint3* position = &Member<NiPoint3>(this, 0xd0);
                void* setWorldFunc = TESObjectREFR_GetWorldSpace(this);
                void* cell = setWorldFunc ? TESWorldSpace_GetCellFromWorldCoord(setWorldFunc, position) : 0;
                if (cell && Member<unsigned char>(cell, 0x44) == 8)
                    AIProcess_KnockExplosion(CurrentProcess(), this, position, 0);
                else Actor_StopInteractingQuick(this, true, true, true);
            }
            hdeathAnimTarget = Member<unsigned>(spinteraction, 0x14);
        }
    }
    if (apAttacker) {
        unsigned handle;
        hdeathAnimTarget = *TESObjectREFR_GetHandle(apAttacker, &handle);
    }
    CountedOwner spragdollPenUtil;
    if (CurrentProcess() && AIProcess_GetRagdollPenetrationUtil(CurrentProcess(), spragdollPenUtil.Receive())) {
        const bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
        bhkRagdollPenetrationUtil_Initialize(spragdollPenUtil, Get3D(), (body
            ? reinterpret_cast<const bhkNPCollisionObject*>(body)->GetCollisionFilterInfo()
            : CFilter()).group);
    }
    Actor_InterruptCast(this, false);
    for (unsigned channel = 0; channel < 4; ++channel) Actor_SetSelectedSpell(this, channel, false);
    Actor_SetSelectedPower(this, false);
    bool playerVictim = this == TESObjectREFR_pPlayerRefr;
    bool playerAttacker = apAttacker && apAttacker == TESObjectREFR_pPlayerRefr;
    if (bEssentialTakeNoDamage_uValue_str && !Actor_CanKillMe(this, originalAttacker)) {
        if (!(HasBit(Flags(), 1u << 26) && ActorState_DoGetMoveModeBits(pState, 0x400))) {
            unsigned life = (State() >> 17) & 15;
            if ((life == 3 || life == 6) && !HasBit(Member<unsigned>(this, 0x440), 0x100u)) {
                void* stat = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                float perm = AVOwner()->GetPermanentValue(stat);
                float pct = fEssentialHealthPercentReGain.Float();
                float desired = pct * perm;
                void* stat2 = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                float actual = AVOwner()->GetValue(stat2);
                void* stat3 = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                AVOwner()->ModValue(2, stat3, desired - actual);
                return;
            }
            void* package = Actor_GetCurrentEditorPackage(this);
            ExtraDataList_RemovePlayerCrimeListExtra(Member<void*>(this, 0x100), this);
            if (package && Member<unsigned char>(package, 0x24) != 15) Actor_EndInterruptPackage(this, false);
            if (CurrentProcess()) {
                AIProcess_SetBreathTimer(CurrentProcess(), real_41a00000);
                unsigned handle;
                const unsigned* furnitureHandle = AIProcess_GetCurrentFurniture(CurrentProcess(), &handle);
                Actor* target = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(furnitureHandle, &target);
                Actor* furniture = target;
                if (furniture) TESObjectREFR_SetMarkerUsed(furniture, AIProcess_GetFurnitureIndex(CurrentProcess()), this, 0, true);
                if (pState->ReadState()) {
                    life = (State() >> 17) & 15;
                    if (life != 6 && life != 3 && !playerVictim) Actor_StopInteractingQuick(this, false, false, true);
                }
                if (furniture) furniture->ReleaseHandle();
            }
            Actor_SetEssentialDown(this, true);
        }
    } else {
        if (CurrentProcess()) {
            ActionObject* deathAnimAction = AIProcess_GetPoseBound(CurrentProcess());
            if (deathAnimAction) deathAnimAction->Stop();
        }
        if (playerAttacker) TESNPC_MakeFriendIntoEnemyofPlayer(Member<void*>(this, 0xe0));
        void* attached = GetObject();
        if (attached) {
            TESObjectREFR_SetSceneDialogueActionsComplete(this);
            BGSScene_EvaluateOutsideActorAction(attached, this, 0, 0);
        }
        if (playerAttacker && !playerVictim) {
            Item victim;
            BGSObjectInstance_ctor_TESForm(&victim, this, 0);
            BGSEntryPoint_HandleEntryPoint(9, pPlayer_2, &victim, this);
            if (Member<unsigned>(BSTSingletonSDMBase_pinstanceS_VATS, 0x40) == 1) ++Member<unsigned>(BSTSingletonSDMBase_pinstanceS_VATS, 0x80);
            Counted::Release(victim.instance);
        }
        if (apAttacker && (!Member<void*>(this, 0x328) || CombatController_IsActoraCombatTarget(Member<void*>(this, 0x328), apAttacker))) {
            if (active || Actor_ShouldAttackWithoutCrime(this, apAttacker)) Flags() &= ~4u;
            else if (Actor_GetCrimeTrackingFaction(this)) Flags() |= 4;
            if (playerAttacker) {
                unsigned rel = Actor_GetFactionFightReaction(this, pPlayer_2);
                if ((rel == 2 || rel == 3) && HasBit(Member<unsigned>(this, 0x10), 0x100000u)) Flags() &= ~4u;
            }
        }
        unsigned handle;
        if (!(Member<unsigned>(this, 0x28) & 0x3ff)) handle = BSUntypedPointerHandle_21_5_hNull;
        else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, this);
        ProcessLists_RemoveAliveActor(BSTSingletonSDMBase_pinstanceS_ProcessLists, &handle);
        if (CurrentProcess()) AIProcess_SetGreetingFlag(CurrentProcess(), false);
        if (apAttacker && apAttacker->CurrentProcess()) {
            unsigned ownerHandle;
            unsigned* pOwnerHandle = AIProcess_GetCommandingActor(apAttacker->CurrentProcess(), &ownerHandle);
            NiPointer<Actor> spcommanding;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(pOwnerHandle, &spcommanding);
            if (spcommanding) {
                apAttacker = spcommanding;
            }
        }
        if ((State() & 0x1e0000) != 0x20000) {
            ActorPair killActorEvent = { apAttacker, this };
            BSTEventSource_ActorKill_Event_Notify(ActorKill_QEventSource(), &killActorEvent);
            if (playerAttacker && HasBit(Flags(), 4u)) PlayerCharacter_SetIsAMurderer(pPlayer_2);
            if (!playerVictim && (!HasBit(Flags(), 1u << 26) || playerAttacker)) {
                float damage = CurrentProcess() ? Member<float>(CurrentProcess(), 0xa0) : 0;
                void* syncMgr = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
                unsigned victimHandle, sourceHandle;
                unsigned* source = TESObjectREFR_GetHandle(originalAttacker, &sourceHandle);
                if (BGSSynchronizedAnimationManager_AreReferencesInSameScene(syncMgr, TESObjectREFR_GetHandle(this, &victimHandle), source)) {
                    void* stat = Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8);
                    damage += AVOwner()->GetValue(stat);
                }
                if (proxy || (damage > 0 && GamePlayFormulas_ShouldRewardExperienceForKill(damage, AVOwner()->GetPermanentValue(Member<void*>(BSTSingletonImplicit_ActorValue_QInstance(), 0xd8))))) {
                    short level = TESNPC_GetXPValue(Member<void*>(this, 0xe0), ExtraDataList_GetInstanceData(Member<void*>(this, 0x100)));
                    float freward = GamePlayFormulas_GetExperienceReward(GamePlayFormulas::EA_KILL_NPC, PlayerCharacter_GetDifficultyLevel(pPlayer_2), static_cast<float>(level));
                    if (originalAttacker == TESObjectREFR_pPlayerRefr) {
                        Item victim;
                        BGSObjectInstance_ctor_TESForm(&victim, this, 0);
                        BGSEntryPoint_HandleEntryPoint(0x52, pPlayer_2, &victim, &freward);
                        Counted::Release(victim.instance);
                    }
                    Item weapon;
                    Actor_GetCurrentWeapon(pPlayer_2, &weapon, BGSEquipIndex_DEFAULT);
                    Actor_RewardExperience(pPlayer_2, freward, 0, this, weapon.base);
                    Counted::Release(weapon.instance);
                }
            }
        }
        if (CurrentProcess()) NotifyProcessTarget(this);
        unsigned sourceHandle;
        Member<unsigned>(this, 0x384) = (apAttacker ? ActorHandle(*TESObjectREFR_GetHandle(apAttacker, &sourceHandle)) : ActorHandle(BSUntypedPointerHandle_21_5_hNull)).value;
        bool hasRagdollFunct = false;
        Counted* graph = 0;
        if (GraphHolder()->GetAnimationGraphManagerImpl(&graph)) BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(graph, &hasRagdollFunct);
        Counted::Release(graph);
        bool played = false;
        float animationTime = 0;
        if (!hasRagdollFunct) {
            unsigned htarget = 0;
            Counted* spinteraction2 = 0;
            void* extras = Member<void*>(this, 0x100);
            bool hasPair;
            {
                BSAutoReadLock locker(&Member<BSReadWriteLock>(extras, 0x20));
                hasPair = BaseExtraList_HasExtra(&Member<void*>(extras, 8), 0xa9);
            }
            if (hasPair && TESObjectREFR_GetInteraction(this, &spinteraction2)) {
                unsigned partner = Member<unsigned>(spinteraction2, 0x14);
                htarget = partner;
                unsigned self;
                if (!(Member<unsigned>(this, 0x28) & 0x3ff)) self = BSUntypedPointerHandle_21_5_hNull;
                else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&self, this);
                if (partner == self) htarget = Member<unsigned>(spinteraction2, 0x10);
            }
            Actor* target = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&htarget, &target);
            Actor* pTarget;
            if (abRagdollInstant) {
                pTarget = target;
                ActionTarget data = { pTarget, false, false, true };
                Actor_RagdollInstant(this, &data);
            } else {
                void* def = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x300);
                pTarget = target;
                TESActionData actionData(this, def, pTarget);
                if (BGSAnimationSystemUtils_RunActionOnActor_bool(this, &actionData, false)) {
                    played = true;
                    animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*actionData.actorRef);
                } else {
                    void* fallbackDef = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x2f8);
                    TESActionData actionData2(this, fallbackDef, pTarget);
                    if (TESActionData_DoIt(&actionData2))
                        animationTime = AnimationSystemUtils::GetAnimationMaxDuration(*actionData2.actorRef);
                }
            }
            if (pTarget) pTarget->ReleaseHandle();
            Counted::Release(spinteraction2);
        }
        if (CurrentProcess()) {
            AIProcess_ClearAllHeadTrackTargets(CurrentProcess(), this);
            if (GetProcessLevel() == 0) {
                bool bQueue = true;
                if (!playerVictim && Main_iSceneIsComplex) {
                    float fDist = fDeathSoundMaxDistance_uValue_str;
                    if (TESObjectREFR_GetDistanceSqFromReference(this, pPlayer_2, false, false, true) > fDist * fDist)
                        bQueue = false;
                }
                if (bQueue)
                    AIProcess_QueueDeathDialogue(CurrentProcess(), this);
            }
            AIProcess_SetEyeTrackingState(CurrentProcess(), false, false);
        }
        {
            unsigned killer = Member<unsigned>(this, 0x384);
            NiPointer<Actor> sourceRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&killer, &sourceRef);
            unsigned self;
            unsigned* victimId = TESObjectREFR_GetHandle(this, &self);
            NiPointer<Actor> victimRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(victimId, &victimRef);
            TESObjectREFR_Events_SendDying(&victimRef, &sourceRef);
        }

        bool wasDown = (State() & 0x1e0000) == 0x80000;
        NiAVObject* character = TESObjectREFR_Get3D(this);
        if (playerVictim) {
            UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
            if (bVATSPlayerDeath_uValue_str) {
                bool change = !pPlayer_2->CheckPlayer();
                if (change) bhkNPCollisionObject_ResetSim(TESObjectREFR_Get3D(this), true);
                void* spcommand = 0;
                if (Member<unsigned>(BSTSingletonSDMBase_pinstanceS_VATS, 0x40) != 1 || !VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, &spcommand) || Member<unsigned>(spcommand, 4) != 9) {
                    VATS_InitPlayerDeath(BSTSingletonSDMBase_pinstanceS_VATS);
                    if (change) {
                        void* cell = Member<void*>(this, 0xb8);
                        void* setWorldFunc = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                        WorldLock worldLock(setWorldFunc);
                        BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d(TESObjectREFR_Get3D(this), StopCollisionVelocityFunctor());
                        worldLock.Release();
                    }
                }
                BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spcommand);
            } else PlayerCamera_StartBleedoutMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        }
        SetLife(1);
        const SOUND_LEVEL killVolume = apAttacker && apAttacker->IsSneaking()
            ? SOUND_LEVEL_SNEAK_KILL : SOUND_LEVEL_KILL;
        Member<unsigned>(this, 0x39c) = AiFormulas::GetSoundLevelValue(killVolume, real_3f800000);
        Member<float>(this, 0x3a0) = fActorAlertSoundTimer_uValue_str;
        void* handler = GetHandler();
        if (handler) CombatGroup_NotifyMemberKilled(handler, this, apAttacker);
        Update();
        if (!wasDown) Actor_AddDeathItems(this);
        if (CurrentProcess() && Actor_CanBeDisarmed(this)) {
            unsigned spcommanding;
            if (!hasRagdollFunct || (character &&
                GetProcessLevel() == 0 && !*AIProcess_GetCommandingActor(CurrentProcess(), &spcommanding) &&
                BSRandom_UnsignedInt_uint(~0u) % 100 < iDeathDropWeaponChance_uValue_str)) Actor_DropAddOnObjects(this);
        }
        ActorState* state = GetActorState();
        state->SetMode(0);
        void* left = Member<void*>(this, 0x3e8);
        void* equipMgr1 = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
        ActorEquipManager_UnequipSpell_BGSEquipSlot(equipMgr1, this, left, Actor_GetMagicEquipSlot(this, MagicSystem::LEFT_HAND));
        void* right = Member<void*>(this, 0x3f0);
        void* equipMgr2 = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
        ActorEquipManager_UnequipSpell_BGSEquipSlot(equipMgr2, this, right, Actor_GetMagicEquipSlot(this, MagicSystem::RIGHT_HAND));
        if (HasBit(uiFlags, 0x800u)) Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, true);
        uiFlags &= ~0x800u;
        if (CurrentProcess()) {
            AIProcess_CloseEyes(CurrentProcess(), this);
            AIProcess_ComputeLastTimeProcessed(CurrentProcess());
            float time = Calendar_GetHoursPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
            AIProcess_SetDeathTime(CurrentProcess(), time);
        }
        void* base = ExtraDataList_GetLevCreaOriginalBase(Member<void*>(this, 0x100));
        TES_AddDeadCount(tes_2, base ? base : Member<void*>(this, 0xe0), 1);
        if (TESObjectREFR_HasLocationRefType(this, false)) {
            BGSLocation_SetRefMetaDataFlag(Member<unsigned>(this, 0x14), SpecialRefMetaData::DEAD, true);
            if (Member<void*>(this, 0x2f8) && !Member<bool>(Member<void*>(this, 0x2f8), 0x134) && BGSLocation_IsBoss(this))
                BGSLocation_CheckLocationCleared(Member<void*>(this, 0x2f8), false, true);
        }
        if (HasBit(uiFlags, 0x1000u)) ExtraDataList_RemoveTrespassPackage(Member<void*>(this, 0x100));
        hkVector4f charVelocity;
        charVelocity.set(0.0f, 0.0f, 0.0f, 0.0f);
        if (CurrentProcess() && CurrentProcess()->GetCharController()) {
            bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
            body->GetLinearVelocityImpl(charVelocity);
        }
        if (playerVictim && CurrentProcess()) {
            bhkCharacterController* body = CurrentProcess()->GetCharController();
            if (body) Member<unsigned>(body, 0x300) |= 0x800;
        }
        if ((GetProcessLevel() == 1 || GetProcessLevel() == 0) && character) {
            float delay;
            if (abRagdollInstant) {
                delay = 0;
            } else {
                delay = fDyingTimer_uValue_str;
                if (animationTime > delay && !hasRagdollFunct) delay = animationTime;
            }
            AIProcess_SetDyingTimer(CurrentProcess(), delay);
            if (state->ReadState()) {
                void* cell = Member<void*>(this, 0xb8);
                GraphWorld setWorldFunc(cell ? TESObjectCELL_GetbhkWorld(cell) : 0, false);
                Counted* graphManager = 0;
                if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(graphManager, &setWorldFunc);
                Counted::Release(graphManager);
            }
            struct LoadedRefData { char pad[0x20]; unsigned char bHas3D : 1; };
            LoadedRefData* attachment = Member<LoadedRefData*>(this, 0xf0);
            bool bHas3D = attachment ? (attachment->bHas3D != 0) : false;
            if (bHas3D) {
                void* cell = Member<void*>(this, 0xb8);
                void* setWorldFunc = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
                WorldLock worldLock(setWorldFunc);
                bhkUtilFunctions_SetLayer(character, L_DEADBIP);
                unsigned movement = (State() >> 21) & 15;
                bool inTransition = movement - 5 <= 1;
                if (!played && (movement == 0 || movement == 7 || inTransition)) {
                    if (hasRagdollFunct) {
                        {
                            bool enabled = false;
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(graphManager, &enabled);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphMode changeMotionFunc = { 1, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments(graphManager, &changeMotionFunc);
                            Counted::Release(graphManager);
                        }
                        {
                            GraphBlend enanbleUnlockedConstraints = { false, false };
                            Counted* graphManager = 0;
                            if (GraphHolder()->GetAnimationGraphManagerImpl(&graphManager)) BSAnimationGraphManager_ForEachAnimationGraph_SetUnlockedBoneConstraintsEnabledFunctor(graphManager, &enanbleUnlockedConstraints);
                            Counted::Release(graphManager);
                        }
                        if (!abRagdollInstant && !inTransition && !HasBit(Member<unsigned>(this, 0x134), 0x200000u)) {
                            uiFlags |= 0x20000000;
                            Actor* target = 0;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hdeathAnimTarget, &target);
                            void* def = Member<void*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(), 0x300);
                            Actor* pTarget = target;
                            {
                                TESActionData deathAnimAction(this, def, pTarget);
                                if (!BGSAnimationSystemUtils_RunActionOnActor_bool(this, &deathAnimAction, false))
                                    uiFlags &= ~0x20000000u;
                            }
                            if (pTarget) pTarget->ReleaseHandle();
                        } else {
                            Actor* target = 0;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hdeathAnimTarget, &target);
                            Actor* pTarget = target;
                            ActionTarget data = { pTarget, false, false, true };
                            Actor_RagdollInstant(this, &data);
                            if (pTarget) pTarget->ReleaseHandle();
                        }
                    } else {
                        uiFlags &= ~0x100u;
                        TESHavokUtilities_NotifyReferenceOfDynamicMovement(this, true);
                        RagdollSetup update;
                        NiAVObject_Update(character, &update);
                        bhkWorld_SetMotion(character, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, true);
                    }
                    bool applyImpulse = CurrentProcess() ? AIProcess_GetAllowDeathForce(CurrentProcess()) : true;
                    if (GetProcessLevel() == 0 && applyImpulse) {
                        if (abRagdollInstant) {
                            AIProcess_ClearDeathForce(CurrentProcess());
                            hkSimdFloat32 minSq;
                            minSq = MinDynamicMotionLinVel.lengthSquared<3>();
                            hkSimdFloat32 minLen = minSq.sqrt();
                            if (charVelocity.length<3>().isLess(minLen))
                                bhkUtilFunctions::AddVelocity(character, MinDynamicMotionLinVel, false);
                        } else {
                            float magnitude = AIProcess_GetDeathForce(CurrentProcess());
                            if (magnitude != fDeathForceCleared_uValue_str) {
                                float forceMult = fDeathForceSpellImpactMult_uValue_str;
                                Actor_DoWeaponKillForce_float(this, apAttacker, magnitude, forceMult, AIProcess_GetDeathForceDirection(CurrentProcess()),
                                              &Member<NiPoint3>(this, 0xd0), true, 0);
                                AIProcess_ClearDeathForce(CurrentProcess());
                            } else {
                                NiPoint3 direction = NiPoint3_ZERO;
                                if (charVelocity.length<3>().getReal() == 0.0f) {
                                    NiMatrix3 rot;
                                    rot.MakeZRotation(GetHeading());
                                    direction = rot * NiPoint3_UNIT_Y;
                                } else {
                                    ConvertVel(charVelocity, direction);
                                    direction.Unitize();
                                }
                                direction.x *= fDeathForceForceMin_uValue_str;
                                direction.y *= fDeathForceForceMin_uValue_str;
                                direction.z *= fDeathForceForceMin_uValue_str;
                                bhkUtilFunctions::AddVelocity(character, direction, false);
                            }
                        }
                    }
                    MarkChanged(4);
                }
                worldLock.Release();
            }
            if (Member<unsigned>(this, 0x134) & 0xc0000) {
                void* stayKw = InteractionUtils_GetStayInFurnitureOnDeathKeyword();
                if (!KeywordBase()->HasKeyword(stayKw, false) && CurrentProcess())
                    AIProcess_SetSitSleepState(CurrentProcess(), this, false);
            }
            bool enabled = false;
            if (GraphHolder()->GetGraphVariableBool(0x21, &enabled) && enabled && hasRagdollFunct) {
                if (CurrentProcess() && CurrentProcess()->GetCharController()) {
                    bhkCharacterController* body = CurrentProcess() ? CurrentProcess()->GetCharController() : 0;
                    body->SetPosition(&Member<NiPoint3>(this, 0x158), true);
                    GraphWorld setWorldFunc(0, false);
                    IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(GraphHolder(), &setWorldFunc);
                }
            } else Actor_DetachCharController(this);
        } else {
            Actor_DoDeathStuff(this);
            Flags() |= 0x800;
        }
        if (!HasBit(Flags(), 4u) && abSendEvent && !HasBit(Member<unsigned>(Member<void*>(this, 0xe0), 0x70), 0x100000u)) {
            unsigned relationship = 0;
            if (apAttacker)
                relationship = BGSRelationship_iNumericValueForRelationShip[BGSRelationship_GetRelationshipLevel_TESNPC(Member<void*>(this, 0xe0), Member<void*>(apAttacker, 0xe0))];
            DeathEvent killActorEvent;
            BGSKillActorEvent_ctor(&killActorEvent, this, apAttacker, TESObjectREFR_GetCurrentLocation(this), 0, relationship);
            BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSKillActorEvent_uiIndex, &killActorEvent);
        }
        if (CurrentProcess()) {
            AIProcess_SetDyingFromBleedout(CurrentProcess(), false);
            AIProcess_ClearKnockState(CurrentProcess(), this, false);
        }
        if (PowerArmor_QActorInPowerArmor(this)) PowerArmor_HandleKill(this);
        TESObjectREFR_SetLinkedRef(this, 0, PowerArmor_GetLinkedFurnitureKeyword());
    }
    if ((State() & 0x1e0000) != 0xe0000) {
        void* syncMgr = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
        unsigned handle;
        BGSSynchronizedAnimationManager_RemoveScenesContainingReference(syncMgr, TESObjectREFR_GetHandle(this, &handle));
    }
    Actor_ClearFurnitureReservation(this);
    void* slots = Actor_GetBodyPartData(this);
    if (slots) {
        void** entries = &Member<void*>(slots, 0x58);
        for (unsigned i = 0; i < 26; ++i)
            if (entries[i]) BGSBodyPart_RemoveOnCrippleArtObject(entries[i], this);
    }
}
