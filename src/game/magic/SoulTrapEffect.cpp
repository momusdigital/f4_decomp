// Functions of game/magic/SoulTrapEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ActorHandle.h"
#include "MagicTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c839d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SoulTrapEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_3917b636_operator_call

// @f4 0x140c83a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SoulTrapEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SoulTrapEffect_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_4b841932_operator_call

// @f4 0x140c83a70  game/magic/SoulTrapEffect.cpp:81
namespace ns_SoulTrapEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* SoulTrapEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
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
void* CreateEffect(void* apCaster, void* apSpell, void* apEffect) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, apCaster, apSpell, apEffect);
        obj->vtbl = SoulTrapEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_SoulTrapEffect_Instantiate

// @f4 0x140c83b30  game/magic/SoulTrapEffect.cpp:63
namespace ns_SoulTrapEffect_CheckTarget {
// src: PC_PDB_2019 0x140c83b30 (SoulTrapEffect::CheckTarget); stand-in types are private.

struct Actor;
extern Actor* TESObjectREFR_pPlayerRefr;        // the player



struct HandleRefObject {
    struct VTable { void* unk00; void (*DeleteThis)(HandleRefObject* self); };
    VTable* vtable;
    long refCount;
};

struct Actor {
    bool IsPlayerRef() const { return this == TESObjectREFR_pPlayerRefr; }
    ActorHandle Actor_GetActorHandle();   // Actor::GetActorHandle
    void** vtable;
    uint64_t unk08, unk10, unk18;
    HandleRefObject handleRef;  // +0x20
    uint64_t unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint32_t flags;                       // +0x130
};

struct CheckTargetArgs {
    MagicTarget* target;
    Actor* caster;
};

struct NiPointer {
    Actor* m_pObject;
    NiPointer() : m_pObject(0) {}
    operator Actor*() const { return m_pObject; }
};

typedef bool (*IsDead)(Actor* self, bool arg);

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle
extern Actor* TESObjectREFR_pPlayerRefr;        // the player

Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);                 // MagicTarget::GetTargetAsActor
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer& out); // GetSmartPointer
bool Actor_GetEssential(Actor* actor, bool arg);                           // Actor::GetEssential
int Actor_GetSoulLevel(Actor* actor);                                      // Actor::GetSoulLevel

bool SoulTrapEffect_CheckTarget(CheckTargetArgs* arArgs)
{
    Actor* target = arArgs->target ? MagicTarget_GetTargetAsActor(arArgs->target) : 0;
    ActorHandle casterHandle = arArgs->caster ? ActorHandle(arArgs->caster->Actor_GetActorHandle()) : BSUntypedPointerHandle_21_5_hNull;

    NiPointer spcaster;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(casterHandle, spcaster);
    NiPointer caster = spcaster;

    bool result = target != 0
        && caster != 0
        && target != TESObjectREFR_pPlayerRefr
        && !((IsDead)target->vtable[0xc0])(target, false)
        && (target->flags & 0x1e0000) != 0x20000
        && !Actor_GetEssential(target, !caster.m_pObject->IsPlayerRef())
        && Actor_GetSoulLevel(target) != 0;

    if (caster != 0) {
        HandleRefObject* ref = &caster.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->vtable->DeleteThis(ref);
    }

    return result;
}
}   // namespace ns_SoulTrapEffect_CheckTarget

// @f4 0x140c83c40  game/magic/SoulTrapEffect.cpp:37
namespace ns_SoulTrapEffect_Update {
struct SoulTrapEffect;
struct Actor;
struct Object3;
struct Object4;
struct NiRefObject;

class MagicTarget;
struct SoulTrapEffect
{
    uint8_t pad0[0x38];
    int hCaster;
    uint8_t pad3c[0x1c];
    MagicTarget* pTarget;
};

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf140();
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
    virtual unsigned char IsDead(int);
};

struct Object3
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf140();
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
    virtual unsigned char IsDead(int);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* ActiveEffect_Dispel(void*, int);
Actor* MagicTarget_GetTargetAsActor(void*);

void SoulTrapEffect_Update(SoulTrapEffect* apArg1, float delta)
{
    void* spcaster;
    int tmp2;
    Object4* value10;
    Actor* result;
    int value3;
    void* result2;
    void* value8;
    Object3* value5;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    NiRefObject* sub;
    long result6;
    void* result7;
    Actor* value2;
    if (apArg1->pTarget != 0)
    {
        result = MagicTarget_GetTargetAsActor(apArg1->pTarget);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->hCaster;
    value3 = apArg1->hCaster;
    spcaster = 0;
    result2 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &spcaster);
    value8 = spcaster;
    if (value2 != 0)
    {
        value5 = (Object3*)spcaster;
        result3 = value2->IsDead(0);
        if (result3 == 0 && value5 != 0)
        {
            result4 = value5->IsDead(0);
            if (result4 == 0)
            {
                value10 = (Object4*)value5;
                goto L_83;
            }
        }
        value8 = value5;
    }
    result5 = ActiveEffect_Dispel(apArg1, 0);
    value10 = (Object4*)value8;
L_83: ;
    if (value10 != 0)
    {
        sub = (NiRefObject*)&value10->m20;
        result6 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            result7 = sub->DeleteThis();
        }
    }
}
}   // namespace ns_SoulTrapEffect_Update

// @f4 0x140c83d00  game/magic/SoulTrapEffect.cpp:50
namespace ns_SoulTrapEffect_Finish {
struct SoulTrapEffect;
struct Object2;
struct NiRefObject;

class MagicTarget;
struct SoulTrapEffect
{
    uint8_t pad0[0x38];
    int hCaster; // +0x38
    uint8_t pad3c[0x1c];
    MagicTarget* pTarget; // +0x58
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TrapSoul(void*, void*);

void SoulTrapEffect_Finish(SoulTrapEffect* apArg1)
{
    void* spcaster;
    int tmp2;
    void* value2;
    if (apArg1->pTarget != 0)
    {
        void* result = MagicTarget_GetTargetAsActor(apArg1->pTarget);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->hCaster;
    spcaster = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp2, &spcaster);
    void* value11 = spcaster;
    if (spcaster != 0)
    {
        Object2* value7 = (Object2*)spcaster;
        if (value2 != 0)
        {
            void* value5 = spcaster;
            Actor_TrapSoul(spcaster, value2);
            value7 = (Object2*)value5;
        }
        NiRefObject* sub = (NiRefObject*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value11 = value7;
    }
}
}   // namespace ns_SoulTrapEffect_Finish

// @f4 0x140c83da0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SoulTrapEffect_lambda_801d60e2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_801d60e2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_801d60e2_operator_call

// @f4 0x140c83e20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SoulTrapEffect_lambda_e96c2e6e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SoulTrapEffect_lambda_e96c2e6e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SoulTrapEffect_lambda_e96c2e6e_operator_call

// @f4 0x140c83eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SoulTrapEffect_lambda_22611a03_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SoulTrapEffect_lambda_22611a03_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SoulTrapEffect_lambda_22611a03_operator_call

// @f4 0x140c83f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SoulTrapEffect_lambda_22611a03_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SoulTrapEffect_lambda_22611a03_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SoulTrapEffect_lambda_22611a03_helper_func_cdecl

// @f4 0x140c83f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SoulTrapEffect_lambda_6d1ff493_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SoulTrapEffect_lambda_6d1ff493_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_6d1ff493_operator_call

// @f4 0x140c83fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SoulTrapEffect_lambda_6d1ff493_helper_func_cdecl

// @f4 0x140c83fd0  game/magic/SoulTrapEffect.h:37
// Base constructor of the object.
void ActiveEffect_ctor(ConstructedObject* object);

extern const char SoulTrapEffect_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* SoulTrapEffect_ctor(ConstructedObject* object)
{
    ActiveEffect_ctor(object);
    object->vtable = &SoulTrapEffect_vftable;
    return object;
}

// @f4 0x140c84010
namespace ns_SoulTrapEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SoulTrapEffect;

void ActiveEffect_dtor(SoulTrapEffect* object);  // SoulTrapEffect's destructor

// src: RTTI (slot 0 of SoulTrapEffect's vtable, .?AVSoulTrapEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SoulTrapEffect* object, unsigned int flags)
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
}   // namespace ns_SoulTrapEffect_scalar_deleting_dtor

// @f4 0x142a98700  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SoulTrapEffect

// @f4 0x142a98730  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SoulTrapEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a98740  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect);
}

// @f4 0x142a98750  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect

// @f4 0x142a98760  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect

// @f4 0x142a98770  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SoulTrapEffect {
extern float DEG_1_SoulTrapEffect;
extern float real_41700000;
extern float DEG_15_SoulTrapEffect;

void init_DEG_15_SoulTrapEffect()
{
	DEG_15_SoulTrapEffect = real_41700000 * DEG_1_SoulTrapEffect;
}
}   // namespace ns_init_DEG_15_SoulTrapEffect

// @f4 0x142a98790  bscore/bscoremath.h:44
extern float DEG_TO_RAD_SoulTrapEffect;
extern float DEG_1_SoulTrapEffect;

void init_DEG_1_SoulTrapEffect()
{
    DEG_1_SoulTrapEffect = DEG_TO_RAD_SoulTrapEffect;
}

// @f4 0x142a987b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SoulTrapEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SoulTrapEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SoulTrapEffect, 0);
}

// @f4 0x142a987c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect {
extern float fHk2BSScaleSC_SoulTrapEffect;
extern float fBS2HkScaleSC_SoulTrapEffect;

float init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect()
{
    fBS2HkScaleSC_SoulTrapEffect = 1.0f / fHk2BSScaleSC_SoulTrapEffect;
    return 1.0f / fHk2BSScaleSC_SoulTrapEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SoulTrapEffect

// @f4 0x142a987e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect {
extern float DEG_15_SoulTrapEffect;
extern float fMaxAngleToConsiderForwardC_SoulTrapEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect()
{
    fMaxAngleToConsiderForwardC_SoulTrapEffect = DEG_15_SoulTrapEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SoulTrapEffect

// @f4 0x142a98800  bspathfinding/MovementDefines.h:205
extern float DEG_1_SoulTrapEffect;
extern float fSmallAngleS_SoulTrapEffect;

void init_Movement_Constants_fSmallAngleS_SoulTrapEffect()
{
    fSmallAngleS_SoulTrapEffect = DEG_1_SoulTrapEffect;
}

// @f4 0x142a98820  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect {
extern float DEG_1_SoulTrapEffect;
extern float fSmallAngleSpeedS_SoulTrapEffect;

void init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect()
{
    fSmallAngleSpeedS_SoulTrapEffect = DEG_1_SoulTrapEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SoulTrapEffect

// @f4 0x142a98840  game/magic/SoulTrapEffect.cpp:30
namespace ns_init_soultrapRegistrar {
extern unsigned char soultrapRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void SoulTrapEffect_Instantiate();
void SoulTrapEffect_CheckTarget();

void init_soultrapRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(soultrapRegistrar, EffectArchetypes::SOUL_TRAP, SoulTrapEffect_Instantiate, 0, SoulTrapEffect_CheckTarget);
}
}   // namespace ns_init_soultrapRegistrar

// @f4 0x142a98870  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect {
extern float fBS2HkScaleSC_SoulTrapEffect;
extern float vBS2HkScaleSC_SoulTrapEffect;
extern float vBS2HkScaleSC_m128_f32_1_SoulTrapEffect;
extern float vBS2HkScaleSC_m128_f32_2_SoulTrapEffect;

void init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect()
{
	vBS2HkScaleSC_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
	vBS2HkScaleSC_m128_f32_1_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
	vBS2HkScaleSC_m128_f32_2_SoulTrapEffect = fBS2HkScaleSC_SoulTrapEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SoulTrapEffect

// @f4 0x142a988a0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_SoulTrapEffect;
extern float vHk2BSScaleSC_SoulTrapEffect;
extern float vHk2BSScaleSC_m128_f32_1_SoulTrapEffect;
extern float vHk2BSScaleSC_m128_f32_2_SoulTrapEffect;

void init_bhkConvert_vHk2BSScaleSC_SoulTrapEffect()
{
	vHk2BSScaleSC_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
	vHk2BSScaleSC_m128_f32_1_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
	vHk2BSScaleSC_m128_f32_2_SoulTrapEffect = fHk2BSScaleSC_SoulTrapEffect;
}

// @f4 0x142bd6080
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

// @f4 0x142bd60e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SoulTrapEffect

// @f4 0x142bd60f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SoulTrapEffect

// @f4 0x142bd6100
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SoulTrapEffect()
{
}
