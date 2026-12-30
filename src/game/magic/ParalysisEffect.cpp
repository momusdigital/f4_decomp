// Functions of game/magic/ParalysisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>
#include "shared/Collector.h"
#include "shared/DispatchObject.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/EffectSetting.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "shared/ProcessLists.h"
#include "types/ParalysisEffect.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c78f40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ParalysisEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_3917b636_operator_call

// @f4 0x140c78f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_4b841932_operator_call

// @f4 0x140c78fe0  game/magic/ParalysisEffect.cpp:62
namespace ns_ParalysisEffect_ctor {
extern const char ParalysisEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* ParalysisEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = ParalysisEffect_vftable;
    return self;
}
}   // namespace ns_ParalysisEffect_ctor

// @f4 0x140c79010  game/magic/ParalysisEffect.cpp:116
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* ParalysisEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = ParalysisEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}

// @f4 0x140c790d0  game/magic/ParalysisEffect.cpp:68
namespace ns_ParalysisEffect_Start {

// src: RTTI (.?AVActor@@); slot 192 is a state test, slot 97 takes a value
class Actor {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v076();
    virtual void v077();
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
    virtual void StopCurrentDialogue(uint32_t value);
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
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
    virtual void v161();
    virtual void v162();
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
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool flag);
};


extern ProcessLists* TaskQueueInterface_pInstance;                                                   // the process lists (modding-community name)
Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);                            // the target's actor
void ValueModifierEffect_Start(ParalysisEffect* effect);                                     // the base effect's finish
void TaskQueueInterface_QueueActorKnockParalyze(ProcessLists* lists, Actor* actor, uint32_t flags);  // updates the actor in the lists

// src: RTTI (slot 22 of ParalysisEffect's vtable); the function's name is not known. Unless the target actor's slot
// 192 (true) holds, runs the base finish, updates the actor in the process lists and calls its slot 97 with 0.
void ParalysisEffect_Start(ParalysisEffect* effect)
{
    if (effect->pTarget) {
        Actor* actor = MagicTarget_GetTargetAsActor(effect->pTarget);
        if (actor && !actor->IsDead(true)) {
            ValueModifierEffect_Start(effect);
            TaskQueueInterface_QueueActorKnockParalyze(TaskQueueInterface_pInstance, actor, 0);
            actor->StopCurrentDialogue(0);
        }
    }
}
}   // namespace ns_ParalysisEffect_Start

// @f4 0x140c79140  game/magic/ParalysisEffect.cpp:85
namespace ns_ParalysisEffect_Update {

struct Actor {
    virtual void unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk028();
    virtual void unk030();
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
    virtual void unk190();
    virtual void unk198();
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
    virtual void unk260();
    virtual void unk268();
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
    virtual void unk380();
    virtual void unk388();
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
    virtual void unk458();
    virtual void unk460();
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
    virtual void unk508();
    virtual void unk510();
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
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual bool SetParentCell(void *node);
    virtual bool IsDead(bool flag);
};

void ValueModifierEffect_Update(ParalysisEffect *node);
Actor *MagicTarget_GetTargetAsActor(void *context);
void ActiveEffect_Dispel(ParalysisEffect *node, bool flag);


void ParalysisEffect_Update(ParalysisEffect *node)
{
    ValueModifierEffect_Update(node);
    if (node->pTarget)
    {
        Actor *resolver = MagicTarget_GetTargetAsActor(node->pTarget);
        if (resolver && resolver->IsDead(true))
        {
            ActiveEffect_Dispel(node, true);
            return;
        }
    }
}
}   // namespace ns_ParalysisEffect_Update

// @f4 0x140c79190  game/magic/ParalysisEffect.cpp:95
namespace ns_ParalysisEffect_Finish {
struct bhkCharacterController
{
    char pad000[0x328];
    float paralysisTime[2];     // 0x328
};

struct Target;

Actor* MagicTarget_GetTargetAsActor(Target* target);
bhkCharacterController* Actor_GetCharController(Actor* actor);

// src: RTTI (ParalysisEffect, virtual function slot 23)
class ParalysisEffect
{
public:
    void ParalysisEffect_Finish();

    char pad00[0x58];
    Target* pTarget;   // 0x58
};

// The base ActiveEffect implementation of the same slot.
void ValueModifierEffect_Finish(ParalysisEffect* effect);

// Clears the target's paralysis timers, then runs the base finish.
void ParalysisEffect::ParalysisEffect_Finish()
{
    if (pTarget)
    {
        Actor* actor = MagicTarget_GetTargetAsActor(pTarget);
        if (actor)
        {
            bhkCharacterController* process = Actor_GetCharController(actor);
            if (process)
                process->paralysisTime[0] = process->paralysisTime[1] = 0.0f;
        }
    }
    ValueModifierEffect_Finish(this);
}
}   // namespace ns_ParalysisEffect_Finish

// @f4 0x140c791f0  game/ai/AIProcess.h:1380
namespace ns_ParalysisEffect_lambda_7a4f3a0f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ParalysisEffect_lambda_7a4f3a0f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ParalysisEffect_lambda_7a4f3a0f_operator_call

// @f4 0x140c79220  game/ai/AIProcess.h:1395
namespace ns_ParalysisEffect_lambda_555e120d_operator_call {
struct ScrapArray;
struct ScrapRecord;
struct AppendVisitor
{
    ScrapArray* records;
};

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(ScrapArray* records, const ScrapRecord& record);

uint32_t ParalysisEffect_lambda_555e120d_operator_call(const AppendVisitor* visitor, const ScrapRecord& arEquippedWeapon)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(visitor->records, arEquippedWeapon);
    return BSContainer::Continue;
}
}   // namespace ns_ParalysisEffect_lambda_555e120d_operator_call

// @f4 0x140c79240  game/magic/ParalysisEffect.cpp:38
namespace ns_CheckTarget {
class Actor;
class MagicTarget {public:Actor* GetTargetAsActor();};
class MagicItem;
class ActiveEffectFactory {
public:struct CheckTargetArgs {
 enum FailReason { NONE=0 };
 MagicTarget* pTarget;Actor* pCaster;float fMagnitude;EffectSetting* pEffectSetting;MagicItem* pSpell;bool bDualCast;FailReason eFailReason;
};
};
class ValueModifierEffect {public:static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs&);};
template<class T,class Owner>class NiTFlags {public:T value;bool IsSet(unsigned int bit)const{return (value>>bit)&1;}};
class Actor {
public:
 unsigned char unknown00[296];ActorState state;unsigned char unknown138[408];NiTFlags<unsigned int,Actor> m_uFlags;
 bool IsDeferredKill();bool CanKnockDown(bool);bool ShouldBeRagdolled()const;
};
namespace {
// src: PC_PDB_2019 0x140c79240
bool CheckTarget(ActiveEffectFactory::CheckTargetArgs& arArgs) {
 bool baseValid=ValueModifierEffect::CheckTarget(arArgs);
 if(baseValid) {
 if(arArgs.pTarget) {
  Actor* actor=arArgs.pTarget->GetTargetAsActor();
  if(actor && !actor->IsDeferredKill() && actor->state.nLifeState!=1 && actor->CanKnockDown(false)) {
   if(!actor->ShouldBeRagdolled() || actor->m_uFlags.IsSet(31))return true;
  }
 }
 baseValid=false;
 }
 return baseValid;
}
}
}   // namespace ns_CheckTarget

// @f4 0x140c792e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ParalysisEffect_lambda_8aefb812_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_8aefb812_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_8aefb812_operator_call

// @f4 0x140c79360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ParalysisEffect_lambda_ba50722b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_ba50722b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_ba50722b_operator_call

// @f4 0x140c793e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ParalysisEffect_lambda_12861291_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_12861291_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_12861291_operator_call

// @f4 0x140c79470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_325ba77e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_325ba77e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_325ba77e_operator_call

// @f4 0x140c794c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_325ba77e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_325ba77e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_325ba77e_helper_func_cdecl

// @f4 0x140c79540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_38f5016f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ParalysisEffect_lambda_38f5016f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_38f5016f_operator_call

// @f4 0x140c79560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_38f5016f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ParalysisEffect_lambda_38f5016f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_38f5016f_helper_func_cdecl

// @f4 0x140c79590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_14721343_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_14721343_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_14721343_operator_call

// @f4 0x140c795e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ParalysisEffect_lambda_14721343_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_14721343_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_14721343_helper_func_cdecl

// @f4 0x140c79680  game/ai/AIProcess.h:1441
namespace ns_ParalysisEffect_lambda_f06f2f05_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ParalysisEffect_lambda_f06f2f05_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ParalysisEffect_lambda_f06f2f05_operator_call

// @f4 0x140c796c0  game/ai/AIProcess.h:1453
namespace ns_ParalysisEffect_lambda_f3c635ff_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ParalysisEffect_lambda_f3c635ff_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ParalysisEffect_lambda_f3c635ff_operator_call

// @f4 0x140c79700  game/ai/AIProcess.h:1441
namespace ns_ParalysisEffect_lambda_846d2b4c_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ParalysisEffect_lambda_846d2b4c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ParalysisEffect_lambda_846d2b4c_operator_call

// @f4 0x140c79740
namespace ns_ParalysisEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ParalysisEffect;

void ActiveEffect_dtor(ParalysisEffect* object);  // ParalysisEffect's destructor

// src: RTTI (slot 0 of ParalysisEffect's vtable, .?AVParalysisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ParalysisEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ParalysisEffect_scalar_deleting_dtor

// @f4 0x142a977e0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect);
}

// @f4 0x142a97810  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ParalysisEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a97820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect

// @f4 0x142a97830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect

// @f4 0x142a97840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect

// @f4 0x142a97850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect

// @f4 0x142a97860  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float real_41700000;
extern float DEG_15_ParalysisEffect;

void init_DEG_15_ParalysisEffect()
{
	DEG_15_ParalysisEffect = real_41700000 * DEG_1_ParalysisEffect;
}
}   // namespace ns_init_DEG_15_ParalysisEffect

// @f4 0x142a97880  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ParalysisEffect {
extern float DEG_TO_RAD_ParalysisEffect;
extern float DEG_1_ParalysisEffect;

void init_DEG_1_ParalysisEffect()
{
    DEG_1_ParalysisEffect = DEG_TO_RAD_ParalysisEffect;
}
}   // namespace ns_init_DEG_1_ParalysisEffect

// @f4 0x142a978a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ParalysisEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ParalysisEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ParalysisEffect, 0);
}

// @f4 0x142a978b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ParalysisEffect {
extern float fHk2BSScaleSC_ParalysisEffect;
extern float fBS2HkScaleSC_ParalysisEffect;

float init_bhkConvert_fBS2HkScaleSC_ParalysisEffect()
{
    fBS2HkScaleSC_ParalysisEffect = 1.0f / fHk2BSScaleSC_ParalysisEffect;
    return 1.0f / fHk2BSScaleSC_ParalysisEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ParalysisEffect

// @f4 0x142a978d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect {
extern float DEG_15_ParalysisEffect;
extern float fMaxAngleToConsiderForwardC_ParalysisEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect()
{
    fMaxAngleToConsiderForwardC_ParalysisEffect = DEG_15_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect

// @f4 0x142a978f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect {
extern float DEG_15_ParalysisEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect = DEG_15_ParalysisEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect

// @f4 0x142a97910  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float fSmallAngleS_ParalysisEffect;

void init_Movement_Constants_fSmallAngleS_ParalysisEffect()
{
    fSmallAngleS_ParalysisEffect = DEG_1_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ParalysisEffect

// @f4 0x142a97930  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float fSmallAngleSpeedS_ParalysisEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect()
{
    fSmallAngleSpeedS_ParalysisEffect = DEG_1_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect

// @f4 0x142a97950  game/magic/ParalysisEffect.cpp:54
namespace ns_init_paralyzeRegistrar {
extern unsigned char paralyzeRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ParalysisEffect_Instantiate();
void CheckTarget();

void init_paralyzeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(paralyzeRegistrar, EffectArchetypes::PARALYZE, ParalysisEffect_Instantiate, 0, CheckTarget);
}
}   // namespace ns_init_paralyzeRegistrar

// @f4 0x142a97980  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ParalysisEffect {
extern float fBS2HkScaleSC_ParalysisEffect;
extern float vBS2HkScaleSC_ParalysisEffect;
extern float vBS2HkScaleSC_m128_f32_1_ParalysisEffect;
extern float vBS2HkScaleSC_m128_f32_2_ParalysisEffect;

void init_bhkConvert_vBS2HkScaleSC_ParalysisEffect()
{
	vBS2HkScaleSC_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
	vBS2HkScaleSC_m128_f32_1_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
	vBS2HkScaleSC_m128_f32_2_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ParalysisEffect

// @f4 0x142a979b0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ParalysisEffect;
extern float vHk2BSScaleSC_ParalysisEffect;
extern float vHk2BSScaleSC_m128_f32_1_ParalysisEffect;
extern float vHk2BSScaleSC_m128_f32_2_ParalysisEffect;

void init_bhkConvert_vHk2BSScaleSC_ParalysisEffect()
{
	vHk2BSScaleSC_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
	vHk2BSScaleSC_m128_f32_1_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
	vHk2BSScaleSC_m128_f32_2_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
}

// @f4 0x142bd5b10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd5b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect

// @f4 0x142bd5b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect

// @f4 0x142bd5b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect

// @f4 0x142bd5ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect
