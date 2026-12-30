// MiddleHighProcessData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "ActorPackage.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/QueuedFile.h"
#include "shared/SubgraphIdentifier.h"
#include "types/ActiveEffectList.h"

struct AIPerkData;
struct ActorInventoryEvent;
class BSAnimationGraphVariableCache;
class BSClothExtraData;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSLightingShaderProperty;
struct CommandedActorData;
struct DeferredHideLimb;
class EquippedItem;
class HitData;
class MagicItem;
class NiAVObject;
class NiNode;
class QueuedItem;
struct SubGraphIdleRootData;
class TESIdleForm;
class TESObjectWEAP;
class bhkCharacterController;
class bhkNPCollisionObject;

struct MiddleHighProcessData
{
public:
    BSTEventSource<ActorInventoryEvent> InventoryEventSource;   // 0x0
    NiPointer<bhkNPCollisionObject> spPoseBound;   // 0x58
    ActorPackage RunOncePackage;   // 0x60
    __declspec(align(8)) uint8_t DeadDetectList[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x90
    BSSimpleList<TESObjectREFR *> RefListChairBed;   // 0xa8
    NiPoint3 Rotation;   // 0xb8
    NiPoint3 RotationSpeed;   // 0xc4
    NiPoint3 ActorMountPosition;   // 0xd0
    NiPoint3 FurniturePathPoint;   // 0xdc
    NiPoint3 lastSeenPosition;   // 0xe8
    __declspec(align(4)) uint8_t hBleedoutAttacker[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xf4
    int eWardState;   // 0xf8
    __declspec(align(8)) uint8_t spAnimResponse[0x8];   // BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BST, 0x100
    BSTArray<CommandedActorData,BSTArrayHeapAllocator> CommandedActorsA;   // 0x108
    NiNode *pDamageRootNode[26];   // 0x120
    NiNode *pWeaponBone;   // 0x1f0
    NiAVObject *pHeadNode;   // 0x1f8
    NiAVObject *pTorsoNode;   // 0x200
    NiAVObject *pFaceTargetSourceNode;   // 0x208
    BSFaceGenNiNode *pFaceNodeSkinned;   // 0x210
    NiPointer<BSLightingShaderProperty> pLightingProperty;   // 0x218
    QueuedItem *pListItemstoEquipUnequip;   // 0x220
    HitData *pLastHitData;   // 0x228
    DeferredHideLimb *pHeadDeferredHideLimb;   // 0x230
    ActiveEffectList ActiveEffects;   // 0x238
    __declspec(align(8)) uint8_t spAnimationGraphManager[0x8];   // BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>, 0x258
    BSAnimationGraphVariableCache *pAnimationVariableCache;   // 0x260
    BSTArray<SubGraphIdleRootData,BSTArrayHeapAllocator> SubGraphIdleManagerRootA;   // 0x268
    BSSpinLock EquippedItemsLock;   // 0x280
    BSTArray<EquippedItem,BSTArrayHeapAllocator> EquippedItems;   // 0x288
    BSTArray<BSClothExtraData *,BSTArrayHeapAllocator> ClothExtraDataCacheA;   // 0x2a0
    __declspec(align(8)) uint8_t SubGraphHandleA[0x18];   // BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>, 0x2b8
    __declspec(align(8)) uint8_t CurrentDefaultSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x2d0
    __declspec(align(8)) uint8_t RequestedDefaultSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x2f0
    __declspec(align(8)) uint8_t CurrentWeaponSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x310
    __declspec(align(8)) uint8_t RequestedWeaponSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x330
    __declspec(align(8)) uint8_t spStanceData[0x8];   // BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>, 0x350
    __declspec(align(8)) uint8_t NodeLocationArray[0x18];   // BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAll, 0x358
    float fStanceHeightArray[6][2];   // 0x370
    float fHeadHeightOffset;   // 0x3a0
    __declspec(align(4)) uint8_t hCurrentFurniture[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x3a4
    __declspec(align(4)) uint8_t hOccupiedFurniture[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x3a8
    TESIdleForm *pCurrentIdle;   // 0x3b0
    __declspec(align(4)) uint8_t hCommandingActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x3b8
    const TESIdleForm *pFurnitureIdle;   // 0x3c0
    BSFaceGenAnimationData *pFaceAnimationData;   // 0x3c8
    MagicItem *pCurrentPackageSpell;   // 0x3d0
    TESObjectWEAP *pLastBoundWeapon;   // 0x3d8
    NiPointer<bhkCharacterController> spCharController;   // 0x3e0
    __declspec(align(8)) uint8_t spPenetrationDetectUtil[0x8];   // BSTSmartPointer<bhkRagdollPenetrationUtil,BSTSmartPointerIntrusiveRefCount>, 0x3e8
    NiPointer<QueuedFile> spBodyPartPreload;   // 0x3f0
    TESIdleForm *pLastIdlePlayed;   // 0x3f8
    AIPerkData *pPerkData;   // 0x400
    NiPoint3 LookAtLocation;   // 0x408
    float fPursueTimer;   // 0x414
    float fFurnitureAngle;   // 0x418
    float fFurnitureEntryFootstepDeltaTarget;   // 0x41c
    float fPackageIdleTimer;   // 0x420
    float fEquippedWeight;   // 0x424
    float fDesiredSpeed;   // 0x428
    float fAnimationSpeed;   // 0x42c
    float fBleedoutTimer;   // 0x430
    float fBleedoutRate;   // 0x434
    float fBleedoutMaxHealth;   // 0x438
    float fMaxWardPower;   // 0x43c
    float fAnimGraphEventTimeout;   // 0x440
    float fTorchEvalTimer;   // 0x444
    float fAlphaMult;   // 0x448
    float fScriptRefractPower;   // 0x44c
    float fSleepingTimer;   // 0x450
    float fDeferredKillTimer;   // 0x454
    float fKillMoveTimer;   // 0x458
    float fStaggerTimer;   // 0x45c
    float fMountDismountSafetyTimer;   // 0x460
    AITimeStamp RangeWaypointIdleTimer;   // 0x464
    int iPackageIdleNumber;   // 0x468
    int iReservationSlot;   // 0x46c
    SubgraphIdentifier CurrentFurnitureSubgraphID;   // 0x470
    unsigned int iCurrentFurnitureMarkerId;   // 0x478
    unsigned int iOccupiedFurnitureMarkerId;   // 0x47c
    unsigned __int64 uiNextExtraArrow3DUpdate;   // 0x480
    unsigned int uiDeferredKill;   // 0x488
    unsigned int uiFlareFlags;   // 0x48c
    int eUseItem;   // 0x490
    short iAnimActionSuccess;   // 0x494
    unsigned short usUpdate3DModel;   // 0x496
    unsigned char ucWeaponCullCounter;   // 0x498
    unsigned char eArchetypeChangeType;   // 0x499
    bool bAnimWeaponCull;   // 0x49a
    bool bAimingTarget;   // 0x49b
    bool bDoneClothesChange;   // 0x49c
    bool bPickPackIdle;   // 0x49d
    bool bDoneOnce;   // 0x49e
    bool bRefreshFlareFlags;   // 0x49f
    bool bPickPocketed;   // 0x4a0
    bool bSummonedCreature;   // 0x4a1
    bool bForceNextUpdate;   // 0x4a2
    bool bPlayedBeginIdles;   // 0x4a3
    bool bPlayedEndIdles;   // 0x4a4
    bool bQuickPlacement;   // 0x4a5
    bool bBeenAttacked;   // 0x4a6
    bool bAlwaysHit;   // 0x4a7
    bool bDoNoDamage;   // 0x4a8
    bool bSoulTrapped;   // 0x4a9
    bool bLookAt;   // 0x4aa
    bool bEating;   // 0x4ab
    bool bCalcLight;   // 0x4ac
    bool bPreventCombat;   // 0x4ad
    bool bDyingFromBleedout;   // 0x4ae
    bool bFleeing;   // 0x4af
    bool bInstantGetOut;   // 0x4b0
    bool bHostileGuard;   // 0x4b1
    bool bStopIdleFailed;   // 0x4b2
    bool bKillQueued;   // 0x4b3
    bool bRagdollInstant;   // 0x4b4
    bool bScriptDeferredKill;   // 0x4b5
    bool bFurnitureEntryLeftFootFirst;   // 0x4b6
    bool bFurnitureAnimationPlayed;   // 0x4b7
    bool bQueuedInstantInteractionAnimation;   // 0x4b8
    bool bQueuedModifyInitialAnimationPose;   // 0x4b9
    bool bAvoidPlayer;   // 0x4ba
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;   // 0x4bb
};   // 0x4c0
