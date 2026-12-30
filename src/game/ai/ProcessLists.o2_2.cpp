// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiAVObject.h"

// @f4 0x140f0d1d0  game/ai/ProcessLists.cpp:1317
namespace ns_ProcessLists_UpdateActorAnimScenegraph {
// src: PC_PDB_2019 0x140f0d1d0



extern float appTimer_fDelta;
class AIProcess
{
public:
	void CheckForExpiredDetectionEvent();
	void CalculateLightValue(class Actor* apActor, bool abFlag);
	void ResolveEquipmentQueue(class Actor* apActor);
};

class hknpBSWorld
{
public:
	static void DeferPhysicsCommands(bool abDefer);
};

class Actor
{
public:
	virtual void vf000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void vf005();
	virtual void vf006();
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
	virtual void vf050();
	virtual void vf051();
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
	virtual void vf076();
	virtual void vf077();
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
	virtual void vf112();
	virtual void vf113();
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
	virtual void vf139();
	virtual NiAVObject* Get3D();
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
	virtual void vf161();
	virtual void vf162();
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
	virtual void vf179();
	virtual void vf180();
	virtual void vf181();
	virtual void vf182();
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
	virtual void UpdateNonRenderSafe(float afDelta);
	bool UpdateQueuedScenegraph();
	bool IsDeleted() const { return (formFlags >> 21) & 1; }
	unsigned int unk08;
	unsigned int unk0c;
	unsigned int formFlags;  // 10
	unsigned int iFormID;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1a0;
	unsigned long long unk1a8;
	unsigned long long unk1b0;
	unsigned long long unk1b8;
	unsigned long long unk1c0;
	unsigned long long unk1c8;
	unsigned long long unk1d0;
	unsigned long long unk1d8;
	unsigned long long unk1e0;
	unsigned long long unk1e8;
	unsigned long long unk1f0;
	unsigned long long unk1f8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2a0;
	unsigned long long unk2a8;
	unsigned long long unk2b0;
	unsigned long long unk2b8;
	unsigned long long unk2c0;
	unsigned long long unk2c8;
	unsigned long long unk2d0;
	unsigned long long unk2d8;
	unsigned long long unk2e0;
	unsigned long long unk2e8;
	unsigned long long unk2f0;
	unsigned long long unk2f8;
	AIProcess* currentProcess;  // 300
};

template<class T> class NiPointer
{
public:
	T* m_pObject;
};

bool TestVisibility(NiAVObject* apObject);

class ProcessLists
{
public:
	static void UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor);
};

void ProcessLists::UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor)
{
	if (aspActor.m_pObject && !aspActor.m_pObject->IsDeleted()) {
		NiAVObject* sp3D = aspActor.m_pObject->Get3D();
		if (sp3D)
			sp3D->IncRefCount();
		bool bVisible = TestVisibility(sp3D);
		AIProcess* pProcess = aspActor.m_pObject->currentProcess;
		if (pProcess) {
			pProcess->CheckForExpiredDetectionEvent();
			aspActor.m_pObject->UpdateNonRenderSafe(appTimer_fDelta);
			if (pProcess != aspActor.m_pObject->currentProcess)
				pProcess = aspActor.m_pObject->currentProcess;
			else if (bVisible)
				pProcess->CalculateLightValue(aspActor.m_pObject, false);
			pProcess->ResolveEquipmentQueue(aspActor.m_pObject);
			hknpBSWorld::DeferPhysicsCommands(true);
			aspActor.m_pObject->UpdateQueuedScenegraph();
			hknpBSWorld::DeferPhysicsCommands(false);
		}
		if (sp3D)
			sp3D->DecRefCount();
	}
}
}   // namespace ns_ProcessLists_UpdateActorAnimScenegraph
