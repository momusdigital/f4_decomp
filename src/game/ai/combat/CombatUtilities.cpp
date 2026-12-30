// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include <malloc.h>
#include "Setting.h"
#include "NiPoint4.h"
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include "NiPoint3A.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "shared/ArrayCount.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Point3.h"
#include "shared/PointerList.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "shared/Position.h"
#include "shared/ReferenceHandle.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"
#include "MagicTarget.h"
#include "NiAVObject.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/NavMeshInfo.h"
#include "shared/Form.h"
#include "fields/Actor.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmesh.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "types/ScrapHeap.h"
#include "types/FORM.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSLocation.h"
#include "NiTransform.h"
#include "types/NiNode.h"
#include "types/DialogueResponse.h"
#include "types/ActorCause.h"
#include "types/ExtraDataList.h"
#include "types/MagicCaster.h"
#include "types/TESModel.h"
#include "types/BipedAnim.h"
#include "shared/TESObjectWEAP.h"
#include "types/TESContainer.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSWorldLocation.h"
#include "types/BGSAttackData.h"
#include "types/CombatState.h"
#include "types/CombatController.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSEquipType.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "BSPathingLocation.h"
#include "types/EquippedItemData.h"
#include "types/EquippedItem.h"
#include "types/StaticAvoidNode.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x1410ae0e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatUtilities_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatUtilities_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatUtilities_lambda_3917b636_operator_call

// @f4 0x1410ae130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatUtilities_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatUtilities_lambda_4b841932_operator_call

// @f4 0x1410ae180  game/ai/combat/CombatUtilities.cpp:130
namespace ns_CombatUtilities_Init {
extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern float fHk2BSScaleSC_CombatUtilities;
extern float CombatUtilities_fWorldGravity;

struct hkVector4f {
    uint32_t unk00;
    float value;
    float scale;
};

hkVector4f* bhkWorld_GetGravity(void* owner);

void CombatUtilities_Init()
{
    void* owner = *(void**)BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    hkVector4f* source = bhkWorld_GetGravity(owner);
    CombatUtilities_fWorldGravity = -(fHk2BSScaleSC_CombatUtilities * source->scale);
}
}   // namespace ns_CombatUtilities_Init

// @f4 0x1410ae830  game/ai/combat/CombatUtilities.cpp:247
namespace ns_CombatUtilities_GetForwardExtent {
struct Pair
{
    float a;
    float b;
};

class TESObjectREFR;
float Actor_GetForwardLength(TESObjectREFR* self);

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual Pair* GetPair(void* out);

    float CombatUtilities_GetForwardExtent();
    float TESObjectREFR_GetScale();

    char pad08[0x1a - 8];
    uint8_t cFormType;       // 0x1a
};

float TESObjectREFR::CombatUtilities_GetForwardExtent()
{
    TESObjectREFR* cast = cFormType == 0x41 ? this : 0;
    if (cast)
        return Actor_GetForwardLength(cast);
    char buffer[16];
    Pair* pair = GetPair(buffer);
    return TESObjectREFR_GetScale() * pair->b;
}
}   // namespace ns_CombatUtilities_GetForwardExtent

// @f4 0x1410ae890  game/ai/combat/CombatUtilities.cpp:256
namespace ns_CombatUtilities_GetForwardCollisionExtent {
struct Vec { float x, y, z, w; };
struct Vec2 { float pad; float value; };

struct Data
{
    char pad[0x1c];
    float a;
    char pad2[8];
    float b;
};

struct Inner
{
    char pad[0x220];
    char pad2[0x220];
};

struct Mover
{
    char pad[0x440];
    uint8_t flag;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void SetEquipStateLocked() {}
    virtual void SendContainerChangedEvent() {}
    virtual void UnequipArmorFromSlot() {}
    virtual void RemoveAllObjectsWorn() {}
    virtual void PostRemoveWornObject() {}
    virtual void Set3DUpdateFlag() {}
    virtual void ClearAll3DUpdateFlags() {}
    virtual void AdjustItemWeight() {}
    virtual void AddObjecttoContainer() {}
    virtual void GetLookingAtLocation() {}
    virtual void GetMagicCaster() {}
    virtual void GetMagicTarget() {}
    virtual void IsChild() {}
    virtual void GetTemplateActorBase() {}
    virtual void SetTemplateActorBase() {}
    virtual void GetFaceNodeSkinned() {}
    virtual void GetFaceNode() {}
    virtual void ClampToGround() {}
    virtual void DetachHavok() {}
    virtual void InitHavok() {}
    virtual void Load3D() {}
    virtual void Release3DRelatedData() {}
    virtual void Set3D() {}
    virtual void ShouldBackgroundClone() {}
    virtual void IsReadyForAttach() {}
    virtual void v138() {}
    virtual void v139() {}
    virtual void GetFullyLoaded3D() {}
    virtual void Is3rdPersonVisible() {}
    virtual void PopulateGraphProjectsToLoad() {}
    virtual void GetTESModel() {}
    virtual void GetVisualsRace() {}
    virtual void GetPhysicsTransform() {}
    virtual void GetBoundMin() {}
    virtual Vec2* GetVec(Vec* out);

    char pad[0x18 - 8];
    char pad3[2];
    uint8_t cFormType;

    float CombatUtilities_GetForwardCollisionExtent();
};

char* Actor_GetCharController(void* actor);
float Actor_GetForwardLength(void* actor);
float TESObjectREFR_GetScale(void* form);

float TESObjectREFR::CombatUtilities_GetForwardCollisionExtent()
{
    TESObjectREFR* actor = cFormType == 0x41 ? this : 0;
    if (actor) {
        char* mover = Actor_GetCharController(actor);
        if (mover) {
            Data* d;
            if (*(uint8_t*)(mover + 0x440))
                d = (Data*)(mover + 0x220);
            else
                d = (Data*)(mover + 0x1f0);
            return d->b + d->a;
        }
        return Actor_GetForwardLength(actor);
    }
    Vec tmp;
    Vec2* r = GetVec(&tmp);
    return TESObjectREFR_GetScale(this) * r->value;
}
}   // namespace ns_CombatUtilities_GetForwardCollisionExtent

// @f4 0x1410ae940  game/ai/combat/CombatUtilities.cpp:278
namespace ns_CombatUtilities_GetAttackerTargetExtents_TESObjectREFR {
class Actor;

float Actor_GetForwardLength(const Actor* apActor);

class TESObjectREFR {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot050();
    virtual void Slot051();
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
    virtual void Slot076();
    virtual void Slot077();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual NiPoint3 GetBoundHalfExtents() const;

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B;

    float GetScale() const;
};

class Actor : public TESObjectREFR {
};

class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

static inline float GetRefExtent(const TESObjectREFR* apRef) {
    if (apRef) {
        const Actor* pActor = (apRef->cFormType == 0x41) ? static_cast<const Actor*>(apRef) : 0;
        if (pActor) {
            return Actor_GetForwardLength(pActor);
        }
        return apRef->GetBoundHalfExtents().y * apRef->GetScale();
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x1410ae940
float CombatUtilities::GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) {
    float fAttacker = GetRefExtent(apAttacker);
    float fTarget = GetRefExtent(apTarget);
    return fTarget + fAttacker;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetExtents_TESObjectREFR

// @f4 0x1410aea20  game/ai/combat/CombatUtilities.cpp:289
namespace ns_CombatUtilities_GetAttackerTargetExtents_Actor {
// src: reasoned
struct Actor
{
    float CombatUtilities_GetAttackerTargetExtents_Actor(Actor* other);
    float Actor_GetForwardLength();
};

// The object's value plus the other's (0 when there is no other).
float Actor::CombatUtilities_GetAttackerTargetExtents_Actor(Actor* apTarget)
{
    float extra = apTarget ? apTarget->Actor_GetForwardLength() : 0.0f;
    return Actor_GetForwardLength() + extra;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetExtents_Actor

// @f4 0x1410aea60  game/ai/combat/CombatUtilities.cpp:298
namespace ns_CombatUtilities_GetAttackerTargetCollisionExtents {
class TESObjectREFR;
extern "C" float CombatUtilities_GetForwardCollisionExtent(void* self);

extern "C" float CombatUtilities_GetAttackerTargetCollisionExtents(TESObjectREFR* apAttacker, TESObjectREFR* apTarget)
{
    float xmm7;
    if (apAttacker != nullptr) {
        xmm7 = CombatUtilities_GetForwardCollisionExtent(apAttacker);
    } else {
        xmm7 = 0.0f;
    }
    float xmm6 = 0.0f;
    if (apTarget != nullptr) {
        xmm6 = CombatUtilities_GetForwardCollisionExtent(apTarget);
    }
    return xmm6 + xmm7;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetCollisionExtents

// @f4 0x1410aed20  game/ai/combat/CombatUtilities.cpp:1129
namespace ns_CombatUtilities_GetTargetAttackOffset {

class TESObjectREFR {
public:
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

enum ACTOR_LOS_LOCATION { kDefault = 0 };

class CombatUtilities {
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* target, ACTOR_LOS_LOCATION loc);
};

extern "C" NiPoint3* CombatUtilities_GetTargetAttackOffset(NiPoint3* out, TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLOSLocation) {
    *out = CombatUtilities::GetTargetAttackLocation(apTarget, aeLOSLocation) - apTarget->pos;
    return out;
}
}   // namespace ns_CombatUtilities_GetTargetAttackOffset

// @f4 0x1410aed90  game/ai/combat/CombatUtilities.cpp:1138
namespace ns_CombatUtilities_GetTargetAttackLocation {

// Four-lane point kept in an SSE register.
struct NiPoint3A {
    union {
        __m128 v;
        struct {
            float x, y, z;
        };
    };

    NiPoint3A() {}

    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    NiPoint3A operator+(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.v = _mm_add_ps(v, other.v);
        return result;
    }
};

struct TESObjectREFR;

// Virtual table of the form: bounds corners at slots 147/148, own position lookup at slot 275.
struct PositionedFormVtbl {
    void* slots0[147];
    const NiPoint3* (*GetBoundLow)(TESObjectREFR* self, NiPoint3* out);   // 498
    const NiPoint3* (*GetBoundHigh)(TESObjectREFR* self, NiPoint3* out);   // 4a0
    void* slots149[126];
    const NiPoint3* (*GetLookupPosition)(TESObjectREFR* self, NiPoint3* out, int mode);   // 898
};

// Reference whose form type 0x41 carries its own position lookup.
struct TESObjectREFR {
    PositionedFormVtbl* vtbl;
    char pad08[0x12];
    unsigned char cFormType;
    char pad1B[0xb5];
    NiPoint3A data_Location;
};

// Returns the centre of a form: type 0x41 asks the form itself (mode 3 when none is given),
// others take the middle of their bounds plus their position.
// src: reasoned name (FUN_ placeholder until the owning class is known)
NiPoint3 CombatUtilities_GetTargetAttackLocation(TESObjectREFR* apTarget, int aeLOSLocation)
{
    TESObjectREFR* typed = apTarget->cFormType == 0x41 ? apTarget : 0;
    if (typed) {
        NiPoint3 scratch;
        const NiPoint3& found = *typed->vtbl->GetLookupPosition(typed, &scratch, aeLOSLocation ? aeLOSLocation : 3);
        return NiPoint3(found.x, found.y, found.z);
    }
    NiPoint3A centre;
    {
        NiPoint3 lowScratch;
        NiPoint3 highScratch;
        centre = (*apTarget->vtbl->GetBoundHigh(apTarget, &highScratch) + *apTarget->vtbl->GetBoundLow(apTarget, &lowScratch)) * 0.5f;
    }
    NiPoint3A sum = apTarget->data_Location + centre;
    return NiPoint3(sum.x, sum.y, sum.z);
}
}   // namespace ns_CombatUtilities_GetTargetAttackLocation

// @f4 0x1410aeed0  game/ai/combat/CombatUtilities.cpp:1177
namespace ns_CombatUtilities_GetAngleToProjectedTarget {
// src: Coordinates of the zero vector returned when there is no target.
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

enum ACTOR_LOS_LOCATION : int; // src: PC_PDB_2019 0x1410aeed0

// src: PC_PDB_2019 0x14040c4f0
// The preceding virtual declarations preserve the position of GetLinearVelocity.
class TESObjectREFR {
public:
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
    virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141();
    virtual void UnmappedVirtual142();
    virtual void UnmappedVirtual143();
    virtual void UnmappedVirtual144();
    virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146();
    virtual void UnmappedVirtual147();
    virtual void UnmappedVirtual148();
    virtual void UnmappedVirtual149();
    virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151();
    virtual void UnmappedVirtual152();
    virtual void UnmappedVirtual153();
    virtual void UnmappedVirtual154();
    virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156();
    virtual void UnmappedVirtual157();
    virtual void UnmappedVirtual158();
    virtual void UnmappedVirtual159();
    virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161();
    virtual void UnmappedVirtual162();
    virtual void UnmappedVirtual163();
    virtual void UnmappedVirtual164();
    virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166();
    virtual void UnmappedVirtual167();
    virtual void UnmappedVirtual168();
    virtual void UnmappedVirtual169();
    virtual void UnmappedVirtual170();
    virtual void UnmappedVirtual171();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
};

// The vector return storage and argument copies are passed indirectly.
void CombatUtilities_GetTargetAttackLocation(NiPoint3& result, TESObjectREFR* target, ACTOR_LOS_LOCATION location);
void CombatUtilities_GetProjectedPointForTarget(NiPoint3& result, NiPoint3& startCopy, NiPoint3& targetCopy, NiPoint3& velocityCopy,
    float speed, float gravity, bool useHighArc);
void CombatUtilities_GetAngleToProjectedPoint(NiPoint3& result, NiPoint3& startCopy, NiPoint3& projectedCopy);

// src: PC_PDB_2019 0x1410aeed0
// Q14: Reuse the attack-location and projection storage after copying their coordinates.
NiPoint3* CombatUtilities_GetAngleToProjectedTarget(NiPoint3* result, const NiPoint3& aStartLocation, TESObjectREFR* apTarget,
    float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLOSLocation)
{
    if (!apTarget) {
        result->x = NiPoint3_ZERO;
        result->y = NiPoint3_ZERO_y;
        result->z = NiPoint3_ZERO_z;
        return result;
    }

    // The caller-owned argument copies are aligned for indirect passing.
    struct ProjectionScratch {
        __declspec(align(16)) NiPoint3 velocity;
        __declspec(align(16)) NiPoint3 startCopy;
        __declspec(align(16)) NiPoint3 velocityCopy;
        __declspec(align(16)) NiPoint3 targetCopy;
        __declspec(align(16)) NiPoint3 projected;
    } scratch;

    apTarget->GetLinearVelocity(scratch.velocity);
    CombatUtilities_GetTargetAttackLocation(scratch.startCopy, apTarget, aeLOSLocation);
    scratch.velocityCopy.x = scratch.velocity.x;
    scratch.velocityCopy.y = scratch.velocity.y;
    scratch.velocityCopy.z = scratch.velocity.z;

    scratch.targetCopy.x = scratch.startCopy.x;
    scratch.targetCopy.y = scratch.startCopy.y;
    scratch.targetCopy.z = scratch.startCopy.z;

    scratch.startCopy.x = aStartLocation.x;
    scratch.startCopy.y = aStartLocation.y;
    scratch.startCopy.z = aStartLocation.z;

    const float startZ = aStartLocation.z;
    const float startY = aStartLocation.y;
    const float startX = aStartLocation.x;
    CombatUtilities_GetProjectedPointForTarget(scratch.projected, scratch.startCopy, scratch.targetCopy, scratch.velocityCopy, afSpeed, afGravity, false);

    scratch.targetCopy.x = scratch.projected.x;
    scratch.targetCopy.y = scratch.projected.y;
    scratch.targetCopy.z = scratch.projected.z;
    scratch.projected.x = startX;
    scratch.projected.y = startY;
    scratch.projected.z = startZ;
    CombatUtilities_GetAngleToProjectedPoint(*result, scratch.projected, scratch.targetCopy);
    return result;
}
}   // namespace ns_CombatUtilities_GetAngleToProjectedTarget

// @f4 0x1410af210  game/ai/combat/CombatUtilities.cpp:1234
namespace ns_CombatUtilities_GetProjectedPointForTarget_TESObjectREFR {
struct Object;
struct TESObjectREFR;

struct Object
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
    virtual void GetLinearVelocity(void*);
};

struct TESObjectREFR
{
    float m0;
    float m4;
    float m8;
};

struct StackObj60
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
};

extern "C" void CombatUtilities_GetTargetAttackLocation(void*, void*, int, float);
extern "C" void CombatUtilities_GetProjectedPointForTarget(void*, void*, void*, void*, float, float, unsigned char);

void* CombatUtilities_GetProjectedPointForTarget_TESObjectREFR(void* aStartLocation, TESObjectREFR* apTarget, Object* afProjectileSpeed, float afProjectileGravity, float aeLOSLocation, int abHighArc, unsigned char apArg7)
{
    StackObj50 targetLoc;
    StackObj40 targetVelocity;
    StackObj60 tmp3;
    CombatUtilities_GetTargetAttackLocation(&targetLoc, afProjectileSpeed, abHighArc, afProjectileGravity);
    afProjectileSpeed->GetLinearVelocity(&targetVelocity);
    (&tmp3.m0)[0] = targetVelocity.m0;
    (&tmp3.m4)[0] = targetVelocity.m4;
    (&tmp3.m8)[0] = targetVelocity.m8;
    (&targetVelocity.m0)[0] = targetLoc.m0;
    (&targetVelocity.m4)[0] = targetLoc.m4;
    (&targetVelocity.m8)[0] = targetLoc.m8;
    (&targetLoc.m0)[0] = apTarget->m0;
    (&targetLoc.m4)[0] = apTarget->m4;
    (&targetLoc.m8)[0] = apTarget->m8;
    CombatUtilities_GetProjectedPointForTarget(aStartLocation, &targetLoc, &targetVelocity, &tmp3, afProjectileGravity, aeLOSLocation, apArg7);
    return aStartLocation;
}
}   // namespace ns_CombatUtilities_GetProjectedPointForTarget_TESObjectREFR

// @f4 0x1410afb60  game/ai/combat/CombatUtilities.cpp:973
namespace ns_CombatUtilities_ComputeProjectileTime_float {
extern "C" float cosf_2(float x);

extern "C" float CombatUtilities_ComputeProjectileTime_float(float afDeltaXY, float afAngle, float afSpeed)
{
    float denom = cosf_2(afAngle) * afSpeed;
    return afDeltaXY / denom;
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_float

// @f4 0x1410afba0  game/ai/combat/CombatUtilities.cpp:983
namespace ns_CombatUtilities_ComputeProjectileTime_Projectile {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

struct MovementController;

struct Projectile {
    void CombatUtilities_ComputeProjectileTime_Projectile(const NiPoint3& target, bool immediate);

    uint8_t unk00[0xd0];
    NiPoint3 data_Location;
};

MovementController* Projectile_GetProjectileBase(Projectile* actor);
float Projectile_GetSpeed(Projectile* actor);
void CombatUtilities_ComputeProjectileTime_BGSProjectile(MovementController* controller, const NiPoint3& from, const NiPoint3& to, bool immediate, float speed);

// Moves the actor from its position toward target at its current speed.
void Projectile::CombatUtilities_ComputeProjectileTime_Projectile(const NiPoint3& aTargetedPoint, bool abHighArc) {
    MovementController* controller = Projectile_GetProjectileBase(this);
    NiPoint3 to = aTargetedPoint;
    NiPoint3 from = data_Location;
    CombatUtilities_ComputeProjectileTime_BGSProjectile(controller, from, to, abHighArc, Projectile_GetSpeed(this));
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_Projectile

// @f4 0x1410afe60  game/ai/combat/CombatUtilities.cpp:1044
namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile {

class Projectile {
public:
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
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
	virtual void Unk32();
	virtual void Unk33();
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
	virtual void Unk4C();
	virtual void Unk4D();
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
	virtual void Unk70();
	virtual void Unk71();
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
	virtual void Unk8B();
	virtual void Unk8C();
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
	virtual void UnkA1();
	virtual void UnkA2();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual NiPoint3 GetVelocity() const;
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void UnkB3();
	virtual void UnkB4();
	virtual void UnkB5();
	virtual void UnkB6();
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
	virtual void IsMissileProjectile();
	virtual void IsGrenadeProjectile();
	virtual void IsFlameProjectile();
	virtual void IsBeamProjectile();
	virtual void IsFogProjectile();
	virtual void IsBarrierProjectile();
	virtual void OnKill();
	virtual void Process3D();
	virtual void PostLoad3D();
	virtual void UpdateImpl();
	virtual void ProcessImpacts();
	virtual void Update3D();
	virtual void IsMine();
	virtual void GetPowerSpeedMult();
	virtual void GetWeaponSpeedMult();
	virtual void GetStopMainSoundAfterImpact();
	virtual void ReportHavokDeactivation();
	virtual void TurnOff();
	virtual void IsPermanent();
	virtual float GetGravity() const;
	char pad0[0xd0 - sizeof(void*)];
	NiPoint3 position;
};

extern float CombatUtilities_fWorldGravity;

// addr: 0x1410afe60
// src: reasoned from PC_PDB_2019 0x1410afe60, CombatUtilities CalculateProjectileTrajectory
void CombatUtilities_CalculateProjectileTrajectory_Projectile(const Projectile& arProjectile, float afTime, NiPoint3& arTrajectoryLocation)
{
	NiPoint3 projectileVelocity = arProjectile.GetVelocity();
	float fGravity = arProjectile.GetGravity();

	float fZ = projectileVelocity.z * afTime + arProjectile.position.z;
	float fY = projectileVelocity.y * afTime + arProjectile.position.y;
	float fX = projectileVelocity.x * afTime + arProjectile.position.x;
	NiPoint3 location;
	location.x = fX;
	location.y = fY;
	location.z = fZ;
	arTrajectoryLocation = location;

	float fDrop = 0.0f;
	if (fGravity > 0.0f) {
		fGravity = fGravity * 0.5f * CombatUtilities_fWorldGravity;
		float fDeltaX = arProjectile.position.x - location.x;
		float fDeltaY = arProjectile.position.y - location.y;
		fDrop = (fDeltaX * fDeltaX + fDeltaY * fDeltaY) * fGravity / (projectileVelocity.x * projectileVelocity.x + projectileVelocity.y * projectileVelocity.y);
	}
	arTrajectoryLocation.z = location.z - fDrop;
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile

// @f4 0x1410b0010  game/ai/combat/CombatUtilities.cpp:1069
namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_2 {

// The host class has a large vtable; the two calls used here live at vtable slots 172 and 217.
class Projectile {
public:
    virtual void slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot5();
    virtual void slot6();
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
    virtual void slot50();
    virtual void slot51();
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
    virtual void slot76();
    virtual void slot77();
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
    virtual void slot112();
    virtual void slot113();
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
    virtual void slot139();
    virtual void slot140();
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
    virtual void slot161();
    virtual void slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity(NiPoint3* out);   // 0x560
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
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
    virtual void IsMissileProjectile();
    virtual void IsGrenadeProjectile();
    virtual void IsFlameProjectile();
    virtual void IsBeamProjectile();
    virtual void IsFogProjectile();
    virtual void IsBarrierProjectile();
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D();
    virtual void UpdateImpl();
    virtual void ProcessImpacts();
    virtual void Update3D();
    virtual void IsMine();
    virtual void GetPowerSpeedMult();
    virtual void GetWeaponSpeedMult();
    virtual void GetStopMainSoundAfterImpact();
    virtual void ReportHavokDeactivation();
    virtual void TurnOff();
    virtual void IsPermanent();
    virtual float GetGravity();           // 0x6c8
    int unk008;
    int unk00c;
    int iFormFlags;
    int iFormID;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int m_uiRefCount;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int mLock_OwningThread;
    int mLock_uiLockCount;
    int unk068;
    int unk06c;
    int pSinksA_iAllocSize;
    int unk074;
    int pSinksA_iSize;
    int unk07c;
    int unk080;
    int unk084;
    int pPendingRegistersA_iAllocSize;
    int unk08c;
    int pPendingRegistersA_iSize;
    int unk094;
    int unk098;
    int unk09c;
    int pPendingUnregistersA_iAllocSize;
    int unk0a4;
    int pPendingUnregistersA_iSize;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int data_Angle_x;
    int data_Angle_y;
    int data_Angle_z;
    int unk0cc;
    NiPoint3 data_Location;  // 0xd0

    void CombatUtilities_CalculateProjectileTrajectory_Projectile_2(NiPoint3* dir, float factor, NiPoint3* out);
};

bool CombatUtilities_CalculateProjectileTrajectory(const NiPoint3* from, const NiPoint3* to, float scale, const NiPoint3* dir, float angle, NiPoint3* result);

void Projectile::CombatUtilities_CalculateProjectileTrajectory_Projectile_2(NiPoint3* arLocation, float afHeading, NiPoint3* arTrajectoryLocation) {
    NiPoint3 projectileVelocity;
    GetLinearVelocity(&projectileVelocity);
    float scale = GetGravity();
    CombatUtilities_CalculateProjectileTrajectory(&data_Location, &projectileVelocity, scale, arLocation, afHeading, arTrajectoryLocation);
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_2

// @f4 0x1410b0090  game/ai/combat/CombatUtilities.cpp:1084
namespace ns_CombatUtilities_CalculateProjectileTrajectory {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  float squaredLength() const {
    NiPoint3 squared(x * x, y * y, z * z);
    return squared.x + squared.y + squared.z;
  }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct Segment {
  NiPoint3 origin, direction;
  float lengthSquared;
  Segment(const NiPoint3 &start, const NiPoint3 &end)
      : origin(start), direction(end - start),
        lengthSquared(direction.squaredLength()) {}
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;
extern float NiPoint3_ZERO_z;
extern float CombatUtilities_fWorldGravity;

struct Plane {
  unsigned short flags;
  unsigned char group, options;
  NiPoint3 normal;
  float constant;
  NiPoint3 origin;
  Plane() : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType), options(0) {}
};

extern bool CombatMathUtilities_CalculateIntersection_Line_HalfSpace(const Segment &, const Plane &, float &, float &);

bool CombatUtilities_CalculateProjectileTrajectory(const NiPoint3 &start, const NiPoint3 &velocity,
                   float afProjectileGravity, const NiPoint3 &arLocation, float afHeading,
                   NiPoint3 &arTrajectoryLocation) {
  Segment projectileTrajectory(start, start + velocity);
  Plane halfSpace;
  halfSpace.normal.z = NiPoint3_ZERO_z;
  halfSpace.normal.x = sinf(afHeading);
  halfSpace.normal.y = cosf(afHeading);
  halfSpace.constant = arLocation.dot(halfSpace.normal);
  halfSpace.origin = arLocation;
  float enter = 0.0f, leave = 0.0f;
  if (CombatMathUtilities_CalculateIntersection_Line_HalfSpace(projectileTrajectory, halfSpace, enter, leave)) {
    float t = leave >= FLT_MAX ? enter : leave;
    NiPoint3 hit = projectileTrajectory.origin + projectileTrajectory.direction * t;
    arTrajectoryLocation = hit;
    float drop = 0.0f;
    if (afProjectileGravity > 0) {
      float dx = start.x - hit.x, dy = start.y - hit.y;
      float distanceSquared = dx * dx + dy * dy;
      float speedSquared = velocity.x * velocity.x + velocity.y * velocity.y;
      drop = (0.5f * afProjectileGravity * CombatUtilities_fWorldGravity) * distanceSquared /
             speedSquared;

    }
    arTrajectoryLocation.z -= (afProjectileGravity > 0.0f ? drop : 0.0f);
    return true;
  }
  return false;
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory

// @f4 0x1410b04d0  game/ai/combat/CombatUtilities.cpp:409
namespace ns_CombatUtilities_IsTargetWithinStrikeAngle {
struct TESObjectREFR;
struct Actor;

struct TESObjectREFR
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Actor
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* Actor_GetActorRotation(void*, void*, void*);
void* CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3(void*, void*, void*, void*, void*, void*, float, void*, unsigned char);

void CombatUtilities_IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngleMult, void* afDelta, bool abStriking)
{
    unsigned char actorRotation[16];
    CombatUtilities_IsTargetWithinStrikeAngle_NiPoint3(apAttacker, apTarget, &apAttacker->md0, (Actor_GetActorRotation(apAttacker, actorRotation, apAttackData)), &apTarget->md0, apAttackData, afAngleMult, afDelta, abStriking);
}
}   // namespace ns_CombatUtilities_IsTargetWithinStrikeAngle

// @f4 0x1410b1680  game/ai/combat/CombatUtilities.cpp:734
namespace ns_CombatUtilities_GetMovementCollisionLayers {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

unsigned __int64 CombatUtilities_GetMovementCollisionLayers()
{

	return BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->u290 & 0xfffffffffe2faecf;
}
}   // namespace ns_CombatUtilities_GetMovementCollisionLayers

// @f4 0x1410b16a0  game/ai/combat/CombatUtilities.cpp:747
namespace ns_CombatUtilities_CalculateMovementLOS {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void CalculateLOSInternal(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateMovementLOS(unsigned __int64 arActor, unsigned __int64 arStartLocation, unsigned __int64 arEndLocation, unsigned __int64 apHitLocation, unsigned __int64 apRefHit, unsigned __int64 apDistanceFraction)
{
	CalculateLOSInternal(arActor, arStartLocation, arEndLocation, BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->u290 & 0xfffffffffe2faecf, apHitLocation, apRefHit, apDistanceFraction);
}
}   // namespace ns_CombatUtilities_CalculateMovementLOS

// @f4 0x1410b16f0  game/ai/combat/CombatUtilities.cpp:761
namespace ns_CombatUtilities_CalculateMovementLOS_2 {
// Line-of-sight style query: runs the pick CalculateLOSInternal with the global collision filter (minus a fixed set of
// layers) and reports success when it hits nothing in the way or when what it hit is the target itself.

struct CollisionSettings
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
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
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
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
	uint64_t unk190;  // 190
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
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t filterMask;  // 290
};

extern CollisionSettings* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

struct Actor
{
	bool CalculateLOSInternal(void* a_from, void* a_to, uint64_t a_filter, void* a_extra, void** a_hit, void* a_options);
	bool CombatUtilities_CalculateMovementLOS_2(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options);
};

bool Actor::CombatUtilities_CalculateMovementLOS_2(void* arTargetRef, void* arStartLocation, void* arEndLocation, void* apHitLocation, void** apRefHit, void* apDistanceFraction)
{
	void* phitRef = 0;
	return CalculateLOSInternal(arStartLocation, arEndLocation, BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->filterMask & ~0x1D05130ull, apHitLocation, apRefHit ? apRefHit : &phitRef,
	                     apDistanceFraction) ||
	       (apRefHit ? *apRefHit == arTargetRef : phitRef == arTargetRef);
}
}   // namespace ns_CombatUtilities_CalculateMovementLOS_2

// @f4 0x1410b17b0  game/ai/combat/CombatUtilities.cpp:778
namespace ns_CombatUtilities_CalculateObstacleLOS {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void CalculateLOSInternal(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateObstacleLOS(unsigned __int64 arStartLocation, unsigned __int64 arEndLocation, unsigned __int64 apHitLocation, unsigned __int64 apRefHit, unsigned __int64 apDistanceFraction)
{
	CalculateLOSInternal(0, arStartLocation, arEndLocation, BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->u290 & 0xffffffffbe2faecf, apHitLocation, apRefHit, apDistanceFraction);
}
}   // namespace ns_CombatUtilities_CalculateObstacleLOS

// @f4 0x1410b1cf0  game/ai/combat/CombatUtilities.cpp:850
namespace ns_CombatUtilities_CheckLOS {
// src: PC_PDB_2019 0x1410b1cf0
extern float AITimer_fTimer; // current AI time

struct AITimeStamp
{
    float fTime;
};

static inline float GetElapsed(AITimeStamp aTime) { return AITimer_fTimer - aTime.fTime; }

class DetectionState
{
public:
    virtual ~DetectionState();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0c[0x3c];
    AITimeStamp kLOSTime; // +0x48
    char pad4c[4];
    unsigned int uiFlags;           // +0x50
    bool GetLOS() const { return (uiFlags >> 3) & 1; }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};


class Actor : public TESObjectREFR
{
public:
    DetectionState* GetDetectionState(Actor* apTarget);
};

class CombatUtilities
{
public:
    static bool CalculateLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFrom, const NiPoint3& arTo, int aiLOSFlags) throw();
    static bool CheckLOS(Actor& arActor, Actor& arTarget);
};

bool CombatUtilities::CheckLOS(Actor& arActor, Actor& arTarget)
{
    bool bLOS;
    DetectionState* pState = arActor.GetDetectionState(&arTarget);
    NiPointer<DetectionState> spState = pState;
    if (!pState || GetElapsed(pState->kLOSTime) >= 2.0f)
        bLOS = CalculateLOS(&arActor, &arTarget, arActor.data.Location, arTarget.data.Location, -1);
    else
        bLOS = pState->GetLOS();
    return bLOS;
}
}   // namespace ns_CombatUtilities_CheckLOS

// @f4 0x1410b1e70  game/ai/combat/CombatUtilities.cpp:1338
namespace ns_CombatUtilities_IsActorUsingMelee {
struct FoundFlag {
    bool* found;
};

struct FoundVisitor {
    FoundFlag* flag;
};

struct FormList;
void AIProcess_ForEachEquippedItem_lambda_7b4684cb(FormList* list, uint8_t formType, FoundVisitor* visitor);

struct Actor {
    bool CombatUtilities_IsActorUsingUnarmed();
    bool CombatUtilities_IsActorUsingMelee();

    uint8_t unk000[0x300];
    FormList* pCurrentProcess;
};

// Returns whether a matching entry exists.
bool Actor::CombatUtilities_IsActorUsingMelee() {
    bool found = false;
    if (pCurrentProcess) {
    FoundFlag flag;
    flag.found = &found;
    FoundVisitor visitor;
    visitor.flag = &flag;
    AIProcess_ForEachEquippedItem_lambda_7b4684cb(pCurrentProcess, 0x2b, &visitor);
    if (found) {
        return found;
    }
    return CombatUtilities_IsActorUsingUnarmed() ? true : found;
    }
    return false;
}
}   // namespace ns_CombatUtilities_IsActorUsingMelee

// @f4 0x1410b2080  game/ai/combat/CombatUtilities.cpp:1407
namespace ns_CombatUtilities_IsActorUsingRanged {
extern "C" void AIProcess_ForEachEquippedItem_lambda_a35ff238(void* self, uint8_t flag, void* out);

extern "C" uint8_t CombatUtilities_IsActorUsingRanged(Actor* self)
{
    void* obj = self->pCurrentProcess;
    uint8_t result = 0;
    if (obj != nullptr) {
        void* inner = &result;
        void* outer = &inner;
        AIProcess_ForEachEquippedItem_lambda_a35ff238(obj, 0x2B, &outer);
        return result;
    }
    return 0;
}
}   // namespace ns_CombatUtilities_IsActorUsingRanged

// @f4 0x1410b20d0  game/ai/combat/CombatUtilities.cpp:1423
namespace ns_CombatUtilities_IsActorFightingTarget {
struct Actor;
struct DetectionProcess;
struct Reference;
struct PlayerTargeting;


struct Reference
{
    uint8_t referenceHeader[0xd0];
    Position position;

    ReferenceHandle Actor_GetActorHandle();
};

struct ActorDispatch
{
    void* actorOperations[0x790 / sizeof(void*)];
    PlayerTargeting* (*GetTargeting)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
    uint8_t actorHeader[0x320];
    DetectionProcess* process;
    uint8_t processState[0x50];
    uint32_t targetHandle;

    bool CombatUtilities_IsActorFightingTarget(Reference* target);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern float DEG_60_CombatUtilities;
bool CombatGroup_IsTarget(PlayerTargeting* targeting, Reference* target);
bool Actor_IsPointInAimCone(Actor* actor, const Position* position, float range);
bool CombatController_IsFighting(DetectionProcess* process);

bool Actor::CombatUtilities_IsActorFightingTarget(Reference* apTarget)
{
    bool found = false;
    if (this == TESObjectREFR_pPlayerRefr)
    {
        PlayerTargeting* targeting = dispatch->GetTargeting(this);
        if (targeting && CombatGroup_IsTarget(targeting, apTarget) &&
            Actor_IsPointInAimCone(this, &apTarget->position, DEG_60_CombatUtilities))
        {
            found = true;
        }
    }
    else if (process && CombatController_IsFighting(process))
    {
        uint32_t selectedHandle = targetHandle;
        if (selectedHandle == apTarget->Actor_GetActorHandle().value)
            found = true;
    }
    return found;
}
}   // namespace ns_CombatUtilities_IsActorFightingTarget

// @f4 0x1410b21b0  game/ai/combat/CombatUtilities.cpp:1449
namespace ns_CombatUtilities_IsActorEngagingTarget {


bool CombatUtilities_IsActorFightingTarget(Actor* self, void* arg);
bool Actor_Request360LOS(Actor* self, void* arg, int mode);
bool CombatState_CheckTargetEngaged(void* handle);
extern Actor* TESObjectREFR_pPlayerRefr;

bool CombatUtilities_IsActorEngagingTarget(Actor* apActor, Actor* apTarget)
{
    bool result = false;
    if (CombatUtilities_IsActorFightingTarget(apActor, apTarget))
    {
        if (apActor != TESObjectREFR_pPlayerRefr || !Actor_Request360LOS(apActor, apTarget, DETECTION_PRIORITY_LOW))
        {
            if (apActor->pCombatController)
            {
                if (CombatState_CheckTargetEngaged(apActor->pCombatController->pCombatState))
                    result = true;
            }
        }
        else
            result = true;
    }
    return result;
}
}   // namespace ns_CombatUtilities_IsActorEngagingTarget

// @f4 0x1410b2260  game/ai/combat/CombatUtilities.cpp:1470
namespace ns_CombatUtilities_IsActorThreateningTarget {
extern const float DEG_180_CombatUtilities;
extern float fCombatTargetThreatenedDistanceThreshold_uValue_str;
extern float AITimer_fTimer;
extern float fCombatTargetRecentlySeenTime_uValue_str;

struct AITimeStamp {
    float fTimeStamp;

    float GetTimeSince() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

class DetectionState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    AITimeStamp lastSeenTime;

    AITimeStamp GetLastSeenTime() const {
        return lastSeenTime;
    }
};

class Actor;

class CombatGroup {
public:
    bool IsTarget(Actor* apActor) const;
};

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_VERY_LOW = 1
};

class TESObjectREFR {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual CombatGroup* GetCombatGroup();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afAngle) const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

class CombatUtilities {
public:
    static bool IsInAttackRange(Actor* apActor, TESObjectREFR* apTarget, float afRangeMultiplier);
    static bool IsActorThreateningTarget(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x1410b2260
bool CombatUtilities::IsActorThreateningTarget(Actor* apActor, Actor* apTarget) {
    bool result = false;
    CombatGroup* group = apActor->GetCombatGroup();
    if (group && group->IsTarget(apTarget)) {
        if (apActor->IsPointInAimCone(apTarget->position, DEG_180_CombatUtilities)) {
            if (IsInAttackRange(apActor, apTarget, fCombatTargetThreatenedDistanceThreshold_uValue_str)) {
                DetectionState* state = apActor->RequestDetectionState(apTarget, DETECTION_PRIORITY_VERY_LOW);
                if (state && state->GetLastSeenTime().GetTimeSince() < fCombatTargetRecentlySeenTime_uValue_str) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_CombatUtilities_IsActorThreateningTarget

// @f4 0x1410b2350  game/ai/combat/CombatUtilities.cpp:1495
namespace ns_CombatUtilities_CanActorExistInTargetSpace {
class Actor;
extern "C" void* TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" bool TESObjectREFR_GetRefPersists(void* self);
extern "C" bool BGSWorldLocation_IsLocationLoaded(void* self);

extern "C" bool CombatUtilities_CanActorExistInTargetSpace(Actor* apActor, Actor* apTarget)
{
    uint8_t buf[0x20];
    void* result = TESObjectREFR_GetWorldLocation(apTarget, buf);
    if (TESObjectREFR_GetRefPersists(apActor)) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(result) != 0;
}
}   // namespace ns_CombatUtilities_CanActorExistInTargetSpace

// @f4 0x1410b23b0  game/ai/combat/CombatUtilities.cpp:1504
namespace ns_CombatUtilities_CanActorExistInSpace {
uint8_t BGSWorldLocation_IsLocationLoaded(void*);
uint8_t TESObjectREFR_GetRefPersists();

bool CombatUtilities_CanActorExistInSpace(void*, void* arWorldLocation)
{
    if (TESObjectREFR_GetRefPersists() != 0) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(arWorldLocation) != 0;
}
}   // namespace ns_CombatUtilities_CanActorExistInSpace

// @f4 0x1410b23f0  game/ai/combat/CombatUtilities.cpp:1519
namespace ns_CombatUtilities_IsDangerousExplosion {
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius;

class BGSExplosion
{
public:
    char beforeDamage[0x120];
    float damage;
    float innerRadius;
    float outerRadius;
};

class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float innerRadius, float outerRadius,
                                             float damage, float minimumDamage);
};

class CombatUtilities
{
public:
    static bool IsDangerousExplosion(BGSExplosion* explosion);
};

// src: PC_PDB_2019 0x1410b23f0
bool CombatUtilities::IsDangerousExplosion(BGSExplosion* apExplosion)
{
    if (!apExplosion)
        return false;

    const float damage = apExplosion->damage;
    const float minimumDamage = fDangerousProjectileExplosionDamage.uValue.f;
    if (!(damage >= minimumDamage))
        return false;

    const float distance = CombatFormulas::CalcExplosionDamageDistance(
        apExplosion->innerRadius, apExplosion->outerRadius, damage, minimumDamage);
    if (distance < fDangerousProjectileExplosionRadius.uValue.f)
        return false;
    return true;
}
}   // namespace ns_CombatUtilities_IsDangerousExplosion

// @f4 0x1410b2d80  game/ai/combat/CombatUtilities.cpp:1960
#pragma push_macro("LocalBSFastNavmeshEdgeHandle")
#pragma push_macro("LocalBSNavmesh")
#pragma push_macro("LocalEDGE_EXTRA_INFO_TYPE")
namespace ns_CombatUtilities_GetMatchingEdge {
// addr: 0x1410b2d80
// src: public symbol name, PC_PDB_2019 0x1410b2d80


struct NavmeshData
{
    char pad[0x28];
    BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    NavmeshData* pNavmesh;
    uint16_t usTriangle;
};

#define LocalBSFastNavmeshEdgeHandle BSFastNavmeshEdgeHandle
struct LocalBSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

#define LocalEDGE_EXTRA_INFO_TYPE EDGE_EXTRA_INFO_TYPE
enum LocalEDGE_EXTRA_INFO_TYPE { E0 };
#define LocalBSNavmesh BSNavmesh
class LocalBSNavmesh
{
public:
    static LocalEDGE_EXTRA_INFO_TYPE GetEdgeType(const LocalBSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const LocalBSFastNavmeshEdgeHandle& arEdge, LocalBSFastNavmeshEdgeHandle& arMatching);
};
bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

bool CombatUtilities_GetMatchingEdge(const LocalBSFastNavmeshEdgeHandle& arEdge, unsigned char aucTraversalFlags, LocalBSFastNavmeshEdgeHandle& arMatchingEdge)
{
    unsigned int type = LocalBSNavmesh::GetEdgeType(arEdge);
    LocalBSFastNavmeshEdgeHandle matchingEdge;
    if (type - 1 > 1 && LocalBSNavmesh::GetMatchingEdge(arEdge, matchingEdge))
    {
        uint16_t tri = matchingEdge.usTriangle;
        NavmeshData* navmesh = matchingEdge.pNavmesh;
        if (TraversalFlagsAreCompatible(aucTraversalFlags, navmesh->pTriangles[tri].ucTraversalFlags))
        {
            arMatchingEdge.pNavmesh = navmesh;
            arMatchingEdge.usTriangle = tri;
            arMatchingEdge.iEdgeIndex = matchingEdge.iEdgeIndex;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_CombatUtilities_GetMatchingEdge
#pragma pop_macro("LocalBSFastNavmeshEdgeHandle")
#pragma pop_macro("LocalBSNavmesh")
#pragma pop_macro("LocalEDGE_EXTRA_INFO_TYPE")

// @f4 0x1410b2e20  game/ai/combat/CombatUtilities.cpp:1980
namespace ns_CombatUtilities_CanTraverseEdge {
// src: PC_PDB_2019 0x1410b2e20
extern "C" int BSNavmesh_GetEdgeType(const void* edge);
extern "C" bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const void* edge, void* out);
extern "C" bool TraversalFlagsAreCompatible_uchar(unsigned char a, unsigned char b);
struct MatchOut { void* nav; unsigned short idx; char pad2[0x10]; };
namespace CombatUtilities {
bool CanTraverseEdge(const void* arEdge, unsigned char aucTraversalFlags) {
    bool result = false;
    int type = BSNavmesh_GetEdgeType(arEdge);
    if ((unsigned int)(type - 1) > 1) {
        MatchOut out;
        if (BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(arEdge, &out)) {
            void* edges = *(void**)((char*)out.nav + 0x28);
            unsigned __int64 n = out.idx;
            unsigned char ef = *(unsigned char*)((char*)edges + n * 24 + 0x14);
            if (TraversalFlagsAreCompatible_uchar(aucTraversalFlags, ef)) result = true;
        }
    }
    return result;
}
}
}   // namespace ns_CombatUtilities_CanTraverseEdge

// @f4 0x1410b47f0  game/ai/combat/CombatUtilities.cpp:2246
namespace ns_CombatUtilities_CheckNavmeshLineOfSight_2 {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor_ushort(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_operator_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation(object, key, result, &tag);
}

bool CombatUtilities_CheckNavmeshLineOfSight_2(void* arStartLocation, void* arEndLocation, void* arIntersection)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(arStartLocation) || !BSPathingLocation_HasNavMeshData(arStartLocation))
    {
        BSPathingLocation_operator_assign(arIntersection, arStartLocation);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(arStartLocation, arEndLocation, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor_ushort(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_operator_assign(arIntersection, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace ns_CombatUtilities_CheckNavmeshLineOfSight_2

// @f4 0x1410b48a0  game/ai/combat/CombatUtilities.cpp:2257
namespace ns_CombatUtilities_CheckPathingLineOfSight {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor_ushort(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_operator_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation(object, key, result, &tag);
}

bool CombatUtilities_CheckPathingLineOfSight(void* arStartLocation, void* arEndLocation, void* arIntersection)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(arStartLocation) || !BSPathingLocation_HasNavMeshData(arStartLocation))
    {
        BSPathingLocation_operator_assign(arIntersection, arStartLocation);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(arStartLocation, arEndLocation, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor_ushort(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_operator_assign(arIntersection, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace ns_CombatUtilities_CheckPathingLineOfSight

// @f4 0x1410b4950  game/ai/combat/CombatUtilities.cpp:2499
namespace ns_CombatUtilities_CheckStraightPath {
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
    static bool CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afMinDistance);
    static bool CheckStraightPathObstacles(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b4950
bool CombatUtilities::CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance)
{
    bool bResult = false;
    if (CheckStraightPathNavmesh(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_CheckStraightPath

// @f4 0x1410b49f0  game/ai/combat/CombatUtilities.cpp:2521
extern "C" bool CombatUtilities_CheckStraightPathNavmeshFast(void* self, void* a, void* b, float f);
extern "C" bool CombatUtilities_CheckStraightPathObstacles(void* self, void* a, void* b, float f, float g);

extern "C" bool CombatUtilities_CheckStraightPathFast(void* self, void* a, void* b, float f, float g)
{
    bool result = false;
    if (CombatUtilities_CheckStraightPathNavmeshFast(self, a, b, g)) {
        if (CombatUtilities_CheckStraightPathObstacles(self, a, b, f, g)) {
            result = true;
        }
    }
    return result;
}

// @f4 0x1410b6680  game/ai/combat/CombatUtilities.cpp:2542
namespace ns_CombatUtilities_CalculatePathingHeightOffset {
extern const float fCombatPathingHeightOffsetMult_uValue_str;

// Vertical gap between two spans.
float CombatUtilities_CalculatePathingHeightOffset(const NiPoint3& arLocation1, const NiPoint3& arLocation2, float afLocationHeight1, float afLocationHeight2) {
    float aZ = arLocation1.z;
    float bZ = arLocation2.z;
    float gap;
    if (!(aZ + afLocationHeight1 >= bZ)) {
        gap = bZ - aZ - afLocationHeight1;
    } else if (!(bZ + afLocationHeight2 >= aZ)) {
        gap = aZ - bZ - afLocationHeight2;
    } else {
        gap = 0.0f;
    }
    return fCombatPathingHeightOffsetMult_uValue_str * gap;
}
}   // namespace ns_CombatUtilities_CalculatePathingHeightOffset

// @f4 0x1410b66f0  game/ai/combat/CombatUtilities.cpp:2553
namespace ns_CombatUtilities_CalculatePathingDistanceSquared_Actor {
struct Actor;


struct Actor
{
	char pad00[0xd0];
	NiPoint3A data_Location;
};

float Actor_GetHeight();
void CombatUtilities_CalculatePathingDistanceSquared(void*, unsigned __int64, float, float);

void CombatUtilities_CalculatePathingDistanceSquared_Actor(Actor* apActor, unsigned __int64 arLocation, float afLocationHeight)
{
	float height = Actor_GetHeight();
	CombatUtilities_CalculatePathingDistanceSquared(&apActor->data_Location, arLocation, height, afLocationHeight);
}
}   // namespace ns_CombatUtilities_CalculatePathingDistanceSquared_Actor

// @f4 0x1410b6740  game/ai/combat/CombatUtilities.cpp:2564
namespace ns_CombatUtilities_CalculatePathingDistanceSquared {

// Scales the vertical separation before it is squared.  src: reasoned name
extern "C" float fCombatPathingHeightOffsetMult_uValue_str;

// Squared distance between two vertical spans.  src: reasoned name
float CombatUtilities_CalculatePathingDistanceSquared(const NiPoint3& arLocation1, const NiPoint3& arLocation2, float afLocationHeight1, float afLocationHeight2)
{
    float dx = arLocation1.x - arLocation2.x;
    float dy = arLocation1.y - arLocation2.y;

    float dz;
    if (!(arLocation1.z + afLocationHeight1 >= arLocation2.z))
        dz = arLocation2.z - arLocation1.z - afLocationHeight1;
    else if (!(arLocation2.z + afLocationHeight2 >= arLocation1.z))
        dz = arLocation1.z - arLocation2.z - afLocationHeight2;
    else
        dz = 0.0f;

    float scaled = fCombatPathingHeightOffsetMult_uValue_str * dz;
    return dx * dx + dy * dy + scaled * scaled;
}
}   // namespace ns_CombatUtilities_CalculatePathingDistanceSquared

// @f4 0x1410b6950  game/ai/combat/CombatUtilities.cpp:2608
namespace ns_CombatUtilities_CalculateAnticipatedMeleeDistanceSquared {
// src: PC_PDB_2019 0x1410b6950 (declaration types; members are read and written at byte offsets)

extern float fCombatAnticipatedLocationMinTime_uValue_str;
float CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(uint8_t*, uint8_t*, uint8_t*, uint8_t*);
uint64_t CalculateAnticipatedPathLocation(uint64_t, float, uint8_t*);
void CombatUtilities_CalculateAnticipatedLocationSimple(uint8_t*, float, uint8_t*);

float CombatUtilities_CalculateAnticipatedMeleeDistanceSquared(uint8_t* apAttacker, uint8_t* apTarget, float afTime)
{
    uint64_t targetAnticipatedLocation[2];
    uint64_t attackerAnticipatedLocation[2];
    uint64_t v0;
    float t0;
    float t1;
    uint8_t t2;
    uint64_t r3;
    float t4;
    float t5;
    uint8_t t6;
    uint64_t r7;
    float niPoint;
    if (((uint64_t)apAttacker != (uint64_t)0)) {
        if (((uint64_t)apTarget != (uint64_t)0)) {
            if (!(afTime >= fCombatAnticipatedLocationMinTime_uValue_str)) {
                t0 = ((fields::Actor *)apAttacker)->data_Location_y;
                *(float*)(attackerAnticipatedLocation) = ((fields::Actor *)apAttacker)->data_Location_x;
                t1 = ((fields::Actor *)apAttacker)->data_Location_z;
                *(float*)((uint8_t*)attackerAnticipatedLocation + 0x4) = t0;
                *(float*)((uint8_t*)attackerAnticipatedLocation + 0x8) = t1;
            } else {
                t2 = ((fields::Actor *)apAttacker)->cFormType;
                r3 = CalculateAnticipatedPathLocation(((t2 == (uint8_t)0x41) ? (uint64_t)apAttacker : (uint64_t)0), afTime, ((uint8_t*)attackerAnticipatedLocation));
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(apAttacker, afTime, ((uint8_t*)attackerAnticipatedLocation));
                }
            }
            if (!(afTime >= fCombatAnticipatedLocationMinTime_uValue_str)) {
                t4 = ((fields::Actor *)apTarget)->data_Location_y;
                *(float*)(targetAnticipatedLocation) = ((fields::Actor *)apTarget)->data_Location_x;
                t5 = ((fields::Actor *)apTarget)->data_Location_z;
                *(float*)((uint8_t*)targetAnticipatedLocation + 0x4) = t4;
                *(float*)((uint8_t*)targetAnticipatedLocation + 0x8) = t5;
                v0 = 0;
            } else {
                t6 = ((fields::Actor *)apTarget)->cFormType;
                r7 = CalculateAnticipatedPathLocation(((t6 == (uint8_t)0x41) ? (uint64_t)apTarget : (uint64_t)0), afTime, ((uint8_t*)targetAnticipatedLocation));
                if (((uint8_t)r7 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(apTarget, afTime, ((uint8_t*)targetAnticipatedLocation));
                }
                v0 = ((t6 == (uint8_t)0x41) ? (uint64_t)apTarget : (uint64_t)0);
            }
            niPoint = CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(apAttacker, ((uint8_t*)attackerAnticipatedLocation), apTarget, ((uint8_t*)targetAnticipatedLocation));
            return niPoint;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedMeleeDistanceSquared

// @f4 0x1410b6a90  game/ai/combat/CombatUtilities.cpp:2628
namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR {
class TESObjectREFR;
extern "C" void TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" void BGSWorldLocation_GetDistanceSquared(void* a, void* b);

extern "C" void CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* apRef1, void* apRef2)
{
    uint8_t worldLoc1[0x18];
    uint8_t worldLoc2[0x18];
    TESObjectREFR_GetWorldLocation(apRef1, worldLoc1);
    TESObjectREFR_GetWorldLocation(apRef2, worldLoc2);
    BGSWorldLocation_GetDistanceSquared(worldLoc1, worldLoc2);
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR

// @f4 0x1410b6ad0  game/ai/combat/CombatUtilities.cpp:2646
namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation {
struct Localm28;

struct Localm28
{
	char pad00[0x20];
};

void TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void BGSWorldLocation_GetDistanceSquared(void*, unsigned __int64);

void CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(unsigned __int64 apRef, unsigned __int64 arWorldLoc)
{
	Localm28 refWorldLoc;
	TESObjectREFR_GetWorldLocation(apRef, &refWorldLoc);
	BGSWorldLocation_GetDistanceSquared(&refWorldLoc, arWorldLoc);
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation

// @f4 0x1410b6b00  game/ai/combat/CombatUtilities.cpp:2656
namespace ns_CombatUtilities_CalculateDistanceSquared_BGSWorldLocation {
void BGSWorldLocation_GetDistanceSquared();

void CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(void)
{
    BGSWorldLocation_GetDistanceSquared();
    return;
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_BGSWorldLocation

// @f4 0x1410b6b10  game/ai/combat/CombatUtilities.cpp:2636
struct CombatUtilities_CalculateDistanceSquared_NiPoint3_Owner {
    char pad[0xd0];
    float position[4];
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(CombatUtilities_CalculateDistanceSquared_NiPoint3_Owner* self, const float* other)
{
    __m128 a = _mm_load_ps(self->position);
    __m128 delta;
    delta.m128_f32[0] = other[0];
    delta.m128_f32[1] = other[1];
    delta.m128_f32[2] = other[2];
    __m128 d = _mm_sub_ps(a, delta);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}

// @f4 0x1410b6b70  game/ai/combat/CombatUtilities.cpp:2679
namespace ns_CombatUtilities_CalculateMeleeDistanceSquared {
struct Arg1;
struct Actor;


struct Arg1
{
	char pad00[0xd0];
	NiPoint3A kd0;
};

struct NiPoint3A
{
	char data[0x8];
};

struct Actor
{
	char pad00[0xd0];
	NiPoint3A data_Location;
};

void CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(Actor*, void*, Arg1*, void*);

void CombatUtilities_CalculateMeleeDistanceSquared(Actor* apAttacker, Arg1* apTarget)
{
	CombatUtilities_CalculateMeleeDistanceSquared_NiPoint3(apAttacker, &apAttacker->data_Location, apTarget, &apTarget->kd0);
}
}   // namespace ns_CombatUtilities_CalculateMeleeDistanceSquared

// @f4 0x1410b6e20  game/ai/combat/CombatUtilities.cpp:2688
namespace ns_CombatUtilities_CalculateBoundDistanceSquared {
struct ReferenceMethods;
struct TESObjectREFR {
  const ReferenceMethods *methods;
  char formAndReferenceData[0xc8];
  NiPoint3 position;
  NiMatrix3 TESObjectREFR_GetOrientation() const;
};

typedef NiPoint3 (TESObjectREFR::*BoundGetter)() const;
struct ReferenceMethods {
  void *formAndReferenceMethods[147];
  BoundGetter minimum;
  BoundGetter maximum;
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
struct OrientedBox {
  unsigned short flags;
  unsigned char group, options;
  NiMatrix3 rotation;
  NiPoint3 center, extent;
  OrientedBox(const NiMatrix3 &basis, const NiPoint3 &low, const NiPoint3 &high)
      : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType), options(0), rotation(basis) {
    center = (low + high) * 0.5f;
    extent = (high - low) * 0.5f;
  }
};
typedef float (*BoxDistance)(const OrientedBox &, const OrientedBox &);
extern BoxDistance **CombatMathUtilities_pCalculateDistanceFunctionArray;

float CombatUtilities_CalculateBoundDistanceSquared(const TESObjectREFR &arRef1, const TESObjectREFR &arRef2) {
  OrientedBox bound1(arRef1.TESObjectREFR_GetOrientation(),
                   arRef1.position + (arRef1.*arRef1.methods->minimum)(),
                   arRef1.position + (arRef1.*arRef1.methods->maximum)());
  OrientedBox bound2(arRef2.TESObjectREFR_GetOrientation(),
                    arRef2.position + (arRef2.*arRef2.methods->minimum)(),
                    arRef2.position + (arRef2.*arRef2.methods->maximum)());
  const float distance = CombatMathUtilities_pCalculateDistanceFunctionArray[bound1.group][bound2.group](bound1, bound2);
  return distance * distance;
}
}   // namespace ns_CombatUtilities_CalculateBoundDistanceSquared

// @f4 0x1410b7100  game/ai/combat/CombatUtilities.cpp:2701
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CalculateBoundDistanceSquared_NiPoint3 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1410b7100 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member and parameter names, layouts, bases and virtual slots of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectCELL;
class TESBoundObject;

// The Box shape-type word in the game's data with no name in the shared map (ShapeT<Box>::uiShapeType).
extern const unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;


// src: PDB 1.10.155 (member Flags, the constructors and their parameter)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // 00
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, the constructor and its parameter)
    class Shape
    {
    public:
        Shape(unsigned int auiType) : usID(0), ucType(static_cast<unsigned char>(auiType)), Flags(static_cast<char>(0)) {}

        unsigned short usID;                 // 00
        unsigned char ucType;                // 02
        CombatFlagsT<char> Flags;            // 03
    };

    // src: PDB 1.10.155 (base, the constructor, the static member uiShapeType)
    template <class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType) {}

        static unsigned int uiShapeType;
    };

    // src: PDB 1.10.155 (base, members, the constructor with its parameters; the size, 0x1c)
    class AABB : public ShapeT<AABB>
    {
    public:
        AABB(const NiPoint3& arMin, const NiPoint3& arMax) : Min(arMin), Max(arMax) {}

        NiPoint3 Min;  // 04
        NiPoint3 Max;  // 10
    };

    // src: PDB 1.10.155 (base, members, the constructor with its parameters; the size, 0x60)
    class Box : public ShapeT<Box>
    {
    public:
        Box(const AABB& arAABB, const NiMatrix3& arOrientation)
            : Orientation(arOrientation)
        {
            Center = (arAABB.Min + arAABB.Max) * 0.5f;
            HalfExtents = (arAABB.Max - arAABB.Min) * 0.5f;
        }

        NiMatrix3 Orientation;  // 10
        NiPoint3 Center;        // 40
        NiPoint3 HalfExtents;   // 4c
    };

    // src: PC_PDB_2019 0x1408c6f50 (CalculateDistanceSquared)
    float CalculateDistanceSquared(const Box& arBox, const NiPoint3& arPoint);
}

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin in slot 147 and GetBoundMax in slot 148, GetOrientation, members data and pParentCell; the size, 0x110)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual void unknownVirtual458();
    virtual void unknownVirtual460();
    virtual void unknownVirtual468();
    virtual void unknownVirtual470();
    virtual void unknownVirtual478();
    virtual void unknownVirtual480();
    virtual void unknownVirtual488();
    virtual void unknownVirtual490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

    uint8_t unknown008[0xb0];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    uint8_t unknown0f0[0x20];
};

// src: PC_PDB_2019 0x1410b7100 (the function); src: PDB 1.10.155 (class CombatUtilities, the static member fWorldGravity)
class CombatUtilities
{
public:
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arLocation);

    static float fWorldGravity;
};

float CombatUtilities::CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arLocation)
{
    NiMatrix3 orientation;
    CombatMathUtilities::Box bound(CombatMathUtilities::AABB(arRef.GetBoundMin() + arRef.data.Location, arRef.GetBoundMax() + arRef.data.Location), arRef.GetOrientation(orientation));
    return CombatMathUtilities::CalculateDistanceSquared(bound, arLocation);
}
}   // namespace ns_CombatUtilities_CalculateBoundDistanceSquared_NiPoint3
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410b72a0  game/ai/combat/CombatUtilities.cpp:2738
void CombatUtilities_IsActorMovingAway_NiPoint3(unsigned __int64, unsigned __int64);

void CombatUtilities_IsActorMovingAway(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	CombatUtilities_IsActorMovingAway_NiPoint3(auiArg0, auiArg1 + 0xd0);
}

// @f4 0x1410b72c0  game/ai/combat/CombatUtilities.cpp:2712
namespace ns_CombatUtilities_IsActorMovingAway_NiPoint3 {
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
class TESFile;
class NiPoint3A;
class NiTransform;
class NiNode;
class TESBoundObject;
class TESModel;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void MoveHavok(bool forceRec);
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};

class CombatUtilities
{
public:
    static bool IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b72c0
bool CombatUtilities::IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation)
{
    using namespace DirectX;
    bool movingAway = false;
    if (apActor)
    {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apActor->data.Location.x;
            locationVec.y = arLocation.y - apActor->data.Location.y;
            locationVec.z = 0.0f;
            velocity.z = 0.0f;
            const float dot = XMVectorGetX(XMVector3Dot(locationVec, velocity));
            if (!(dot >= 0.0f))
                movingAway = true;
        }
    }
    return movingAway;
}
}   // namespace ns_CombatUtilities_IsActorMovingAway_NiPoint3

// @f4 0x1410b73a0  game/ai/combat/CombatUtilities.cpp:2775
void CombatUtilities_IsActorMovingToward_NiPoint3(unsigned __int64, unsigned __int64);

void CombatUtilities_IsActorMovingToward(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	CombatUtilities_IsActorMovingToward_NiPoint3(auiArg0, auiArg1 + 0xd0);
}

// @f4 0x1410b73c0  game/ai/combat/CombatUtilities.cpp:2748
namespace ns_CombatUtilities_IsActorMovingToward_NiPoint3 {
// src: modding community (NiPoint3A: 16-byte aligned point, SSE operations)
struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float Dot(const NiPoint3A& arPt) const
    {
        __m128 kProduct = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 kShuffled = _mm_shuffle_ps(kProduct, kProduct, 0x99);
        kProduct = _mm_add_ss(kProduct, kShuffled);
        kShuffled = _mm_shuffle_ps(kShuffled, kShuffled, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(kProduct, kShuffled));
    }

    float x, y, z, w;
};

// The squared horizontal speed below which an actor counts as standing still.
extern const float real_322bcc76;

// src: PC_PDB_2019 (Actor; only the parts used here)
class Actor
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void GetLinearVelocity(NiPoint3A& arVelocity);   // slot 172, reasoned name

    char unk08[0xd0 - 0x08];
    NiPoint3 kLocation;   // d0 (TESObjectREFR data.location)
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static bool IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b73c0
bool CombatUtilities::IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation)
{
    bool bResult = false;
    if (apActor) {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > real_322bcc76) {
            NiPoint3A locationVec(arLocation.x - apActor->kLocation.x, arLocation.y - apActor->kLocation.y, 0.0f);
            velocity.z = 0.0f;
            if (velocity.Dot(locationVec) > 0.0f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_IsActorMovingToward_NiPoint3

// @f4 0x1410b74a0  game/ai/combat/CombatUtilities.cpp:2783
namespace ns_CombatUtilities_IsTargetIncapacitated {
struct Actor {
    char pad0000[0x134];
    uint32_t flags134;
};

bool Actor_IsMovementAnimationDriven(Actor* self);
bool Actor_IsMobile(Actor* self);
extern Actor* TESObjectREFR_pPlayerRefr;

bool CombatUtilities_IsTargetIncapacitated(Actor* apTarget)
{
    uint8_t b = (uint8_t)(apTarget->flags134 >> 9);
    if (!(b & 1) || (apTarget != TESObjectREFR_pPlayerRefr && !Actor_IsMovementAnimationDriven(apTarget))) {
        if (!(apTarget->flags134 & 0xc0)) { if (Actor_IsMobile(apTarget)) return false; }
    }
    return true;
}
}   // namespace ns_CombatUtilities_IsTargetIncapacitated

// @f4 0x1410b7500  game/ai/combat/CombatUtilities.cpp:2798
namespace ns_CombatUtilities_CalculateRelativeVelocity {
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
class TESFile;
class NiPoint3A;
class TESBoundObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESFileArray;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity; // DirectX::g_XMInfinity

class CombatUtilities
{
public:
    static float CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b7500
float CombatUtilities::CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    using namespace DirectX;
    float relativeVelocity = 0.0f;
    if (apRef)
    {
        NiPoint3A velocity;
        apRef->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apRef->data.Location.x;
            locationVec.y = arLocation.y - apRef->data.Location.y;
            velocity.z = 0.0f;
            locationVec.z = 0.0f;
            const XMVECTOR dot = XMVector3Dot(velocity, locationVec);
            const XMVECTOR length = XMVector3Length(locationVec);
            const XMVECTOR divisor = XMVectorAndInt(length, XMVectorNotEqual(DirectX_g_XMInfinity, length));
            relativeVelocity = XMVectorGetX(dot) / XMVectorGetX(divisor);
        }
    }
    return relativeVelocity;
}
}   // namespace ns_CombatUtilities_CalculateRelativeVelocity

// @f4 0x1410b7720  game/ai/combat/CombatUtilities.cpp:2854
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CalculateRelativeDistance {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// DirectX::g_XMInfinity (+inf in all four lanes), not bound by name in the shared symbol map.
static const DirectX::XMVECTORI32 DirectX_g_XMInfinity = { 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000 };

class CombatUtilities
{
public:
    static float CalculateRelativeDistance(NiPoint3 const& arLocation1, NiPoint3 const& arLocation2, NiPoint3 const& arReferenceLocation);
};

static inline float NiPoint3A_Dot(const NiPoint3A& a, const NiPoint3A& b)
{
    // Q14: _mm_load_ps (with 16-byte-aligned locals) matches the original stack slot order and movaps loads.
    DirectX::XMVECTOR va = _mm_load_ps(&a.x);
    DirectX::XMVECTOR vb = _mm_load_ps(&b.x);
    return DirectX::XMVectorGetX(DirectX::XMVector3Dot(va, vb));
}

static inline float NiPoint3A_Length(const NiPoint3A& v)
{
    DirectX::XMVECTOR len = DirectX::XMVector3Length(_mm_load_ps(&v.x));
    return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(len, DirectX_g_XMInfinity), len));
}

// src: PC_PDB_2019 0x1410b7720
float CombatUtilities::CalculateRelativeDistance(NiPoint3 const& arLocation1, NiPoint3 const& arLocation2, NiPoint3 const& arReferenceLocation)
{
    // Q14: NiPoint3A.h omits __declspec(align(16)); aligning the locals here produces the original movaps loads.
    __declspec(align(16)) NiPoint3A vec1 = arLocation1 - arReferenceLocation;
    __declspec(align(16)) NiPoint3A vec2 = arLocation2 - arReferenceLocation;
    float fDot = NiPoint3A_Dot(vec1, vec2);
    float fLength = NiPoint3A_Length(vec1);
    if (fLength > 0.0f)
        return fDot / fLength - fLength;
    return NiPoint3A_Length(vec2);
}
}   // namespace ns_CombatUtilities_CalculateRelativeDistance
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410b7830  game/ai/combat/CombatUtilities.cpp:2869
namespace ns_CombatUtilities_CalculateHeadingVector {
extern "C" float sinf_2(float x);
extern "C" float cosf_2(float x);


extern "C" NiPoint3* CombatUtilities_CalculateHeadingVector(float afHeadingAngle, NiPoint3& arHeadingVector)
{
    float s = sinf_2(afHeadingAngle);
    arHeadingVector.x = s;
    float c = cosf_2(afHeadingAngle);
    arHeadingVector.z = 0.0f;
    arHeadingVector.y = c;
    return &arHeadingVector;
}
}   // namespace ns_CombatUtilities_CalculateHeadingVector

// @f4 0x1410b7880  game/ai/combat/CombatUtilities.cpp:2881
namespace ns_CombatUtilities_CalculateHeadingVector_2 {

extern void BSUtilities_RotateVector(NiPoint3*, float, int);

NiPoint3* CombatUtilities_CalculateHeadingVector_2(float afHeadingAngle, float afLookingAngle, NiPoint3& arHeadingVector)
{
    arHeadingVector.y = 1.0f;
    arHeadingVector.z = 0.0f;
    arHeadingVector.x = 0;
    BSUtilities_RotateVector(&arHeadingVector, -afLookingAngle, 0);
    BSUtilities_RotateVector(&arHeadingVector, -afHeadingAngle, 2);
    return &arHeadingVector;
}
}   // namespace ns_CombatUtilities_CalculateHeadingVector_2

// @f4 0x1410b78e0  game/ai/combat/CombatUtilities.cpp:2895
namespace ns_CombatUtilities_CalculateHeadingVector_3 {


void BSUtilities_RotateVector(NiPoint3*, float, unsigned int);
void ActorUtils_ApplyActorRotation(const NiPoint3*, NiPoint3*);

NiPoint3* CombatUtilities_CalculateHeadingVector_3(float afAimHeadingAngle, float afAimLookingAngle, const NiPoint3& arActorRotation, NiPoint3& arHeadingVector)
{
    arHeadingVector.x = 0.0f;
    arHeadingVector.y = 1.0f;
    arHeadingVector.z = 0.0f;
    BSUtilities_RotateVector(&arHeadingVector, -afAimLookingAngle, 0);
    BSUtilities_RotateVector(&arHeadingVector, -afAimHeadingAngle, 2);
    ActorUtils_ApplyActorRotation(&arActorRotation, &arHeadingVector);
    return &arHeadingVector;
}
}   // namespace ns_CombatUtilities_CalculateHeadingVector_3

// @f4 0x1410b7960  game/ai/combat/CombatUtilities.cpp:2907
namespace ns_CombatUtilities_CheckEncounterZoneBoundary {
// Zone object reached from a reference; only its flags byte at +0x32 is read here.
struct BGSEncounterZone
{
    bool HasFlagBit2() const { return (static_cast<uint32_t>(*(reinterpret_cast<const int8_t*>(this) + 0x32)) >> 2) & 1; }
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;  // shared default zone used in place of a missing one

static inline BGSEncounterZone* OrDefault(BGSEncounterZone* zone)
{
    return zone == 0 ? BGSEncounterZone_pNoZone : zone;
}

struct Actor
{
    BGSEncounterZone* TESObjectREFR_GetLocationEncounterZone();
    BGSEncounterZone* TESObjectREFR_GetEncounterZone();
    bool CombatUtilities_CheckEncounterZoneBoundary(BGSEncounterZone* zone);
};

// True when either zone of this reference is the given zone (missing ones count as the default) or has flag bit 2 set.
bool Actor::CombatUtilities_CheckEncounterZoneBoundary(BGSEncounterZone* apDestinationZone)
{
    bool result = false;
    BGSEncounterZone* current = OrDefault(TESObjectREFR_GetLocationEncounterZone());
    if (current == OrDefault(apDestinationZone) || current->HasFlagBit2())
        result = true;
    else
    {
        BGSEncounterZone* other = OrDefault(TESObjectREFR_GetEncounterZone());
        if (other == OrDefault(apDestinationZone) || other->HasFlagBit2())
            result = true;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckEncounterZoneBoundary

// @f4 0x1410b7eb0  game/ai/combat/CombatUtilities.cpp:3048
namespace ns_CombatUtilities_CalculateItemMaxRange {
class Actor;
class TESForm;
struct CombatUtilities_CalculateItemMaxRange_Pair
{
    float first;
    float second;
};

void CombatUtilities_CalculateItemRanges(void* a, void* b, CombatUtilities_CalculateItemMaxRange_Pair* result, void* c);

// Reasoned: the second value of the computed pair.
float CombatUtilities_CalculateItemMaxRange(Actor* apAttacker, void* arItem, TESForm* apSecondaryItem)
{
    CombatUtilities_CalculateItemMaxRange_Pair range = { 0.0f, 0.0f };
    CombatUtilities_CalculateItemRanges(apAttacker, arItem, &range, apSecondaryItem);
    return range.second;
}
}   // namespace ns_CombatUtilities_CalculateItemMaxRange

// @f4 0x1410b8170  game/ai/combat/CombatUtilities.cpp:3141
namespace ns_CombatUtilities_IsOffensiveItem {
// src: modding community
enum ENUM_FORM_ID : int {
    kEnchantment = 0x18,
    kSpell = 0x19,
    kScroll = 0x1A,
    kWeapon = 0x2B,
    kAmmo = 0x2C,
    kShout = 0x7B
};

// src: modding community
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(formType);
    }
};

// src: modding community
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

// src: modding community
class TESBoundObject : public TESForm {
    int16_t boundMinX, boundMinY, boundMinZ;
    int16_t boundMaxX, boundMaxY, boundMaxZ;
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};


// src: modding community
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
    struct EffectList {
        BSTArrayHeapAllocator storage;
        BSTArrayBase entries;
    };

    EffectList effects;

public:
    int32_t hostileCount;
};

class TESWordOfPower;
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

// src: modding community
class BGSMenuDisplayObject {
protected:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

// src: modding community

// src: modding community
class TESDescription {
protected:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t descriptionLength;
    void* descriptionText;
};

// src: RTTI
class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    enum VariationID : int {};

    struct Variation {
        TESWordOfPower* word;
        SpellItem* spell;
        float recoveryTime;
    };

    VariationID GetHighestVariation() const;

    Variation variations[3];
};

// src: modding community
class BGSModelMaterialSwap {
protected:
    virtual ~BGSModelMaterialSwap();

    const char* modelName;
    const void* textures;
    const void* materials;
    const void* addons;
    const void* materialSwap;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class TESIcon {
protected:
    virtual ~TESIcon();

    const char* textureName;
};

// src: modding community
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* formEnchanting;
    uint16_t amount;
};

// src: RTTI
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESEnchantableForm {
public:
    enum WeaponType : uint8_t { kStaff = 8 };

    struct InstanceData {
        const void* attackSound;
        const void* attackSound2D;
        const void* attackLoopSound;
        const void* attackFailSound;
        const void* idleSound;
        const void* equipSound;
        const void* unequipSound;
        const void* blockBashImpactData;
        const void* impactDataSet;
        const void* npcAmmoList;
        const void* ammo;
        const void* equipSlot;
        const void* effect;
        const void* aimModel;
        const void* zoomData;
        const void* rangedData;
        const void* damageTypes;
        const void* keywords;
        const void* materialSwaps;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint32_t : 32;
        uint16_t : 16;
        uint8_t : 8;
        WeaponType weaponType;
    };

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    InstanceData weaponData;
};

class TBO_InstanceData;

// src: PC_PDB_2019 0x1410b8170
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
};

// src: PC_PDB_2019 0x1410b8170
bool CombatUtilities::IsOffensiveItem(const BGSObjectInstance& arItem)
{
    const TESForm* item = arItem.pObject;
    bool isOffensive = false;
    switch (item->GetFormType()) {
    case kEnchantment:
    case kSpell:
    case kScroll:
        isOffensive = static_cast<const MagicItem*>(item)->hostileCount > 0;
        break;
    case kWeapon: {
        const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(item);
        isOffensive = true;
        if (weapon->weaponData.weaponType == TESObjectWEAP::kStaff) {
            const EnchantmentItem* enchantment = weapon->formEnchanting;
            if (!enchantment || enchantment->hostileCount <= 0) {
                isOffensive = false;
            }
        }
        break;
    }
    case kAmmo:
        isOffensive = true;
        break;
    case kShout: {
        const TESShout* shout = static_cast<const TESShout*>(item);
        const SpellItem* spell = shout->variations[shout->GetHighestVariation()].spell;
        if (!spell) {
            isOffensive = false;
        } else {
            isOffensive = spell->hostileCount > 0;
        }
        break;
    }
    }
    return isOffensive;
}
}   // namespace ns_CombatUtilities_IsOffensiveItem

// @f4 0x1410b8260  game/ai/combat/CombatUtilities.cpp:3193
uint8_t CombatUtilities_IsSecondaryItem(uint64_t arItem)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arItem);
    const uint8_t value31 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value31 != 0x2b)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arItem + 0x8);
        if (!(value91 == 0)) {
            const uint32_t value181 = *reinterpret_cast<const uint32_t*>(value91 + 0x110);
            result = (static_cast<uint8_t>((value181 >> 0x17)) & 1);
        } else {
            const uint32_t value301 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
            result = (static_cast<uint8_t>((value301 >> 0x17)) & 1);
        }
    } else {
        result = 0;
    }
    return result;
}

// @f4 0x1410b82a0  game/ai/combat/CombatUtilities.cpp:3244
namespace ns_CombatUtilities_CalculateAttackRange {
class Actor;
class TESObjectREFR;
// addr: 0x1410b82a0
// src: reasoned name -- wrapper passing a zeroed byte and a pointer to arg1 to CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f

void CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(void*, void*, void*, void*);

struct Flag { char c; };

void CombatUtilities_CalculateAttackRange(Actor* apAttacker, TESObjectREFR* apTarget)
{
    Flag flag = {};
    void* ctx = &apAttacker;
    CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(apAttacker, apTarget, &flag, &ctx);
}
}   // namespace ns_CombatUtilities_CalculateAttackRange

// @f4 0x1410b82e0  game/ai/combat/CombatUtilities.cpp:3254
namespace ns_CombatUtilities_CalculateAccurateAttackRange {
class TESObjectREFR;
struct Value
{
    void*  m_pSelf;    // 0x00
    void** m_ppArg2;   // 0x08
};

struct Flag
{
    unsigned char m_uValue;  // 0x00
};

extern "C" float CalculateActorRange_lambda_303410dd_lambda_45b2f58a(void* self, void* arg2, Flag* flag, Value* value);

float CombatUtilities_CalculateAccurateAttackRange(void* self, void* apTarget)
{
    Flag flag = Flag();
    Value value;
    value.m_pSelf = self;
    value.m_ppArg2 = &apTarget;
    return CalculateActorRange_lambda_303410dd_lambda_45b2f58a(self, apTarget, &flag, &value);
}
}   // namespace ns_CombatUtilities_CalculateAccurateAttackRange

// @f4 0x1410b8320  game/ai/combat/CombatUtilities.cpp:3264
namespace ns_CombatUtilities_CalculateMeleeAttackRange {
class Actor;
class TESObjectREFR;
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculateMeleeAttackRange(void* apAttacker, TESObjectREFR* apTarget)
{
    Flag flag = Flag();
    void** p = &apAttacker;
    return CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a(apAttacker, apTarget, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculateMeleeAttackRange

// @f4 0x1410b8360  game/ai/combat/CombatUtilities.cpp:3274
namespace ns_CombatUtilities_CalculatePhysicalAttackRange {
class Actor;
class TESObjectREFR;
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_lambda_563a82c3_lambda_ba5e8452(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculatePhysicalAttackRange(void* apAttacker, TESObjectREFR* apTarget)
{
    Flag flag = Flag();
    void** p = &apAttacker;
    return CalculateActorRange_lambda_563a82c3_lambda_ba5e8452(apAttacker, apTarget, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculatePhysicalAttackRange

// @f4 0x1410b83a0  game/ai/combat/CombatUtilities.cpp:3284
namespace ns_CombatUtilities_CalculatePrimaryAttackRange {
class Actor;
class TESObjectREFR;
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" void CalculateActorRange_lambda_855d791c_lambda_e8bcdb62(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
void CombatUtilities_CalculatePrimaryAttackRange(void* apAttacker, TESObjectREFR* apTarget)
{
    Flag flag = Flag();
    void** p = &apAttacker;
    CalculateActorRange_lambda_855d791c_lambda_e8bcdb62(apAttacker, apTarget, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculatePrimaryAttackRange

// @f4 0x1410b83e0  game/ai/combat/CombatUtilities.cpp:3294
float CalculateActorRange_lambda_275958fa_lambda_d3c7e972(void* apAttacker, void* apTarget, char* arItemFunctor, void*** arRangeFunctor);  // CalculateActorRange<...>  // src: PDB 1.10.155

// CombatUtilities::CalculateItemAttackRange  // src: PDB 1.10.155
float CombatUtilities_CalculateItemAttackRange(void* apAttacker, void* apTarget)
{
    char itemFunctor[1] = {};
    void** rangeFunctor;
    rangeFunctor = &apAttacker;
    return CalculateActorRange_lambda_275958fa_lambda_d3c7e972(apAttacker, apTarget, itemFunctor, &rangeFunctor);
}

// @f4 0x1410b8420  game/ai/combat/CombatUtilities.cpp:3305
class TESWorldSpace;


struct AttackRangeLambda1
{
    bool bFlag;
};

struct AttackRangeLambda2
{
    explicit AttackRangeLambda2(Actor*& arpAttacker) : rpAttacker(arpAttacker) {}

    Actor*& rpAttacker;
};

float CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(Actor* apActor, TESObjectREFR* apTarget, const AttackRangeLambda1& akFirst, const AttackRangeLambda2& akSecond);

struct CheckDistanceProxy
{
    float fDistSq;
    float fRadius;

    CheckDistanceProxy operator+(float afExtra) const
    {
        CheckDistanceProxy res = { fDistSq, fRadius + afExtra };
        return res;
    }

    bool IsWithin() const
    {
        return fDistSq < (fRadius * fRadius);
    }
};

class CombatUtilities
{
public:
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange);
};

// src: PC_PDB_2019 0x1410b8420
bool CombatUtilities::IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange)
{
    bool bResult = false;
    if (apAttacker && apTarget)
    {
        Actor* pAttacker;
        AttackRangeLambda1 firstLambda = {};
        AttackRangeLambda2 secondLambda(pAttacker);
        pAttacker = apAttacker;

        float fRange = CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(apAttacker, apTarget, firstLambda, secondLambda);
        if (fRange > 0.0f)
        {
            BGSWorldLocation kAttackerLocation = apAttacker->GetWorldLocation();
            BGSWorldLocation kTargetLocation = apTarget->GetWorldLocation();
            CheckDistanceProxy proxy = { kAttackerLocation.GetDistanceSquared(kTargetLocation), fRange };
            bResult = (proxy + afAdditionalRange).IsWithin();
        }
    }
    return bResult;
}

// @f4 0x1410b84e0  game/ai/combat/CombatUtilities.cpp:3323
namespace ns_CombatUtilities_CalculateDesiredAttackRange {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class Actor;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda CalculateDesiredAttackRange passes to the equipped item array's ForEach
// (<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76>): the attacker and the range, by reference.
struct FindMinimumItemRange
{
    Actor*& rpAttacker;
    float& rfRange;
};

class EquippedItemArray
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although objects with destructors
    // are alive across these calls, which under /EHsc means they could not throw.
    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& akFunctor) const throw();
};

class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock() const;                // AIProcess::GetEquippedItemArray (not in the map): the array's lock
    EquippedItemArray* GetEquippedItemArray() const throw(); // AIProcess::GetEquippedItemArray (not in the map). Q14: throw() as above
};

class CombatInventory
{
public:
    // fOptimalMaxRange (+0x1b8).
    float QOptimalMaxRange() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x1b8); }
};

class CombatController
{
public:
    // The inventory (+0x50).
    CombatInventory* QInventory() const { return *reinterpret_cast<CombatInventory* const*>(reinterpret_cast<const char*>(this) + 0x50); }
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern float fCombatMaximumRange_uValue_str;       // the longest desired attack range
extern const float real_7f7fffff; // the largest float (FLT_MAX)

class CombatUtilities
{
public:
    static float CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget);
    // Q14: declared throw() for the bytes, as EquippedItemArray::ForEach above.
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1410b84e0
float CombatUtilities::CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget)
{
    float frange = 0.0f;
    frange = real_7f7fffff;
    if (apAttacker->QCombatController())
        return apAttacker->QCombatController()->QInventory()->QOptimalMaxRange();
    {
        AIProcess* pProcess = apAttacker->QCurrentProcess();
        FindMinimumItemRange kFunctor = { apAttacker, frange };
        BSAutoLock<BSSpinLock> kLock(pProcess->GetEquippedItemArrayLock());
        if (EquippedItemArray* pArray = pProcess->GetEquippedItemArray())
            pArray->ForEach(kFunctor);
    }
    frange = frange >= real_7f7fffff ? GetWeaponReach(apAttacker, BGSObjectInstanceT<TESObjectWEAP>(0, 0)) : frange;
    if (frange >= fCombatMaximumRange_uValue_str)
        frange = fCombatMaximumRange_uValue_str;
    frange += GetAttackerTargetExtents(apAttacker, apTarget);
    return frange;
}
}   // namespace ns_CombatUtilities_CalculateDesiredAttackRange

// @f4 0x1410b87a0  game/ai/combat/CombatUtilities.cpp:3397
namespace ns_CombatUtilities_CheckLocationBetween {
// Returns whether the directions from this point to a_first and to a_second are at least 90 degrees apart
// (their dot product is not positive).

struct NiPoint3;

struct __declspec(align(16)) AlignedPoint
{
	AlignedPoint(const NiPoint3& a_point);

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

struct NiPoint3;

struct NiPoint3
{
	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}

	NiPoint3 operator-(const NiPoint3& a_rhs) const { return NiPoint3(x - a_rhs.x, y - a_rhs.y, z - a_rhs.z); }
	bool CombatUtilities_CheckLocationBetween(const NiPoint3& a_first, const NiPoint3& a_second) const;

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

inline AlignedPoint::AlignedPoint(const NiPoint3& a_point) : x(a_point.x), y(a_point.y), z(a_point.z) {}

inline float Dot3(const AlignedPoint& a_lhs, const AlignedPoint& a_rhs)
{
	__m128 product = _mm_mul_ps(_mm_load_ps(&a_lhs.x), _mm_load_ps(&a_rhs.x));
	__m128 shuffled = _mm_shuffle_ps(product, product, 0x99);
	product = _mm_add_ss(product, shuffled);
	shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
	product = _mm_add_ss(product, shuffled);
	return _mm_cvtss_f32(product);
}

bool NiPoint3::CombatUtilities_CheckLocationBetween(const NiPoint3& arStart, const NiPoint3& arEnd) const
{
	AlignedPoint startVec(arStart - *this);
	AlignedPoint endVec(arEnd - *this);
	return !(Dot3(startVec, endVec) > 0.0f);
}
}   // namespace ns_CombatUtilities_CheckLocationBetween

// @f4 0x1410b8840  game/ai/combat/CombatUtilities.cpp:3409
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CheckLocationSide {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatUtilities
{
public:
    static bool CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation);
};

extern NiPoint3 NiPoint3_UNIT_Z;

// src: PC_PDB_2019 0x1410b8840
bool CombatUtilities::CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation)
{
    NiPoint3 diff = arLocation - arStartLocation;
    NiPoint3 side = NiPoint3(
        arVector.y * NiPoint3_UNIT_Z.z - arVector.z * NiPoint3_UNIT_Z.y,
        arVector.z * NiPoint3_UNIT_Z.x - arVector.x * NiPoint3_UNIT_Z.z,
        arVector.x * NiPoint3_UNIT_Z.y - arVector.y * NiPoint3_UNIT_Z.x
    );
    return (diff.x * side.x + diff.y * side.y + diff.z * side.z) > 0.0f;
}
}   // namespace ns_CombatUtilities_CheckLocationSide
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410b8920  game/ai/combat/CombatUtilities.cpp:3418
namespace ns_CombatUtilities_GetCombatDirection {
float fmodf_2(float x, float y);   // fmodf

extern float DEG_45_CombatUtilities;     // bucket width
extern float DEG_360_CombatUtilities;     // period
extern float real_3f000000;     // half
extern float real_3f800000;     // one

int CombatUtilities_GetCombatDirection(float afDirection)
{
    float a = fmodf_2(afDirection + real_3f000000 * DEG_45_CombatUtilities, DEG_360_CombatUtilities);
    if (!(a >= 0.0f))
        a += DEG_360_CombatUtilities;
    float scaled = a / DEG_45_CombatUtilities;
    float whole = (float)(int)scaled;
    if (!(scaled - whole >= 0.0f))
        whole -= real_3f800000;
    return (int)whole;
}
}   // namespace ns_CombatUtilities_GetCombatDirection

// @f4 0x1410b8aa0  game/ai/combat/CombatUtilities.cpp:3440

struct Space;

void  ActorUtils_ApplyActorRotationInverse(Space* space, NiPoint3* point); // converts the point in place
void* CombatUtilities_GetAimAnglesFromVector(const NiPoint3* point, void* first, void* second);

// Converts a copy of the point into the given space and passes it on.
void* CombatUtilities_GetAimAnglesFromVector_2(const NiPoint3& point, Space* space, void* first, void* second)
{
    NiPoint3 local;
    local.x = point.x;
    local.y = point.y;
    local.z = point.z;
    ActorUtils_ApplyActorRotationInverse(space, &local);
    return CombatUtilities_GetAimAnglesFromVector(&local, first, second);
}

// @f4 0x1410b8c70  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatUtilities_lambda_8ed33b06_operator_call {
struct Condition
{
    uint8_t unk00[2];
    uint8_t kind;  // 0x02
    uint8_t flags; // 0x03, bit 0: expected result, bit 7: disabled
};

struct Subject
{
    uint8_t unk00[2];
    uint8_t kind; // 0x02
};

typedef bool (*LocalCheck)(Condition* condition, Subject* subject);

// Check functions, by condition kind and then subject kind.
extern LocalCheck** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Holder
{
    uint32_t CombatUtilities_lambda_8ed33b06_operator_call(Condition* condition);

    Subject* subject; // 0x00
};

// Returns 0 when the condition is enabled and its check gives the expected result, otherwise 1.
uint32_t Holder::CombatUtilities_lambda_8ed33b06_operator_call(Condition* arShape)
{
    if (!(arShape->flags & 0x80))
    {
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->kind][subject->kind](arShape, subject);
        if (result == static_cast<bool>(arShape->flags & 1))
        {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_8ed33b06_operator_call

// @f4 0x1410b8ce0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatUtilities_lambda_99179ca0_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatUtilities_lambda_99179ca0_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatUtilities_lambda_99179ca0_operator_call

// @f4 0x1410b8d50  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatUtilities_lambda_386d6b7f_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatUtilities_lambda_386d6b7f_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatUtilities_lambda_386d6b7f_operator_call

// @f4 0x1410b8dc0  game/ai/AIProcess.h:1380
namespace ns_CombatUtilities_lambda_6d357fe9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatUtilities_lambda_6d357fe9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_6d357fe9_operator_call

// @f4 0x1410b8df0  game/ai/AIProcess.h:1395
namespace ns_CombatUtilities_lambda_04ae16d1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatUtilities_lambda_04ae16d1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_04ae16d1_operator_call

// @f4 0x1410b91a0  game/ai/combat/CombatUtilities.cpp:1596
namespace ns_GetControllingActor {
// src: PC_PDB_2019 0x1410b91a0
// GetControllingActor (Game/AI/Combat/CombatUtilities.cpp): the mount an actor rides controls it,
// otherwise the actor controls itself.


class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const throw();
};

Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? (Actor*)spmount : apActor;
}
}   // namespace ns_GetControllingActor

// @f4 0x1410b9590  game/ai/combat/CombatUtilities.cpp:1942
namespace ns_CombatNavmeshUtilities_CalculateStraightPathDistanceSquared {
uint64_t CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_CombatUtilities();

extern float real_7f7fffff;

float CombatNavmeshUtilities_CalculateStraightPathDistanceSquared(BSPathingLocation* arStartLocation, uint64_t arEndLocation, BSPathingLocation* arIntersection)
{
    const uint64_t callResult1 = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_CombatUtilities();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const float value2 = arStartLocation->Location.x;
        const float value3 = arStartLocation->Location.y;
        const float value4 = arIntersection->Location.y;
        const float value5 = arIntersection->Location.x;
        return (((value3 - value4) * (value3 - value4)) + ((value2 - value5) * (value2 - value5)));
    }
    const float value2 = real_7f7fffff;
    return value2;
}
}   // namespace ns_CombatNavmeshUtilities_CalculateStraightPathDistanceSquared

// @f4 0x1410b9710  game/ai/combat/CombatUtilities.cpp:2470
namespace ns_CombatUtilities_lambda_5d91e673_operator_call {
extern float real_bf800000;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct AvoidNode {
    float x, y, z, radius;
    unsigned char flags;
};

namespace CombatMathUtilities {
class Sphere {
public:
    float x, y, z, radius;
    Sphere(float px, float py, float pz, float pr) : x(px), y(py), z(pz), radius(pr) {}
};
struct ShapeFlags {
    unsigned short a;
    unsigned char b;
    unsigned char c;
};
struct ShapeSetup {
    ShapeFlags flags;
    float bounds[3];
};
template <class T> class SweptShape {
public:
    unsigned short kind;
    unsigned char flagB;
    unsigned char mode;
    ShapeFlags flags;
    T shape;
    float dirX, dirY, dirZ;
    SweptShape(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : kind(0), flagB(mb), mode(2), flags(fl), shape(sh), dirX(dx), dirY(dy), dirZ(dz) {}
};
template <class T> struct ShapeHolder {
    unsigned id;
    SweptShape<T> shape;
    ShapeHolder(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : shape(mb, fl, sh, dx, dy, dz) {}
};
bool CalculateIntersection(const SweptShape<Sphere>& a, const SweptShape<Sphere>& b, float& t);
} // namespace CombatMathUtilities

using CombatMathUtilities::SweptShape;
using CombatMathUtilities::Sphere;
using CombatMathUtilities::ShapeFlags;
using CombatMathUtilities::ShapeSetup;

// src: PC_PDB_2019 0x1410b9710
struct AvoidLambda {
    const SweptShape<Sphere>* self;
    float* nearest;
    unsigned char* result;
    float* minDist;
    float* mult;

    int CombatUtilities_lambda_5d91e673_operator_call(const AvoidNode& arAvoidNode) const;
};

int AvoidLambda::CombatUtilities_lambda_5d91e673_operator_call(const AvoidNode& arAvoidNode) const
    {
        float fintersectionMult = real_bf800000;
        if (arAvoidNode.flags & 1) {
            ShapeSetup f;
            f.flags.a = 0;
            f.flags.b = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
            f.flags.c = 0;
            CombatMathUtilities::ShapeHolder<Sphere> s(CombatMathUtilities_ShapeT_uiShapeType_Sphere, f.flags, Sphere(arAvoidNode.x, arAvoidNode.y, arAvoidNode.z, arAvoidNode.radius),
                                 NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
            if (CombatMathUtilities::CalculateIntersection(*self, s.shape, fintersectionMult)) {

float cur = *nearest; if (fintersectionMult <= cur) cur = fintersectionMult; *nearest = cur;
                *result = (*minDist >= 0.0f && fintersectionMult * *mult >= *minDist) ? 1 : 0;
            }
        }
        return *result != 0;
    }
}   // namespace ns_CombatUtilities_lambda_5d91e673_operator_call

// @f4 0x1410b9880  game/ai/combat/CombatUtilities.cpp:3245
namespace ns_CombatUtilities_lambda_5917634f_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float CombatUtilities_lambda_5917634f_operator_call(ValueHolder** a_holder, void* arItem)
{
	return (*a_holder)->GetFloat(arItem);
}
}   // namespace ns_CombatUtilities_lambda_5917634f_operator_call

// @f4 0x1410b9db0  game/ai/combat/CombatUtilities.cpp:3265
namespace ns_CombatUtilities_lambda_cb0c6d3a_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float CombatUtilities_lambda_cb0c6d3a_operator_call(ValueHolder** a_holder, void* arItem)
{
	return (*a_holder)->GetFloat(arItem);
}
}   // namespace ns_CombatUtilities_lambda_cb0c6d3a_operator_call

// @f4 0x1410ba040  game/ai/combat/CombatUtilities.cpp:3275
namespace ns_CombatUtilities_lambda_ba5e8452_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float CombatUtilities_lambda_ba5e8452_operator_call(ValueHolder** a_holder, void* arItem)
{
	return (*a_holder)->GetFloat(arItem);
}
}   // namespace ns_CombatUtilities_lambda_ba5e8452_operator_call

// @f4 0x1410ba260  game/ai/combat/CombatUtilities.cpp:3285
namespace ns_CombatUtilities_lambda_855d791c_operator_call {

class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        bool IsFlag23Set() const { return (flags >> 23) & 1; }

        char pad000[0x110];
        uint32_t flags;  // 110
        char pad114[0x137 - 0x114];
        uint8_t type;  // 137
    };

    char pad01B[0x198 - 0x1B];
    InstanceData weaponData;  // 198
};

class BGSObjectInstance
{
public:
    TESForm* object;                 // 00
    TBO_InstanceData* instanceData;  // 08
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& instance);
};

bool CombatUtilities_lambda_855d791c_operator_call(void* owner, const BGSObjectInstance& arItem)
{
    if (CombatUtilities::IsOffensiveItem(arItem)) {
        TESForm* object = arItem.object;
        if (object->formType == 0x2B) {
            TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(object);
            uint8_t type = weapon->weaponData.type;
            if (type == 10 || type == 11) {
                return false;
            }
            bool flagSet =
                arItem.instanceData
                    ? reinterpret_cast<const TESObjectWEAP::InstanceData*>(arItem.instanceData)->IsFlag23Set()
                    : weapon->weaponData.IsFlag23Set();
            if (flagSet) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_CombatUtilities_lambda_855d791c_operator_call

// @f4 0x1410ba2d0  game/ai/combat/CombatUtilities.cpp:3285
namespace ns_CombatUtilities_lambda_855d791c_helper_func_cdecl {
struct Flags
{
	uint32_t low : 23;
	uint32_t bit23 : 1;
	uint32_t high : 8;
};

struct Base
{
	char pad00[0x1a];
	uint8_t type;			// 0x1a
};

struct Form : Base
{
	char pad1b[0x2a8 - 0x1b];
	uint32_t flags;			// 0x2a8
	char pad2ac[0x2cf - 0x2ac];
	uint8_t kind;			// 0x2cf
};

struct Other
{
	char pad00[0x110];
	uint32_t flags;			// 0x110
};

struct BGSObjectInstance
{
	Form* pObject;	// 0x00
	Other* other;	// 0x08

	bool CombatUtilities_IsOffensiveItem();
	bool CombatUtilities_lambda_855d791c_helper_func_cdecl();
};

static inline bool Flag(uint32_t flags)
{
	return (flags >> 23) & 1;
}

bool BGSObjectInstance::CombatUtilities_lambda_855d791c_helper_func_cdecl()
{
	if (CombatUtilities_IsOffensiveItem())
	{
		Form* f = pObject;
		if (f->type != 0x2b || ((uint8_t)(f->kind - 10) > 1 && !(other ? Flag(other->flags) : Flag(f->flags))))
			return true;
	}
	return false;
}
}   // namespace ns_CombatUtilities_lambda_855d791c_helper_func_cdecl

// @f4 0x1410ba350  game/ai/combat/CombatUtilities.cpp:3285
namespace ns_CombatUtilities_lambda_e8bcdb62_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float CombatUtilities_lambda_e8bcdb62_operator_call(ValueHolder** a_holder, void* arItem)
{
	return (*a_holder)->GetFloat(arItem);
}
}   // namespace ns_CombatUtilities_lambda_e8bcdb62_operator_call

// @f4 0x1410ba610  game/ai/combat/CombatUtilities.cpp:3295
namespace ns_CombatUtilities_lambda_275958fa_operator_call {
struct ItemForm;

struct ItemFormDispatch
{
    void* formMethods[46];
    bool (*isUsable)(ItemForm* form);
};

struct ItemForm
{
    ItemFormDispatch* dispatch;
    uint64_t formFlags;
    uint32_t formId;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct ValuedItem : ItemForm
{
    uint8_t itemData[0x90];
    int32_t value;
};

struct LinkedItem : ItemForm
{
    uint8_t itemData[0xb0];
    ValuedItem* item;
    uint8_t itemProperties[0x1f7];
    uint8_t itemClass;
};

struct ItemVariant
{
    ValuedItem* item;
    void* conditions;
    uint64_t flags;
};

struct VariantItem : ItemForm
{
    uint8_t itemData[0x50];
    ItemVariant variants[3];
};

int32_t TESShout_GetHighestVariation(VariantItem* form);

struct ItemFilter
{
    bool CombatUtilities_lambda_275958fa_operator_call(ItemForm* const& candidate);
};

__forceinline bool HasValue(ItemForm* form)
{
    int type = form->type;
    switch (type)
    {
    case 0x18:
    case 0x19:
    case 0x1a:
        return static_cast<ValuedItem*>(form)->value > 0;

    case 0x2b:
    {
        LinkedItem* linked = static_cast<LinkedItem*>(form);
        if (linked->itemClass != 8)
            return true;
        if (!linked->item)
            return false;
        if (linked->item->value > 0)
            return true;
        return false;
    }

    case 0x2c:
        return true;

    case 0x7b:
    {
        VariantItem* variant = static_cast<VariantItem*>(form);
        ValuedItem* item = variant->variants[TESShout_GetHighestVariation(variant)].item;
        if (!item)
            return false;
        return item->value > 0;
    }
    }
    return false;
}

bool ItemFilter::CombatUtilities_lambda_275958fa_operator_call(ItemForm* const& arItem)
{
    if (!arItem->dispatch->isUsable(arItem))
        return false;
    if (!HasValue(arItem))
        return false;
    return true;
}
}   // namespace ns_CombatUtilities_lambda_275958fa_operator_call

// @f4 0x1410ba6e0  game/ai/combat/CombatUtilities.cpp:3295
namespace ns_CombatUtilities_lambda_d3c7e972_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float CombatUtilities_lambda_d3c7e972_operator_call(ValueHolder** a_holder, void* arItem)
{
	return (*a_holder)->GetFloat(arItem);
}
}   // namespace ns_CombatUtilities_lambda_d3c7e972_operator_call

// @f4 0x1410ba990  game/ai/combat/CombatUtilities.cpp:3333
namespace ns_CombatUtilities_lambda_e3ac6f6d_operator_call {
// addr: 0x1410ba990
// src: public symbol name, PC_PDB_2019 0x1410ba990
// CombatUtilities.cpp, lambda over the equipped items: operator()(arEquippedItem)

class Actor;
class TESForm;
class BGSObjectInstance;

// CombatRange
struct LocalCombatRange
{
    float fMin;
    float fMax;
};

// CombatUtilities::IsOffensiveItem
bool CombatUtilities_IsOffensiveItem(const BGSObjectInstance& arItem);
// CombatUtilities::CalculateItemRanges
void CombatUtilities_CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, LocalCombatRange& arRange, TESForm* apAmmo);

extern float real_7f7fffff;

// Captures of the lambda, both by reference.
struct Lambda
{
    Actor** ppActor;
    float* pfMinRange;

    static float GetMaxItemRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        LocalCombatRange range = { 0.0f, 0.0f };
        CombatUtilities_CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMax;
    }

    int CombatUtilities_lambda_e3ac6f6d_operator_call(const BGSObjectInstance& arEquippedItem);
};

int Lambda::CombatUtilities_lambda_e3ac6f6d_operator_call(const BGSObjectInstance& arEquippedItem)
{
    float fRange;
    if (CombatUtilities_IsOffensiveItem(arEquippedItem)) {
        fRange = GetMaxItemRange(*ppActor, arEquippedItem);
    } else {
        fRange = real_7f7fffff;
    }
    float* pfMin = pfMinRange;
    *pfMin = !(*pfMin >= fRange) ? *pfMin : fRange;
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_e3ac6f6d_operator_call

// @f4 0x1410baa30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatUtilities_lambda_bb16ea95_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatUtilities_lambda_bb16ea95_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatUtilities_lambda_bb16ea95_operator_call

// @f4 0x1410baab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatUtilities_lambda_2d362a1e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatUtilities_lambda_2d362a1e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatUtilities_lambda_2d362a1e_operator_call

// @f4 0x1410bab30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatUtilities_lambda_0be706ab_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatUtilities_lambda_0be706ab_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatUtilities_lambda_0be706ab_operator_call

// @f4 0x1410babc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_e283d843_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatUtilities_lambda_e283d843_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatUtilities_lambda_e283d843_operator_call

// @f4 0x1410bac10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_e283d843_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatUtilities_lambda_e283d843_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatUtilities_lambda_e283d843_helper_func_cdecl

// @f4 0x1410bac90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_91229bb5_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatUtilities_lambda_91229bb5_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatUtilities_lambda_91229bb5_operator_call

// @f4 0x1410bacb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_91229bb5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatUtilities_lambda_91229bb5_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatUtilities_lambda_91229bb5_helper_func_cdecl

// @f4 0x1410bad00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_a0d8056c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatUtilities_lambda_a0d8056c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatUtilities_lambda_a0d8056c_operator_call

// @f4 0x1410bad50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatUtilities_lambda_a0d8056c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatUtilities_lambda_a0d8056c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatUtilities_lambda_a0d8056c_helper_func_cdecl

// @f4 0x1410bae10  game/ai/AIProcess.h:1441
namespace ns_CombatUtilities_lambda_03cb7385_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatUtilities_lambda_03cb7385_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_03cb7385_operator_call

// @f4 0x1410bae50  game/ai/AIProcess.h:1453
namespace ns_CombatUtilities_lambda_29aff850_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatUtilities_lambda_29aff850_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_29aff850_operator_call

// @f4 0x1410baf70  game/ai/movement/StaticAvoidNodeManager.h:143
namespace ns_CombatUtilities_lambda_89419d57_operator_call {
// addr: 0x1410baf70
// src: PC_PDB_2019 0x1410baf70
// src: public symbol name, PC_PDB_2019 0x1410baf70
// src: reasoned from the code, the element stride and the capture layout

// One element of the avoid node array (20 bytes).
struct AvoidNode { char data[0x14]; };

// The array iterates through a small iterator that wraps the element pointer.
struct AvoidNodeArray {
    AvoidNode* pData;
    unsigned long long uiCapacity;
    unsigned int uiSize;

    struct Iterator {
        const AvoidNode* p;
        Iterator(const AvoidNode* a) : p(a) {}
        const AvoidNode& operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
        bool operator!=(const Iterator& o) const { return p != o.p; }
    };

    Iterator begin() const
    {
        const AvoidNode* p = 0;
        if (uiSize) p = pData;
        return Iterator(p);
    }
    Iterator end() const
    {
        const AvoidNode* p = 0;
        if (uiSize) p = pData + uiSize;
        return Iterator(p);
    }
};

// The captured context, an 8-byte value passed by value.
struct Context { void* p; };

int CombatUtilities_lambda_5d91e673_operator_call(Context aContext, const AvoidNode* apNode);

// <lambda_89419d5786a1edd332e79ab979e6da1c>: captures the result by pointer and the context by value.
struct Lambda {
    int* pResult;
    Context context;
    int CombatUtilities_lambda_89419d57_operator_call(void* __formal, const AvoidNodeArray* apAvoidNodeArray) const;
};

int Lambda::CombatUtilities_lambda_89419d57_operator_call(void* __formal, const AvoidNodeArray* apAvoidNodeArray) const
{
    Context c = context;
    int result = 1;
    for (const AvoidNode& node : *apAvoidNodeArray) {
        result = CombatUtilities_lambda_5d91e673_operator_call(c, &node);
        if (result != 1) break;
    }
    *pResult = result;
    return *pResult;
}
}   // namespace ns_CombatUtilities_lambda_89419d57_operator_call

// @f4 0x1410bb0b0  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_584bb344_operator_call {
class Actor;
class TESObjectREFR;
class TESForm;
class BGSObjectInstance;

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static float CalculateItemAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstance& arItem, TESForm* apAmmo);
};

struct RangeContext
{
    Actor* pActor;
    TESObjectREFR** ppTarget;
};

struct MaxRangeFunctor
{
    void* unused;
    RangeContext* pContext;
    float* pMaxRange;

    int operator()(const BGSObjectInstance& arEquippedItem) const;
};

// src: PC_PDB_2019 0x1410bb0b0
int MaxRangeFunctor::operator()(const BGSObjectInstance& arEquippedItem) const
{
    if (CombatUtilities::IsOffensiveItem(arEquippedItem))
    {
        float range = CombatUtilities::CalculateItemAccurateRange(*pContext->pActor, *pContext->ppTarget, arEquippedItem, 0);
        float cur = *pMaxRange;
        *pMaxRange = cur > range ? cur : range;
    }
    return 1;
}
}   // namespace ns_CombatUtilities_lambda_584bb344_operator_call

// @f4 0x1410bb130  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_287b762c_operator_call {
struct Form
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x2cf - 0x1b];
    signed char kind;       // 0x2cf
};

struct Range
{
    float lo;
    float hi;
};

struct Inner { void* first; };
struct Middle { Inner* inner; };

void CombatUtilities_CalculateItemRanges(void* a, Form** form, Range* out, int flags);

class Visitor
{
public:
    char pad00[8];
    Inner** source;      // 0x08
    float* maxValue;                // 0x10

    int CombatUtilities_lambda_287b762c_operator_call(Form** form);
};

int Visitor::CombatUtilities_lambda_287b762c_operator_call(Form** form)
{
    Form* f = *form;
    if (f->type == 0x2b && (unsigned)(f->kind + 1) <= 7)
    {
        Inner* in = *source;
        Range r; r.lo = 0.0f; r.hi = 0.0f;
        CombatUtilities_CalculateItemRanges(in->first, form, &r, 0);
        float v = r.hi;
        float cur = *maxValue;
        if (!(cur > v))
            cur = v;
        *maxValue = cur;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_287b762c_operator_call

// @f4 0x1410bb1c0  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_a25b16e5_operator_call {
extern "C" void CombatUtilities_CalculateItemRanges(void* a, void* b, void* out, uint32_t flags);

struct Cls {
    uint8_t unk00[8];
    void** unk08;
    float* unk10;
};

extern "C" int CombatUtilities_lambda_a25b16e5_operator_call(Cls* self, void** param)
{
    uint8_t* rax = static_cast<uint8_t*>(*param);
    if (rax[0x1a] == 0x2b && rax[0x2cf] != 8) {
        void** p = self->unk08;
        void* rcx = *p;
        uint64_t local = 0;
        rcx = *static_cast<void**>(rcx);
        CombatUtilities_CalculateItemRanges(rcx, param, &local, 0);
        float* out = self->unk10;
        float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
        float xmm0 = *out;
        if (!(xmm0 > xmm1)) {
            xmm0 = xmm1;
        }
        *out = xmm0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_a25b16e5_operator_call

// @f4 0x1410bb250  game/ai/combat/CombatUtilities.cpp:3218
namespace ns_CombatUtilities_lambda_3a5c52fb_operator_call {

class TBO_InstanceData
{
	public:
		uint8_t unk000[0x110];   // 000
};

class TESObjectWEAP : public TESForm
{
	public:
		class InstanceData : public TBO_InstanceData
		{
			public:
				uint32_t uiFlags;           // 110
				uint8_t unk114[0x23];       // 114
				uint8_t eType;              // 137
		};

		uint8_t unk020[0x178];   // 020
		InstanceData weaponData; // 198
};

class BGSObjectInstance
{
	public:
		TESForm* pObject;                 // 00
		TBO_InstanceData* pInstanceData;  // 08
};

class BGSEquippedItem
{
	public:
		BGSObjectInstance item;   // 00
};

class CombatRange
{
	public:
		CombatRange() : fMinRange( 0.0f ), fMaxRange( 0.0f ) {}

		float fMinRange;   // 0
		float fMaxRange;   // 4
};

class CombatUtilities
{
	public:
		static bool IsOffensiveItem( const BGSObjectInstance& arInstance );
		static void CalculateItemRanges( Actor* apActor, const BGSObjectInstance& arInstance, CombatRange& arRange, TESForm* apAmmo );
};

// What the lambda's captured reference points at: its first member is the actor.
struct CombatActorRef
{
	Actor* pActor;   // 00
};

// The closure of <lambda_3a5c52fbee94af996709c5742eba377f> (CombatUtilities.cpp).
struct ItemRangeClosure
{
	void* unk00;                 // 00
	CombatActorRef** ppOwner;    // 08
	float* pfMaxRange;           // 10

	int CombatUtilities_lambda_3a5c52fb_operator_call( const BGSEquippedItem& arEquippedItem ) const;
};

inline bool IsWeaponExcluded( const TESObjectWEAP* apWeapon, const BGSObjectInstance& arInstance )
{
	if ( (uint8_t)( apWeapon->weaponData.eType - 10 ) <= 1 )
	{
		return true;
	}
	return arInstance.pInstanceData ? ( ( static_cast<const TESObjectWEAP::InstanceData*>( arInstance.pInstanceData )->uiFlags >> 23 ) & 1 ) != 0
	                                : ( ( apWeapon->weaponData.uiFlags >> 23 ) & 1 ) != 0;
}

// src: PC_PDB_2019 0x1410bb250
// <lambda_3a5c52fbee94af996709c5742eba377f>::operator()( arEquippedItem ): a lambda has no nameable type, so the
// body is written as a function taking its closure.
// The longest range the actor reaches with the item.
static __forceinline float GetItemMaxRange( Actor* apActor, const BGSObjectInstance& arInstance )
{
	CombatRange range;
	CombatUtilities::CalculateItemRanges( apActor, arInstance, range, 0 );
	return range.fMaxRange;
}

int ItemRangeClosure::CombatUtilities_lambda_3a5c52fb_operator_call( const BGSEquippedItem& arEquippedItem ) const
{
	const ItemRangeClosure* pSelf = this;
	const BGSEquippedItem* const& rpItem = &arEquippedItem;
	if ( CombatUtilities::IsOffensiveItem( rpItem->item ) )
	{
		TESForm* pObject = rpItem->item.pObject;
		if ( pObject->cFormType == 0x2b )
		{
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>( pObject );
			if ( IsWeaponExcluded( pWeapon, rpItem->item ) )
			{
				return BSContainer::Continue;
			}
		}
		CombatActorRef* pOwner = *pSelf->ppOwner;
		float fRange = GetItemMaxRange( pOwner->pActor, rpItem->item );
		float& rfMax = *pSelf->pfMaxRange;
		rfMax = rfMax > fRange ? rfMax : fRange;
	}
	return BSContainer::Continue;
}
}   // namespace ns_CombatUtilities_lambda_3a5c52fb_operator_call

// @f4 0x1410bb3d0  game/ai/AIProcess.h:1441
namespace ns_CombatUtilities_lambda_b2c66f69_operator_call {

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

uint32_t CombatUtilities_lambda_b2c66f69_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatUtilities_lambda_b2c66f69_operator_call

// @f4 0x1410bb570  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BSFastNavmeshEdgeHandle {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
 ScrapHeap* pScrapHeap;
 void* pBuffer;
 unsigned int uiAllocSize;
};
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh;
 unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
 int iEdgeIndex;
 BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& h):BSFastNavmeshTriHandle(h),iEdgeIndex(h.iEdgeIndex) {}
};
template<class A,class B> struct BSTTuple {
 A first; B second;
 BSTTuple(A a,B b):first(a),second(b) {}
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
 template<class A,class B> unsigned int Add(A aP0,B aP1);
};
typedef BSTTuple<BSFastNavmeshEdgeHandle,float> EdgeCost;
// src: PC_PDB_2019 0x1410bb570
template<> template<>
unsigned int BSTArray<EdgeCost,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>(BSFastNavmeshEdgeHandle aP0,float aP1) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(EdgeCost));
 if(index!=~0u) {
  BSFastNavmeshEdgeHandle handle(aP0);
  new (static_cast<EdgeCost*>(pBuffer)+index) EdgeCost(handle,aP1);
 }
 return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BSFastNavmeshEdgeHandle

// @f4 0x1410bb5f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_LineSegment {
// src: PC_PDB_2019 0x1410bb5f0

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class LineSegment
{
public:
    LineSegment(const LineSegment& aSrc)
        : Start(aSrc.Start), Vector(aSrc.Vector), fSquaredLength(aSrc.fSquaredLength) {}

    NiPoint3 Start;         // 0x00
    NiPoint3 Vector;        // 0x0c
    float fSquaredLength;   // 0x18
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;        // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return data; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aP0, V aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aP0, aP1);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x18
};

typedef BSTTuple<LineSegment, float> SegmentFloatPair;
typedef BSTArray<SegmentFloatPair, BSScrapArrayAllocator> SegmentFloatArray;

template unsigned int SegmentFloatArray::Add<LineSegment, float>(LineSegment aFirst, float aSecond);
}   // namespace ns_BSTArray_Add_LineSegment

// @f4 0x1410bb6b0  bscore/bstarrayalg.h:381
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;
    BSFastNavmeshEdgeHandle* data;
    unsigned int cap;
    unsigned int pad;
};

struct LocalBSTArray : public BSScrapArrayAllocator
{
    unsigned int size;
    unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const BSFastNavmeshEdgeHandle& v);
};

unsigned int AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator(LocalBSTArray& arArray, const BSFastNavmeshEdgeHandle& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(arValue);
    return r;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator

// @f4 0x1410bb720  bscore/bstarrayalg.h:381
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;
    BSFastNavmeshEdgeHandle* data;
    unsigned int cap;
    unsigned int pad;
};

struct LocalBSTArray : public BSScrapArrayAllocator
{
    unsigned int size;
    unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const BSFastNavmeshEdgeHandle& v);
};

unsigned int AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator(LocalBSTArray& arArray, const BSFastNavmeshEdgeHandle& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(arValue);
    return r;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator

// @f4 0x1410bb790  bscore/bstarrayalg.h:381
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_a324ea0d_BSScrapArrayAllocator {


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

typedef struct {
    bool operator()(const BSFastNavmeshEdgeHandle& a, const BSFastNavmeshEdgeHandle& b) const {
        return a == b;
    }
} Functor;

template <class T, class Allocator, class Predicate>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}

// src: PC_PDB_2019 0x1410bb790
template <class T, class Predicate, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = Find(arArray, arValue, arFunctor);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}

template unsigned int AddUnique<BSFastNavmeshEdgeHandle, Functor, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
    const BSFastNavmeshEdgeHandle& arValue,
    const Functor& arFunctor
);
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_a324ea0d_BSScrapArrayAllocator

// @f4 0x1410bb800  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight across the navmesh: blocked by edges of extra-info type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckNavmeshLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1 && edgeType != 2;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter

// @f4 0x1410bbc60  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_CheckPathingLineOfSightFilter {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight for combat pathing: blocked by edges of extra-info type 1.  src: modding community (Buffout 4 PDB)
struct CheckPathingLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckPathingLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckPathingLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CheckPathingLineOfSightFilter

// @f4 0x1410bc0c0  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// The standard rules of combat pathing for crossing navmesh edges.  src: modding community (Buffout 4 PDB)
class CombatPathingSearchPolicyStandard {
public:
    // CombatPathingSearchPolicyStandard::CanCrossEdge  // src: modding community (Buffout 4 PDB)
    bool CanCrossEdge(BSFastNavmeshEdgeHandle& from, BSFastNavmeshEdgeHandle& to);
};

namespace CombatNavmeshUtilities {
// Line of sight along a straight path: the edge must be crossable by the standard pathing rules, and not of extra-info
// type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckStraightPathLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return searchPolicy.CanCrossEdge(from, to) && edgeType != 1 && edgeType != 2;
    }

    CombatPathingSearchPolicyStandard searchPolicy;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter

// @f4 0x1410bc550  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_Actor_TESObjectREFR {
void  TESObjectREFR_GetWorldLocation(void* reference, NiPoint3* position); // fills the reference's position (callers give it 24 bytes)
float BGSWorldLocation_GetDistanceSquared(const NiPoint3* a, const NiPoint3* b); // distance

// src: reasoned (a float result with a type word)
struct FloatResult
{
    FloatResult(float v)
    {
        type = 0;
        value = v;
    }

    float    value; // 0x00
    uint32_t type;  // 0x04
};

// The distance between the two references.
FloatResult CombatUtilities_CheckDistance_Actor_TESObjectREFR(void* const* arArg1, void* const* arArg2)
{
    void* second = *arArg2;
    NiPoint3 pa[2];
    TESObjectREFR_GetWorldLocation(*arArg1, pa);
    NiPoint3 pb[2];
    TESObjectREFR_GetWorldLocation(second, pb);
    return FloatResult(BGSWorldLocation_GetDistanceSquared(pa, pb));
}
}   // namespace ns_CombatUtilities_CheckDistance_Actor_TESObjectREFR

// @f4 0x1410bc660  game/ai/combat/CombatUtilities.cpp:1894
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t TriangleFlags;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, TriangleFlags, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, TriangleFlags, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};


class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    struct CheckNavmeshLineOfSightFilter {};
}

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc660
    template<>
    bool CheckNavmeshLineOfSight<CheckNavmeshLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckNavmeshLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation

// @f4 0x1410bc810  game/ai/combat/CombatUtilities.cpp:1894
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t TriangleFlags;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, TriangleFlags, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, TriangleFlags, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};


class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    struct CheckPathingLineOfSightFilter {};
}

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc810
    template<>
    bool CheckNavmeshLineOfSight<CheckPathingLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckPathingLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation

// @f4 0x1410bc910  game/ai/combat/CombatUtilities.cpp:1917
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_CombatUtilities {
struct NavmeshInfo;
struct Navmesh;
struct NavmeshReference;
struct NavmeshQueryFilter;

struct NavmeshQueryResult
{
    NavmeshInfo* meshInfo;
    uint16_t triangle;
    NavmeshReference* meshReference;
    Point3 point;
};


bool BSPathingLocation_ResolveNavMeshInfo(const BSPathingLocation* start);
bool BSPathingLocation_HasNavMeshData(const BSPathingLocation* start);
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_BSFastNavmeshEdgeLocation(const BSPathingLocation* start, const Point3* target, NavmeshQueryResult* result, const NavmeshQueryFilter* filter);
Navmesh* BSNavmesh_QNavmeshInfo(NavmeshInfo* meshInfo);
BSPathingLocation* BSPathingLocation_ctor_ushort(BSPathingLocation* position, const Point3* point, Navmesh* mesh, uint16_t triangle);
void BSPathingLocation_operator_assign(BSPathingLocation* output, const BSPathingLocation* position);
void BSPathingLocation_dtor(BSPathingLocation* position);

bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_CombatUtilities(const BSPathingLocation* arStartLocation, const Point3* arEndLocation, BSPathingLocation* arIntersection, const NavmeshQueryFilter* arFilter)
{
    if (BSPathingLocation_ResolveNavMeshInfo(arStartLocation) && BSPathingLocation_HasNavMeshData(arStartLocation))
    {
        NavmeshQueryResult intersectionEdgeLocation;
        const bool reachedTarget = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_BSFastNavmeshEdgeLocation(arStartLocation, arEndLocation, &intersectionEdgeLocation, arFilter);
        Navmesh* mesh = BSNavmesh_QNavmeshInfo(intersectionEdgeLocation.meshInfo);
        BSPathingLocation position;
        BSPathingLocation_operator_assign(arIntersection, BSPathingLocation_ctor_ushort(&position, &intersectionEdgeLocation.point, mesh, intersectionEdgeLocation.triangle));
        BSPathingLocation_dtor(&position);
        return reachedTarget;
    }

    BSPathingLocation_operator_assign(arIntersection, arStartLocation);
    return false;
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_CombatUtilities

// @f4 0x1410bc9c0  game/ai/combat/CombatUtilities.cpp:1894
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_BSFastNavmeshEdgeLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t TriangleFlags;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, TriangleFlags, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, TriangleFlags, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};


class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    class CheckStraightPathLineOfSightFilter {};
}

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc9c0
    template<>
    bool CheckNavmeshLineOfSight<CheckStraightPathLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckStraightPathLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckStraightPathLineOfSightFilter_BSFastNavmeshEdgeLocation

// @f4 0x1410bcac0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeHandle_float {
class ScrapHeap;
struct BSFastNavmeshTriangleHandle {
    const NavMeshInfo* mesh;
    unsigned short triangle;
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& other)
        : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle surface;
    unsigned edge;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x1410bcac0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, BSFastNavmeshEdgeHandle, float);
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshEdgeHandle_float

// @f4 0x1410bcbe0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_LineSegment {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 origin, direction;
    float length;
};
}
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& left, const B& right) : first(left), second(right) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410bcbe0
void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::LineSegment aP0, float aP1)
{
    BSTTuple<CombatMathUtilities::LineSegment, float>* next = static_cast<BSTTuple<CombatMathUtilities::LineSegment, float>*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSTTuple<CombatMathUtilities::LineSegment, float>(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_LineSegment

// @f4 0x1410bcdd0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_733afe3c {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgePredicateB
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgePredicateB, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgePredicateB&);
}   // namespace ns_Find_lambda_733afe3c

// @f4 0x1410bce30  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_8437e6a0 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgeFunctor
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgeFunctor, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgeFunctor&);
}   // namespace ns_Find_lambda_8437e6a0

// @f4 0x1410bce90  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_a324ea0d {
// A scratched array allocator base.  src: PC_PDB_2019 type
struct BSScrapArrayAllocator {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    T* m_pData;                  // +0x08
    uint32_t m_uiField10;        // +0x10
    uint32_t m_uiField14;        // +0x14
    BSTArrayBase m_Base;         // +0x18

    unsigned int GetSize() const { return m_Base.size; }
    const T& operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    uint64_t m_uData0;   // +0x00
    uint16_t m_uData1;   // +0x08
    uint8_t m_pad00a[6];
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;      // +0x10
    uint8_t m_pad014[4];
};

// The comparator the template is instantiated with.  src: reasoned name
struct EdgeEqual {
    bool operator()(const BSFastNavmeshEdgeHandle& arLeft,
                    const BSFastNavmeshEdgeHandle& arRight) const
    {
        return arLeft.m_uData0 == arRight.m_uData0 && arLeft.m_uData1 == arRight.m_uData1;
    }
};

// Finds the first element at or after aiStartIndex that satisfies arFunctor,
// returning -1 when there is none.
unsigned int Find_lambda_a324ea0d(const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           const BSFastNavmeshEdgeHandle& arValue,
                           unsigned int aiStartIndex,
                           const EdgeEqual& arFunctor)
{
    unsigned int result = (unsigned int)-1;

    for (unsigned int i = aiStartIndex;
         i < arArray.GetSize() && result == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            result = i;
    }

    return result;
}
}   // namespace ns_Find_lambda_a324ea0d

// @f4 0x1410bcef0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c {

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    TBO_InstanceData* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is -1 to 6.
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(EntryArray& a_array, const Functor& functor)
{
    for (Entry& entry : a_array) {
        Form* form = reinterpret_cast<Form*>(entry.item.object);
        if (form->formType == 0x2b) {
            switch (form->GetLevel()) {
            case -1:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                Actor** const actor = *functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *functor.best;
                best = best > range.maxRange ? best : range.maxRange;
                break;
            }
            default:
                break;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c

// @f4 0x1410bcfa0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2f4071ce {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct EquippedItemObject
{
    uint8_t unk00[0x1A];
    uint8_t cFormType;
    uint8_t unk1B[0x2B4];
    int8_t cAnimType;
};

struct EquippedItem
{
    EquippedItemObject* pObject;
    uint64_t Item_spInstanceData_pPtr;
    uint64_t pEquipSlot;
    uint64_t unk18;
    uint64_t spData_m_pObject;
};

struct OuterCapture
{
    bool* pbFound;
};

struct lambda_2f4071ce1e7aa93fe795c979d4586da5
{
    const uint8_t* pcFormType;
    OuterCapture* const* ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            OuterCapture* pOuter = *ppOuter;
            bool bMatch = false;
            int32_t iType = arItem.pObject->cAnimType;
            if (iType >= -1 && iType <= 6)
            {
                bMatch = true;
            }
            *pOuter->pbFound = bMatch;
            return *pOuter->pbFound ? BSContainer::kStop : BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

// src: PC_PDB_2019 0x1410bcfa0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<lambda_2f4071ce1e7aa93fe795c979d4586da5>(
    const lambda_2f4071ce1e7aa93fe795c979d4586da5& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const EquippedItem* pIter = begin();
    const EquippedItem* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2f4071ce

// @f4 0x1410bd040  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t CombatUtilities_lambda_3a5c52fb_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatUtilities_lambda_3a5c52fb_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb

// @f4 0x1410bd150  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344 {
class TESFile;

// src: modding community (form header and weapon form identifier)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType : uint8_t {
        Weapon = 0x2B
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: reasoned name (partial layout through the base weapon's animation type)
class TESObjectWEAP : public TESForm {
public:
    // Unmapped weapon form components and default instance data.
    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t : 32;
    uint16_t : 16;
    uint8_t : 8;
    // src: reasoned name (weapon types accepted by the gun range calculation)
    enum WeaponType : uint8_t {
        Gun = 7,
        AlternateGun = 9
    };
    WeaponType weaponType;

    bool IsRangedGun() const
    {
        return weaponType == Gun || weaponType == AlternateGun;
    }
};

// src: modding community (object and instance-data pair)
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x1412403e0
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

// src: reasoned name (an object instance stored with its equipment metadata)
class EquippedItem {
public:
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equipData;
};

// src: reasoned name (minimum and maximum distances calculated together)
class CombatRange {
public:
    float minRange;
    float maxRange;

    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

// src: PC_PDB_2019 0x1410b8170
// src: PC_PDB_2019 0x1410b7a30
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range,
        TESForm* ammunition);
};

// src: PC_PDB_2019 0x1412403e0
class CombatAIFormulas {
public:
    static float CalcRangedGunAccurateRange(Actor& actor, TESObjectREFR* target,
        const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

extern const float real_7f7fffff;

namespace BSContainer {
    // src: reasoned name (completion result of a full traversal)
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: reasoned name (captured actor, target and accumulated range)
struct AttackRangeContext {
    Actor& actor;
    TESObjectREFR*& target;
};

// src: reasoned name (tracks the longest accurate range across equipped items)
struct AccurateAttackRangeVisitor {
    const void* visitContext;
    const AttackRangeContext& context;
    float& maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& item = equipped.item;
        if (CombatUtilities::IsOffensiveItem(item)) {
            const AttackRangeContext& attack = context;
            TESObjectREFR* target = attack.target;
            Actor& actor = attack.actor;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(&actor, item, range, nullptr);

            float itemRange = range.maxRange;
            const TESForm* object = item.object;
            float accurateRange = object && object->formType == TESForm::Weapon &&
                    static_cast<const TESObjectWEAP*>(object)->IsRangedGun()
                ? CombatAIFormulas::CalcRangedGunAccurateRange(actor, target,
                      static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item))
                : real_7f7fffff;
            if (itemRange >= accurateRange)
                itemRange = accurateRange;
            maxRange = maxRange > itemRange ? maxRange : itemRange;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1410bd150
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <>
template <>
BSContainer::ForEachResult
BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const AccurateAttackRangeVisitor& functor) const
{
    // Q14: Initialize both iterators before the independent begin and end checks.
    const EquippedItem* last = nullptr;
    const EquippedItem* first = nullptr;
    if (size != 0)
        first = static_cast<const EquippedItem*>(data);
    if (size != 0)
        last = static_cast<const EquippedItem*>(data) + size;
    for (; first != last; ++first) {
        if (functor(*first) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344

// @f4 0x1410bd260  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9985ecde(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1410bd2e0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5 {

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    TBO_InstanceData* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is not 8.
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(EntryArray& a_array, const Functor& functor)
{
    for (Entry& entry : a_array) {
        Form* form = reinterpret_cast<Form*>(entry.item.object);
        if (form->formType == 0x2b) {
            if (form->level != 8) {
                Actor** const actor = *functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *functor.best;
                best = best > range.maxRange ? best : range.maxRange;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5

// @f4 0x1410bd380  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595 {

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

class CombatUtilities {
public:
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};


struct ActorHolder {
    Actor* actor;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern bool CombatUtilities_lambda_275958fa_operator_call(void* ctx, const EquippedItem& item);

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

struct CalcRangeFunctor {
    void* filterCtx;
    ActorHolder** holder;
    float* maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        if (CombatUtilities_lambda_275958fa_operator_call(filterCtx, equipped)) {
            const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1410bd380
BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arr, const CalcRangeFunctor& functor)
{
    const EquippedItem* last = 0;
    const EquippedItem* it = 0;
    if (arr.size != 0) {
        it = static_cast<const EquippedItem*>(arr.data);
    }
    if (arr.size != 0) {
        last = static_cast<const EquippedItem*>(arr.data) + arr.size;
    }
    for (; it != last; ++it) {
        functor(*it);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595

// @f4 0x1410bd420  bscore/BSTArray.h:700
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e {
struct Element
{
    uint8_t unknown000[0x14];
};

struct Visitor
{
    uint64_t unknown000;
};

uint32_t CombatUtilities_lambda_5d91e673_operator_call(uint64_t context, Element* element);

class ElementArray
{
public:
    uint32_t BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = CombatUtilities_lambda_5d91e673_operator_call(functor->unknown000, element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e

// @f4 0x1410bd4a0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346 {

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0), maxRange(0) {}
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);  // src: PC_PDB_2019 0x1410b8170
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    char item[0x28];
};

struct ActorHolder {
    Actor* actor;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

// Captures of the lambda in the combat utilities' range scan.
struct RangeScanLambda {
    void* unusedCapture;
    ActorHolder** holder;
    float* maxRange;

    ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
        if (CombatUtilities::IsOffensiveItem(inst)) {
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return kContinue;
    }
};


template <>
class BSTArray<EquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* first = 0;
        if (size)
            first = static_cast<const EquippedItem*>(data);
        return first;
    }
    const EquippedItem* end() const
    {
        const EquippedItem* last = 0;
        if (size)
            last = static_cast<const EquippedItem*>(data) + size;
        return last;
    }
};

// src: PC_PDB_2019 0x1410bd4a0
ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(const BSTArray<EquippedItem, BSTArrayHeapAllocator>* array, const RangeScanLambda& functor)
{
    const EquippedItem* it = array->begin();
    const EquippedItem* end = array->end();
    for (; it != end; ++it)
        functor(*it);
    return kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346

// @f4 0x1410bd540  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);

    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange range;
        CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMaxRange;
    }
};

extern float real_7f7fffff;

struct EquippedItem
{
    BGSObjectInstance kItem;
    BGSEquipSlot* pSlot;
    void* pItemData;
    uint32_t uiStackID;
};

struct FindMinimumItemRange
{
    Actor*& pActor;
    float& fMinimumRange;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        float fRange;
        if (CombatUtilities::IsOffensiveItem(arItem.kItem))
        {
            fRange = CombatUtilities::CalculateItemMaxRange(pActor, arItem.kItem);
        }
        else
        {
            fRange = real_7f7fffff;
        }
        float fMin = fMinimumRange;
        if (fMin >= fRange)
        {
            fMin = fRange;
        }
        fMinimumRange = fMin;
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data);
        }
        return p;
    }

    const EquippedItem* end() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data) + this->size;
        }
        return p;
    }

    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& aFunctor) const;
};

// src: PC_PDB_2019 0x1410bd540
BSContainer::ForEachResult EquippedItemArray::ForEach(const FindMinimumItemRange& functor) const
{
    const EquippedItem* it = begin();
    const EquippedItem* last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) != BSContainer::kContinue)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d

// @f4 0x1410bd5e0  bscore/BSTArray.h:688
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor {
struct Element
{
    uint8_t unknown000[0x28];
};

class CheckMagicFunctor
{
public:
    uint32_t CheckMagicFunctor_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(CheckMagicFunctor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(CheckMagicFunctor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CheckMagicFunctor_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor

// @f4 0x1410bd710  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016

// @f4 0x1410bdb20  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_a33a0595 {
// Acquires the lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct EventHandler {
    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(void* event);
};

struct AIProcess {
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    EventHandler* AIProcess_GetEquippedItemArray();
    int AIProcess_ForEachEquippedItem_lambda_a33a0595(void* event);
};

int AIProcess::AIProcess_ForEachEquippedItem_lambda_a33a0595(void* arFunctor) {
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock();
    if (lock)
        BSSpinLock_Lock(lock, 0);
    int result;
    EventHandler* handler = AIProcess_GetEquippedItemArray();
    if (handler)
        result = handler->BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(arFunctor);
    else
        result = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a33a0595

// @f4 0x1410bdd40  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_e3ac6f6d {
// Lock-protected helper: acquires a guard, runs two callbacks and releases the guard.
// src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t reserved);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* arg);
void* AIProcess_GetEquippedItemArray(void* arg);
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d(void* object, void* value);

int AIProcess_ForEachEquippedItem_lambda_e3ac6f6d(void* self, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(self);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    void* object = AIProcess_GetEquippedItemArray(self);
    int result;
    if (object)
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d(object, arFunctor);
    else
        result = 1;

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_e3ac6f6d

// @f4 0x1410bde60  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_030d3816 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_7b4684cb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_030d3816(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_7b4684cb(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_030d3816

// @f4 0x1410bde80  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_a35ff238(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_a35ff238(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4

// @f4 0x1410bdea0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_89419d57 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}


struct StaticAvoidNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTArrayConstIterator<StaticAvoidNode> const_iterator;

    const_iterator begin() const
    {
        // Q14: ternary avoids early return altering inner-loop register priorities
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data) + size);
    }

    template <class Fn>
    BSContainer::ForEachResult ForEach(const Fn& a_fn) const
    {
        BSContainer::ForEachResult res = BSContainer::Continue;
        for (const_iterator node = begin(), nodeEnd = end(); node != nodeEnd; ++node)
        {
            res = a_fn(*node);
            if (res != BSContainer::Continue)
            {
                break;
            }
        }
        return res;
    }
};

struct AvoidTableEntry
{
    const void* key;
    StaticAvoidNodeArray* value;
    uint64_t next;
};

struct AvoidTable
{
    uint32_t unk00;
    uint32_t m_size;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AvoidTableEntry* m_entries;

    struct ConstIterator
    {
        const AvoidTableEntry* m_cur;
        const AvoidTableEntry* m_end;

        ConstIterator(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
            : m_cur(a_cur), m_end(a_end)
        {
        }

        const AvoidTableEntry& operator*() const { return *m_cur; }
        const AvoidTableEntry* operator->() const { return m_cur; }

        static bool IsUnoccupied(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
        {
            return a_cur < a_end && !a_cur->next;
        }

        ConstIterator& operator++()
        {
            do
            {
                ++m_cur;
            } while (m_cur < m_end && !m_cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
    };

    ConstIterator begin() const
    {
        const AvoidTableEntry* cur = 0;
        const AvoidTableEntry* endPtr = 0;
        if (m_entries)
        {
            cur = m_entries;
            endPtr = m_entries + m_size;
            while (ConstIterator::IsUnoccupied(cur, endPtr))
            {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const
    {
        const AvoidTableEntry* endPtr = m_entries ? m_entries + m_size : 0;
        return ConstIterator(endPtr, endPtr);
    }

    template <class Fn>
    void ForEachImpl(const Fn& a_functor) const;
};

struct AvoidInnerFunctor;
extern "C" BSContainer::ForEachResult CombatUtilities_lambda_5d91e673_operator_call(AvoidInnerFunctor* self, const StaticAvoidNode* node);

struct AvoidInnerWrapper
{
    AvoidInnerFunctor* fn;

    BSContainer::ForEachResult operator()(const StaticAvoidNode& node) const
    {
        return CombatUtilities_lambda_5d91e673_operator_call(fn, &node);
    }
};

struct AvoidForEachFunctor
{
    BSContainer::ForEachResult* result;
    AvoidInnerFunctor* inner;

    BSContainer::ForEachResult operator()(const AvoidTableEntry& entry) const
    {
        AvoidInnerWrapper w = { inner };
        *result = entry.value->ForEach(w);
        return *result;
    }
};

// src: PC_PDB_2019 0x1410bdea0
template <>
void AvoidTable::ForEachImpl<AvoidForEachFunctor>(const AvoidForEachFunctor& a_functor) const
{
    ConstIterator it = begin();
    ConstIterator endIt = end();
    BSContainer::ForEachResult res = BSContainer::Continue;
    while (it != endIt && res == BSContainer::Continue)
    {
        res = a_functor(*it);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_89419d57

// @f4 0x1410bdfb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor(RecordScrapArray* array, uint32_t auiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, auiReserveSize, 0x20);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor

// @f4 0x1410be020  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float>>: a BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>.
class BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_ctor

// @f4 0x1410be090  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSFastNavmeshEdgeHandle_float {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
class BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSFastNavmeshEdgeHandle_float

// @f4 0x1410be100  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_LineSegment {

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base); // constructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-heap array of 32-byte items.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    Array* BSTArray_ctor_LineSegment(uint32_t count);
};

// Constructor: an empty array, then room for count items.
Array* Array::BSTArray_ctor_LineSegment(uint32_t aiReserveSize)
{
    allocator = NULL;
    data = NULL;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 0x20);
    return this;
}
}   // namespace ns_BSTArray_ctor_LineSegment

// @f4 0x1410be2f0  game/ai/combat/CombatUtilities.cpp:1877
extern "C" void CombatPathingSearchPolicyStandard_Setup_Actor(void* self, void* arg);

struct CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

extern "C" CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct* CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor(CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct* self, uint8_t* arg)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0x10000;
    self->unk14 = 0;
    void* pass = (arg[0x1A] == 0x41) ? arg : nullptr;
    CombatPathingSearchPolicyStandard_Setup_Actor(self, pass);
    return self;
}

// @f4 0x1410be330  game/ai/combat/CombatMathUtilities.h:303
namespace ns_CombatMathUtilities_HalfSpace_ctor_float {
extern const NiPoint3 NiPoint3_ZERO;
extern unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : value(0) {}
    T value;
};

namespace CombatMathUtilities {
class Shape {
public:
    Shape(unsigned int type) : usID(0), ucType(static_cast<unsigned char>(type)) {}
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

template <class T>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType) {}
};

class Plane {
public:
    Plane() {
        Normal.x = NiPoint3_ZERO.x;
        Normal.y = NiPoint3_ZERO.y;
        Normal.z = NiPoint3_ZERO.z;
    }
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    HalfSpace(const NiPoint3& arPoint, float afAngle);
    Plane m_Plane;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1410be330
HalfSpace::HalfSpace(const NiPoint3& arPoint, float afAngle) {
    const float x = m_Plane.Normal.x = sinf(afAngle);
    const float y = cosf(afAngle);
    m_Plane.Normal.y = y;
    // Q14: Accumulate the distance and copy the point component by component.
    float distance = x * arPoint.x;
    distance += y * arPoint.y;
    distance += m_Plane.Normal.z * arPoint.z;
    m_Plane.fPosition = distance;
    Point.x = arPoint.x;
    Point.y = arPoint.y;
    Point.z = arPoint.z;
}
}
}   // namespace ns_CombatMathUtilities_HalfSpace_ctor_float

// @f4 0x1410be450  game/ai/combat/CombatMathUtilities.h:83
namespace ns_CombatMathUtilities_Plane_ctor_float {
// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: Gamebryo (NiPlane: normal and constant, normal . p = constant)
class NiPlane
{
public:
    NiPlane() : normal(NiPoint3_ZERO) {}

    NiPoint3 normal;  // 00
    float constant;   // 0c
};

// Builds the vertical plane through a point whose horizontal normal points along a heading angle.
NiPlane CombatMathUtilities_Plane_ctor_float(const NiPoint3& arPoint, float afAngle)
{
    NiPlane plane;
    plane.normal.x = sinf(afAngle);
    plane.normal.y = cosf(afAngle);
    plane.constant = plane.normal.y * arPoint.y + plane.normal.x * arPoint.x + arPoint.z * plane.normal.z;
    return plane;
}
}   // namespace ns_CombatMathUtilities_Plane_ctor_float

// @f4 0x1410be4f0  game/ai/combat/CombatUtilities.cpp:466
namespace ns_ProjectileLOSCollector_ctor {
class hknpBSWorld;

typedef hkHandle<unsigned int,0x7fffffff,hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short,0xffff,hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpClosestHitCollector() { hknpClosestHitCollector::reset(); }
    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_closestHit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_closestHit;
    hkBool m_hasHit;
};

class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce);
    virtual ~ProjectileLOSCollector();
    virtual void addHit(const hknpCollisionResult& hit);

    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410be4f0
ProjectileLOSCollector::ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce)
    : fProjectileForce(afProjectileForce)
{
    pWorld=apWorld;
}
}   // namespace ns_ProjectileLOSCollector_ctor

// @f4 0x1410be5e0  bshavok/bhkCollisionFilter.h:326
namespace ns_hknpBSCustomCollisionFilter_ctor {
// src: RTTI (vtable ??_7hknpBSCustomCollisionFilter@@6B@)
class hknpBSCustomCollisionFilter
{
public:
    hknpBSCustomCollisionFilter() throw();
    virtual ~hknpBSCustomCollisionFilter() throw();

    uint32_t memSizeAndRefCount;    // 0x08
    uint32_t pad0c;
    uint8_t type;                   // 0x10
    uint8_t pad11[7];
    void* c;                        // 0x18
    uint32_t d;                     // 0x20
    uint8_t e;                      // 0x24
};

hknpBSCustomCollisionFilter::hknpBSCustomCollisionFilter() throw()
{
    memSizeAndRefCount = 0xffff0001;
    type = 4;
    c = 0;
    d = 0;
    e = 0;
}
}   // namespace ns_hknpBSCustomCollisionFilter_ctor

// @f4 0x1410be610
namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor

// @f4 0x1410be640
namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor

// @f4 0x1410be670  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSFastNavmeshEdgeHandle_float {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSFastNavmeshEdgeHandle_float();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSFastNavmeshEdgeHandle_float()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSFastNavmeshEdgeHandle_float

// @f4 0x1410be6a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LineSegment {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_LineSegment();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_LineSegment()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_LineSegment

// @f4 0x1410be7e0  game/ai/combat/CombatUtilities.cpp:1366
namespace ns_CheckMagicFunctor_operator_call {
// src: PC_PDB_2019 0x1410be7e0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;   // +0x1a
};

class TESObjectWEAP : public TESForm
{
public:
    char pad1b[0x2cf - 0x1b];
    unsigned char ucWeaponType;   // +0x2cf
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class EquippedItem
{
public:
    BGSObjectInstance Item;        // +0x00
    const BGSEquipSlot* pEquipSlot;        // +0x10
    unsigned int EquipIndex;       // +0x18
    EquippedItemData* spData;                  // +0x20
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arInstance);
};

template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (Flags & (1 << aiBit)) != 0; }
    void Set(int aiBit, bool abValue)
    {
        if (abValue)
            Flags |= 1 << aiBit;
        else
            Flags &= ~(1 << aiBit);
    }
    T Flags;
};

class CheckMagicFunctor
{
public:
    enum
    {
        kCheckSpell = 0,
        kCheckStaff = 1,
        kCheckGrenade = 2,
        kCheckScroll = 3,
        kFound = 31
    };

    BSContainer::ForEachResult operator()(const EquippedItem& arItem);

    CombatFlagsT<int> Flags;
};

BSContainer::ForEachResult CheckMagicFunctor::operator()(const EquippedItem& arItem)
{
    if (CombatUtilities::IsOffensiveItem(arItem.Item)) {
        TESForm* pObject = arItem.Item.pObject;
        switch (pObject->ucFormType) {
        case 0x19:
            Flags.Set(kFound, Flags.IsSet(kCheckSpell));
            break;
        case 0x7b:
            Flags.Set(kFound, Flags.IsSet(kCheckStaff));
            break;
        case 0x1a:
            Flags.Set(kFound, Flags.IsSet(kCheckScroll));
            break;
        case 0x2b:
            Flags.Set(kFound, Flags.IsSet(kCheckGrenade) && static_cast<TESObjectWEAP*>(pObject)->ucWeaponType == 8);
            break;
        }
    }
    return Flags.IsSet(kFound) ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_CheckMagicFunctor_operator_call

// @f4 0x1410be8b0  game/ai/combat/CombatUtilities.cpp:1880
// Checks the arguments.  src: reasoned name
extern "C" bool CombatPathingSearchPolicyStandard_CanCrossEdge(void* a1, void* a2, void* a3);

// Reports whether the check passes and the mode is not 1 or 2.
// src: reasoned name
bool CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_operator_call(void* a1, void* a2, void* a3, int a4)
{
    if (CombatPathingSearchPolicyStandard_CanCrossEdge(a1, a2, a3) && (unsigned int)(a4 - 1) > 1)
        return true;
    return false;
}

// @f4 0x1410be8e0
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ProjectileLOSCollector; REASONED destroys the object and conditionally releases its storage.
void* DeleteProjectileLOSCollector(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        const uint32_t size = 144;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}

// @f4 0x1410be920  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities {
struct Object;
struct BSFastNavmeshEdgeHandle;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct BSFastNavmeshEdgeHandle
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};

unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities(Object* apThis, BSFastNavmeshEdgeHandle* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x18);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	v1->u8 = (unsigned short)amValue->u8;
	v1->u10 = amValue->u10;
	}
	return r0;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities

// @f4 0x1410be990  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSFastNavmeshEdgeHandle_float {
struct BSTTupleBSFastNavmeshEdgeHandleFloat;  // BSTTuple<BSFastNavmeshEdgeHandle,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
struct BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFastNavmeshEdgeHandle_float

// @f4 0x1410be9d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LineSegment {
struct BSTTupleCombatMathUtilities_LineSegmentFloat;  // BSTTuple<CombatMathUtilities::LineSegment,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>
struct BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_LineSegment

// @f4 0x1410bea10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSFastNavmeshEdgeHandle_float {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSFastNavmeshEdgeHandle_float(bool enable);
};

void NiCamera::BSTArray_Clear_BSFastNavmeshEdgeHandle_float(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFastNavmeshEdgeHandle_float

// @f4 0x1410bea40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LineSegment {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_LineSegment(bool enable);
};

void NiCamera::BSTArray_Clear_LineSegment(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LineSegment

// @f4 0x1410bead0  shared/tesforms/gameplay/TESShout.h:131
extern "C" {
    int32_t TESShout_GetHighestVariation(void* self);
}

struct TESShout_GetHighestVariationSpell_Struct {
    uint8_t unk00[0x70];
    void* data[0x10];
};

extern "C" void* TESShout_GetHighestVariationSpell(TESShout_GetHighestVariationSpell_Struct* self)
{
    int32_t count = TESShout_GetHighestVariation(self);
    uint64_t index = (uint64_t)count * 3;
    return self->data[index];
}

// @f4 0x1410beb00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSFastNavmeshEdgeHandle_float {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSFastNavmeshEdgeHandle_float(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSFastNavmeshEdgeHandle_float(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_BSFastNavmeshEdgeHandle_float

// @f4 0x1410beb40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CombatMathUtilities {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatMathUtilities(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatMathUtilities(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_CombatMathUtilities

// @f4 0x1410beb80  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_MoveItems_LineSegment(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rdx_dest = *(void**)((uint8_t*)self + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)self + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, aiDestIndex, aiSrcIndex, aiCount, 0x20);
}

// @f4 0x1410bec80  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_CombatMathUtilities(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}

// @f4 0x1410bed00  game/ai/combat/CombatUtilities.cpp:471
namespace ns_ProjectileLOSCollector_addHit {


// src: PC_PDB_2019, collision result layout and collector symbols
struct hknpCollisionQueryType
{
    enum Enum { Unknown };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_materialId;
        uint32_t m_collisionFilterInfo;
        uint64_t m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(const hknpCollisionResult& hit);
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

protected:
    uint32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);

protected:
    hknpCollisionResult m_hit;
    hkSimdFloat32 m_earlyOutHitFraction;
};


// src: reasoned from the body stride, motion index and Havok body symbols
class hknpBody
{
public:
    enum Flags { STATIC = 1, KEYFRAMED = 4 };

    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint16_t m_aabbMin[4];
    uint16_t m_aabbMax[4];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    uint16_t m_materialId;
    uint8_t m_qualityId;
    uint8_t m_shapeSizeDiv16;
    uint32_t m_motionToBodyRotation;
    uint64_t m_userData;
    hkVector4f m_motionToBodyTranslation;
};

// src: reasoned from the inertia and mass load, motion stride and velocity symbols
class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    float m_massFactor;
    float m_maxLinearAcceleration;
    uint32_t m_firstAttachedBodyId;
    uint16_t m_motionPropertiesId;
    uint16_t m_solverId;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline float getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        return mass.getReal();
    }
};

// src: PC_PDB_2019, threaded read and world access symbols
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned from the scoped read checks around world lookups
    class ScopedReadAccess
    {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check->releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck* m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_bodies[static_cast<int>(bodyId.m_value)];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_motions[static_cast<int>(motionId.m_value)];
    }

private:
    std::aligned_storage<0x20 - sizeof(hkReferencedObject), 8>::type m_worldSettings;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0xe0 - 0x20 - sizeof(hkArray<hknpBody>), 8>::type m_bodyManagerState;
    hkArray<hknpMotion> m_motions;
    std::aligned_storage<0x690 - 0xe0 - sizeof(hkArray<hknpMotion>), 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: RTTI, game-specific Havok world
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019, ScaleGameplayImpulseForce symbol
class TESHavokUtilities
{
public:
    static float ScaleGameplayImpulseForce(float force, uint32_t filterInfo, float mass, bool applyLimit);
};

extern const float fProjectileLOSForceMult_uValue_str;

// src: PC_PDB_2019 0x1410bed00
class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410bed00
void ProjectileLOSCollector::addHit(const hknpCollisionResult& arHit)
{
    if (m_hit.m_fraction > arHit.m_fraction)
    {
        // src: reasoned from the collision filter layer tests
        enum CollisionLayer
        {
            LayerMask = 0x7f,
            Clutter = 4,
            Debris = 29,
            IgnoredLayer = 64
        };

        const uint32_t layer = arHit.m_hitBodyInfo.m_collisionFilterInfo & LayerMask;
        if ((layer == Clutter || layer == Debris) && !(0.0f >= fProjectileForce))
        {
            const hknpBody& body = pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
            if (!(body.m_flags & (hknpBody::STATIC | hknpBody::KEYFRAMED)))
            {
                const float mass = pWorld->getMotion(body.m_motionId).getMass();
                const float scaledForce = TESHavokUtilities::ScaleGameplayImpulseForce(
                    fProjectileForce, arHit.m_hitBodyInfo.m_collisionFilterInfo, mass, true);
                if (!(mass >= fProjectileLOSForceMult_uValue_str * scaledForce))
                    return;
            }
        }

        if (layer != IgnoredLayer)
            hknpClosestHitCollector::addHit(arHit);
    }
}
}   // namespace ns_ProjectileLOSCollector_addHit

// @f4 0x142abb2a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities

// @f4 0x142abb2d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abb2e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities

// @f4 0x142abb2f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities

// @f4 0x142abb300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities

// @f4 0x142abb310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities

// @f4 0x142abb320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities

// @f4 0x142abb330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities

// @f4 0x142abb340  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_15_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_15_CombatUtilities()
{
    DEG_15_CombatUtilities = DEG_1_CombatUtilities * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatUtilities

// @f4 0x142abb360  bscore/bscoremath.h:56
extern float DEG_1_CombatUtilities;
extern float DEG_180_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_180_CombatUtilities()
{
    DEG_180_CombatUtilities = DEG_1_CombatUtilities * 180.0f;
}

// @f4 0x142abb380  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatUtilities {
extern float DEG_TO_RAD_CombatUtilities;
extern float DEG_1_CombatUtilities;

void init_DEG_1_CombatUtilities()
{
    DEG_1_CombatUtilities = DEG_TO_RAD_CombatUtilities;
}
}   // namespace ns_init_DEG_1_CombatUtilities

// @f4 0x142abb3a0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_360_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_360_CombatUtilities()
{
    DEG_360_CombatUtilities = DEG_1_CombatUtilities * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatUtilities

// @f4 0x142abb3c0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_45_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_45_CombatUtilities()
{
    DEG_45_CombatUtilities = DEG_1_CombatUtilities * 45.0f;
}
}   // namespace ns_init_DEG_45_CombatUtilities

// @f4 0x142abb3e0  bscore/bscoremath.h:50
namespace ns_init_DEG_60_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_60_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_60_CombatUtilities()
{
    DEG_60_CombatUtilities = DEG_1_CombatUtilities * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatUtilities

// @f4 0x142abb400  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_90_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_90_CombatUtilities()
{
    DEG_90_CombatUtilities = DEG_1_CombatUtilities * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatUtilities

// @f4 0x142abb420  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatUtilities, 0);
}

// @f4 0x142abb550  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatUtilities {
extern const float real_3f800000;
extern const float fHk2BSScaleSC_CombatUtilities;
extern float fBS2HkScaleSC_CombatUtilities;

// Static initializer: stores the ratio of two constants in a global float.
void init_bhkConvert_fBS2HkScaleSC_CombatUtilities()
{
    fBS2HkScaleSC_CombatUtilities = real_3f800000 / fHk2BSScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatUtilities

// @f4 0x142abb6c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities {
extern float DEG_15_CombatUtilities;
extern float fMaxAngleToConsiderForwardC_CombatUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities()
{
    fMaxAngleToConsiderForwardC_CombatUtilities = DEG_15_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities

// @f4 0x142abb6e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities {
extern float DEG_15_CombatUtilities;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities = DEG_15_CombatUtilities;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities

// @f4 0x142abb770  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float fSmallAngleS_CombatUtilities;

void init_Movement_Constants_fSmallAngleS_CombatUtilities()
{
    fSmallAngleS_CombatUtilities = DEG_1_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatUtilities

// @f4 0x142abb790  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float fSmallAngleSpeedS_CombatUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities()
{
    fSmallAngleSpeedS_CombatUtilities = DEG_1_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities

// @f4 0x142abb7b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatUtilities {
extern float fBS2HkScaleSC_CombatUtilities;
extern float vBS2HkScaleSC_CombatUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatUtilities()
{
	vBS2HkScaleSC_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatUtilities

// @f4 0x142abb7e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatUtilities {
extern float fHk2BSScaleSC_CombatUtilities;
extern float vHk2BSScaleSC_CombatUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatUtilities()
{
	vHk2BSScaleSC_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatUtilities

// @f4 0x142beb030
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

// @f4 0x142beb090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatUtilities

// @f4 0x142beb0a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatUtilities()
{
}

// @f4 0x142beb0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatUtilities

// @f4 0x142beb0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatUtilities

// @f4 0x142beb0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatUtilities

// @f4 0x142beb0e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatUtilities
