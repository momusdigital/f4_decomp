// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <Windows.h>
#include "enums/BSContainer.h"

// @f4 0x140f19450  game/ai/ProcessLists.cpp:2470
// Visitor over references: for each actor other than the player that has a process, is not disabled or deleted and
// passes the remaining checks, re-registers the actor with its process when needed; then clears the actor's pending
// flag (bit 28 at +43C).  Always continues.

class AIProcess
{
public:
	int32_t GetFurnitureIndex();
	void InitActorAnimPose(class Actor* a_actor);
};

class TESObjectREFR  // src: RTTI
{
public:
	virtual void Unk000();

	uint64_t SourceFiles_pArray;     // 08
	uint32_t flags;     // 10
	uint32_t iFormID;     // 14
	uint16_t sInGameFormFlags;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
};

class Actor  // src: RTTI
{
public:
	virtual void Unk000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk005();
	virtual void Unk006();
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
	virtual void Unk032();
	virtual void Unk033();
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
	virtual void Unk04C();
	virtual void Unk04D();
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
	virtual void Unk070();
	virtual void Unk071();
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
	virtual void Unk08B();
	virtual void Unk08C();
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
	virtual void Unk0A1();
	virtual void Unk0A2();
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
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual bool Check192(bool a_flag);   // slot 192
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
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon();
	virtual void UseAmmo();
	virtual void CalculateCachedOwnerIsInCombatantFaction();
	virtual void GetCombatGroup();
	virtual void SetCombatGroup();
	virtual void CheckValidTarget();
	virtual void InitiateDialogue();
	virtual void EndDialogue();
	virtual void SetUpTalkingActivatorActor();
	virtual void InitiateFlee();
	virtual void InitiateGetUpPackage();
	virtual void PutCreatedPackage();
	virtual void UpdateAlpha();
	virtual void SetAlpha();
	virtual void GetAlpha();
	virtual bool Check254();              // slot 254

	bool IsEscortingPlayer();
	bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
	bool IsDisabled() const { return ((flags >> 11) & 1) != 0; }
	bool IsRefreshPending() const { return ((actorFlags >> 28) & 1) != 0; }
	bool IsFollowing(Actor* a_other);

	uint64_t SourceFiles_pArray;          // 008
	uint32_t flags;          // 010
	uint32_t iFormID;          // 014
	uint16_t sInGameFormFlags;          // 018
	uint8_t formType;        // 01A
	uint8_t unk1B;           // 01B
	uint32_t unk1C;          // 01C
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t pParentCell;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t data_pObjectReference;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t pLoadedData;  // 0F0
	uint64_t pInventoryList;  // 0F8
	uint64_t spExtraList_pPtr;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t pPostUpdateDispelList;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t pPendingRegistersA_pBuffer;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t pSinksA_pBuffer;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t pPendingUnregistersA_pBuffer;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t pEditorLocForm;  // 2F0
	uint64_t pEditorLocation;  // 2F8
	AIProcess* currentProcess;  // 300
	uint64_t pActorMover;  // 308
	uint64_t pSpeakingAnimArchType;  // 310
	uint64_t spMovementController_pPtr;  // 318
	uint64_t pInitialPackage;  // 320
	uint64_t pCombatController;  // 328
	uint64_t pVendorFaction;  // 330
	uint64_t AVStorage_BaseValuesA_pBuffer;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t AVStorage_ModifiersA_pBuffer;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t pExclusiveBranch;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t pCastPowerItems;  // 408
	uint64_t pSelectedPower;  // 410
	uint64_t pRace;  // 418
	uint64_t pPerks;  // 420
	uint64_t spBiped_pPtr;  // 428
	uint64_t unk430;  // 430
	uint32_t PerkArrayLock_uiLock;         // 438
	uint32_t actorFlags;     // 43C
};

extern Actor* pPlayer_2;  // the player

struct ProcessRefreshVisitor
{
	uint32_t ProcessActorsAnimationPoseFunctor_operator_call(TESObjectREFR** a_ref);  // 1: continue
};

uint32_t ProcessRefreshVisitor::ProcessActorsAnimationPoseFunctor_operator_call(TESObjectREFR** aspRef)
{
	TESObjectREFR* ref = *aspRef;
	if (!ref)
		return BSContainer::Continue;
	Actor* actor = ref->formType == 0x41 ? reinterpret_cast<Actor*>(ref) : 0;
	if (actor && actor != pPlayer_2 && actor->currentProcess && !actor->IsDeleted() &&
	    !actor->IsDisabled() && !actor->Check254() && !actor->Check192(true)) {
		if (!actor->IsEscortingPlayer() && !actor->IsFollowing(pPlayer_2)) {
			AIProcess* process = actor->currentProcess;
			if (!actor->IsRefreshPending() && process->GetFurnitureIndex() == -1)
				process->InitActorAnimPose(actor);
		}
		actor->actorFlags &= ~0x10000000;
	}
	return BSContainer::Continue;
}
