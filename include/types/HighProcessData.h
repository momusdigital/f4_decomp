// HighProcessData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BSFixedStringCS.h"

class ActorValueInfo;
class BGSAttackData;
class BGSSoundOutput;
class BSNavmesh;
class Crime;
struct DetectionEvent;
class DialogueItem;
class IAIWorldLocation;
class NiBillboardNode;
class NiNode;
struct QueuedDialogueType;
class SpellItem;
class TESForm;
class TESIdleForm;
class TESObjectREFR;
class TESPackage;
class TESShout;
class TESTopicInfo;

struct HighProcessData
{
public:
    __declspec(align(8)) uint8_t NonMorphChannelsInstance[0x8];   // NonMorphFaceManagement::InstanceData, 0x0
    __declspec(align(8)) uint8_t GunState[0x18];   // `anonymous-namespace'::GunStateData, 0x8
    __declspec(align(8)) uint8_t replayDelayA[0x20];   // BSTSmallArray<IDLE_REPLAY_DELAY,1>, 0x20
    int eVoiceState;   // 0x40
    TESShout *pCurrentShout;   // 0x48
    int eCurrentShoutVariation;   // 0x50
    float fVoiceTimeElapsed;   // 0x54
    float fVoiceRecoveryTime;   // 0x58
    float fHealthRegenDelay;   // 0x5c
    float fConditionRegenDelay;   // 0x60
    float fStaminaRegenDelay;   // 0x64
    float fAPRegenDelay;   // 0x68
    float fRadsRegenDelay;   // 0x6c
    const IAIWorldLocation *pSandBoxLocation;   // 0x70
    __declspec(align(8)) uint8_t LastSpokenToArray[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x78
    BGSAnimationSequencer AnimSequencer;   // 0x90
    NiPoint3 PathingCurrentMovementSpeed;   // 0xc8
    NiPoint3 PathingCurrentRotationSpeed;   // 0xd4
    NiPoint3 PathingDesiredPosition;   // 0xe0
    NiPoint3 PathingDesiredOrientation;   // 0xec
    NiPoint3 PathingDesiredMovementSpeed;   // 0xf8
    NiPoint3 PathingDesiredRotationSpeed;   // 0x104
    __declspec(align(8)) uint8_t PathingIdleSelectionEnums[0x10];   // MovementLargeDelta::IdleSelectionData, 0x110
    __declspec(align(8)) uint8_t MovementOutput[0x50];   // ActorMovementData, 0x120
    float fMotionFeedbackTimer;   // 0x170
    float fLastBumpDirection;   // 0x174
    __declspec(align(4)) uint8_t hLastExtDoorActivated[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x178
    float fActivationHeight;   // 0x17c
    __declspec(align(8)) uint8_t MyReanimateData[0x10];   // `anonymous-namespace'::ReanimateData, 0x180
    unsigned int uiCRCA[3];   // 0x190
    __declspec(align(8)) uint8_t CurrentMovementType[0x80];   // Movement::TypeData, 0x1a0
    int eFadeState;   // 0x220
    float fFadeAlpha;   // 0x224
    TESObjectREFR *pTeleportFadeRef;   // 0x228
    float fElevatorFadeTimer;   // 0x230
    __declspec(align(4)) uint8_t HeadTrackingTargets[0x18];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >[24], 0x234
    bool HeadTrackingTargetFlags[6];   // 0x24c
    float fHeadTrackTargetTimer;   // 0x254
    NiPoint3 HeadTrackTargetOffset;   // 0x258
    float fHeadTrackHoldOffsetHoldTimer;   // 0x264
    float fHeadTrackTargetOffsetTimer;   // 0x268
    unsigned int uiEyeTrackHandle;   // 0x26c
    __declspec(align(4)) uint8_t hLastTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x270
    __declspec(align(4)) uint8_t hPathLookAtTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x274
    BSPathingLocation CachedPathingLocation;   // 0x278
    BSNavmesh *pCachedPathingLocationNavmesh;   // 0x2a8
    BSSpinLock CachedPathingLocationLock;   // 0x2b0
    float fPrevTailPitchChange;   // 0x2b8
    float fCachedActorHeight;   // 0x2bc
    AITimeStamp fBumpTimer;   // 0x2c0
    AITimeStamp fBumpReactionTimer;   // 0x2c4
    int eBumped;   // 0x2c8
    float fTakeBackTimer;   // 0x2cc
    void *pAvoidAreas;   // `anonymous-namespace'::AvoidAreaStruct *, 0x2d0
    float fAvoidWaitTimer;   // 0x2d8
    int ePlayerActionReactionType;   // 0x2dc
    BSFixedStringCS strVoiceSubtitle;   // 0x2e0
    __declspec(align(8)) uint8_t KnowledgeArray[0x18];   // BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>, 0x2e8
    BSReadWriteLock KnowledgeLock;   // 0x300
    BSTArray<QueuedDialogueType *,BSTArrayHeapAllocator> QueueofGreetingsArray;   // 0x308
    NiPointer<BGSAttackData> spAttackData;   // 0x320
    NiPoint3 LocationOffsetByWaterPoint;   // 0x328
    BGSSoundOutput *pOutputModel;   // 0x338
    unsigned int uiActivateTopicID;   // 0x340
    float fDistanceSqFromPlayer;   // 0x344
    NiPoint3 DeathForceDirection;   // 0x348
    float fDeathForce;   // 0x354
    float fStaggerDirection;   // 0x358
    float fStaggerMagnitude;   // 0x35c
    float fLastAngleToCamera;   // 0x360
    float fTalkTimer;   // 0x364
    float fDetectListTimer;   // 0x368
    float fIdleChatterTimer;   // 0x36c
    float fClearTalkToListTimer;   // 0x370
    float fMaxAlpha;   // 0x374
    float fPackageEvalTimer;   // 0x378
    float fUseItemTimer;   // 0x37c
    float fProcedureEvalTimer;   // 0x380
    float fCheckToTalkTimer;   // 0x384
    unsigned int uiRandomEventID;   // 0x388
    NiNode *pNode;   // 0x390
    float fDelayTimer;   // 0x398
    float fDistanceMoved;   // 0x39c
    float fTurnTime;   // 0x3a0
    float fEvaluateAcquireTimer;   // 0x3a4
    short iLastDetection;   // 0x3a8
    NiPoint3 LeftWeaponLastPos;   // 0x3ac
    NiPoint3 RightWeaponLastPos;   // 0x3b8
    __declspec(align(4)) uint8_t hGreetActor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x3c4
    float fSoundDelay;   // 0x3c8
    BSSoundHandle SoundHandle[2];   // 0x3cc
    float fGreetingTimer;   // 0x3dc
    float fExclusiveTimer;   // 0x3e0
    float fIdleTimer;   // 0x3e4
    float fDetectGreetTimer;   // 0x3e8
    float fBreathTimer;   // 0x3ec
    float fVoiceTimer;   // 0x3f0
    float fDyingTimer;   // 0x3f4
    float fAwarePlayerTimer;   // 0x3f8
    float fHelloTimer;   // 0x3fc
    TESTopicInfo *pLastGreeting;   // 0x400
    TESTopicInfo *pNextGreeting;   // 0x408
    TESIdleForm *pIdleToPlay;   // 0x410
    TESIdleForm *pTalkIdle;   // 0x418
    BSFixedString LoadingDynamicIdleFilename;   // 0x420
    __declspec(align(4)) uint8_t hIdleTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x428
    TESPackage *pCommandPackage;   // 0x430
    DialogueItem *pGreetTopic;   // 0x438
    __declspec(align(4)) uint8_t hDialogTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x440
    __declspec(align(8)) uint8_t hFaceGenGeomHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x448
    float fScriptPackageEndTime;   // 0x450
    const ActorValueInfo *pLastCrippleValue;   // 0x458
    float fHealthBarAlphaValue;   // 0x460
    NiPointer<NiBillboardNode> spHealthBarNode;   // 0x468
    float fActorHealthPercentage;   // 0x470
    float fHealthBarEmittanceValue;   // 0x474
    int iNumberGuardsPursuing;   // 0x478
    float fReEquipArmorTimer;   // 0x47c
    BSSimpleList<SpellItem *> *pLeveledSpellList;   // 0x480
    float fDetectionModifier;   // 0x488
    float fDetectionModifierTimer;   // 0x48c
    float fLightLevel;   // 0x490
    float fSceneHeadTrackTimer;   // 0x494
    float fPCapVoiceFailsafeTimer;   // 0x498
    AITimeStamp fLightLevelTimeStamp;   // 0x49c
    __declspec(align(8)) uint8_t hLipSynchAnim[0x8];   // BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync, 0x4a0
    float fLipTime;   // 0x4a8
    float fActivateDoorFailedTimer;   // 0x4ac
    unsigned int iDetectionCounter;   // 0x4b0
    DetectionEvent *pActorsGeneratedDetectionEvent;   // 0x4b8
    __declspec(align(8)) uint8_t spDetectionListener[0x8];   // NiPointer<`anonymous namespace'::StandardDetectionListener>, 0x4c0
    AITimer UpdateDetectionTimer;   // 0x4c8
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x4d0
    __declspec(align(8)) uint8_t QueuedActionA[0x18];   // BSTSmallArray<enum DEFAULT_OBJECT,2>, 0x4d8
    __declspec(align(8)) uint8_t QueuedAdjustmentA[0x18];   // BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTArrayHeapAllocator>, 0x4f0
    __declspec(align(8)) uint8_t LastQueuedAdjustmentA[0x18];   // BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTArrayHeapAllocator>, 0x508
    NiPoint3 nipAnimationDelta;   // 0x520
    NiPoint3 AnimationAngleMod;   // 0x52c
    float fAnimationUpdateDeltaTime;   // 0x538
    float fAbsorbVisualTimer;   // 0x53c
    float fHitReactionTimer;   // 0x540
    float fHoldFaceTimer;   // 0x544
    float fTryTalkIdleTimer;   // 0x548
    unsigned short uiTryTalk;   // 0x54c
    Crime *pCrimeToReactTo;   // 0x550
    char cLastTurnDir;   // 0x558
    char cLastTurn;   // 0x559
    unsigned char ucTracerCounter;   // 0x55a
    int eCommandType;   // 0x55c
    TESForm *pRetrieveTarget;   // 0x560
    __declspec(align(4)) uint8_t hQueuedDialogueTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x568
    bool bProcessGreetSayTo;   // 0x56c
    bool bCheckDeadTalk;   // 0x56d
    bool bSkippedUpdate;   // 0x56e
    bool bAutomaticFireAtLeastOne;   // 0x56f
    bool bGreetingFlag;   // 0x570
    bool bPickNewIdle;   // 0x571
    bool bSkipVoiceEndIdleStop;   // 0x572
    bool bWeaponAlertDrawn;   // 0x573
    bool bDialoguewithPlayer;   // 0x574
    bool bInCommandState;   // 0x575
    bool bInWorkShopCommandState;   // 0x576
    bool bContinuingPackageforPC;   // 0x577
    bool bActivateAnim;   // 0x578
    bool bStop;   // 0x579
    bool bUnequippedArmorToSwim;   // 0x57a
    bool bAllowForceReadyWeapon;   // 0x57b
    bool bActivateReady;   // 0x57c
    bool bDualCasting;   // 0x57d
    bool bPlantedExplosive;   // 0x57e
    bool bApproachingAutoTeleportDoor;   // 0x57f
    bool bAllowDeathForce;   // 0x580
    bool bArrested;   // 0x581
    bool bForceGreeting;   // 0x582
    bool bQueuedActivation;   // 0x583
    bool bIsDoingSayTo;   // 0x584
    bool bHiding;   // 0x585
    bool bStopShoutAudioManually;   // 0x586
    bool bFarGeometry;   // 0x587
    bool bProcedureDoesEquip;   // 0x588
    bool bForceRotate;   // 0x589
    bool bSpeakingDeathLine;   // 0x58a
    bool bFistsDrawn;   // 0x58b
    bool bFreezeGraphLocomotionChannels;   // 0x58c
    bool bFreezeGraphLocomotionEvents;   // 0x58d
    bool bLastGraphAllowRotation;   // 0x58e
    bool bLastGraphDriven;   // 0x58f
    bool bActivateDoor;   // 0x590
    bool bStartedDialogue;   // 0x591
    bool bStartingAggroRadius;   // 0x592
    bool bPlayerActivated;   // 0x593
    bool bItemEquipQueued;   // 0x594
    bool bDoingCommand;   // 0x595
    bool bpCapLineFired;   // 0x596
    bool bUpdateMovmentTypeCacheQueued;   // 0x597
    bool bHasGreetingIdleChatterTicket;   // 0x598
    bool bProcessingForceEquip;   // 0x599
    bool bpCapLinePlaying;   // 0x59a
    bool bFaceGenLoadPending;   // 0x59b
    bool bDonotInterruptAnimation;   // 0x59c
    bool bDialogueInterruptQueued;   // 0x59d
    bool bpCapLineFailed;   // 0x59e
    bool bPathingRequestQuickTurn;   // 0x59f
};   // 0x5a0
