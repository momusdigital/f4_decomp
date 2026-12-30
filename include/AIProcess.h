// AIProcess.h: AIProcess (game/ai/aiprocess.h, class, 0xe8)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// The process-level data (MiddleLowProcessData, MiddleHighProcessData, HighProcessData) is only forward-declared here.
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
class EquippedWeaponData;
class BSClothExtraData;
class BGSAttackData;
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;
template<class T> class NiPointer;
template<class T0, class T1> class BSTArray;
class BSTArrayHeapAllocator;

class BGSListForm;
class CachedValues;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectstoAcquire;
class TESBoundObject;
class TESObjectREFR;

class AITimeStamp;
class ActiveEffectList;
class Actor;
class ActorKnowledge;
struct ActorMovementData;
class ActorPackage;
class ActorPackageData;
class ActorStance;
class ActorValueInfo;
class AimModel;
class BGSBodyPartData;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSPerkEntry;
class BGSSaveFormBuffer;
class BGSSoundOutput;
class BSAnimationGraphManager;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFixedString;
class BSFixedStringCS;
class BSLightingShaderProperty;
class BSPathingLocation;
class BSReadWriteLock;
class BSSoundHandle;
class BSSpinLock;
struct CommandedActorData;
class Crime;
struct DetectionEvent;
class DialogueItem;
class DialogueResponse;
class EquippedItem;
class EquippedWeapon;
struct EvaluateForAcquire_Results;
class ExtraAnimGraphPreload;
class GuardActorPackageData;
class HitData;
class IAIWorldLocation;
class IVisitProcedures;
class LipSynchAnim;
class MagicItem;
class NiAVObject;
class NiNode;
class NiPoint3;
class PackageTarget;
class SpellItem;
struct SubgraphIdentifier;
class TESAmmo;
class TESForm;
class TESIdleForm;
class TESObjectCELL;
class TESPackage;
class TESShout;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
class bhkCharacterController;
class bhkNPCollisionObject;
class AIProcess
{
public:
    // src: PC_PDB_2019
    enum HEAD_TRACK_TYPE
    {
        HEAD_TRACK_TYPE_DEFAULT,
        HEAD_TRACK_TYPE_ACTION,
        HEAD_TRACK_TYPE_COMBAT,
        HEAD_TRACK_TYPE_DIALOG,
        HEAD_TRACK_TYPE_SCRIPT,
        HEAD_TRACK_TYPE_PROCEDURE,
        HEAD_TRACK_TYPE_COUNT,
    };

    // src: PC_PDB_2019
    enum FADE_STATE
    {
        FADE_NORMAL,
        FADE_IN,
        FADE_OUT,
        FADE_TELEPORT_IN,
        FADE_TELEPORT_OUT,
        FADE_OUT_DISABLE,
        FADE_OUT_DELETE,
        FADE_STATE_COUNT,
    };

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MoveToHigh(Actor &);
    void MoveToMiddleHigh();
    void MoveToMiddleLow();
    void MoveToLow();
    void Update(Actor *, float);
    void Update(Actor *);
    void UpdateMissedPackages(Actor *, bool);
    bool VisitProcedureTree(Actor &, ActorPackage &, IVisitProcedures &, float, bool, bool, bool);
    void InitActorAnimPose(Actor *);
    bool CheckforNewPackage(Actor *, bool);
    float GetTimeDelta() const;
    void ComputeLastTimeProcessed();
    void SetLastTimeProcessed(float, bool);
    float GetLastTimeProcessed(bool) const;
    int GetProcessedDay() const;
    int GetProcessedMonth() const;
    bool FindSpecialIdletoPlay(Actor &, int, TESBoundObject *, TESObjectREFR *);
    bool SetupSpecialIdle(Actor &, int, TESIdleForm *, bool, TESObjectREFR *);
    bool StopCurrentIdle(Actor &, bool, bool);
    void SetPickNewIdle(bool);
    bool GetPickNewIdle() const;
    bool QRunningPackageIdle() const;
    const ActorValueInfo *GetLastCrippledValue() const;
    void SetTryTalkTimer(float);
    float GetTryTalkTimer();
    void SetTryTalkAmount(unsigned short);
    unsigned short GetTryTalkAmount();
    void SetLastSeenLocationFromTarget();
    void SetLastSeenLocation(const NiPoint3 &);
    const NiPoint3 *GetLastSeenLocation() const;
    MagicItem *GetCurrentPackageSpell();
    void ClearFaceAnimationData();
    bool GetIdleDoneOnce() const;
    bool ProcessActivateOneHour(Actor *);
    void SetDoingSayTo(bool);
    void ProcessSandman(Actor *);
    void ProcessCannibal(Actor *);
    void ClearFurniture(Actor &, int);
    void ClearOccupiedFurniture(Actor &, int);
    bool SetTargetForPackage(Actor *);
    TESObjectREFR *SetLocationForPackage(Actor *, bool);
    TESObjectREFR *GetCurrentDestinationReference(Actor *, bool);
    NiPoint3 GetCurrentDestinationCoordinate(Actor *, bool);
    void ClearDialogTarget();
    const IAIWorldLocation *GetSandboxLocation() const;
    void SetSandboxLocation(const IAIWorldLocation *);
    bool GetIgnoringCombat() const;
    void SetIgnoringCombat(bool);
    void ProcessRemoveWorn(Actor *, bool);
    void CreateFollowforEscort(Actor *, TESPackage *);
    void RandomlyPlaySpecialIdles(Actor *);
    void ModEssentialDownTimer();
    float GetEssentialDownTimer() const;
    void SetEssentialDownTimer(float);
    DetectionEvent *GetActorsDetectionEvent();
    void SetActorsDetectionEvent(Actor *, const NiPoint3 &, int, TESObjectREFR *);
    void RemoveDetectionEvent();
    void CheckForExpiredDetectionEvent();
    void SetPickpocketed(bool);
    void SetCurrentActionComplete(bool);
    bool GetCurrentActionComplete() const;
    bool IsEscortingPlayer();
    void ClearTarget();
    void ClearTarget_MiddleHigh();
    void SetUpdateEditorDeadActorModel(bool);
    bool QUpdateEditorDeadActorModel() const;
    BSFaceGenAnimationData *GetFaceAnimationData(Actor &);
    TESAmmo *GetCurrentAmmo(BGSEquipIndex) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex) const;
    void SetCurrentAmmo(BGSEquipIndex, TESAmmo *);
    void SetCurrentAmmoCount(BGSEquipIndex, unsigned int);
    void ResolveEquipmentQueue(Actor *);
    void ForceEquipmentWornQueue(Actor *);
    bool IsItemQueued() const;
    void RemoveQueuedItem(TESBoundObject *, unsigned int);
    void RemoveAllQueuedItems();
    void *GetBoneScaleMap(Actor &, bool, NiAVObject *) const;
    bool AddSubGraphIdleManagerRoot(const BSFixedString &, bool, const SubgraphIdentifier &);
    bool ActivateSubGraphIdleManagerRoot(const Actor &, const SubgraphIdentifier &);
    bool DeactivateSubGraphIdleManagerRoot(const Actor &, const SubgraphIdentifier &);
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier &);
    void SetupSubgraphData(const Actor &, const SubgraphIdentifier &);
    void GenerateStanceData(const Actor &);
    float GetStanceHeight(const ActorStance &) const;
    bool GetQueuedModifyInitialAnimationPose() const;
    void ClearQueuedModifyInitialAnimationPose() const;
    void ClearSubGraphs(const Actor &, const bool);
    void SetPreloadedInitialSubgraphs(const Actor &, ExtraAnimGraphPreload &);
    void SetPreloadedFurnitureSubgraph(const Actor &, ExtraAnimGraphPreload &);
    void SetIsAggressor(bool);
    bool LoadInitialSubGraphs(const Actor &, const BSAnimationGraphManager &);
    bool LoadSubGraphsForLoadGame(Actor &, const BSAnimationGraphManager &);
    bool AreInitialSubGraphsLoaded(const Actor &, const int) const;
    bool LoadInstantInteractionAnimations(Actor &);
    bool PerformInstantInteractionAnimationIfQueued(Actor &, bool);
    bool IsInstantInteractionInProgress() const;
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor &) const;
    bool IsDefaultSubgraphFinishedLoading(const Actor &) const;
    bool RequestLoadAnimationsForDefaultChange(Actor &);
    void ClearUnusedDefaultAnimationSet(const Actor &);
    bool HasDefaultAnimationSet() const;
    bool IsWeaponSubgraphFinishedLoading(const Actor &) const;
    bool RequestLoadAnimationsForWeaponChange(Actor &);
    void ClearUnusedWeaponAnimationSet(const Actor &);
    bool CurrentlyLoadingWeaponSet() const;
    bool QueueItemEquip();
    void ClearItemEquipQueued();
    void SetProcessingForceEquip(const bool);
    bool IsDoingCommand() const;
    void SetDoingCommand(bool);
    bool IsPCapLineFired() const;
    void SetPCapLineFired(bool);
    bool IsPlayingPCap() const;
    void SetPlayingPCap(bool);
    void SetPCapLineFailed(bool);
    void LoadFurnitureSubGraph(const Actor &, TESObjectREFR &, bool);
    void SwapFurnitureSubGraphs();
    void ReleaseFurnitureSubGraphs(const Actor &, bool, bool);
    void QueueAnimationAction(const int &);
    void RunQueuedAnimationActionAndAdjustments(Actor &);
    void SetItemBeingUsed(TESBoundObject *);
    void CreateFollownoEscort(Actor *, bool, bool);
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float);
    void SetAwarePlayerTimer(float);
    void ModHelloTimer(float);
    bool CheckCombatDelayTimer() const;
    void SendRandomDialogue(Actor *);
    TESPackage *GetRunOncePackage();
    const TESPackage *GetRunOncePackage() const;
    void SetRunOncePackage(TESPackage *, Actor *);
    void ClearRunOncePackage(Actor &);
    int GetRunOnceProcedureIndex() const;
    void ClearGreetingInfoData();
    bool IsPackageDone(Actor *) const;
    const TESPackage *GetCurrentPackage() const;
    TESPackage *GetCurrentPackage();
    void SetCurrentPackage(TESPackage *, Actor *);
    void ClearCurrentPackage(Actor &);
    int GetCurrentProcedureIndex() const;
    void SetupNewPackage();
    const BSFixedStringCS &GetSubtitleItem() const;
    void ClearSubtitleItem();
    void SetAvoidWaitTimer(float);
    ActorPackageData *GetRunOncePackageInstanceData();
    ActorPackageData *GetInstanceDataThatIsRunning();
    ActorPackage *GetActorPackageThatIsRunning();
    TESPackage *GetPackageThatIsRunning();
    const TESPackage *GetPackageThatIsRunning() const;
    int GetProcedureIndexRunning() const;
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor *, int);
    bhkCharacterController *GetCharController();
    void SetCharController(NiPointer<bhkCharacterController>);
    void ProcessFollow(Actor *, bool, int, bool);
    void ProcessPursue(Actor *, int);
    void ProcessFlee(Actor *);
    bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool, bool);
    bool ProcessGreet(Actor *, int, int, TESObjectREFR *, BGSDialogueBranch *, bool, bool, bool, bool);
    void CleanUpGreetingInfo();
    void ClearDeathDialogue();
    void QueueDialogueToSay(Actor *, int, int, TESTopic *, TESObjectREFR *);
    void PlayQueuedGreeting(Actor *);
    void ClearQueueofGreetings();
    bool GetGreetingsQueued() const;
    DialogueItem *GetGreetingInfo();
    bool GetSkippingRestofGreeting() const;
    void ProcessObserveCombat(Actor *);
    void SetCommandState(bool, bool, Actor *);
    bool GetCommandState() const;
    TESPackage *GetCommandPackage() const;
    void SetCommandPackage(TESPackage *);
    int QCommandType();
    void SetCommandType(int);
    bool QBlockPackageEvalForCompanionCommand(Actor &);
    TESForm *GetCurrentRetrieveTarget() const;
    void SetCurrentRetrieveTarget(TESForm *, Actor *);
    void ProcessGetUpOneHour(Actor *);
    bool SitOrSleep(Actor &);
    void AlignToFurnitureAndAddPostAnimSitSleep(Actor &);
    bool ShouldDisableCharController(const TESObjectREFR *, unsigned int) const;
    bool ProcessGetUp(Actor *);
    void ProcessTravel(Actor *, bool, bool, int, bool);
    bool QTalkingtoPC() const;
    void SetTalkingtoPC(bool);
    bool GetGreetingFlag() const;
    void SetGreetingFlag(bool);
    void GetPreviousDynamicIdleCRCSImpl(unsigned int *, unsigned int) const;
    bool GetAlert() const;
    void SetAlert(bool);
    bool GetPackageIdleDone() const;
    void ClearAcquireList();
    void SetIdleTimer(float);
    bool EnterCombat(Actor *, Actor *, Actor *);
    void StartCombatFleePackage(Actor *, Actor *);
    void CallforHelp(Actor *, Crime *);
    void CallforHelpQueued(Actor *, Crime *);
    void SetStaggerDirection(float);
    float GetStaggerDirection() const;
    void SetStaggerMagnitude(float);
    float GetStaggerMagnitude() const;
    int CalculateMoveMode(Actor *, float, float, float, bool, bool);
    void SetActorsAnimation(Actor *, int, bool);
    void SetEvalTimer(float);
    void DelayPackAndProcEval(float);
    void SetProcedureEvalTimer(float);
    void FinishDying(Actor *);
    bool IsRunningRunOnce() const;
    bool IsAFollower() const;
    void SetFollower(bool);
    bool GetWaitingforLipFile() const;
    bool GetLipQueued() const;
    bool GetLipFileFailed() const;
    const LipSynchAnim *GetLipAnim() const;
    void ClearLipAnim(Actor *);
    void SetPlantedExplosive(bool);
    bool GetPlantedExplosive() const;
    TESIdleForm *GetLastIdlePlayed();
    void SetAggroRadiusStarted(bool);
    void SetSoundOutPutModel(BGSSoundOutput *);
    ActiveEffectList *GetActiveEffectList();
    void SetDesiredSpeed(const float);
    void SetAnimationSpeed(const float);
    float GetDirection() const;
    void SetDirection(const float);
    float GetPitch() const;
    void SetPitch(const float);
    float GetRoll() const;
    void SetRoll(const float);
    void SetHeadingRotationSpeed(const float);
    float GetPitchRotationSpeed() const;
    void SetPitchRotationSpeed(const float);
    void SetRollRotationSpeed(const float);
    bool GetLookAt() const;
    void DisableLookAt(Actor &);
    void SetEating(bool);
    bool GetFleeing() const;
    bool CanForceGreet(Actor *) const;
    void KnockParalyze(Actor &);
    void KnockExplosion(Actor *, const NiPoint3 &, float);
    void UpdateKnockState(Actor &);
    void ClearKnockState(Actor &, const bool);
    void SetTracerCounter(unsigned char);
    const NiPoint3 &GetWeaponLastPos(BGSEquipIndex) const;
    void QueueBodyPartData(const Actor &, int);
    void Update3dModel(Actor *, bool);
    void Set3DUpdateFlag(int);
    void Clear3DUpdateFlag(int);
    void ClearAll3DUpdateFlags();
    bool Get3DUpdateFlag(int) const;
    unsigned short GetAll3DUpdateFlags() const;
    void ClearObjectFromAcquireList(TESObjectREFR *);
    void ClearObjectFromAcquireList(unsigned int);
    const BSSoundHandle &GetSoundHandle(int) const;
    void SetSoundHandle(int, const BSSoundHandle &);
    void StopSoundHandle(int);
    void StartTorchSound(Actor *);
    void ClearMovementStopped();
    bool ActivateLastDoor(Actor *);
    void ForceDetectionUpdate();
    float GetGreetingTimer() const;
    void SetSpeakingTopic(TESTopic *);
    TESTopic *GetSpeakingTopic() const;
    void SetExclusiveTimer(float);
    bool IsTalking(Actor *);
    void SetSitSleepState(Actor *, int);
    unsigned int GetOccupiedFurnitureMarkerID() const;
    void SetFurnitureMarkerID(unsigned int);
    bool GetIsFurnitureForSleeping(bool) const;
    bool GetIsFurnitureForSitting(bool) const;
    void SetStartedFurnitureAnimation() const;
    const NiPoint3 &GetFurnitureEntryPosition() const;
    void SetFurnitureEntryPosition(const NiPoint3 &);
    float GetFurnitureEntryAngle() const;
    void SetFurnitureEntryAngle(float);
    float GetFurnitureEntryFootstepDeltaTarget() const;
    void SetFurnitureSubgraphID(const SubgraphIdentifier &);
    unsigned int GetFurnitureIndex() const;
    bool GetFurnitureEntryLeftFootFirst() const;
    void SetCurrentFurnitureToOccupied();
    bool CalculateFurnitureEntryPointandAnimation(Actor &, bool);
    bool IsInCombatFurniture() const;
    void SetHostileGuard(bool);
    const NiPoint3 &GetActorMountEntryPosition() const;
    bool CalculateMountPosition(Actor &, Actor &, float, float, float);
    bool ContinuingPackageforPC() const;
    void SetContinuingPackage(bool);
    void SetHorseMountEntryPosition(const NiPoint3 &);
    void MoveRider(Actor *);
    bool IsTargetActivated() const;
    void SetTargetActivated(bool);
    void UpdateSleepTimer(Actor *);
    BSLightingShaderProperty *GetLightingShaderProperty();
    void SetLightingShaderProperty(BSLightingShaderProperty *);
    void CalculateLightValue(Actor *, bool);
    float CalculateDynamicLightValue() const;
    AITimeStamp GetLightLevelTimeStamp() const;
    void SetLightLevelTimeStamp(AITimeStamp);
    void SetShouldCalculateLight();
    void ComputeShouldUseTorch(Actor *);
    void SetGenericLocation(TESObjectREFR *);
    void ClearCurrentDataforProcess(Actor *);
    void SetPackageEndTimerValue(float);
    void LoadGame(Actor &, BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);
    void StartNewPackage(Actor *, TESPackage *);
    void ChangePackage(Actor *, TESPackage *);
    void PackageDone(Actor *, TESPackage *);
    void SetPCapVoiceFailsafeTimer(float);
    void CalculateIgnoreCombatState(Actor *, TESPackage *);
    bool IsPackageDoneOnce() const;
    void SetPackageDoneOnce(bool);
    float GetAlphaMult() const;
    void SetAlphaMult(float);
    void SetScriptRefractionPower(float);
    void SetNumberGuardsArresting(int);
    bool ShouldCheckFlare(ActiveEffectList *, int);
    void SetRefreshFlareFlags();
    BSSimpleList<SpellItem *> *GetLeveledSpells(Actor *, bool);
    void SetArrested(bool);
    bool GetArrested() const;
    void RespondToSmallBump(Actor *, Actor *);
    void SetBumped(int);
    int GetBumped() const;
    void ClearBumpTimer();
    void NotifyGuardAboutActivation(Actor *, TESObjectREFR *, TESObjectREFR *, bool);
    int GetFadeState() const;
    bool DoesFadeProhibitAction() const;
    void FadeIn(Actor *, bool);
    void FadeOut(Actor *, TESObjectREFR *, bool);
    bool FadeUpdate(Actor *, float);
    float GetFadeAlpha() const;
    void SkipFadeIn(Actor *);
    void ForceFadeToNormal(Actor *);
    void SetElevatorFadeTimer(float);
    void SetDefaultHeadTrackTarget(Actor *, TESObjectREFR *);
    void SetActionHeadTrackTarget(Actor *, TESObjectREFR *);
    void SetScriptHeadTrackTarget(Actor *, TESObjectREFR *);
    void SetDialogHeadTrackTarget(Actor *, TESObjectREFR *);
    void SetProcedureHeadTrackTarget(Actor *, TESObjectREFR *);
    void ClearDefaultHeadTrackTarget(Actor *);
    void ClearActionHeadTrackTarget(Actor *, bool);
    void ClearScriptHeadTrackTarget(Actor *);
    void ClearCombatHeadTrackTarget(Actor *);
    void ClearDialogHeadTrackTarget(Actor *, bool);
    void ClearProcedureHeadTrackTarget(Actor *, bool);
    void ResetEyeTracking(Actor *);
    float GetDetectionModifierTimer() const;
    void ClearAllHeadTrackTargets(Actor *);
    void RemoveHeadTrackTarget(Actor *, TESObjectREFR *);
    bool CanSetActionHeadTrackTarget() const;
    int GetCurrentHeadTrackType() const;
    AITimeStamp GetDeathTimeStamp() const;
    float GetDeathForce() const;
    const NiPoint3 &GetDeathForceDirection() const;
    bool GetAllowDeathForce() const;
    void SetAllowDeathForce(bool);
    void ClearMuzzleFlashes();
    AimModel *GetAimModel(BGSEquipIndex) const;
    void StoreNodes(NiNode *, BGSBodyPartData *);
    void StoreDismemberedLimbNode(int, NiNode *);
    NiNode *GetDamageNode(int) const;
    NiAVObject *GetHeadNode();
    NiAVObject *GetTorsoNode();
    NiAVObject *GetFaceTargetSourceNode() const;
    void SavePackageToExtraData(Actor *);
    void LoadPackageFromExtraData(Actor *);
    TESIdleForm *GetCurrentProcessIdle() const;
    void SetCurrentProcessIdle(TESIdleForm *);
    unsigned char GetArchetypeChangeType() const;
    void SetArchetypeChangeType(const unsigned char &);
    void ModTrackedDamage(Actor *, float);
    float GetActorLightLevel() const;
    void SetActorLightLevel(float);
    void DeferHideDismemberedLimb(int, NiNode *, NiNode *, bool);
    void UpdateDeferredHideDismemberedLimbs(Actor *, float);
    void SetLastHitData(const HitData &);
    void ClearLastHitData();
    BSFaceGenNiNode *GetFaceSkinnedNode();
    void SetFaceSkinnedNode(BSFaceGenNiNode *);
    void CheckCachedValueFlags(Actor *);
    void OpenEyes(Actor &);
    void CloseEyes(Actor &);
    void CloseEyesInstantly(Actor &);
    bool TransitionToExpression(Actor &, const BSFixedString &);
    void ResetFaceData(Actor &, float);
    bool QFaceGenLoadPending() const;
    static void SetFaceGenLoadPending(void *);
    static void ClearFaceGenLoadPending(void *);
    ActorKnowledge *GetActorKnowledge(Actor *) const;
    ActorKnowledge *CreateActorKnowledge(Actor *, Actor *);
    void UpdateDetection(Actor *, Actor *);
    void UpdateDetection(Actor *);
    void ClearDetection();
    bool AimAtTarget(Actor *, TESObjectREFR *, bool, float, int);
    bhkNPCollisionObject *GetPoseBound() const;
    void RefreshClothExtraDataCache(const Actor &);
    const BSTArray<BSClothExtraData *,BSTArrayHeapAllocator> *GetClothExtraDataCache(const Actor &) const;
    CachedValues *QCachedValues() const;
    bool GetEquippedItem(BGSEquipIndex, EquippedItem &) const;
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot *) const;
    void SetEquippedItem(Actor *, const BGSObjectInstance &, const BGSEquipSlot *);
    void ClearEquippedItem(Actor *, TESForm *, const BGSEquipSlot *);
    void ClearEquippedItems(Actor *);
    void NotifyItemEquipped(Actor *, const EquippedItem &);
    bool GetEquippedWeapon(BGSEquipIndex, EquippedWeapon &) const;
    bool GetEquippedWeaponData(BGSEquipIndex, NiPointer<EquippedWeaponData> &) const;
    void SetWeaponIdleSound(BGSEquipIndex, const BSSoundHandle &);
    void GetWeaponIdleSound(BGSEquipIndex, BSSoundHandle &) const;
    void SetupFireSounds(const Actor &, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) const;
    void PlayFireSounds(const Actor &, BGSEquipIndex) const;
    void FinishCurrentShout(bool, const char *);
    int GetCurrentVoiceState() const;
    void SetCurrentVoiceState(int);
    TESShout *GetCurrentShout() const;
    int GetCurrentShoutVariation() const;
    void SetVoiceRecoveryTime(float);
    float GetRegenDelay(const ActorValueInfo &) const;
    void UpdateRegenDelay(const ActorValueInfo &, float);
    void SetRegenDelay(const ActorValueInfo &, float);
    bool GetAlwaysHit() const;
    void SetAlwaysHit(bool);
    bool GetDoNoDamage() const;
    void SetDoNoDamage(bool);
    bool GetPreventCombat() const;
    void SetPreventCombat(bool);
    const NiPointer<BGSAttackData> &GetAttackData();
    bool FindAttackData(Actor *, const BSFixedString &, NiPointer<BGSAttackData> &);
    float GetBleedoutRate() const;
    bool GetDyingFromBleedout() const;
    void SetKillQueued(bool);
    void SetPlayerActionReactionType(int);
    void SetLastBumpDirection(float);
    float GetLastBumpDirection() const;
    void HandleExtraArrow3DUpdate(Actor *, bool);
    void AddPerkEntry(BGSPerkEntry *);
    void ClearPerks();
    void QueueUpdateMovmentTypeCache(bool);
    void SetCrimeReaction(Crime *);
    Crime *GetCrimeReaction();
    void StartDeferredKill(bool);
    void EndDeferredKill(bool, Actor &);
    bool IsDeferredKill() const;
    void StartStaggerTimer();
    void StartMountDismountTimer();
    void ClearMountDismountTimer();
    bool CheckRangeWaypointIdleTimer() const;
    void FreezeGraphLocomotionEvents(bool);
    void GetLastGraphMotionVariables(bool &, bool &) const;
    void SetLastGraphMotionVariables(const bool, const bool);
    float GetAbsorbTimer() const;
    void SetAbsorbTimer(float);
    bool GetEndAlarm() const;
    void SetEndAlarm(bool);
    void SetReanimateData(Actor *, MagicItem *);
    void ProcessGuard(Actor *);
    bool CanProcessPackage(Actor *, TESPackage *) const;
    void ClearNodes();
    void SaveCharController(BGSSaveFormBuffer *);
    void LoadCharController(BGSLoadFormBuffer *);
    void SetFarGeometry(bool);
    bool QFarGeometry() const;
    float GetActorHeight() const;
    void SetActorHeight(float);
    void SetHitReactionTimer(float);
    float GetHitReactionTimer() const;
    void SetSkippedLastUpdate(bool);
    void QueuePlayerActivation(bool, TESTopicInfo *);
    bool QPlayerActivationQueued() const;
    void PlayTorchUnequip(Actor &, TESBoundObject *);
    float QMaxAlpha() const;
    void SetPlayerActivated(bool);
    void SetDesiredPathingDataFromMovementController(const Actor &);
    void ClearDesiredPathingData();
    const NiPoint3 &QPathingDesiredPosition() const;
    const NiPoint3 &QPathingDesiredOrientation() const;
    bool GetCachedPathingLocation(const Actor &, BSPathingLocation &);
    void ClearCachedPathingLocation();
    void UpdateTimers(Actor &, float);
    void SetApproachingAutoTeleportDoor(bool);
    bool GetMovementOutputData(ActorMovementData &) const;
    void SetMovementOutputData(const ActorMovementData &);
    TESIdleForm *GetTalkIdle() const;
    bool GetActorEyeLocation(const Actor *, NiPoint3 &) const;
    void SetEyeTrackingState(bool, Actor *);
    void PlayVoiceFile(DialogueResponse *, Actor *, BGSSoundOutput *, bool);
    void UpdateGunState(Actor &);
    bool SetWeaponBonesCulled(const Actor &, bool, int);
    bool UpdateWeaponCullState(const Actor &);
    bool GetShouldWeaponsBeCulled() const;
    unsigned char QCodeWeaponCulled() const;
    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor &, TESPackage &, TESObjectREFR *);
    static bool ForceMountToLand(Actor &);
    void SetupCharacterControllerForSitSleep(Actor &, TESObjectREFR *, unsigned int);
    void ResetTarget(Actor *);
    void SetupAnimationForSitSleep(Actor &, TESObjectREFR *);
    BSSpinLock *GetEquippedItemArrayLock() const;
    const BSTArray<EquippedItem,BSTArrayHeapAllocator> *GetEquippedItemArray() const;
    void GetTargetForPackage(Actor *, TESPackage *, NiPointer<TESObjectREFR> &);
    TESObjectREFR *GetLocationForPackage(Actor *, TESPackage *, bool);
    void SetAnimationActiveFlag(bool);
    bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
    void SortObjectListByType();
    void SortObjectListByDistance();
    void EvaluateOrderAcquireList_High(EvaluateForAcquire_Results &);
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results &);
    void AddCommandedActor(CommandedActorData &, Actor *);
    void RemoveCommandedActor(CommandedActorData &);
    bool SetCurrentPackageFromSchedule(Actor *);
    TESObjectREFR *SetTargetData(Actor *, TESPackage *, PackageTarget *);
    void ProcessNotify(Actor *);
    void UpdateAnimGraphEventTimeout(Actor &, float);
    void FindBedChairs(Actor *, bool, TESObjectREFR *);
    void ReactToCrime(Actor *);
    void CheckForGreetingIdleChatter(Actor *);
    bool CullWeapons(int);
    bool UncullWeapons(int);
    void ComputeIsAggroRadiusViolated(Actor *);
    BSReadWriteLock &QKnowledgeLock();
    void StartDeferredKillTimer();
    void UpdateMountDismountTimer(Actor &, float);
    void UpdateMiddleHigh(Actor *, float);
    void UpdateMiddleHigh(Actor *);
    void UpdateLow(Actor *);
    void ProcessFollow_MiddleHigh(Actor *, bool, int);
    void ProcessFollow_Low(Actor *);
    bool ProcessFollowOneHour_MiddleHigh(Actor *, bool);
    bool ProcessFollowOneHour_High(Actor *, bool);
    void ProcessPursue_MiddleHigh(Actor *, int);
    void ProcessPursue_Low(Actor *, int);
    void ProcessFlee_MiddleHigh(Actor *);
    void ProcessFlee_High(Actor *);
    bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool, bool);
    void ProcessResponse(DialogueItem *, Actor *, Actor *);
    void ProcessTravel_High(Actor *, bool, bool, int, bool);
    bool EnterCombat_MiddleHigh(Actor *, Actor *, Actor *);
    bool EnterCombat_Low(Actor *, Actor *, Actor *);
    bool CheckforNewPackage_High(Actor *, bool);
    bool CheckforNewPackage_MiddleHigh(Actor *, bool);
    bool CheckforNewPackage_Priv(Actor *, bool);
    void ProcessFleeNonCombat_High(Actor *);
    void ProcessFleeNonCombat_MiddleHigh(Actor *);
    void ProcessFleeNonCombat_Low(Actor *);
    void ProcessLand_Low(Actor *);
    void ProcessLand_High(Actor *);
    bool ProcessActivate_High(Actor *, bool);
    bool ProcessActivate_MiddleHigh(Actor *, bool);
    bool ProcessActivate_Low(Actor *, bool);
    bool ProcessUseItem_Low_Generic(Actor *);
    bool ProcessUseItemAt_High(Actor *);
    void ProcessAcquire_Low(Actor *);
    void ProcessAcquire_MiddleHigh(Actor *);
    void ProcessAlarm_Low(Actor *);
    void ProcessAlarm_MiddleHigh(Actor *);
    void ProcessMovementBlocked(Actor *);
    void ProcessAmbushWait_High(Actor *);
    void ProcessAmbushWait_Low(Actor *);
    void ProcessCustom(Actor *, bool, bool, float);
    void ProcessEscort_Low(Actor *);
    void ProcessEscort_MiddleHigh(Actor *);
    bool ProcessEscortOneHour_MiddleHigh(Actor *);
    bool ProcessEscortOneHour_High(Actor *);
    void ProcessAvoidArea_Low(Actor *);
    void ProcessEat_MiddleHigh(Actor &);
    bool ProcessEatOneHour_MiddleHigh(Actor *);
    bool ProcessEatOneHour_High(Actor *);
    void ProcessBuyObject_MiddleHigh(Actor *);
    void ProcessBuyObject_High(Actor *);
    void ProcessDialogue_MiddleHigh(Actor *);
    bool ProcessDialogueActivate_MiddleHigh(Actor *);
    bool ProcessDialogueActivate_High(Actor *);
    bool CheckIfHasObject_LowOrMiddleHigh(Actor *, int);
    bool CheckIfHasObject_High(Actor *, int);
    void ProcessSurface_High(Actor *);
    void ProcessClearMountPosition_High(Actor *);
    void ProcessClearPowerArmorExit_High(Actor *);
    void ProcessAvoidArea_High(Actor *);
    void ProcessBumpReaction_High(Actor *);
    void ProcessGreetDead_High(Actor *);
    void ProcessGuardStartTravelToLocation(Actor *, GuardActorPackageData *);
    void ProcessGuardWaitToAttack(Actor *, GuardActorPackageData *);
    void ProcessUseIdleMarker_High(Actor *, TESObjectREFR *);
    void ProcessMountHorse_High(Actor *, TESObjectREFR *);
    void ProcessAcquire_High(Actor *);
    void ProcessAccompany_High(Actor *);
    void ProcessTakeBackItem_High(Actor *);
    void ProcessWarning_High(Actor *);
    void ProcessCreateFollow_High(Actor *);
    void ProcessWander_High(Actor *, const NiPoint3 *, float);
    bool ProcessWanderOneHour_High(Actor *);
    void ProcessSleep_High(Actor *);
    void ProcessPickPocket_High(Actor *);
    void ProcessKill_High(Actor *);
    void ProcessSteal_High(Actor *);
    bool ShouldPickPackIdle(Actor *);
    void CleanUpAfterProcessUseWeapon(Actor *);
    void ClearData();
    BSTArray<BSClothExtraData *,BSTArrayHeapAllocator> *AccessClothExtraDataCache(const Actor &) const;
    void DoKnockExplosion(Actor *, const NiPoint3 &, float);
    void DoUpdate3dModel(Actor *, unsigned short);
};
