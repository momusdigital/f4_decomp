// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "Actor.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/BSIRagdollDriver.h"
#include "shared/BucketNode.h"
#include "shared/Collector.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/PointerPair.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Sink.h"
#include "AIProcess.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RefObject.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "shared/BGSEquipIndex.h"
#include "NiPoint3A.h"
#include "shared/BSPathingSolution.h"
#include "shared/RefCountedObject.h"
#include "BSTEventSource.h"
#include "shared/EffectSetting.h"
#include "shared/BGSObjectInstance.h"
#include "shared/HandleRefObject.h"
#include "fields/GridCellArray.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BShkbAnimationGraph.h"
#include "types/ActorMediator.h"
#include "types/BGSBehaviorRootData.h"
#include "types/HUDModeType.h"
#include "types/PlayerControls.h"
#include "types/VATS.h"
#include "types/NiNode.h"
#include "NiAVObject.h"
#include "types/hknpCharacterContext.h"
#include "types/PerkPointIncreaseEvent.h"
#include "types/BGSEncounterZone.h"
#include "types/Calendar.h"
#include "types/TESObjectCELL.h"
#include "types/UI.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSEquipSlot.h"
#include "types/TESQuestTarget.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSInstancedQuestObjective.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ContainerItemExtra.h"
#include "types/MuzzleFlash.h"
#include "types/SayOnceTimeStampStruct.h"
#include "shared/Visitor.h"
#include "enums/BSContainer.h"
#include "enums/DEFAULT_OBJECT.h"
#include "types/ActionInput.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140ebf760  game/ai/PlayerCharacter.cpp:5511
namespace ns_PlayerCharacter_ConstructAnimationGraph {
class PlayerCharacter;
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (NiRefObject: the reference count at +8; slot 0 the scalar deleting destructor)
class BShkbAnimationGraph {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct PlayerCreatedPointer {
    BShkbAnimationGraph* object;

    PlayerCreatedPointer& operator=(BShkbAnimationGraph* other) throw()
    {
        BShkbAnimationGraph* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeletingDestructor(1);
            }
        }
        return *this;
    }
};

class PlayerCharacterCreateView;
BShkbAnimationGraph* BShkbAnimationGraph_ctor(void* memory, PlayerCharacterCreateView* player, uint32_t flags);  // the object's constructor; returns it

// src: RTTI (slot 7 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Makes a new
// 0x3D0-byte object for the player on the engine heap (16-byte aligned), stores it in the pointer and says whether it
// is set.
bool PlayerCharacter_ConstructAnimationGraph(PlayerCharacter* base, PlayerCreatedPointer* aspAnimGraph)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3d0, 0x10, true);
    BShkbAnimationGraph* object = memory ? BShkbAnimationGraph_ctor(memory, reinterpret_cast<PlayerCharacterCreateView*>(reinterpret_cast<char*>(base) - 0x48), 0) : 0;
    *aspAnimGraph = object;
    return aspAnimGraph->object != 0;
}
}   // namespace ns_PlayerCharacter_ConstructAnimationGraph

// @f4 0x140ebfe70  game/ai/PlayerCharacter.cpp:5558
namespace ns_PlayerCharacter_PostCreateAnimationGraphManager {
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;


template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace {
struct DisableFootIKFunctor {
    bool disabled;
};
}

namespace AnimationSystemUtils {
template <class Visitor>
struct VisithkbGraphFunctor {
    Visitor& visitor;
};
}


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int graphIndex);
    // ForEachAnimationGraph specialization for the foot IK visitor.
    void ForEachAnimationGraph(AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor>& visitor);

    unsigned char channelArrays[0x30];
    struct {
        unsigned int capacityAndStorage;
        union {
            BShkbAnimationGraph** heap;
            BShkbAnimationGraph* inlineGraph[1];
        };
        BSTArrayBase elements;
    } spGraphA;
    struct SubManagerArray : BSTArrayHeapAllocator, BSTArrayBase {} spSubManagersA;
    unsigned char eventQueueAndVariableCache[0x58];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned int uiActiveGraph;
};

typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

namespace AnimationSystemUtils {
template <class Event>
bool GetEventSourcePointerFromGraph(const ManagerPtr& manager, unsigned int graphIndex, BSTEventSource<Event>*& source);
}

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_ActorMediator;

class TESFileArray;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
    unsigned char referenceData[0x110 - 0x50];
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent> {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    unsigned char actorData[0x490 - 0x148];
};
class PlayerCharacter : public Actor {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    enum { kKeepThirdPersonGraph = 0x10 };
    unsigned char playerData[0xdfe - sizeof(Actor)];
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140ebfe70
void PlayerCharacter::PostCreateAnimationGraphManager(ManagerPtr& manager)
{
    Actor::PostCreateAnimationGraphManager(manager);
    if (manager.get() && manager->spGraphA.elements.size == 2) {
        if (manager->uiActiveGraph == 0 && !(movementFlags & kKeepThirdPersonGraph))
            manager->SetActiveGraph(1);

        const unsigned int inactiveGraph = (manager->uiActiveGraph - 1) & 1;
        DisableFootIKFunctor setVarFunctor;
        {
            BSTEventSource<BSAnimationGraphEvent>* animationEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, animationEvents))
                animationEvents->UnregisterSink(BSTSingletonSDMBase_pinstanceS_ActorMediator);
        }

        {
            BSTEventSource<BSMovementDataChangedEvent>* movementEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, movementEvents))
                movementEvents->UnregisterSink(this);
        }

        {
            BSTEventSource<BSTransformDeltaEvent>* transformEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, transformEvents))
                transformEvents->UnregisterSink(this);
        }

        {
            setVarFunctor.disabled = manager->uiActiveGraph == 1;
            AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor> visitor = { setVarFunctor };
            manager->ForEachAnimationGraph(visitor);
        }
    }
}
}   // namespace ns_PlayerCharacter_PostCreateAnimationGraphManager

// @f4 0x140ebffa0  game/ai/PlayerCharacter.cpp:5734
namespace ns_PlayerCharacter_PopulateGraphNodesToTarget {

struct PlayerCharacter {
    uint8_t unk00[0xb30];
    RefCounted* PlayerCurrentCommandType_DataLock;
};

struct ScrapArray {
    uint8_t unk00[0x10];
    uint32_t count;
    uint32_t unk14;
    void* unk18;
};

struct Functor {
    void* unk00;
    ScrapArray* allocator;
};

extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

void BSTArrayBase_SetAllocSize(void* array, Functor* functor, uint32_t count, uint32_t mode, uint32_t itemSize);
bool TESObjectREFR_PopulateGraphNodesToTarget(PlayerCharacter* owner, ScrapArray* array);
void BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(ScrapArray* array, RefCounted** target);

bool PlayerCharacter_PopulateGraphNodesToTarget(PlayerCharacter* owner, ScrapArray* arNodeToAnimateA)
{
    uint32_t count = arNodeToAnimateA->count;
    Functor functor = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, arNodeToAnimateA };
    BSTArrayBase_SetAllocSize(&arNodeToAnimateA->unk18, &functor, count, 2, 8);
    bool ok = TESObjectREFR_PopulateGraphNodesToTarget(owner, arNodeToAnimateA);
    RefCounted* target = owner->PlayerCurrentCommandType_DataLock;
    if (!target)
        return ok;
    _InterlockedIncrement(&target->refCount);
    RefCounted* savedTarget = target;
    BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(arNodeToAnimateA, &savedTarget);
    return true;
}
}   // namespace ns_PlayerCharacter_PopulateGraphNodesToTarget

// @f4 0x140ec02e0  game/ai/PlayerCharacter.cpp:5802
namespace ns_PlayerCharacter_PreLoadAnimationGraphManager {
// src: RTTI (.?AVPlayerCharacter@@); slot 139 takes a bool and returns an object (non-null tested)
class PlayerCharacter {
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
    virtual void* v139(bool flag);
};

// src: reasoned layout from this function: the event (its kind at +0x50, a 0/1 value at +0xD8)
struct PlayerEventData {
    uint8_t unk00[0x50];
    uint32_t kind;     // 50
    uint8_t unk54[0x84];
    uint32_t value;    // D8
};

// src: RTTI (PlayerCharacter's event-sink base at +0x48); fields from this function
struct PlayerCharacterSinkView {
    uint8_t unk000[0xdb6];
    uint8_t flagsDB6;   // DB6 (bit 4)
};

class PlayerCamera;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;                              // the player camera (modding community: PlayerCamera singleton)
bool PlayerCamera_QCameraEquals(PlayerCamera* camera, bool flag);             // a camera state query
void PlayerCharacter_DoShow1stPerson(PlayerCharacter* player, bool value);  // applies it to the player
void PlayerCharacter_SwitchBehaviorGraph(PlayerCharacter* player);             // the update when the event's value differs
int32_t Actor_PreLoadAnimationGraphManager(PlayerCharacterSinkView* sink, PlayerEventData** event);  // the base class's handler

// src: RTTI (slot 24 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Updates the
// player from the camera when slot 139 gives an object, updates it again when a kind-2 event's value differs from
// the inverse of bit 4 at +0xDB6, then passes the event to the base handler.
int32_t PlayerCharacter_PreLoadAnimationGraphManager(PlayerCharacterSinkView* sink, PlayerEventData** aspAnimGraphMgrC)
{
    PlayerCharacter* player = reinterpret_cast<PlayerCharacter*>(reinterpret_cast<char*>(sink) - 0x48);
    if (player->v139(true)) {
        PlayerCharacter_DoShow1stPerson(player, PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, false));
    }
    PlayerEventData* data = *aspAnimGraphMgrC;
    if (data && data->kind == 2 && (~(sink->flagsDB6 >> 4) & 1) != data->value) {
        PlayerCharacter_SwitchBehaviorGraph(player);
    }
    return Actor_PreLoadAnimationGraphManager(sink, aspAnimGraphMgrC);
}
}   // namespace ns_PlayerCharacter_PreLoadAnimationGraphManager

// @f4 0x140ec04f0  game/ai/PlayerCharacter.cpp:5818
namespace ns_PlayerCharacter_GetAnimationCanBeInterpolated {
class PlayerCharacter;

bool PlayerCharacter_GetAnimationCanBeInterpolated(const PlayerCharacter*)
{
    return false;
}
}   // namespace ns_PlayerCharacter_GetAnimationCanBeInterpolated

// @f4 0x140ec0500  game/ai/PlayerCharacter.cpp:5825
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 Actor_ModifyAnimationUpdateData();

void PlayerCharacter_ModifyAnimationUpdateData(void*, Arg1* apArg1)
{
	unsigned __int64 modifyAnimationUpdateData = Actor_ModifyAnimationUpdateData();
	unsigned __int64 v0 = modifyAnimationUpdateData;
	apArg1->u8 = 0;
}

// @f4 0x140ec0530  game/ai/PlayerCharacter.cpp:5833
namespace ns_PlayerCharacter_GetBehaviorRootNameOverrides {
class PlayerCharacter;

class PlayerCharacter
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual unsigned char Is3rdPersonVisible();
	char pad08[0x2f8];
	unsigned __int64 pCurrentProcess;
};

unsigned char AIProcess_GetSubGraphIdleManagerRoots(unsigned __int64, unsigned char, unsigned __int64);

unsigned char PlayerCharacter_GetBehaviorRootNameOverrides(PlayerCharacter* apThis, unsigned __int64 arBehaviorRootA)
{
	unsigned __int64 u3002 = apThis->pCurrentProcess;
	if (u3002)
	{
	unsigned char r0 = apThis->Is3rdPersonVisible();
	unsigned char subGraphIdleManagerRoots = AIProcess_GetSubGraphIdleManagerRoots(u3002, !(unsigned char)r0, arBehaviorRootA);
	if ((unsigned char)subGraphIdleManagerRoots)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PlayerCharacter_GetBehaviorRootNameOverrides

// @f4 0x140ec0590  game/ai/PlayerCharacter.cpp:5840
namespace ns_PlayerCharacter_GetBehaviorRootNameReplacement {
struct StringBuffer {
    char inlineBuffer[0x100];
    uint64_t field_100;
    char* heapData;
    uint32_t length;
    uint32_t capacity;
    char field_118[8];
};

struct PathOwner;

struct PlayerCharacter {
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
    virtual bool HasOverridePath();
};

extern bool Actor_GetBehaviorRootNameReplacement(PlayerCharacter* player, BSFixedString* result);
extern PathOwner* BGSAnimationSystemUtils_GetProjectForActor(PlayerCharacter* player);
extern void BSFixedString_ctor(BSFixedString* string);
extern bool AnimationSystemUtils_GetPotentialFirstPersonProject(PathOwner* owner, BSFixedString* path);
extern const char* BSFixedString_QString(BSFixedString* string);
extern void FilePathUtilities_SplitPath(const char* source, StringBuffer* first, StringBuffer* second);
extern bool AnimationSystemUtils_GetRootBehaviorFilenameFromProject(const char* first, const char* second, StringBuffer* output);
extern void BSFixedString_operator_shl(BSFixedString* string, const char* text);
extern void BSFixedString_dtor(BSFixedString* string);

bool PlayerCharacter_GetBehaviorRootNameReplacement(PlayerCharacter* player, BSFixedString* arRootNameReplacement) {
    bool resolved = false;
    if (player->HasOverridePath())
        return Actor_GetBehaviorRootNameReplacement(player, arRootNameReplacement);
    PathOwner* owner = BGSAnimationSystemUtils_GetProjectForActor(player);
    BSFixedString path;
    BSFixedString_ctor(&path);
    if (AnimationSystemUtils_GetPotentialFirstPersonProject(owner, &path)) {
        StringBuffer rootDir;
        rootDir.heapData = 0;
        rootDir.length = 0;
        StringBuffer fileName;
        fileName.heapData = 0;
        fileName.length = 0;
        StringBuffer firstPersonBehaviorRoot;
        firstPersonBehaviorRoot.heapData = 0;
        firstPersonBehaviorRoot.length = 0;
        FilePathUtilities_SplitPath(BSFixedString_QString(&path), &rootDir, &fileName);
        if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(rootDir.heapData ? rootDir.heapData : "", fileName.heapData ? fileName.heapData : "", &firstPersonBehaviorRoot)) {
            BSFixedString_operator_shl(arRootNameReplacement, firstPersonBehaviorRoot.heapData ? firstPersonBehaviorRoot.heapData : "");
            resolved = true;
        }
    }
    BSFixedString_dtor(&path);
    return resolved;
}
}   // namespace ns_PlayerCharacter_GetBehaviorRootNameReplacement

// @f4 0x140ec06d0  game/ai/PlayerCharacter.cpp:5865
// addr: 0x140ec06d0
// src: reasoned, PC_PDB_2019 0x140ec06d0
// PlayerCharacter::GetBehaviorRootData
//
// Collects the actor's behavior roots, then (for active roots only) drops
// those that do not belong to the current first or third person view.


// Scrap array of behavior roots: allocator block followed by the element count.
class BehaviorRootArray
{
public:
    class iterator
    {
    public:
        iterator(BehaviorRootArray& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        BGSBehaviorRootData* operator->() const { return pItem; }

        BGSBehaviorRootData* pItem;
    };

    // BSTArray::Remove
    void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove(uint32_t auiIndex, uint32_t auiCount);

    void* pScrapHeap;                       // 00
    BGSBehaviorRootData* pData;   // 08
    uint32_t uiCapacity;                    // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiSize;                        // 18
};

class LocalActor
{
public:
    virtual ~LocalActor();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInThirdPerson() const;   // 142
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();

    // Actor::GetBehaviorRootData
    bool Actor_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray& arBehaviorRootA) const;
};

class LocalPlayerCharacter : public LocalActor
{
public:
    bool PlayerCharacter_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray& arBehaviorRootA) const;
};

bool LocalPlayerCharacter::PlayerCharacter_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray& arBehaviorRootA) const
{
    bool bResult = LocalActor::Actor_GetBehaviorRootData(abOnlyCollectActiveRoots, arBehaviorRootA);
    if (bResult && abOnlyCollectActiveRoots)
    {
        BehaviorRootArray::iterator iter(arBehaviorRootA, 0);
        while (abOnlyCollectActiveRoots && iter != BehaviorRootArray::iterator(arBehaviorRootA, arBehaviorRootA.uiSize))
        {
            if (iter->bFirstPerson != !IsInThirdPerson())
            {
                uint32_t uiIndex = (uint32_t)(iter.pItem - arBehaviorRootA.pData);
                arBehaviorRootA.BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove(uiIndex, 1);
                iter = BehaviorRootArray::iterator(arBehaviorRootA, uiIndex);
            }
            else
            {
                ++iter;
            }
        }
    }
    return bResult;
}

// @f4 0x140ec07b0  game/ai/PlayerCharacter.cpp:13754
extern char FixedStrings_strPlayerResponse;

class BGSProcedureRangeExecState
{
public:
    const void* PlayerCharacter_GetResponseString() const;
};

const void* BGSProcedureRangeExecState::PlayerCharacter_GetResponseString() const
{
    return &FixedStrings_strPlayerResponse;
}

// @f4 0x140ec0a90  game/ai/PlayerCharacter.cpp:3830
namespace ns_PlayerCharacter_ComputeMotionFeedbackSpeedAndDirection {
extern bool bPlayerGraphFeedback_uValue_str;

extern bool AIProcess_ComputeMotionFeedbackSpeedAndDirection(void* object);

class AIProcess;
struct PlayerCharacter
{
    uint8_t unknown000[0x300];
    AIProcess* pCurrentProcess;
};

bool PlayerCharacter_ComputeMotionFeedbackSpeedAndDirection(PlayerCharacter* object)
{
    void* field = object->pCurrentProcess;
    if (field == nullptr)
        return false;
    if (bPlayerGraphFeedback_uValue_str)
        return AIProcess_ComputeMotionFeedbackSpeedAndDirection(field);
    return false;
}
}   // namespace ns_PlayerCharacter_ComputeMotionFeedbackSpeedAndDirection

// @f4 0x140ec0ac0  game/ai/PlayerCharacter.cpp:15497
namespace ns_PlayerCharacter_EffectAdded {
class PlayerCharacter;
extern "C" void SendHUDMessage_ShowHUDMessage(void* self, uint32_t a, uint8_t b, uint8_t c);
extern "C" void Actor_EffectAdded(void* self, void* obj);
extern "C" void* PlayerActiveEffectChanged_QEventSource();
extern "C" void BSTEventSource_PlayerActiveEffectChanged_Event_Notify(void* self, void* holder);

extern "C" uint32_t S114;
extern "C" uint32_t hlastPoisoner;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void* sPoisoned_uValue_str;

struct ActiveEffect {
    uint8_t unk00[0x38];
    uint32_t hCaster;
};

struct Holder {
    void* ptr;
    uint32_t flag;
};

extern "C" void PlayerCharacter_EffectAdded(PlayerCharacter* self, ActiveEffect* apEffect)
{
    if (apEffect != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apEffect) + 0x48);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x75])(p);
            if (r) {
                uint32_t eax;
                if ((S114 & 1U) == 0) {
                    S114 |= 1U;
                    hlastPoisoner = BSUntypedPointerHandle_21_5_hNull;
                    eax = BSUntypedPointerHandle_21_5_hNull;
                } else {
                    eax = hlastPoisoner;
                }
                if (eax != apEffect->hCaster) {
                    SendHUDMessage_ShowHUDMessage(sPoisoned_uValue_str, 0, 1, 1);
                    hlastPoisoner = apEffect->hCaster;
                }
            }
        }
    }

    Actor_EffectAdded(self, apEffect);

    Holder holder;
    holder.ptr = apEffect;
    if (apEffect != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(apEffect)->refCount);
    }
    holder.flag = 0;
    void* q = PlayerActiveEffectChanged_QEventSource();
    BSTEventSource_PlayerActiveEffectChanged_Event_Notify(q, &holder);

    void* rc = holder.ptr;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rc)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace ns_PlayerCharacter_EffectAdded

// @f4 0x140ec0ba0  game/ai/PlayerCharacter.cpp:15519
namespace ns_PlayerCharacter_EffectRemoved {
class PlayerCharacter;
extern "C" void Actor_EffectRemoved(void* self);
extern "C" void* PlayerActiveEffectChanged_QEventSource();
extern "C" void BSTEventSource_PlayerActiveEffectChanged_Event_Notify(void* self, void* ref);

struct ActiveEffect {
    void* vtable;
    volatile long refCount;
};

extern "C" void PlayerCharacter_EffectRemoved(PlayerCharacter* self, ActiveEffect* apEffect)
{
    Actor_EffectRemoved(self);
    struct {
        ActiveEffect* ptr;
        int flag;
    } local;
    local.ptr = apEffect;
    if (apEffect != nullptr) {
        _InterlockedIncrement(&apEffect->refCount);
    }
    local.flag = 1;
    void* obj = PlayerActiveEffectChanged_QEventSource();
    BSTEventSource_PlayerActiveEffectChanged_Event_Notify(obj, &local);
    ActiveEffect* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(ActiveEffect*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace ns_PlayerCharacter_EffectRemoved

// @f4 0x140ec0c00  game/ai/PlayerCharacter.cpp:15529
namespace ns_PlayerCharacter_EffectActiveStatusChanged {
uint64_t MagicTarget_EffectActiveStatusChanged();
uint64_t PlayerActiveEffectChanged_QEventSource();
uint64_t BSTEventSource_PlayerActiveEffectChanged_Event_Notify(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class ActiveEffect {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t PlayerCharacter_EffectActiveStatusChanged(uint64_t self, uint64_t apEffect)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    MagicTarget_EffectActiveStatusChanged();
    localState1.value1 = apEffect;
    if (!(apEffect == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apEffect)->value);
    }
    localState1.value2 = 2;
    const uint64_t callResult361 = PlayerActiveEffectChanged_QEventSource();
    const uint64_t callResult491 = BSTEventSource_PlayerActiveEffectChanged_Event_Notify(callResult361, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value12 = localState1.value1;
    if (value12 == 0) {
        return callResult491;
    } else {
        const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value12)->value));
        if (atomicValue641 != 0) {
            return callResult491;
        } else {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value12);
            const uint64_t callResult781 = reinterpret_cast<ActiveEffect*>(value12)->Invoke(1);
            return callResult781;
        }
    }
}
}   // namespace ns_PlayerCharacter_EffectActiveStatusChanged

// @f4 0x140ec1110  game/ai/PlayerCharacter.cpp:15625
namespace ns_PlayerCharacter_SetInIronSightsImpl {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class TESObjectWEAP {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char instanceData[0x110 - 0x10];
    unsigned uiFlags;
    char combatData[0x137 - 0x114];
    char eType;
    bool IsFlagSet(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char formData[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TESObjectWEAP::InstanceData *pInstanceData;
  bool TestFlag(unsigned bit) const {
    return pInstanceData ? pInstanceData->IsFlagSet(bit)
                         : pObject->WeaponData.IsFlagSet(bit);
  }
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
namespace InterfaceStrings {
BSFixedString const &QVATSMenu() throw();
}
class UI {
public:
  bool IsVATSMenuOpen() { return GetMenuOpen(InterfaceStrings::QVATSMenu()); }
  bool GetMenuOpen(BSFixedString const &) throw();
};
class PlayerCamera;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR() throw();
  char referenceData[0x128 - 8];
};
class ActorState {
public:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();
  unsigned movementState;
  unsigned : 14;
  unsigned nGunState : 4;
  bool IsInIronSights() const { return (nGunState == 6 || nGunState == 8); }
};
class Actor : public TESObjectREFR, public ActorState {
protected:
  virtual bool SetInIronSightsImpl(bool) throw();

public:
  void StopSprinting() throw();
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  bool PerformAction(unsigned, TESObjectREFR *) throw();
};
class PlayerCharacter : public Actor {
public:
  char actorAndPlayerData[0xcd8 - 16];
  unsigned char otherFlags : 3;
  unsigned char sprinting : 1;
  void ToggleSprint() { sprinting = ~sprinting; }

protected:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();

public:
  void EnterIronSights() throw();
  void ExitIronSights() throw();
  void StopIronSightsImageSpace() throw();
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
namespace InterfaceStrings {
BSFixedString const &QScopeMenu() throw();
}
class PlayerCamera {
  friend class PlayerCharacter;
  bool QCameraEquals(unsigned) const throw();
};
enum UI_MESSAGE_TYPE { kUpdate, kShow };
class BSUIMessageData {
public:
  static void SendUIMessage(BSFixedString const &, UI_MESSAGE_TYPE,
                            unsigned) throw();
};
extern bool PlayerControls_GetRightAttackHeld(PlayerControls const *) throw();
namespace ActorUtils {
int GetAttackAction(BGSObjectInstanceT<TESObjectWEAP> const &) throw();
}
class ScopeMenu {
public:
  enum ScopeReason { kEnter, kExit };
  static void PlayIronSightsSound(TESObjectWEAP const &, ScopeReason) throw();
};
namespace HUDMode {
HUDModeType const &QIronSights() throw();
}
extern void SendHUDMessage_PushHudMode(HUDModeType const &) throw();
extern void SendHUDMessage_PopHudMode(HUDModeType const &) throw();

// src: PC_PDB_2019 0x140ec1110
bool PlayerCharacter::SetInIronSightsImpl(bool abSighted) throw() {
  bool changed;
  if (abSighted != IsInIronSights()) {
    if (abSighted && sprinting) {
      StopSprinting();
      ToggleSprint();
    }
    changed = Actor::SetInIronSightsImpl(abSighted);
    if (changed) {
      BGSObjectInstanceT<TESObjectWEAP> weapon =
          GetCurrentWeapon(BGSEquipIndex_DEFAULT);
      bool scoped = weapon.pObject && weapon.TestFlag(21) &&
                    !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->IsVATSMenuOpen() &&
                    !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12);
      ScopeMenu::ScopeReason reason =
          abSighted ? ScopeMenu::kEnter : ScopeMenu::kExit;
      if (abSighted && scoped)
        BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kShow,
                                       reason);
      BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kUpdate,
                                     reason);
      if (abSighted && PlayerControls_GetRightAttackHeld(BSTSingletonSDMBase_pinstanceS_PlayerControls) && weapon.pObject &&
          weapon.pObject->WeaponData.eType == 9 && weapon.TestFlag(15))
        PerformAction(ActorUtils::GetAttackAction(weapon), 0);
      if (weapon.pObject)
        ScopeMenu::PlayIronSightsSound(*weapon.pObject, reason);
      if (abSighted) {
        EnterIronSights();
        if (!BSTSingletonSDMBase_pinstanceS_VATS->eMode && !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12))
          SendHUDMessage_PushHudMode(HUDMode::QIronSights());
      } else {
        ExitIronSights();
        StopIronSightsImageSpace();
        if (!BSTSingletonSDMBase_pinstanceS_VATS->eMode && !BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12))
          SendHUDMessage_PopHudMode(HUDMode::QIronSights());
      }
    }
  } else {
    changed = false;
  }
  return changed;
}
}   // namespace ns_PlayerCharacter_SetInIronSightsImpl

// @f4 0x140ec13a0  game/ai/PlayerCharacter.cpp:15678
namespace ns_PlayerCharacter_SetReloadingImpl {
class PlayerCharacter;
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class TBO_InstanceData {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the item the query finds (a type byte at +0x2CF; 9 is the type this needs)
struct PlayerQueryItem {
    uint8_t unk000[0x2cf];
    uint8_t type;   // 2CF
};

// src: reasoned layout from this function: the query result, the item and a reference held on its owner
struct PlayerQueryResult {
    PlayerQueryItem* item;            // 00
    TBO_InstanceData* owner;     // 08 (holds a reference)

    ~PlayerQueryResult() throw()
    {
        TBO_InstanceData* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

class PlayerCharacterQueryView;
class PlayerTutorialManager;
extern uint32_t BGSEquipIndex_DEFAULT;                     // the key the query uses
extern PlayerTutorialManager* BSTSingletonSDMBase_pinstanceS_PlayerControls;       // the manager notified
void Actor_GetCurrentWeapon(PlayerCharacterQueryView* player, PlayerQueryResult* result, uint32_t key) throw();  // runs the query
bool PlayerControls_GetLeftAttackHeld(PlayerTutorialManager* manager) throw();                                         // first state test
bool PlayerControls_GetRightAttackHeld(PlayerTutorialManager* manager) throw();                                         // second state test
uint32_t ActorUtils_GetAttackAction_BGSObjectInstanceT(PlayerQueryResult* result) throw();                                          // the result's message
void PlayerControls_DoAction(PlayerTutorialManager* manager, uint32_t message, uint32_t kind) throw();        // posts a message

// src: RTTI (slot 38 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. Unless
// the flag is set, runs the query and, for a type-9 item, posts message 0x6E (first state) or the result's message
// (second state) to BSTSingletonSDMBase_pinstanceS_PlayerControls.
void PlayerCharacter_SetReloadingImpl(PlayerCharacter* base, bool abReloading)
{
    PlayerQueryResult result;
    Actor_GetCurrentWeapon(reinterpret_cast<PlayerCharacterQueryView*>(reinterpret_cast<char*>(base) - 0x128), &result, BGSEquipIndex_DEFAULT);
    if (!abReloading && result.item && result.item->type == 9) {
        if (PlayerControls_GetLeftAttackHeld(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
            PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_SIGHTED, ActionInput::AP_TRY);
        } else if (PlayerControls_GetRightAttackHeld(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
            PlayerTutorialManager* manager = BSTSingletonSDMBase_pinstanceS_PlayerControls;
            PlayerControls_DoAction(manager, ActorUtils_GetAttackAction_BGSObjectInstanceT(&result), ActionInput::AP_TRY);
        }
    }
}
}   // namespace ns_PlayerCharacter_SetReloadingImpl

// @f4 0x140ec1450  game/ai/PlayerCharacter.cpp:16020
namespace ns_PlayerCharacter_ShowHidePipboyFX {
template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  static T *Acquire(T *ptr) {
    if (ptr)
      ptr->IncRefCount();
    return ptr;
  }
  NiPointer(T *const &ptr) : object(Acquire(ptr)) {}
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
  T *get() const { return object; }
};


class BipedAnim;
struct BIPOBJECT {
  char head[0x30];
  NiAVObject *partClone;
  char tail[0x58 - 0x38];
};

class BipedAnim {
public:
  long refCount;
  char header[0x0c];
  BIPOBJECT object[1];
  void BipedAnim_dtor() throw();
  ~BipedAnim() { BipedAnim_dtor(); }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
};

class BipedPtr {
public:
  BipedAnim *pPtr;
  BipedPtr(const BipedPtr &other) : pPtr(other.pPtr) {
    BipedAnim *p = other.pPtr;
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BipedPtr &operator=(const BipedPtr &other) {
    BipedAnim *const &newPtr = other.pPtr;
    if (newPtr != pPtr) {
      BipedAnim *oldPtr = pPtr;
      pPtr = newPtr;
      if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
      if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0)
        delete oldPtr;
    }
    return *this;
  }
  BipedAnim *get() const { return pPtr; }
  ~BipedPtr() {
    BipedAnim *entry = pPtr;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
      delete entry;
  }
};

struct NodeVisibility {
  const bool &recurse;
  const bool &show;
};
extern void NiNode_ForEachChild_lambda_81515686(NiNode *, const NodeVisibility &);
extern int TESObjectREFR_GetPipboyObject(TESObjectREFR *);
struct ActorMethods {
  void *beforeGetBiped[161];
  const BipedPtr *(*GetBiped)(Actor *, bool);
  static const ActorMethods &Get(Actor *actor) {
    return **reinterpret_cast<const ActorMethods *const *>(actor);
  }
};
class PlayerCharacter : public Actor {
protected:
  void ShowHidePipboyFX(bool abShow) throw();
};

static inline void ShowNode(NiAVObject *root, bool recurse, bool show) {
  if (NiNode *node = root->IsNode()) {
    NodeVisibility visit = {recurse, show};
    NiNode_ForEachChild_lambda_81515686(node, visit);
  }
}
// src: PC_PDB_2019 0x140ec1450
void PlayerCharacter::ShowHidePipboyFX(bool abShow) throw() {
  int slot = TESObjectREFR_GetPipboyObject(this);
  if (slot != -1) {
    BipedPtr spBiped = *ActorMethods::Get(this).GetBiped(this, false);
    NiAVObject *root =
        (spBiped.pPtr
             ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
             : NiPointer<NiAVObject>(0))
            .get();
    if (root)
      ShowNode(root, true, abShow);
    spBiped = *ActorMethods::Get(this).GetBiped(this, true);
    root = (spBiped.pPtr
                ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
                : NiPointer<NiAVObject>(0))
               .get();
    if (root)
      ShowNode(root, true, abShow);
  }
}
}   // namespace ns_PlayerCharacter_ShowHidePipboyFX

// @f4 0x140ec1a70  game/ai/PlayerCharacter.cpp:15807
namespace ns_PlayerCharacter_ShouldPlayLargeDeltas {
// The character-state enum and the Havok character context.  src: RTTI (PDB types)
namespace hknpCharacterState {
    enum hknpCharacterStateType { kInvalid = 0 };
}


// The character controller; its context sits at +0x2a0.  src: reasoned name
class bhkCharacterController {
public:
    uint8_t m_pad000[0x2a0];
    hknpCharacterContext m_context;
};

// The actor.  src: PC_PDB_2019 0x140ec1a70
class Actor {
public:
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();  virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27();
    virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31();
    virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35();
    virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39();
    virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43();
    virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47();
    virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51();
    virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55();
    virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59();
    virtual void a60(); virtual void a61(); virtual void a62(); virtual void a63();
    virtual void a64(); virtual void a65(); virtual void a66(); virtual void a67();
    virtual void a68(); virtual void a69(); virtual void a70(); virtual void a71();
    virtual void a72(); virtual void a73(); virtual void a74(); virtual void a75();
    virtual void a76(); virtual void a77(); virtual void a78(); virtual void a79();
    virtual void a80(); virtual void a81(); virtual void a82(); virtual void a83();
    virtual void a84(); virtual void a85(); virtual void a86(); virtual void a87();
    virtual void a88(); virtual void a89(); virtual void a90(); virtual void a91();
    virtual void a92(); virtual void a93(); virtual void a94(); virtual void a95();
    virtual void a96(); virtual void a97(); virtual void a98(); virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117(); virtual void a118(); virtual void a119();
    virtual void a120(); virtual void a121(); virtual void a122(); virtual void a123();
    virtual void a124(); virtual void a125(); virtual void a126(); virtual void a127();
    virtual void a128(); virtual void a129(); virtual void a130(); virtual void a131();
    virtual void a132(); virtual void a133(); virtual void a134(); virtual void a135();
    virtual void a136(); virtual void a137(); virtual void a138(); virtual void a139();
    virtual void a140(); virtual void a141();

    virtual bool Target() const;   // slot 0x8e

    bhkCharacterController* GetCharController() const;
};

// The player character; the movement filter's v-table sub-object is at +0x4c0.
class PlayerCharacter : public Actor {
public:
    virtual bool ShouldPlayLargeDeltas() const;
};

// Large movement deltas are played while the controller is idle.
bool PlayerCharacter::ShouldPlayLargeDeltas() const
{
    const Actor* pActor = (const Actor*)((const char*)this - 0x4c0);
    if (pActor->Target() && pActor->GetCharController() &&
        pActor->GetCharController()->m_context.getState() == 0)
        return true;
    return false;
}
}   // namespace ns_PlayerCharacter_ShouldPlayLargeDeltas

// @f4 0x140ec1ad0  game/ai/PlayerCharacter.cpp:15813
namespace ns_PlayerCharacter_IsInCombatStance {
// The interface this routine is a slot of. The character implements it past its own data, so the
// pointer the call hands over is not a pointer to the character.  // src: RTTI
struct IMovementPlayerControlsFilter;

// Stands in for the character: only the flag this routine reads.
struct PlayerCharacter {
    unsigned char pad_000[0x134];  // +0x000
    unsigned int flags;            // +0x134
};

// Whether the three bits of the character's own flag that sit one bit in have reached the third of
// them. The routine is reached through the character's controls-filter interface, which sits 0x4c0
// into the character, so the character itself lies that far below the pointer the call hands over.
bool PlayerCharacter_IsInCombatStance(const IMovementPlayerControlsFilter* controlsFilter)
{
    const PlayerCharacter* character = reinterpret_cast<const PlayerCharacter*>(
        reinterpret_cast<const unsigned char*>(controlsFilter) - 0x4c0);

    int state = (character->flags >> 1) & 7;

    return state >= 3;
}
}   // namespace ns_PlayerCharacter_IsInCombatStance

// @f4 0x140ec1af0  game/ai/PlayerCharacter.cpp:15819
namespace ns_PlayerCharacter_DampenRotationInput {
// src: PC_PDB_2019 0x140ec1af0


struct ActorVTable
{
    char padFirst[0x470];
    bool (__fastcall *const fnFirst)(const Actor* self);
    char padSecond[0x8a8 - 0x470 - 8];
    bool (__fastcall *const fnSecond)(const Actor* self);
};


class PlayerCharacter
{
protected:
    virtual bool DampenRotationInput() const;
};

bool PlayerCharacter::DampenRotationInput() const
{
    const Actor* actor = reinterpret_cast<const Actor*>(reinterpret_cast<const char*>(this) - 0x4c0);
    if ((*reinterpret_cast<const ActorVTable* const*>(actor))->fnFirst(actor) &&
        actor->UseScreenSpaceMovement() &&
        !(*reinterpret_cast<const ActorVTable* const*>(actor))->fnSecond(actor))
        return true;
    return false;
}
}   // namespace ns_PlayerCharacter_DampenRotationInput

// @f4 0x140ec1d30  game/ai/PlayerCharacter.cpp:15911
// The record that holds this part at 0x4c0 (virtual 0x470).
class PlayerCharacter_IsInThirdPerson_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();    virtual void Run();
};

struct PlayerCharacter_IsInThirdPerson_Inner
{
    void PlayerCharacter_IsInThirdPerson();
};

void PlayerCharacter_IsInThirdPerson_Inner::PlayerCharacter_IsInThirdPerson()
{
    reinterpret_cast<PlayerCharacter_IsInThirdPerson_Outer*>(reinterpret_cast<char*>(this) - 0x4c0)->Run();
}

// @f4 0x140ec1d50  game/ai/PlayerCharacter.cpp:15875
namespace ns_PlayerCharacter_FilterDampenedOutput {

// src: PC_PDB_2019 0x140ec1d50
struct MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// src: PC_PDB_2019 0x140ec1d50
class PlayerCharacter
{
protected:
    virtual void FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const;
};

// src: PC_PDB_2019 for the class name; reasoned names for the dialogue movement guards.
class MenuTopicManager
{
    // The leading state is outside the movement filter.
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

public:
    bool dialogueActive;
    uint8_t : 8;
    uint8_t : 8;
    uint8_t : 8;
    bool dampenMovement;
};

extern const float fPlayerMaxLookDown_uValue_str;
extern const float fPlayerMaxLookUp_uValue_str;
extern const float real_3a83126f;
extern const float fDialogueMenuPlayerSlowDownMult_uValue_str;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// src: PC_PDB_2019 0x140ec1d50
void PlayerCharacter::FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const
{
    const float lowestPitchDegrees = fPlayerMaxLookDown_uValue_str;
    const float radiansPerDegree = 0.01745329252f;
    const float pitch = arInOutData.MovementRotation.x;
    const float lowerPitch = lowestPitchDegrees * radiansPerDegree;
    const float angleTolerance = real_3a83126f;
    const bool atLowerLimit = pitch > lowerPitch
        ? !(pitch - lowerPitch >= angleTolerance)
        : !(lowerPitch - pitch >= angleTolerance);

    if (atLowerLimit && arInOutData.RotationSpeed.x < 0.0f) {
        arInOutData.RotationSpeed.x = 0.0f;
    } else {
        const float upperPitch = fPlayerMaxLookUp_uValue_str * radiansPerDegree;
        const bool atUpperLimit = pitch > upperPitch
            ? !(pitch - upperPitch >= angleTolerance)
            : !(upperPitch - pitch >= angleTolerance);
        if (atUpperLimit && !(0.0f >= arInOutData.RotationSpeed.x)) {
            arInOutData.RotationSpeed.x = 0.0f;
        }
    }

    const MenuTopicManager* topicManager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    if (topicManager->dialogueActive && topicManager->dampenMovement
        && arInOutData.fMovementSpeed > 0.0f) {
        arInOutData.fMovementSpeed *= fDialogueMenuPlayerSlowDownMult_uValue_str;
    }
}
}   // namespace ns_PlayerCharacter_FilterDampenedOutput

// @f4 0x140ec1e10  game/ai/PlayerCharacter.cpp:15889
namespace ns_PlayerCharacter_ForceWalkBeforeRun {
extern "C" bool Actor_UseScreenSpaceMovement(void* self);

struct PlayerCharacter {
    void* vtable;
    uint8_t unk08[0x468];
};

struct Vtbl {
    void* unk00[0x8e];
    bool (__fastcall* fn470)(void* self);
};

extern "C" bool PlayerCharacter_ForceWalkBeforeRun(PlayerCharacter* self)
{
    PlayerCharacter* obj = reinterpret_cast<PlayerCharacter*>(reinterpret_cast<uint8_t*>(self) - 0x4c0);
    if (Actor_UseScreenSpaceMovement(obj)) {
        Vtbl* vt = *reinterpret_cast<Vtbl**>(obj);
        if (vt->fn470(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_PlayerCharacter_ForceWalkBeforeRun

// @f4 0x140ec1e50  game/ai/PlayerCharacter.cpp:15895
namespace ns_PlayerCharacter_GetNormalizedAngleAccelerationMultiplier {
class Actor {
public:
    virtual ~Actor();
    char pad[0x4b8];
    float GetNormalizedAngleAcceleration() const;
};

class IMovementPlayerControlsFilter {
public:
    virtual ~IMovementPlayerControlsFilter();
protected:
    virtual float GetNormalizedAngleAccelerationMultiplier() const;
};

class PlayerCharacter : public Actor, public IMovementPlayerControlsFilter {
protected:
    virtual float GetNormalizedAngleAccelerationMultiplier() const;
};

// src: PC_PDB_2019 0x140ec1e50
float PlayerCharacter::GetNormalizedAngleAccelerationMultiplier() const {
    return GetNormalizedAngleAcceleration();
}
}   // namespace ns_PlayerCharacter_GetNormalizedAngleAccelerationMultiplier

// @f4 0x140ec1e70  game/ai/PlayerCharacter.cpp:15901
namespace ns_PlayerCharacter_ValidateNewPath {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fMaxDistanceToPathToFurnitureS_uValue_str;

struct TESObjectREFR;


struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle* handle, TESObjectREFR*& outRef);
extern bool TESFurniture_ShouldPlayerPathTo(TESObjectREFR* furniture);
extern float BSPathingSolution_ComputeDetailedPathLength(const BSPathingSolution* solution);
extern void Actor_ClearPath(void* actor);

struct ObjectRefHandle {
    uint32_t value;
    ObjectRefHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : value(rhs.value) {}

    TESObjectREFR* Get() const {
        TESObjectREFR* ref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(this, ref);
        return ref;
    }
};

struct AIProcess {
    ObjectRefHandle GetCurrentFurniture();
};

struct MovementMessageNewPath {
    uint8_t header[0x18];
    BSPathingSolution* pathingSolution;
};

class PlayerCharacter {
public:
    uint8_t actorData[0x2F8];
    AIProcess* currentProcess;

    ObjectRefHandle GetOccupiedFurniture() const {
        if (currentProcess) {
            return currentProcess->GetCurrentFurniture();
        }
        return ObjectRefHandle();
    }

    virtual void ValidateNewPath(const MovementMessageNewPath& arNewPathMessage);
};

// src: PC_PDB_2019 0x140ec1e70
void PlayerCharacter::ValidateNewPath(const MovementMessageNewPath& arNewPathMessage)
{
    ObjectRefHandle handle = currentProcess ? ObjectRefHandle(currentProcess->GetCurrentFurniture()) : ObjectRefHandle();
    TESObjectREFR* furniture = handle.Get();
    if (furniture) {
        if (TESFurniture_ShouldPlayerPathTo(furniture)) {
            BSPathingSolution* solution = arNewPathMessage.pathingSolution;
            if (solution) {
                float maxDist = fMaxDistanceToPathToFurnitureS_uValue_str;
                if (BSPathingSolution_ComputeDetailedPathLength(solution) > maxDist) {
                    Actor_ClearPath(this);
                }
            }
        }
        furniture->handleRef.DecRefCount();
    }
}
}   // namespace ns_PlayerCharacter_ValidateNewPath

// @f4 0x140ec1f40  game/ai/PlayerCharacter.cpp:6364
namespace ns_PlayerCharacter_OnExperienceModified {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class ActorValue {
public:
    char pad000[0xd0];
    ActorValueInfo *pExperience;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();

struct XPChangeData {
    XPChangeData(unsigned int auiLevel, float afOriginal, float afDelta, bool abSyncing) throw();
    unsigned int uiLevel;
    float fOriginal;
    float fDelta;
    unsigned int uiExtra;
};

template <class T>
struct BSTOptional {
    T value;
    bool bEngaged;
    BSTOptional(const T &arValue) : value(arValue), bEngaged(true) {}
    BSTOptional &operator=(const T &arValue) {
        if (bEngaged) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bEngaged = true;
        }
        return *this;
    }
};

class HUDExperienceUpdateEvent {
public:
    HUDExperienceUpdateEvent(const XPChangeData &arData) : XPChange(arData) {}
    BSTOptional<XPChangeData> XPChange;
};


template <class T>
class BSTEventSource {
public:
    void Notify(const T &arEvent) throw();
};

extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char *BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent[];
extern char *BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent[];

namespace BSTGlobalEvent {
    template <class T>
    class EventSource {
    public:
        EventSource(void *apSource) throw();
    };
}

namespace GamePlayFormulas {
    float GetRequiredExperiencePoints(unsigned int auiLevel) throw();
}

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad008[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad060[0xcf1 - 0x60];
    unsigned char ucPerkCount;
    char padCF2[0xde0 - 0xcf2];
    BSTOptional<XPChangeData> LastXPChange;
    char padDF4[0xdfc - 0xdf4];
    unsigned char ucFlagsDFC;

    bool UpdateLevel() throw();
    void OnExperienceModified(float aOriginalValue, float aDelta);
};

extern PlayerCharacter *pPlayer_2;
extern unsigned int LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

template <class T>
static inline BSTEventSource<T> *GetEventSource(char *&arpSource, char *apStorage) {
    if (!arpSource)
        arpSource = reinterpret_cast<char *>(new (apStorage) BSTGlobalEvent::EventSource<T>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16));
    return reinterpret_cast<BSTEventSource<T> *>(arpSource + 16);
}

// src: PC_PDB_2019 0x140ec1f40
void PlayerCharacter::OnExperienceModified(float aOriginalValue, float aDelta) {
    unsigned int uiOldLevel = GetLevel();
    XPChangeData xpChange(uiOldLevel, aOriginalValue, aDelta, ((ucFlagsDFC >> 1) & 1) != 0);
    if (ucFlagsDFC & 2)
        LastXPChange = xpChange;
    GetEventSource<HUDExperienceUpdateEvent>(BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent, BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent)->Notify(HUDExperienceUpdateEvent(xpChange));
    if (UpdateLevel()) {
        unsigned char ucPerks = ucPerkCount;
        unsigned char ucNewCount = static_cast<unsigned char>(ucPerks - uiOldLevel + GetLevel());
        ucPerkCount = ucNewCount;
        PerkPointIncreaseEvent event = { ucNewCount };
        GetEventSource<PerkPointIncreaseEvent>(BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent, BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent)->Notify(event);
    }
    unsigned int uiLevel = pPlayer_2->GetLevel();
    float fRequired = GamePlayFormulas::GetRequiredExperiencePoints(uiLevel + 1) - GamePlayFormulas::GetRequiredExperiencePoints(uiLevel);
    PlayerCharacter *pPlayer = pPlayer_2;
    float fCurrent = pPlayer->GetValue(*BSTSingletonImplicit_ActorValue_QInstance().pExperience) - GamePlayFormulas::GetRequiredExperiencePoints(pPlayer->GetLevel());
    LoadingMenu_uiLoadGameLevel = pPlayer_2->GetLevel();
    LoadingMenu_fLoadGameLevelProgress = fCurrent;
    LoadingMenu_fLoadGameLevelThreshold = fRequired;
}
}   // namespace ns_PlayerCharacter_OnExperienceModified

// @f4 0x140ec2130  game/ai/PlayerCharacter.cpp:16806
namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_ctor {
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;

uint64_t PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(uint64_t self, uint64_t aSuppressMessages, uint64_t aSuppressAudio)
{
    *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(aSuppressMessages);
    *reinterpret_cast<uint8_t*>(self + 0x1) = static_cast<uint8_t>(aSuppressAudio);
    if (!(static_cast<uint8_t>(aSuppressMessages) == 0)) {
        PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter = (PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter + 1);
    }
    const uint8_t value421 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value421 == 0)) {
        PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter = (PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter + 1);
    }
    return self;
}
}   // namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_ctor

// @f4 0x140ec2180  game/ai/PlayerCharacter.cpp:16818
namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_dtor {
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;

void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value1 == 0)) {
        PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter = (PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter - 1);
    }
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(self);
    if (!(value361 == 0)) {
        PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter = (PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter - 1);
    }
}
}   // namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_dtor

// @f4 0x140ec21d0  game/ai/PlayerCharacter.cpp:16830
namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed {
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;

bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed()
{
    const uint32_t value261 = PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    return value261 != 0;
}
}   // namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed

// @f4 0x140ec2200  game/ai/PlayerCharacter.cpp:16835
namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed {
extern __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;

bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed()
{
    const uint32_t value261 = PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;
    return value261 != 0;
}
}   // namespace ns_PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed

// @f4 0x140ec2430  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PlayerCharacter_lambda_831ba88d_operator_call: notify the optional object, then report success.
int PlayerCharacter_lambda_831ba88d_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140ec2460  shared/tesforms/character/BGSBaseAlias.h:166
// PlayerCharacter_lambda_831ba88d_helper_func_cdecl: calls slot 6 of the object when there is one; always reports success.

class SlotSixObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Update();
};

unsigned int PlayerCharacter_lambda_831ba88d_helper_func_cdecl(SlotSixObject* a_object)
{
    if (a_object) {
        a_object->Update();
    }
    return 1;
}

// @f4 0x140ec24a0  game/ai/AIProcess.h:1380
namespace ns_PlayerCharacter_lambda_d835c3fd_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCharacter_lambda_d835c3fd_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_d835c3fd_operator_call

// @f4 0x140ec24d0  game/ai/AIProcess.h:1395
namespace ns_PlayerCharacter_lambda_248a6bb9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCharacter_lambda_248a6bb9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_248a6bb9_operator_call

// @f4 0x140ec2520  game/ai/PlayerCharacter.cpp:634
namespace ns_CriticalHitEvent_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S23_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter;
void atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* CriticalHitEvent_QEventSource()
{
	if (!(S23_PlayerCharacter & 1))
	{
		S23_PlayerCharacter |= 1;
		evtSource_PlayerCharacter.kLock.owningThread = 0;
		evtSource_PlayerCharacter.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter.kLock;
		InitArray(&evtSource_PlayerCharacter.kSinks);
		InitArray(&evtSource_PlayerCharacter.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter.kPendingUnregister);
		evtSource_PlayerCharacter.ucNotifying = 0;
		atexit_atonexit(atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter;
}
}   // namespace ns_CriticalHitEvent_QEventSource

// @f4 0x140ec25c0  game/ai/PlayerCharacter.cpp:651
uint64_t CriticalHitEvent_QEventSource();
uint64_t BSTEventSource_CriticalHitEvent_Event_Notify(uint64_t, uint64_t);

void CriticalHitEvent_NotifyOfCriticalHitEvent(uint64_t apActor, uint64_t apWeapon, uint64_t abSneakAttack)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    if (apActor == 0) {
        return;
    }
    localState1.value1 = apActor;
    localState1.value2 = apWeapon;
    localState1.value3 = static_cast<uint8_t>(abSneakAttack);
    const uint64_t callResult1 = CriticalHitEvent_QEventSource();
    BSTEventSource_CriticalHitEvent_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}

// @f4 0x140ec2600  game/ai/PlayerCharacter.cpp:676
namespace ns_BobbleheadCollected_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S24_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_2;
void atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* BobbleheadCollected_QEventSource()
{
	if (!(S24_PlayerCharacter & 1))
	{
		S24_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_2.kLock.owningThread = 0;
		evtSource_PlayerCharacter_2.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_2.kLock;
		InitArray(&evtSource_PlayerCharacter_2.kSinks);
		InitArray(&evtSource_PlayerCharacter_2.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_2.kPendingUnregister);
		evtSource_PlayerCharacter_2.ucNotifying = 0;
		atexit_atonexit(atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_2;
}
}   // namespace ns_BobbleheadCollected_QEventSource

// @f4 0x140ec26a0  game/ai/PlayerCharacter.cpp:677
namespace ns_Bounty_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S25_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_3;
void atexit_Bounty_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* Bounty_QEventSource()
{
	if (!(S25_PlayerCharacter & 1))
	{
		S25_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_3.kLock.owningThread = 0;
		evtSource_PlayerCharacter_3.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_3.kLock;
		InitArray(&evtSource_PlayerCharacter_3.kSinks);
		InitArray(&evtSource_PlayerCharacter_3.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_3.kPendingUnregister);
		evtSource_PlayerCharacter_3.ucNotifying = 0;
		atexit_atonexit(atexit_Bounty_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_3;
}
}   // namespace ns_Bounty_QEventSource

// @f4 0x140ec2740  game/ai/PlayerCharacter.cpp:678
namespace ns_ChestLooted_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S26_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_4;
void atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ChestLooted_QEventSource()
{
	if (!(S26_PlayerCharacter & 1))
	{
		S26_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_4.kLock.owningThread = 0;
		evtSource_PlayerCharacter_4.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_4.kLock;
		InitArray(&evtSource_PlayerCharacter_4.kSinks);
		InitArray(&evtSource_PlayerCharacter_4.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_4.kPendingUnregister);
		evtSource_PlayerCharacter_4.ucNotifying = 0;
		atexit_atonexit(atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_4;
}
}   // namespace ns_ChestLooted_QEventSource

// @f4 0x140ec27e0  game/ai/PlayerCharacter.cpp:679
namespace ns_CorpseEaten_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S27_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_5;
void atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* CorpseEaten_QEventSource()
{
	if (!(S27_PlayerCharacter & 1))
	{
		S27_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_5.kLock.owningThread = 0;
		evtSource_PlayerCharacter_5.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_5.kLock;
		InitArray(&evtSource_PlayerCharacter_5.kSinks);
		InitArray(&evtSource_PlayerCharacter_5.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_5.kPendingUnregister);
		evtSource_PlayerCharacter_5.ucNotifying = 0;
		atexit_atonexit(atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_5;
}
}   // namespace ns_CorpseEaten_QEventSource

// @f4 0x140ec2880  game/ai/PlayerCharacter.cpp:680
namespace ns_CustomMarkerUpdate_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S28_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_6;
void atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* CustomMarkerUpdate_QEventSource()
{
	if (!(S28_PlayerCharacter & 1))
	{
		S28_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_6.kLock.owningThread = 0;
		evtSource_PlayerCharacter_6.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_6.kLock;
		InitArray(&evtSource_PlayerCharacter_6.kSinks);
		InitArray(&evtSource_PlayerCharacter_6.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_6.kPendingUnregister);
		evtSource_PlayerCharacter_6.ucNotifying = 0;
		atexit_atonexit(atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_6;
}
}   // namespace ns_CustomMarkerUpdate_QEventSource

// @f4 0x140ec2920  game/ai/PlayerCharacter.cpp:681
namespace ns_DaysJailed_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S29_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_7;
void atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* DaysJailed_QEventSource()
{
	if (!(S29_PlayerCharacter & 1))
	{
		S29_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_7.kLock.owningThread = 0;
		evtSource_PlayerCharacter_7.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_7.kLock;
		InitArray(&evtSource_PlayerCharacter_7.kSinks);
		InitArray(&evtSource_PlayerCharacter_7.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_7.kPendingUnregister);
		evtSource_PlayerCharacter_7.ucNotifying = 0;
		atexit_atonexit(atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_7;
}
}   // namespace ns_DaysJailed_QEventSource

// @f4 0x140ec29c0  game/ai/PlayerCharacter.cpp:682
namespace ns_FatmanDeaths_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S30_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_8;
void atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* FatmanDeaths_QEventSource()
{
	if (!(S30_PlayerCharacter & 1))
	{
		S30_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_8.kLock.owningThread = 0;
		evtSource_PlayerCharacter_8.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_8.kLock;
		InitArray(&evtSource_PlayerCharacter_8.kSinks);
		InitArray(&evtSource_PlayerCharacter_8.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_8.kPendingUnregister);
		evtSource_PlayerCharacter_8.ucNotifying = 0;
		atexit_atonexit(atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_8;
}
}   // namespace ns_FatmanDeaths_QEventSource

// @f4 0x140ec2a60  game/ai/PlayerCharacter.cpp:683
namespace ns_FinePaid_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S31_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_9;
void atexit_FinePaid_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* FinePaid_QEventSource()
{
	if (!(S31_PlayerCharacter & 1))
	{
		S31_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_9.kLock.owningThread = 0;
		evtSource_PlayerCharacter_9.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_9.kLock;
		InitArray(&evtSource_PlayerCharacter_9.kSinks);
		InitArray(&evtSource_PlayerCharacter_9.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_9.kPendingUnregister);
		evtSource_PlayerCharacter_9.ucNotifying = 0;
		atexit_atonexit(atexit_FinePaid_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_9;
}
}   // namespace ns_FinePaid_QEventSource

// @f4 0x140ec2b00  game/ai/PlayerCharacter.cpp:684
namespace ns_FusionCoreConsumed_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S32_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_10;
void atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* FusionCoreConsumed_QEventSource()
{
	if (!(S32_PlayerCharacter & 1))
	{
		S32_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_10.kLock.owningThread = 0;
		evtSource_PlayerCharacter_10.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_10.kLock;
		InitArray(&evtSource_PlayerCharacter_10.kSinks);
		InitArray(&evtSource_PlayerCharacter_10.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_10.kPendingUnregister);
		evtSource_PlayerCharacter_10.ucNotifying = 0;
		atexit_atonexit(atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_10;
}
}   // namespace ns_FusionCoreConsumed_QEventSource

// @f4 0x140ec2ba0  game/ai/PlayerCharacter.cpp:685
namespace ns_FusionCoreEjected_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S33_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_11;
void atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* FusionCoreEjected_QEventSource()
{
	if (!(S33_PlayerCharacter & 1))
	{
		S33_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_11.kLock.owningThread = 0;
		evtSource_PlayerCharacter_11.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_11.kLock;
		InitArray(&evtSource_PlayerCharacter_11.kSinks);
		InitArray(&evtSource_PlayerCharacter_11.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_11.kPendingUnregister);
		evtSource_PlayerCharacter_11.ucNotifying = 0;
		atexit_atonexit(atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_11;
}
}   // namespace ns_FusionCoreEjected_QEventSource

// @f4 0x140ec2c40  game/ai/PlayerCharacter.cpp:686
namespace ns_HolotapeStateChanged_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S34_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_12;
void atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* HolotapeStateChanged_QEventSource()
{
	if (!(S34_PlayerCharacter & 1))
	{
		S34_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_12.kLock.owningThread = 0;
		evtSource_PlayerCharacter_12.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_12.kLock;
		InitArray(&evtSource_PlayerCharacter_12.kSinks);
		InitArray(&evtSource_PlayerCharacter_12.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_12.kPendingUnregister);
		evtSource_PlayerCharacter_12.ucNotifying = 0;
		atexit_atonexit(atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_12;
}
}   // namespace ns_HolotapeStateChanged_QEventSource

// @f4 0x140ec2ce0  game/ai/PlayerCharacter.cpp:687
namespace ns_InvestmentMade_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S35_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_13;
void atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* InvestmentMade_QEventSource()
{
	if (!(S35_PlayerCharacter & 1))
	{
		S35_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_13.kLock.owningThread = 0;
		evtSource_PlayerCharacter_13.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_13.kLock;
		InitArray(&evtSource_PlayerCharacter_13.kSinks);
		InitArray(&evtSource_PlayerCharacter_13.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_13.kPendingUnregister);
		evtSource_PlayerCharacter_13.ucNotifying = 0;
		atexit_atonexit(atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_13;
}
}   // namespace ns_InvestmentMade_QEventSource

// @f4 0x140ec2d80  game/ai/PlayerCharacter.cpp:688
namespace ns_ItemCrafted_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S36_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_14;
void atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ItemCrafted_QEventSource()
{
	if (!(S36_PlayerCharacter & 1))
	{
		S36_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_14.kLock.owningThread = 0;
		evtSource_PlayerCharacter_14.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_14.kLock;
		InitArray(&evtSource_PlayerCharacter_14.kSinks);
		InitArray(&evtSource_PlayerCharacter_14.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_14.kPendingUnregister);
		evtSource_PlayerCharacter_14.ucNotifying = 0;
		atexit_atonexit(atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_14;
}
}   // namespace ns_ItemCrafted_QEventSource

// @f4 0x140ec2e20  game/ai/PlayerCharacter.cpp:689
namespace ns_ItemPickpocketed_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S37_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_15;
void atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ItemPickpocketed_QEventSource()
{
	if (!(S37_PlayerCharacter & 1))
	{
		S37_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_15.kLock.owningThread = 0;
		evtSource_PlayerCharacter_15.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_15.kLock;
		InitArray(&evtSource_PlayerCharacter_15.kSinks);
		InitArray(&evtSource_PlayerCharacter_15.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_15.kPendingUnregister);
		evtSource_PlayerCharacter_15.ucNotifying = 0;
		atexit_atonexit(atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_15;
}
}   // namespace ns_ItemPickpocketed_QEventSource

// @f4 0x140ec2ec0  game/ai/PlayerCharacter.cpp:690
namespace ns_ItemSteal_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S38_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_16;
void atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ItemSteal_QEventSource()
{
	if (!(S38_PlayerCharacter & 1))
	{
		S38_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_16.kLock.owningThread = 0;
		evtSource_PlayerCharacter_16.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_16.kLock;
		InitArray(&evtSource_PlayerCharacter_16.kSinks);
		InitArray(&evtSource_PlayerCharacter_16.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_16.kPendingUnregister);
		evtSource_PlayerCharacter_16.ucNotifying = 0;
		atexit_atonexit(atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_16;
}
}   // namespace ns_ItemSteal_QEventSource

// @f4 0x140ec2f60  game/ai/PlayerCharacter.cpp:691
namespace ns_JailEscape_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S39_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_17;
void atexit_JailEscape_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* JailEscape_QEventSource()
{
	if (!(S39_PlayerCharacter & 1))
	{
		S39_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_17.kLock.owningThread = 0;
		evtSource_PlayerCharacter_17.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_17.kLock;
		InitArray(&evtSource_PlayerCharacter_17.kSinks);
		InitArray(&evtSource_PlayerCharacter_17.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_17.kPendingUnregister);
		evtSource_PlayerCharacter_17.ucNotifying = 0;
		atexit_atonexit(atexit_JailEscape_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_17;
}
}   // namespace ns_JailEscape_QEventSource

// @f4 0x140ec3000  game/ai/PlayerCharacter.cpp:692
namespace ns_Jailing_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S40_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_18;
void atexit_Jailing_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* Jailing_QEventSource()
{
	if (!(S40_PlayerCharacter & 1))
	{
		S40_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_18.kLock.owningThread = 0;
		evtSource_PlayerCharacter_18.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_18.kLock;
		InitArray(&evtSource_PlayerCharacter_18.kSinks);
		InitArray(&evtSource_PlayerCharacter_18.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_18.kPendingUnregister);
		evtSource_PlayerCharacter_18.ucNotifying = 0;
		atexit_atonexit(atexit_Jailing_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_18;
}
}   // namespace ns_Jailing_QEventSource

// @f4 0x140ec30a0  game/ai/PlayerCharacter.cpp:693
namespace ns_JunkItemFound_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S41_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_19;
void atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* JunkItemFound_QEventSource()
{
	if (!(S41_PlayerCharacter & 1))
	{
		S41_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_19.kLock.owningThread = 0;
		evtSource_PlayerCharacter_19.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_19.kLock;
		InitArray(&evtSource_PlayerCharacter_19.kSinks);
		InitArray(&evtSource_PlayerCharacter_19.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_19.kPendingUnregister);
		evtSource_PlayerCharacter_19.ucNotifying = 0;
		atexit_atonexit(atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_19;
}
}   // namespace ns_JunkItemFound_QEventSource

// @f4 0x140ec3140  game/ai/PlayerCharacter.cpp:694
namespace ns_LevelIncrease_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S42_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_20;
void atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* LevelIncrease_QEventSource()
{
	if (!(S42_PlayerCharacter & 1))
	{
		S42_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_20.kLock.owningThread = 0;
		evtSource_PlayerCharacter_20.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_20.kLock;
		InitArray(&evtSource_PlayerCharacter_20.kSinks);
		InitArray(&evtSource_PlayerCharacter_20.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_20.kPendingUnregister);
		evtSource_PlayerCharacter_20.ucNotifying = 0;
		atexit_atonexit(atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_20;
}
}   // namespace ns_LevelIncrease_QEventSource

// @f4 0x140ec31e0  game/ai/PlayerCharacter.cpp:695
namespace ns_LocationMarkerArrayUpdate_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S43_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_21;
void atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* LocationMarkerArrayUpdate_QEventSource()
{
	if (!(S43_PlayerCharacter & 1))
	{
		S43_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_21.kLock.owningThread = 0;
		evtSource_PlayerCharacter_21.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_21.kLock;
		InitArray(&evtSource_PlayerCharacter_21.kSinks);
		InitArray(&evtSource_PlayerCharacter_21.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_21.kPendingUnregister);
		evtSource_PlayerCharacter_21.ucNotifying = 0;
		atexit_atonexit(atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_21;
}
}   // namespace ns_LocationMarkerArrayUpdate_QEventSource

// @f4 0x140ec3280  game/ai/PlayerCharacter.cpp:696
namespace ns_MineDisarmed_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S44_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_22;
void atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* MineDisarmed_QEventSource()
{
	if (!(S44_PlayerCharacter & 1))
	{
		S44_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_22.kLock.owningThread = 0;
		evtSource_PlayerCharacter_22.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_22.kLock;
		InitArray(&evtSource_PlayerCharacter_22.kSinks);
		InitArray(&evtSource_PlayerCharacter_22.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_22.kPendingUnregister);
		evtSource_PlayerCharacter_22.ucNotifying = 0;
		atexit_atonexit(atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_22;
}
}   // namespace ns_MineDisarmed_QEventSource

// @f4 0x140ec3320  game/ai/PlayerCharacter.cpp:697
namespace ns_MysteriousStrangerVisits_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S45_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_23;
void atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* MysteriousStrangerVisits_QEventSource()
{
	if (!(S45_PlayerCharacter & 1))
	{
		S45_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_23.kLock.owningThread = 0;
		evtSource_PlayerCharacter_23.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_23.kLock;
		InitArray(&evtSource_PlayerCharacter_23.kSinks);
		InitArray(&evtSource_PlayerCharacter_23.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_23.kPendingUnregister);
		evtSource_PlayerCharacter_23.ucNotifying = 0;
		atexit_atonexit(atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_23;
}
}   // namespace ns_MysteriousStrangerVisits_QEventSource

// @f4 0x140ec33c0  game/ai/PlayerCharacter.cpp:698
namespace ns_PlayerAddicted_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S46_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_24;
void atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerAddicted_QEventSource()
{
	if (!(S46_PlayerCharacter & 1))
	{
		S46_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_24.kLock.owningThread = 0;
		evtSource_PlayerCharacter_24.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_24.kLock;
		InitArray(&evtSource_PlayerCharacter_24.kSinks);
		InitArray(&evtSource_PlayerCharacter_24.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_24.kPendingUnregister);
		evtSource_PlayerCharacter_24.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_24;
}
}   // namespace ns_PlayerAddicted_QEventSource

// @f4 0x140ec3460  game/ai/PlayerCharacter.cpp:699
namespace ns_PlayerDifficultySettingChanged_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S47_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_25;
void atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerDifficultySettingChanged_QEventSource()
{
	if (!(S47_PlayerCharacter & 1))
	{
		S47_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_25.kLock.owningThread = 0;
		evtSource_PlayerCharacter_25.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_25.kLock;
		InitArray(&evtSource_PlayerCharacter_25.kSinks);
		InitArray(&evtSource_PlayerCharacter_25.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_25.kPendingUnregister);
		evtSource_PlayerCharacter_25.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_25;
}
}   // namespace ns_PlayerDifficultySettingChanged_QEventSource

// @f4 0x140ec3500  game/ai/PlayerCharacter.cpp:700
namespace ns_PlayerInDialogueChanged_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S48_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_26;
void atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerInDialogueChanged_QEventSource()
{
	if (!(S48_PlayerCharacter & 1))
	{
		S48_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_26.kLock.owningThread = 0;
		evtSource_PlayerCharacter_26.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_26.kLock;
		InitArray(&evtSource_PlayerCharacter_26.kSinks);
		InitArray(&evtSource_PlayerCharacter_26.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_26.kPendingUnregister);
		evtSource_PlayerCharacter_26.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_26;
}
}   // namespace ns_PlayerInDialogueChanged_QEventSource

// @f4 0x140ec35a0  game/ai/PlayerCharacter.cpp:701
namespace ns_PlayerLifeStateChanged_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S49_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_27;
void atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerLifeStateChanged_QEventSource()
{
	if (!(S49_PlayerCharacter & 1))
	{
		S49_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_27.kLock.owningThread = 0;
		evtSource_PlayerCharacter_27.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_27.kLock;
		InitArray(&evtSource_PlayerCharacter_27.kSinks);
		InitArray(&evtSource_PlayerCharacter_27.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_27.kPendingUnregister);
		evtSource_PlayerCharacter_27.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_27;
}
}   // namespace ns_PlayerLifeStateChanged_QEventSource

// @f4 0x140ec3640  game/ai/PlayerCharacter.cpp:702
namespace ns_PoisonedWeapon_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S50_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_28;
void atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PoisonedWeapon_QEventSource()
{
	if (!(S50_PlayerCharacter & 1))
	{
		S50_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_28.kLock.owningThread = 0;
		evtSource_PlayerCharacter_28.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_28.kLock;
		InitArray(&evtSource_PlayerCharacter_28.kSinks);
		InitArray(&evtSource_PlayerCharacter_28.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_28.kPendingUnregister);
		evtSource_PlayerCharacter_28.ucNotifying = 0;
		atexit_atonexit(atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_28;
}
}   // namespace ns_PoisonedWeapon_QEventSource

// @f4 0x140ec36e0  game/ai/PlayerCharacter.cpp:703
namespace ns_RelationshipChange_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S51_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_29;
void atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* RelationshipChange_QEventSource()
{
	if (!(S51_PlayerCharacter & 1))
	{
		S51_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_29.kLock.owningThread = 0;
		evtSource_PlayerCharacter_29.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_29.kLock;
		InitArray(&evtSource_PlayerCharacter_29.kSinks);
		InitArray(&evtSource_PlayerCharacter_29.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_29.kPendingUnregister);
		evtSource_PlayerCharacter_29.ucNotifying = 0;
		atexit_atonexit(atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_29;
}
}   // namespace ns_RelationshipChange_QEventSource

// @f4 0x140ec3780  game/ai/PlayerCharacter.cpp:704
namespace ns_RicochetHit_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S52_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_30;
void atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* RicochetHit_QEventSource()
{
	if (!(S52_PlayerCharacter & 1))
	{
		S52_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_30.kLock.owningThread = 0;
		evtSource_PlayerCharacter_30.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_30.kLock;
		InitArray(&evtSource_PlayerCharacter_30.kSinks);
		InitArray(&evtSource_PlayerCharacter_30.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_30.kPendingUnregister);
		evtSource_PlayerCharacter_30.ucNotifying = 0;
		atexit_atonexit(atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_30;
}
}   // namespace ns_RicochetHit_QEventSource

// @f4 0x140ec3820  game/ai/PlayerCharacter.cpp:705
namespace ns_SandmanKill_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S53_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_31;
void atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SandmanKill_QEventSource()
{
	if (!(S53_PlayerCharacter & 1))
	{
		S53_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_31.kLock.owningThread = 0;
		evtSource_PlayerCharacter_31.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_31.kLock;
		InitArray(&evtSource_PlayerCharacter_31.kSinks);
		InitArray(&evtSource_PlayerCharacter_31.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_31.kPendingUnregister);
		evtSource_PlayerCharacter_31.ucNotifying = 0;
		atexit_atonexit(atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_31;
}
}   // namespace ns_SandmanKill_QEventSource

// @f4 0x140ec38c0  game/ai/PlayerCharacter.cpp:706
namespace ns_SpeechChallengeSucceeded_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S54_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_32;
void atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SpeechChallengeSucceeded_QEventSource()
{
	if (!(S54_PlayerCharacter & 1))
	{
		S54_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_32.kLock.owningThread = 0;
		evtSource_PlayerCharacter_32.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_32.kLock;
		InitArray(&evtSource_PlayerCharacter_32.kSinks);
		InitArray(&evtSource_PlayerCharacter_32.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_32.kPendingUnregister);
		evtSource_PlayerCharacter_32.ucNotifying = 0;
		atexit_atonexit(atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_32;
}
}   // namespace ns_SpeechChallengeSucceeded_QEventSource

// @f4 0x140ec3960  game/ai/PlayerCharacter.cpp:707
namespace ns_TerminalHacked_QEventSource {
union QueueLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } fields;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    void Initialize()
    {
        fields.owner = 0;
        fields.depth = 0;
        (void)Read();
    }
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

struct QueueArray
{
    ArrayStorage storage;
    uint32_t count;
};

struct GuardedQueues
{
    QueueLock lock;
    QueueArray pending;
    QueueArray active;
    QueueArray completed;
    bool updating;
};

extern GuardedQueues evtSource_PlayerCharacter_33;
extern uint32_t S55_PlayerCharacter;
void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);
void atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*cleanup)());

inline void InitializeArray(QueueArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.count);
}

GuardedQueues* TerminalHacked_QEventSource()
{
    uint32_t flags = S55_PlayerCharacter;
    if (!(static_cast<uint8_t>(flags) & 1)) {
        S55_PlayerCharacter = flags | 1;
        evtSource_PlayerCharacter_33.lock.Initialize();
        InitializeArray(evtSource_PlayerCharacter_33.pending);
        InitializeArray(evtSource_PlayerCharacter_33.active);
        InitializeArray(evtSource_PlayerCharacter_33.completed);
        evtSource_PlayerCharacter_33.updating = false;
        atexit_atonexit(atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_PlayerCharacter_33;
}
}   // namespace ns_TerminalHacked_QEventSource

// @f4 0x140ec3a00  game/ai/PlayerCharacter.cpp:708
namespace ns_WeaponAttack_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S56_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_34;
void atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* WeaponAttack_QEventSource()
{
	if (!(S56_PlayerCharacter & 1))
	{
		S56_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_34.kLock.owningThread = 0;
		evtSource_PlayerCharacter_34.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_34.kLock;
		InitArray(&evtSource_PlayerCharacter_34.kSinks);
		InitArray(&evtSource_PlayerCharacter_34.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_34.kPendingUnregister);
		evtSource_PlayerCharacter_34.ucNotifying = 0;
		atexit_atonexit(atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_34;
}
}   // namespace ns_WeaponAttack_QEventSource

// @f4 0x140ec3aa0  game/ai/PlayerCharacter.cpp:714
namespace ns_TravelMarkerStateChange_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S57_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_35;
void atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* TravelMarkerStateChange_QEventSource()
{
	if (!(S57_PlayerCharacter & 1))
	{
		S57_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_35.kLock.owningThread = 0;
		evtSource_PlayerCharacter_35.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_35.kLock;
		InitArray(&evtSource_PlayerCharacter_35.kSinks);
		InitArray(&evtSource_PlayerCharacter_35.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_35.kPendingUnregister);
		evtSource_PlayerCharacter_35.ucNotifying = 0;
		atexit_atonexit(atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_35;
}
}   // namespace ns_TravelMarkerStateChange_QEventSource

// @f4 0x140ec3b40  game/ai/PlayerCharacter.cpp:766
namespace ns_FirstThirdPersonSwitch_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S59_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_37;
void atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* FirstThirdPersonSwitch_QEventSource()
{
	if (!(S59_PlayerCharacter & 1))
	{
		S59_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_37.kLock.owningThread = 0;
		evtSource_PlayerCharacter_37.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_37.kLock;
		InitArray(&evtSource_PlayerCharacter_37.kSinks);
		InitArray(&evtSource_PlayerCharacter_37.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_37.kPendingUnregister);
		evtSource_PlayerCharacter_37.ucNotifying = 0;
		atexit_atonexit(atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_37;
}
}   // namespace ns_FirstThirdPersonSwitch_QEventSource

// @f4 0x140ec3be0  game/ai/PlayerCharacter.cpp:782
namespace ns_FirstThirdPersonSwitch_NotifyPerspectiveChange {
struct Local18;

struct Local18
{
	unsigned int u0;
	unsigned int u4;
};

unsigned __int64 FirstThirdPersonSwitch_QEventSource();
void BSTEventSource_FirstThirdPersonSwitch_Event_Notify(unsigned __int64, void*);

void FirstThirdPersonSwitch_NotifyPerspectiveChange(unsigned int eFrom, unsigned int eTo)
{
	Local18 e;
	if ((unsigned int)eFrom != (unsigned int)eTo)
	{
	e.u0 = (unsigned int)eFrom;
	e.u4 = (unsigned int)eTo;
	unsigned __int64 eventSource = FirstThirdPersonSwitch_QEventSource();
	BSTEventSource_FirstThirdPersonSwitch_Event_Notify(eventSource, &e);
	}
}
}   // namespace ns_FirstThirdPersonSwitch_NotifyPerspectiveChange

// @f4 0x140ec3c10  game/ai/PlayerCharacter.cpp:796
namespace ns_PlayerActiveEffectChanged_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S60_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_38;
void atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerActiveEffectChanged_QEventSource()
{
	if (!(S60_PlayerCharacter & 1))
	{
		S60_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_38.kLock.owningThread = 0;
		evtSource_PlayerCharacter_38.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_38.kLock;
		InitArray(&evtSource_PlayerCharacter_38.kSinks);
		InitArray(&evtSource_PlayerCharacter_38.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_38.kPendingUnregister);
		evtSource_PlayerCharacter_38.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_38;
}
}   // namespace ns_PlayerActiveEffectChanged_QEventSource

// @f4 0x140ec3cb0  game/ai/PlayerCharacter.cpp:17477
namespace ns_SpellExpiredFeedback_Clear {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t capacity;
    union {
        void* Buffer;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : Buffer; }
};

struct SmallArray {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* allocator);

extern SmallArray SpellExpiredFeedback_DataA;

// src: reasoned name (frees the global small array's storage and empties it)
void SpellExpiredFeedback_Clear()
{
    if (SpellExpiredFeedback_DataA.allocator.GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&SpellExpiredFeedback_DataA.allocator);
        SpellExpiredFeedback_DataA.count.size = 0;
    }
}
}   // namespace ns_SpellExpiredFeedback_Clear

// @f4 0x140ec3cf0  game/ai/PlayerCharacter.cpp:830
// addr: 0x140ec3cf0
// src: public symbols, PC_PDB_2019 0x140ec3cf0
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;
struct UpdateData
{
    float fTime;
    void* pCamera;
    unsigned int uiFlags;
    unsigned int pad14;
    unsigned int pad18;
};
void ProcessForwardableRequest(void* a, void* b);
void UpdatePlayerScenegraph(float afTime, void* ar3dRoot, void* apCamera, bool abWarpCollision)
{
    UpdateData updateData;
    updateData.fTime = afTime;
    int old = etMemContextS;
    unsigned int v = 1;
    if (!abWarpCollision) v = 0x101;
    updateData.uiFlags = v;
    etMemContextS = 0x66;
    updateData.pad14 = 0;
    updateData.pad18 = 0;
    updateData.pCamera = apCamera;
    ProcessForwardableRequest(ar3dRoot, &updateData);
    etMemContextS = old;
}

// @f4 0x140ec4310  game/ai/PlayerCharacter.cpp:16986
namespace ns_PerkUtilities_ClearHighlightedObjects {
namespace PerkUtilities {
void ClearHighlightedObjects();
}

struct VatsEffectTarget {
    volatile long refCount;
    ~VatsEffectTarget();
};

struct HighlightEntry {
    uint32_t key;
    uint32_t pad;
    VatsEffectTarget* value;
    void* next;
};

struct VatsEffectControl {
    static void Disable(bool clear);
};

struct MemoryManager {
public:
    void Deallocate(void* memory, bool align);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
    friend void PerkUtilities::ClearHighlightedObjects();
};

extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiSize;
extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiFree;
extern "C" uint32_t PerkUtilities_HighlightedObjectMap_uiLastFree;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" float real_3f800000;
extern "C" float ImageSpaceEffectVatsTarget_fBurstAmount;
extern "C" float ImageSpaceEffectVatsTarget_fBrightness;
extern "C" HighlightEntry* PerkUtilities_HighlightedObjectMap_pTable;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter(const uint32_t* key, VatsEffectTarget* const* value);

namespace PerkUtilities {

// src: PC_PDB_2019 0x140ec4310
void ClearHighlightedObjects()
{
    // Only do work when the table holds targets that have not been processed yet.
    if (PerkUtilities_HighlightedObjectMap_uiSize - PerkUtilities_HighlightedObjectMap_uiFree != 0) {
        ImageSpaceEffectVatsTarget_fBurstAmount = 0.0f;
        ImageSpaceEffectVatsTarget_fBrightness = real_3f800000;
        VatsEffectControl::Disable(true);

        HighlightEntry* entry = PerkUtilities_HighlightedObjectMap_pTable;
        if (entry != 0) {
            uint32_t count = PerkUtilities_HighlightedObjectMap_uiSize;
            if (count != 0) {
                do {
                    --count;
                    if (entry->next != 0) {
                        uint32_t key = entry->key;
                        BSTScatterTableKernel_NoOpFunctor_PlayerCharacter(&key, &entry->value);
                        VatsEffectTarget* target = entry->value;
                        entry->next = 0;
                        // Release the target and free it when the last reference goes away.
                        if (target != 0 && _InterlockedDecrement(&target->refCount) == 0) {
                            target->~VatsEffectTarget();
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                            MemoryManager_Instance_cbuffer.Deallocate(target, false);
                        }
                    }
                    ++entry;
                } while (count != 0);
            }
        } else {
            PerkUtilities_HighlightedObjectMap_uiSize = 0;
        }

        PerkUtilities_HighlightedObjectMap_uiFree = PerkUtilities_HighlightedObjectMap_uiSize;
        PerkUtilities_HighlightedObjectMap_uiLastFree = PerkUtilities_HighlightedObjectMap_uiSize;
    }
}

} // namespace PerkUtilities
}   // namespace ns_PerkUtilities_ClearHighlightedObjects

// @f4 0x140ec4930  game/ai/PlayerCharacter.cpp:17201
namespace ns_PerkUtilities_RemoveGrenadeTrajectory {
struct Object;
struct TESObjectREFR;
struct NiRefObject;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

struct TESObjectREFR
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
    virtual void* Set3D(int, unsigned char);
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern NiRefObject* PerkUtilities_spGrenadeTrajectoryEffect;
extern int BGSEquipIndex_INVALID;
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PerkUtilities_hGrenadeTrajectory;
extern int PerkUtilities_GrenadeEquipIndex;
extern void* PerkUtilities_pGrenadeProjectile;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectCELL_RemoveReference(void*, void*);
void* DeferredDeleter_Add_BSPointerHandle(void*);

void PerkUtilities_RemoveGrenadeTrajectory()
{
    Object* spgrenadeTrajectory;
    spgrenadeTrajectory = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&PerkUtilities_hGrenadeTrajectory, &spgrenadeTrajectory);
    void* value7 = spgrenadeTrajectory;
    if (spgrenadeTrajectory != 0)
    {
        TESObjectREFR* value4 = (TESObjectREFR*)spgrenadeTrajectory;
        if (spgrenadeTrajectory->mb8 != 0)
        {
            void* value2 = spgrenadeTrajectory;
            TESObjectCELL_RemoveReference(spgrenadeTrajectory->mb8, spgrenadeTrajectory);
            value4 = (TESObjectREFR*)value2;
        }
        value4->Set3D(0, 1);
        DeferredDeleter_Add_BSPointerHandle(&PerkUtilities_hGrenadeTrajectory);
        value7 = value4;
    }
    PerkUtilities_hGrenadeTrajectory = BSUntypedPointerHandle_21_5_hNull;
    PerkUtilities_pGrenadeProjectile = 0;
    PerkUtilities_GrenadeEquipIndex = BGSEquipIndex_INVALID;
    Object4* value10 = (Object4*)value7;
    if (PerkUtilities_spGrenadeTrajectoryEffect != 0)
    {
        NiRefObject* value8 = PerkUtilities_spGrenadeTrajectoryEffect;
        PerkUtilities_spGrenadeTrajectoryEffect = 0;
        long count0 = _InterlockedDecrement((long*)&value8->m_uiRefCount);
        if (count0 == 0)
        {
            value8->DeleteThis();
        }
        value10 = (Object4*)spgrenadeTrajectory;
    }
    int value14 = -1;
    if (value10 != 0)
    {
        Object5* sub = (Object5*)&value10->m20;
        long result6 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result6) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value14 = result6;
    }
}
}   // namespace ns_PerkUtilities_RemoveGrenadeTrajectory

// @f4 0x140ec4d50  game/ai/PlayerCharacter.cpp:1431
namespace ns_ClearAllWaterEffects {
// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate() throw();

    ScrapHeap* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }

    T* begin() { T* p = (T*)this->pData; if (!this->size) p = 0; return p; }
    T* end() { return !this->size ? 0 : (T*)this->pData + this->size; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor {
public:
    void ClearWaterEffects() throw();
    bool CollectFollowers(BSScrapArray<Actor*>& arFollowers) throw();
};

// The player character singleton.
extern Actor* pPlayer_2;

namespace {

// src: PC_PDB_2019 0x140ec4d50
void ClearAllWaterEffects()
{
    Actor* pPlayer = pPlayer_2;
    if (pPlayer) {
        pPlayer->ClearWaterEffects();
        BSScrapArray<Actor*> followersA;
        followersA.Reserve(5);
        pPlayer_2->CollectFollowers(followersA);
        for (Actor** ppIter = followersA.begin(), **ppEnd = followersA.end(); ppIter != ppEnd; ++ppIter) {
            if (*ppIter)
                (*ppIter)->ClearWaterEffects();
        }
    }
}

}
}   // namespace ns_ClearAllWaterEffects

// @f4 0x140ec4e50  game/ai/PlayerCharacter.cpp:2017
namespace ns_SetZoneAttachDetachTimes {
class TESObjectREFR;
class TESWorldSpace;
void SetZoneAttachDetachTimes(uint8_t *a1);
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};
class TESWorldSpace {
public:
    BGSEncounterZone * GetEncounterZone() const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_Calendar;
extern uint8_t * pPlayer_2;

inline uint8_t * acc_0xb8_0(uint8_t *r) { return *(uint8_t * *)(r + 0xb8); }

void SetZoneAttachDetachTimes(uint8_t *apNewZone)
{
    uint32_t v1;
    uint8_t *self;
    uint8_t *v2;

    self = (uint8_t *)0x0;
    if (*(uint8_t **)(pPlayer_2 + 0xb8) != (uint8_t *)0x0) {
        self = ((uint8_t *)(((TESObjectCELL *)(acc_0xb8_0((uint8_t *)(pPlayer_2))))->GetEncounterZone()));
    }
    else {
        v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_2))->GetWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v2 = ((uint8_t *)(((TESObjectREFR *)(pPlayer_2))->GetWorldSpace()));
            self = ((uint8_t *)(((TESWorldSpace *)(v2))->GetEncounterZone()));
        }
    }
    if (self != apNewZone) {
        v1 = ((Calendar *)(BSTSingletonSDMBase_pinstanceS_Calendar))->GetHoursPassed();
        if (self != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(self))->SetDetachTime(v1);
        }
        if (apNewZone != (uint8_t *)0x0) {
            ((BGSEncounterZone *)(apNewZone))->SetAttachTime(v1);
        }
    }
    return;
}
}   // namespace ns_SetZoneAttachDetachTimes

// @f4 0x140ec4f10  game/ai/PlayerCharacter.cpp:2382
namespace ns_PlayerCharacter_lambda_247a5d98_operator_call {
// src: PC_PDB_2019 0x140ec4f10 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer_2;
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
uint8_t* ActiveEffect_QEffectSetting(uint8_t*);
void MagicTarget_Dispel_EffectSetting(uint8_t*, uint8_t*, uint8_t*);

struct Acc48_uint64_t {
    uint8_t pad[0x48];
    uint64_t f;
    uint64_t Get() const { return f; }
};

uint32_t PlayerCharacter_lambda_247a5d98_operator_call(uint8_t* self, uint8_t* arspEffect)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* instanceData;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint8_t* effectSetting;
        v0 = (*(uint64_t*)(arspEffect) != (uint64_t)0) ? ((const Acc48_uint64_t*)(*(uint64_t*)(arspEffect)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        t0 = *(uint64_t*)(self + 0x8);
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x100);
        instanceData = ExtraDataList_GetInstanceData((uint8_t*)t1);
        t3 = *(uint64_t*)(self);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x80));
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r6 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x8))((v0 + (uint64_t)0x80), t5, instanceData);
        if (((uint8_t)r6 != (uint8_t)0x0)) {
            t7 = *(uint64_t*)(arspEffect);
            t8 = pPlayer_2;
            effectSetting = ActiveEffect_QEffectSetting((uint8_t*)t7);
            MagicTarget_Dispel_EffectSetting((uint8_t*)(t8 + (uint64_t)0x110), effectSetting, 0);
            v1 = t8;
        } else {
            v1 = v0;
        }
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_247a5d98_operator_call

// @f4 0x140ec5090  game/ai/PlayerCharacter.cpp:2590
namespace ns_PlayerCharacter_lambda_22a6eea3_operator_call {
extern "C" int CombatGroup_ForEachMemberT_lambda_620b808c(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget_Actor(void* self, void* arg);
extern "C" void* pPlayer_2;

extern "C" int PlayerCharacter_lambda_22a6eea3_operator_call(void* self, void* apGroup)
{
    void* local;
    if (CombatGroup_ForEachMemberT_lambda_620b808c(apGroup, &local, 0)) {
        CombatGroup_RemoveTarget_Actor(apGroup, pPlayer_2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_22a6eea3_operator_call

// @f4 0x140ec50d0  game/ai/PlayerCharacter.cpp:2596
namespace ns_PlayerCharacter_lambda_22a6eea3_helper_func_cdecl {
extern "C" int CombatGroup_ForEachMemberT_lambda_620b808c(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget_Actor(void* self, void* arg);
extern "C" void* pPlayer_2;

extern "C" int PlayerCharacter_lambda_22a6eea3_helper_func_cdecl(void* apGroup)
{
    void* local;
    if (CombatGroup_ForEachMemberT_lambda_620b808c(apGroup, &local, 0)) {
        CombatGroup_RemoveTarget_Actor(apGroup, pPlayer_2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_22a6eea3_helper_func_cdecl

// @f4 0x140ec5120  game/ai/PlayerCharacter.cpp:2591
namespace ns_PlayerCharacter_lambda_620b808c_operator_call {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the second argument, else 0.
uint32_t PlayerCharacter_lambda_620b808c_operator_call(void* owner, NegatedCheckSubject* arMember)
{
    return TESObjectREFR_IsCellAttached(arMember) ? 0 : 1;
}
}   // namespace ns_PlayerCharacter_lambda_620b808c_operator_call

// @f4 0x140ec5140  game/ai/PlayerCharacter.cpp:2591
namespace ns_PlayerCharacter_lambda_620b808c_helper_func_cdecl {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the argument, else 0.
uint32_t PlayerCharacter_lambda_620b808c_helper_func_cdecl(NegatedCheckSubject* arMember)
{
    return TESObjectREFR_IsCellAttached(arMember) ? 0 : 1;
}
}   // namespace ns_PlayerCharacter_lambda_620b808c_helper_func_cdecl

// @f4 0x140ec51e0  game/ai/PlayerCharacter.cpp:3501
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t PlayerCharacter_lambda_53935fb6_operator_call(void* self, void* apMuzzleFlash)
{
    void* param_rax = *(void**)self;
    void* param_r8 = *(void**)((uint8_t*)self + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(apMuzzleFlash, param_xmm1, param_r8);

    return 1;
}

// @f4 0x140ec56a0  game/ai/PlayerCharacter.cpp:3631
namespace ns_PlayerCharacter_lambda_2a26719a_operator_call {
extern unsigned __int64 pPlayer_2;
float TESObjectREFR_GetDistanceSqFromReference(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int PlayerCharacter_lambda_2a26719a_operator_call(void*, unsigned __int64 apRef1, unsigned __int64 apRef2)
{
	unsigned __int64 v0 = pPlayer_2;
	float distanceSqFromReference = TESObjectREFR_GetDistanceSqFromReference(apRef1, v0, 0, 0, 1);
	float distanceSqFromReference2 = TESObjectREFR_GetDistanceSqFromReference(apRef2, v0, 0, 0, 1);
	return (int)(distanceSqFromReference - distanceSqFromReference2);
}
}   // namespace ns_PlayerCharacter_lambda_2a26719a_operator_call

// @f4 0x140ec5710  game/ai/PlayerCharacter.cpp:3631
namespace ns_PlayerCharacter_lambda_2a26719a_helper_func_cdecl {
extern "C" float TESObjectREFR_GetDistanceSqFromReference(void* self, void* a, int b, int c, uint8_t d);
extern "C" void* pPlayer_2;

extern "C" int PlayerCharacter_lambda_2a26719a_helper_func_cdecl(void* apRef1, void* apRef2)
{
    void* g = pPlayer_2;
    float f1 = TESObjectREFR_GetDistanceSqFromReference(apRef1, g, 0, 0, 1);
    float f2 = TESObjectREFR_GetDistanceSqFromReference(apRef2, g, 0, 0, 1);
    return static_cast<int>(f1 - f2);
}
}   // namespace ns_PlayerCharacter_lambda_2a26719a_helper_func_cdecl

// @f4 0x140ec57b0  game/ai/PlayerCharacter.cpp:3919
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t PlayerCharacter_lambda_00600dc5_operator_call(void* self, void* apMuzzleFlash)
{
    void* param_rax = *(void**)self;
    void* param_r8 = *(void**)((uint8_t*)self + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(apMuzzleFlash, param_xmm1, param_r8);

    return 1;
}

// @f4 0x140ec57e0  game/ai/PlayerCharacter.cpp:4660
namespace ns_SetStartSpellFunctor {
struct SpellItem;

// Return value of the 0x400 slot.  src: reasoned name
struct A {
    char pad000[4];
    uint32_t flags;     // +4
};

// Return value of the 0x3d0 slot.  src: reasoned name
struct B {
    char pad000[0x170];
    int32_t field170;   // +0x170
};

// Virtual table of the object (slots 0x3d0 and 0x400).  src: reasoned name
struct Vtbl {
    char pad000[0x3d0];
    B* (*slot3d0)(SpellItem* self);       // +0x3d0
    char pad3d8[0x28];
    A* (*slot400)(SpellItem* self);       // +0x400
};

struct SpellItem {
    Vtbl* vtbl;         // +0
};

// Interface method used to read the scalar value.  src: reasoned name
struct SubVtbl {
    char pad000[8];
    float (*get)(void* sub, B* b);  // +8
};

struct Sub {
    SubVtbl* vtbl;      // +0
};

// Global interface object with the sub-object at +0x58.  src: reasoned name
struct Iface {
    char pad000[0x58];
    Sub sub;            // +0x58
};

extern "C" Iface* pPlayer_2;
extern "C" int32_t iPCStartSpellSkillLevel_uValue_str;
extern "C" void Actor_AddSpell(void* iface, SpellItem* self);

// Tests the flag and distance before reporting the object.  src: reasoned name
int SetStartSpellFunctor(SpellItem* apForm)
{
    A* a = apForm->vtbl->slot400(apForm);
    if ((a->flags & 0x20000) == 0)
        return BSContainer::Continue;

    B* b = apForm->vtbl->slot3d0(apForm);
    if (b->field170 == 2) {
        Iface* iface = pPlayer_2;
        Sub* sub = (Sub*)((char*)iface + 0x58);
        float value = sub->vtbl->get(sub, b);
        if ((int)value < iPCStartSpellSkillLevel_uValue_str)
            return BSContainer::Continue;
    }

    Actor_AddSpell(pPlayer_2, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_SetStartSpellFunctor

// @f4 0x140ec5860  game/ai/PlayerCharacter.cpp:5108
namespace ns_GetPlayerVoiceNode {
class NiNode;

class NiAVObject {
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V03();
    virtual NiNode* IsNode(); // 0x20
};

class NiNode : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t pad130;
    uint16_t childCount;
};

static __forceinline NiAVObject* GetFirstChild(NiAVObject* obj) {
    if (!obj) {
        return nullptr;
    }
    NiNode* node = obj->IsNode();
    if (node && node->childCount > 0) {
        return node->children[0];
    }
    return nullptr;
}

extern "C" NiAVObject* GetPlayerVoiceNode(NiAVObject* ap3D) {
    NiAVObject* first = GetFirstChild(ap3D);
    return first ? first : ap3D;
}
}   // namespace ns_GetPlayerVoiceNode

// @f4 0x140ec5aa0  game/ai/PlayerCharacter.cpp:5156
namespace ns_ClearPlayerAudioOverrides {
// src: PC_PDB_2019 0x140ec5aa0

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiAVObject* GetAudioObject();
};

class BSAudioManager
{
public:
    void UnRegisterObjectOutputOverride(const NiAVObject* apObject);
    void ClearLocationOverride(const NiAVObject* apObject);
};

BSAudioManager* BSAudioManager_QInstance();


namespace {
 NiAVObject* FindAudioObject(NiAVObject* apObject)
{
    NiAVObject* pFound;
    if (apObject == 0)
        return 0;
    pFound = apObject->GetAudioObject();
    if (pFound == 0 || *(unsigned short*)((char*)pFound + 0x132) <= 0)
        return 0;
    return **(NiAVObject***)((char*)pFound + 0x128);
}
} // namespace

void ClearPlayerAudioOverrides(NiAVObject* apFirst, NiAVObject* apThird)
{
    NiAVObject* pFirst = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pFirst ? pFirst : apFirst);
    NiAVObject* pThird = FindAudioObject(apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pThird ? pThird : apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apThird);
    NiAVObject* pLast = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(pLast ? pLast : apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(apFirst);
}
}   // namespace ns_ClearPlayerAudioOverrides

// @f4 0x140ec5bd0  game/ai/PlayerCharacter.cpp:5171
namespace ns_SwapPlayerFollowObjects {
// The element list a node hands out.
struct ElementList
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** items;          // 0x128
    uint16_t unk130;
    uint16_t count;        // 0x132

    // The element at index, or null when index is out of range.
    void* GetAt(uint32_t index) const { return count > index ? items[index] : 0; }
};

struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual ElementList* unk20();
};

struct Manager;

Manager* BSAudioManager_QInstance();
void BSAudioManager_FollowedObjectSwap(Manager* manager, NiAVObject* first, NiAVObject* second);

// The first element of the node's list, or null.
static inline NiAVObject* FirstElement(NiAVObject* node)
{
    if (node != 0)
    {
        ElementList* list = node->unk20();
        if (list != 0)
            return (NiAVObject*)list->GetAt(0);
    }
    return 0;
}

// Links the two nodes' first elements (or the nodes themselves when they have none), then the nodes.
void SwapPlayerFollowObjects(NiAVObject* apFrom, NiAVObject* apTo)
{
    NiAVObject* secondInner = FirstElement(apTo);
    NiAVObject* firstInner = FirstElement(apFrom);
    NiAVObject* a = secondInner ? secondInner : apTo;
    NiAVObject* b = firstInner ? firstInner : apFrom;
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), b, a);
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), apFrom, apTo);
}
}   // namespace ns_SwapPlayerFollowObjects

// @f4 0x140ec5ca0  game/ai/PlayerCharacter.cpp:5219
uint64_t BSVisit_TraverseScenegraphNodes_lambda_72a26a41(uint64_t, uint64_t);

uint64_t GetAddonLightHelper(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value2 = arg1;
    BSVisit_TraverseScenegraphNodes_lambda_72a26a41(arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (arg3 == 0) {
        return arg1;
    }
    const uint64_t value6 = localState2;
    if (value6 == 0) {
        return arg1;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value7 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg3) = value6;
    return arg1;
}

// @f4 0x140ec5d30  game/ai/PlayerCharacter.cpp:5224
namespace ns_PlayerCharacter_lambda_72a26a41_operator_call {
// <lambda_72a26a413cb70dcf0f29017c9129f7af>::operator()
// src: PC_PDB_2019 0x140ec5d30
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI BSValueNode_ms_RTTI; // BSValueNode::ms_RTTI

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiAVObject
{
public:
    virtual void Fn00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x13c];
    unsigned int uiValue; // +0x144
};

template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* p); // NiPointer_NiNode_operator_assign_ExtraDataList
    T* pObject;
};

struct TESObjectLIGH
{
    char pad[0x154];
    unsigned int data_flags; // +0x154
    bool IsFlag5() const { return (data_flags >> 5) & 1; }
};

class BGSAddonNode
{
public:
    char pad[0xb8];
    TESObjectLIGH* pTarget; // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // TESDataHandler::pinstanceS

struct Lambda
{
    TESObjectLIGH*& rpTarget;
    NiPointer<NiNode>& rspNode;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisit::BSVisitControl Lambda::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {
        for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == &BSValueNode_ms_RTTI)
            {
                BGSAddonNode* addon = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(apObject->uiValue);
                if (addon)
                {
                    rpTarget = addon->pTarget;
                    if (rpTarget && rpTarget->IsFlag5())
                        rspNode = (NiNode*)apObject;
                }
                break;
            }
        }
    }
    return rpTarget ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_PlayerCharacter_lambda_72a26a41_operator_call

// @f4 0x140ec5e40  game/ai/PlayerCharacter.cpp:5869
namespace ns_PlayerCharacter_lambda_f2efa159_operator_call {
struct Vtbl {
    uint8_t unk00[0x470];
    bool (__fastcall* fn470)(void* self);
};

struct Obj {
    void* vtable;
};

struct Arg {
    uint8_t unk00[0x18];
    uint8_t flag18;
};

extern "C" uint32_t PlayerCharacter_lambda_f2efa159_operator_call(Obj* self, Arg* rdata, uint8_t* arbRemove)
{
    void* inner = *reinterpret_cast<void**>(self);
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(inner);
    bool r = vtbl->fn470(inner);
    uint32_t expected = r ? 0U : 1U;
    *arbRemove = (rdata->flag18 != expected) ? 1 : 0;
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_f2efa159_operator_call

// @f4 0x140ec5eb0  game/ai/PlayerCharacter.cpp:6818
namespace ns_PlayerCharacter_lambda_3ab28a41_operator_call {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 u0;
};

struct Type2_10
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void PlayerCharacter_Generate1stTo3rdBoneMap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int PlayerCharacter_lambda_3ab28a41_operator_call(Object* apThis, unsigned __int64 ap3rdChildAV)
{
	PlayerCharacter_Generate1stTo3rdBoneMap(apThis->u0, ap3rdChildAV, apThis->p8->u0, apThis->p10->u0, apThis->p18->u0);
	return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_3ab28a41_operator_call

// @f4 0x140ec7090  game/ai/PlayerCharacter.cpp:14418
namespace ns_PlayerCharacter_lambda_6dd04e6c_operator_call {
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* self);

struct PlayerCharacter_lambda_6dd04e6c_operator_call_Inner {
    uint32_t unk00;
};

struct PlayerCharacter_lambda_6dd04e6c_operator_call_Arg1 {
    PlayerCharacter_lambda_6dd04e6c_operator_call_Inner* unk00;
    uint32_t* unk08;
};

struct PlayerCharacter_lambda_6dd04e6c_operator_call_Arg2 {
    uint8_t* unk00;
};

extern "C" int PlayerCharacter_lambda_6dd04e6c_operator_call(PlayerCharacter_lambda_6dd04e6c_operator_call_Arg1* self, PlayerCharacter_lambda_6dd04e6c_operator_call_Arg2* arItem)
{
    uint8_t* p = arItem->unk00;
    if (p != nullptr) {
        uint32_t value = p[0x1A];
        if (value == self->unk00->unk00) {
            uint32_t* counter = self->unk08;
            uint32_t result = BGSInventoryItem_SumStackCounts(arItem);
            *counter += result;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_6dd04e6c_operator_call

// @f4 0x140ec7170  game/ai/PlayerCharacter.cpp:15484
namespace ns_PlayerCharacter_lambda_b3adb1ec_operator_call {
void TESObjectCELL_QueueReferences(void*, int);
void TESObjectCELL_QueueGrassData(void*);

int PlayerCharacter_lambda_b3adb1ec_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_QueueReferences(arCell, 0);
    TESObjectCELL_QueueGrassData(arCell);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_b3adb1ec_operator_call

// @f4 0x140ec71a0  game/ai/PlayerCharacter.cpp:15489
// PlayerCharacter_lambda_b3adb1ec_helper_func_cdecl: resets the object's state (with option 0), refreshes it and reports success.

struct ResettableObject
{
    unsigned int PlayerCharacter_lambda_b3adb1ec_helper_func_cdecl();
    void TESObjectCELL_QueueReferences(int a_option);
    void TESObjectCELL_QueueGrassData();
};

unsigned int ResettableObject::PlayerCharacter_lambda_b3adb1ec_helper_func_cdecl()
{
    TESObjectCELL_QueueReferences(0);
    TESObjectCELL_QueueGrassData();
    return 1;
}

// @f4 0x140ec7280  game/ai/PlayerCharacter.cpp:15960
namespace ns_EnableLightEffects {
// Processes the two byte arguments through a context.  src: traced callee
extern "C" void NiNode_ForEachChild_lambda_81515686(void* self, void* pContext);

// The context holding the two argument addresses.  src: reasoned name
struct ByteContext {
    uint8_t* m_pArg3;   // +0x00
    uint8_t* m_pArg2;   // +0x08
};

// Forwards the two byte arguments to the processor.  src: reasoned name
void EnableLightEffects(void* apRoot, uint8_t abShow, uint8_t abRecurse)
{
    if (!apRoot)
        return;

    ByteContext context;
    context.m_pArg3 = &abRecurse;
    context.m_pArg2 = &abShow;

    NiNode_ForEachChild_lambda_81515686(apRoot, &context);
}
}   // namespace ns_EnableLightEffects

// @f4 0x140ec7530  game/ai/PlayerCharacter.cpp:16143
class PlayerCharacter_lambda_06eeb997_operator_call_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetEnabled(bool enabled); // 0x168
};

// Reasoned: functor; enables the target when the setting is clear; continues.
struct PlayerCharacter_lambda_06eeb997_operator_call_Functor
{
    int32_t PlayerCharacter_lambda_06eeb997_operator_call(PlayerCharacter_lambda_06eeb997_operator_call_Target* target);
    const bool* disabled; // 0x00
};

int32_t PlayerCharacter_lambda_06eeb997_operator_call_Functor::PlayerCharacter_lambda_06eeb997_operator_call(PlayerCharacter_lambda_06eeb997_operator_call_Target* target)
{
    target->SetEnabled(*disabled == 0);
    return 0;
}

// @f4 0x140ec76a0  game/ai/PlayerCharacter.cpp:16879
namespace ns_PerkUtilities_GatherHighlightObjects {
// addr: 0x140ec76a0
// src: public symbol PC_PDB_2019 0x140ec76a0
// PerkUtilities::GatherHighlightObjects(arHighlightObjectArena)

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t N>
struct BSTObjectArena
{
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> HighlightArena;

// BGSEntryPoint::HandleEntryPoint
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* actor, float* outValue) throw();

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
    uint32_t data[4];
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

struct GatherFunctor
{
    float* pDistance;
    HighlightArena* pArena;
};

struct GatherFunctorRef
{
    GatherFunctor* pFunctor;
};

struct HighlightMapA
{
    char pad[0x98];
};

struct HighlightMapB
{
    char pad[0x98];
};

void BSTScatterTableBase_ForEachImpl_lambda_e15454ee(HighlightMapA* map, GatherFunctorRef* functor) throw();
void BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(HighlightMapB* map, GatherFunctorRef* functor) throw();

struct LockedMapA
{
    BSReadWriteLock lock;
    HighlightMapA map;

    void ForEach(GatherFunctor& f)
    {
        BSAutoReadLock guard(&lock);
        GatherFunctorRef ref = { &f };
        BSTScatterTableBase_ForEachImpl_lambda_e15454ee(&map, &ref);
    }
};

struct LockedMapB
{
    BSReadWriteLock lock;
    HighlightMapB map;

    void ForEach(GatherFunctor& f)
    {
        BSAutoReadLock guard(&lock);
        GatherFunctorRef ref = { &f };
        BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(&map, &ref);
    }
};

struct HighlightManager
{
    LockedMapA mapA;
    LockedMapB mapB;
};

struct BSTHashMapBase
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    void* sentinel;
    void* pad20;
    void* entries;
    uint32_t size() const { return capacity - freeCount; }
};

struct PlayerCharacterGlobals
{
    char pad00[0x180];
    BSTHashMapBase map;
};

extern Actor* pPlayer_2;
extern PlayerCharacterGlobals* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern HighlightManager* pLoadedReferenceCollection;

struct LocalPerkUtilities
{
    static void PerkUtilities_GatherHighlightObjects(HighlightArena& arHighlightObjectArena);   // GatherHighlightObjects
};

void LocalPerkUtilities::PerkUtilities_GatherHighlightObjects(HighlightArena& arHighlightObjectArena)
{
    float fcomponentRadarDistance = 0.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::GET_COMPONENT_RADAR_DISTANCE, pPlayer_2, &fcomponentRadarDistance);
    if (fcomponentRadarDistance > 0.0f && BSTSingletonSDMBase_pinstanceS_FavoritesManager->map.size() != 0)
    {
        {
            GatherFunctor f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapA.ForEach(f);
        }
        {
            GatherFunctor f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapB.ForEach(f);
        }
    }
}
}   // namespace ns_PerkUtilities_GatherHighlightObjects

// @f4 0x140ec77c0  game/ai/PlayerCharacter.cpp:16888
namespace ns_PlayerCharacter_lambda_e51f56fd_operator_call {
// The object whose value is looked up.  src: reasoned name
struct LookupSource {
    float* value;  // +0x00
    void* table;   // +0x08
};

// The object the slot receives.  src: reasoned name
struct TargetObject {
    char pad00[0xE0];
    void* fieldE0;  // +0xE0
};

// The global registration context.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// Whether the reference passes the value test.  src: reasoned name
extern "C" bool PerkUtilities_CheckComponentRadarDistance(TargetObject* target, float value);

// Whether the object is registered in the context.  src: reasoned name
extern "C" bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* context, void* object);

// Returns the slot owned by the table entry.  src: reasoned name
extern "C" void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* table);

// Stores the reference in the slot its value selects.  src: reasoned name
int32_t PlayerCharacter_lambda_e51f56fd_operator_call(LookupSource* self, TargetObject* arRef)
{
    float value = *self->value;

    if (PerkUtilities_CheckComponentRadarDistance(arRef, value))
    {
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, arRef->fieldE0))
        {
            void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self->table);
            if (slot != NULL)
                *slot = arRef;
        }
    }

    return true;
}
}   // namespace ns_PlayerCharacter_lambda_e51f56fd_operator_call

// @f4 0x140ec7850  game/ai/PlayerCharacter.cpp:16892
namespace ns_PlayerCharacter_lambda_b9221fcd_operator_call {
struct Source
{
    float* values;
    void* unk08;
};

struct Node
{
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x18];
    void* unk78;
    uint8_t unk80[0x78];
    void* unkF8;
};

struct Object
{
    void* first;
    void* second;
};

extern "C" bool PerkUtilities_CheckComponentRadarDistance(void* object, float value);
extern "C" void BSReadWriteLock_LockForRead(void* array);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(void* target, Object* pair);
extern "C" void BSReadWriteLock_UnlockRead(void* array);
extern "C" void* TESObjectREFR_HasContainer(void* object);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_1027b657(void* object, void** args);

int PlayerCharacter_lambda_b9221fcd_operator_call(Source* source, Node* arRef)
{
    if (PerkUtilities_CheckComponentRadarDistance(arRef, source->values[0]))
    {
        Object pair;
        pair.first = source->unk08;
        pair.second = arRef;

        void* existing = arRef->unkF8;
        if (existing != 0)
        {
            void* array = (char*)existing + 0x78;
            BSReadWriteLock_LockForRead(array);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4((char*)existing + 0x58, &pair);
            if (array != 0)
                BSReadWriteLock_UnlockRead(array);
            return BSContainer::Continue;
        }

        void* created = TESObjectREFR_HasContainer(arRef);
        if (created != 0)
        {
            void* value = BGSInventoryItem_GetScratchItem();
            void* args[2];
            args[0] = value;
            args[1] = &pair;
            TESContainer_ForEachContainerObject_lambda_1027b657(created, args);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_b9221fcd_operator_call

// @f4 0x140ec7930  game/ai/PlayerCharacter.cpp:16898
namespace ns_PlayerCharacter_lambda_f1ce30c4_operator_call {
extern "C" {
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a1, void* a2);
void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* a1);
}

extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

struct Holder {
    void* field0;
    void* field8;
};

int PlayerCharacter_lambda_f1ce30c4_operator_call(Holder* self, void** arItem) {
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, *arItem)) {
        void* value = self->field8;
        void* p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self->field0);
        if (p)
            *(void**)p = value;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_f1ce30c4_operator_call

// @f4 0x140ec79f0  game/ai/PlayerCharacter.cpp:16932
namespace ns_PerkUtilities_CanHighlightObjects {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
unsigned __int64 InterfaceStrings_QVATSMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
unsigned __int64 InterfaceStrings_QExamineMenu();
unsigned __int64 InterfaceStrings_QCookingMenu();
unsigned __int64 InterfaceStrings_QPowerArmorModMenu();
unsigned char Workshop_QEnabled();

unsigned char PerkUtilities_CanHighlightObjects()
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 vATSMenu = InterfaceStrings_QVATSMenu();
	unsigned char bSFixedString = UI_GetMenuOpen_BSFixedString(v0, vATSMenu);
	if (!(unsigned char)bSFixedString)
	{
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 examineMenu = InterfaceStrings_QExamineMenu();
	unsigned char bSFixedString2 = UI_GetMenuOpen_BSFixedString(v1, examineMenu);
	if (!(unsigned char)bSFixedString2)
	{
	unsigned __int64 v2 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 cookingMenu = InterfaceStrings_QCookingMenu();
	unsigned char bSFixedString3 = UI_GetMenuOpen_BSFixedString(v2, cookingMenu);
	if (!(unsigned char)bSFixedString3)
	{
	unsigned __int64 v3 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 powerArmorModMenu = InterfaceStrings_QPowerArmorModMenu();
	unsigned char bSFixedString4 = UI_GetMenuOpen_BSFixedString(v3, powerArmorModMenu);
	if (!(unsigned char)bSFixedString4)
	{
	unsigned char enabled = Workshop_QEnabled();
	if (!(unsigned char)enabled)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_PerkUtilities_CanHighlightObjects

// @f4 0x140ec7a90  game/ai/PlayerCharacter.cpp:16952
namespace ns_PlayerCharacter_lambda_be787e3e_operator_call {
void VatsEffectControl_AddTarget(void*, void*, void*);

int PlayerCharacter_lambda_be787e3e_operator_call(void* apArg1, void* apArg2, void* arspTarget)
{
    VatsEffectControl_AddTarget(arspTarget, apArg2, arspTarget);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_be787e3e_operator_call

// @f4 0x140ec7ab0  game/ai/PlayerCharacter.cpp:16952
namespace ns_PlayerCharacter_lambda_be787e3e_helper_func_cdecl {
void VatsEffectControl_AddTarget(void*, void*);

int PlayerCharacter_lambda_be787e3e_helper_func_cdecl(void* apArg1, void* arspTarget)
{
    VatsEffectControl_AddTarget(arspTarget, arspTarget);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_be787e3e_helper_func_cdecl

// @f4 0x140ec7ae0  game/ai/PlayerCharacter.cpp:16974
namespace ns_PlayerCharacter_lambda_2dc2248e_operator_call {
extern uint8_t PerkUtilities_HighlightedObjectMap_at_8[];
extern uint64_t PerkUtilities_HighlightedObjectMap_pTable;
void BSCRC32_GenerateCRC_2(uint64_t, uint32_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);
void VatsEffectControl_RemoveTarget(uint64_t);

uint64_t PlayerCharacter_lambda_2dc2248e_operator_call(uint64_t self,uint32_t *ahRef,uint64_t arspTarget)

{
  uint8_t auStackX_20 [8];
  uint32_t value1 [4];

  BSCRC32_GenerateCRC_2((uint64_t)(value1),(uint32_t)(*ahRef),(uint64_t)(0));
  BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget((uint64_t)(reinterpret_cast<uintptr_t>(PerkUtilities_HighlightedObjectMap_at_8)),(uint64_t)(PerkUtilities_HighlightedObjectMap_pTable),(uint32_t)(value1[0]),(uint64_t)(ahRef),(uint64_t)(auStackX_20));
  VatsEffectControl_RemoveTarget((uint64_t)(arspTarget));
  return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_2dc2248e_operator_call

// @f4 0x140ec7b50  game/ai/PlayerCharacter.cpp:16974
namespace ns_PlayerCharacter_lambda_2dc2248e_helper_func_cdecl {
// PlayerCharacter_lambda_2dc2248e_helper_func_cdecl (Game/AI/PlayerCharacter.cpp): drops a VATS effect target: takes its reference handle out of the
// handle -> target map at PerkUtilities_HighlightedObjectMap_at_8, then removes the target from VatsEffectControl. Returns true so a
// for-each over targets carries on.
// src: PC_PDB_2019 0x140ec7b50

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
class ObjectRefHandle
{
public:
    unsigned int uiHandle;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

class VatsEffectTarget;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the default reference policy)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>, reduced)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl::RemoveTarget)
class VatsEffectControl
{
public:
    static void RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, BSTSmartPointer<VatsEffectTarget>>, reduced to its erase)
struct VatsTargetMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget_(void* apEntries, unsigned int auiHash, const ObjectRefHandle& akKey,
                                           const AlwaysMatchFunctor& akFunctor);

    bool erase(ObjectRefHandle akKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey.uiHandle, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget_(pEntries, hash, akKey, functor);
    }

    char unk00[0x20];
    void* pEntries;   // 20
};

extern VatsTargetMap PerkUtilities_HighlightedObjectMap_at_8;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// a lambda of PlayerCharacter.cpp (<helper_func_cdecl>), written as a free function
BSContainer::ForEachResult PlayerCharacter_lambda_2dc2248e_helper_func_cdecl(const ObjectRefHandle& ahRef, const BSTSmartPointer<VatsEffectTarget>& arspTarget)
{
    PerkUtilities_HighlightedObjectMap_at_8.erase(ahRef);
    VatsEffectControl::RemoveTarget(arspTarget);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_2dc2248e_helper_func_cdecl

// @f4 0x140ec7d10  game/ai/PlayerCharacter.cpp:17029
namespace ns_PerkUtilities_CanShowTrajectory {

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ab90
    const BSFixedString& QContainerMenu();
    // src: PC_PDB_2019 0x14204abf0
    const BSFixedString& QCookingMenu();
    // src: PC_PDB_2019 0x14204ac50
    const BSFixedString& QCraftingMenu();
    // src: PC_PDB_2019 0x14204beb0
    const BSFixedString& QPowerArmorModMenu();
    // src: PC_PDB_2019 0x14204c870
    const BSFixedString& QVATSMenu();
}


namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

struct MenuModeState // src: reasoned from the menu mode checks
{
    // Only the menu mode flag is known here.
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
    bool inMenuMode;
};

class ActorState // src: RTTI
{
public:
    // Other virtual functions precede and separate these movement queries.
    virtual void UnidentifiedSlot0();
    virtual void UnidentifiedSlot1();
    virtual void UnidentifiedSlot2();
    virtual void UnidentifiedSlot3();
    virtual void UnidentifiedSlot4();
    virtual void UnidentifiedSlot5();
    virtual void UnidentifiedSlot6();
    virtual void UnidentifiedSlot7();
    virtual void UnidentifiedSlot8();
    virtual void UnidentifiedSlot9();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual bool IsSprinting() const; // src: reasoned from the movement checks
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual int GetFlyState() const; // src: reasoned from the movement checks

    bool IsSwimming() const // src: reasoned from the move mode bit
    {
        const unsigned short swimming = 0x400;
        return DoGetMoveModeBits(swimming);
    }

protected:
    // src: PC_PDB_2019 0x140e23070
    bool DoGetMoveModeBits(unsigned short moveModeBits) const;
};

class Actor // src: RTTI
{
public:
    // src: PC_PDB_2019 0x140e00c10
    bool IsMeleeAttacking() const;
    // src: PC_PDB_2019 0x140d72930
    bool IsJumping();

    // Only the ActorState subobject is modeled here.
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
    ActorState actorState;
};

extern MenuModeState* appMain;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; // src: PC_PDB_2019 pinstanceS
extern Actor* pPlayer_2;
extern bool bwasInMenuModeS; // src: PC_PDB_2019 bwasInMenuModeS

namespace
{
    // src: reasoned from the repeated menu queries
    bool IsMenuOpen(const BSFixedString& (*getMenuName)())
    {
        UI* const ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        const BSFixedString& menuName = getMenuName();
        return ui->GetMenuOpen(menuName);
    }
}

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec7d10
    bool CanShowTrajectory()
    {
        const bool inMenuMode = appMain->inMenuMode
            || IsMenuOpen(InterfaceStrings::QContainerMenu)
            || IsMenuOpen(InterfaceStrings::QCookingMenu)
            || IsMenuOpen(InterfaceStrings::QCraftingMenu)
            || IsMenuOpen(InterfaceStrings::QPowerArmorModMenu)
            || IsMenuOpen(InterfaceStrings::QVATSMenu);

        const bool canShow = !pPlayer_2->actorState.IsSprinting()
            && !pPlayer_2->IsMeleeAttacking()
            && !pPlayer_2->IsJumping()
            && !pPlayer_2->actorState.IsSwimming()
            && pPlayer_2->actorState.GetFlyState() == 0
            && !inMenuMode
            && bwasInMenuModeS == inMenuMode
            && !Workshop::QEnabled();

        bwasInMenuModeS = inMenuMode;
        return canShow;
    }
}
}   // namespace ns_PerkUtilities_CanShowTrajectory

// @f4 0x140ec8730  game/ai/PlayerCharacter.cpp:17453
namespace ns_SpellExpiredFeedback_Process {
extern uint8_t SpellExpiredFeedback_RWLock[];   // handled first and last
extern uint8_t SpellExpiredFeedback_DataA[];   // the list taken from

void BSReadWriteLock_LockForWrite(void* value);                              // the first step
void BSTArray_ConditionalRemove_MagicItem(void* list, void** removed, void* extra);  // takes from the list
void BSReadWriteLock_UnlockWrite(void* value);                              // the last step

// src: the function's name is not known. Runs BSReadWriteLock_LockForWrite on SpellExpiredFeedback_RWLock, takes from the SpellExpiredFeedback_DataA list into a local, then
// runs BSReadWriteLock_UnlockWrite on SpellExpiredFeedback_RWLock.
void SpellExpiredFeedback_Process()
{
    BSReadWriteLock_LockForWrite(SpellExpiredFeedback_RWLock);
    {
        void* removed;
        BSTArray_ConditionalRemove_MagicItem(SpellExpiredFeedback_DataA, &removed, 0);
    }
    BSReadWriteLock_UnlockWrite(SpellExpiredFeedback_RWLock);
}
}   // namespace ns_SpellExpiredFeedback_Process

// @f4 0x140ec8770  game/ai/PlayerCharacter.cpp:17456
namespace ns_PlayerCharacter_lambda_ea09930a_operator_call {
// src: PC_PDB_2019 0x140ec8770

class PlayerCharacter;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const char* sMiscUnknownEffect_uValue_str;
extern const char* sChemsWornOff_uValue_str;
extern const char str_empty[];
extern PlayerCharacter* pPlayer_2;

class MagicItem;

class TESFullName
{
public:
    static const char* GetFullName(TESForm const* apForm);
};

class MagicItem : public TESForm
{
};

class MagicTarget
{
public:
    bool IsSpellTarget(MagicItem* apItem);
};


struct StringBufferReleaser : public MemoryManager
{
    static void Release(char* apData)
    {
        if (apData)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

            MemoryManager_Instance_cbuffer.Deallocate(apData, false);
        }
    }
};

class BSString
{
public:
    BSString() : m_data(nullptr), m_size(0), m_capacity(0) {}

    char* m_data;
    unsigned short m_size;
    unsigned short m_capacity;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x110];
    MagicTarget m_magicTarget;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

namespace UIUtils
{
    void PlayMenuSound(const char* apSound);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abFlag, bool abPriority);
}


class WornOffChemNotifier
{
public:
    int operator()(MagicItem* apItem, bool* apOut) const;
};

int WornOffChemNotifier::operator()(MagicItem* apItem, bool* apOut) const
{
    if (!pPlayer_2->m_magicTarget.IsSpellTarget(apItem))
    {
        UIUtils::PlayMenuSound("UIHealthChemsWearOff");

        BSString message;

        const char* pName = TESFullName::GetFullName(apItem);
        if (!pName || !*pName)
            pName = sMiscUnknownEffect_uValue_str;

        FormatBSString(&message, sChemsWornOff_uValue_str, pName);

        char* pText = message.m_data;
        SendHUDMessage::ShowHUDMessage(pText ? pText : str_empty, nullptr, true, true);

        *apOut = true;

        StringBufferReleaser::Release(pText);
    }

    return 1;
}
}   // namespace ns_PlayerCharacter_lambda_ea09930a_operator_call

// @f4 0x140ec8890  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PlayerCharacter_lambda_cbfdd822_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x140ec8910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_lambda_c8a37555_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_lambda_c8a37555_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_lambda_c8a37555_operator_call

// @f4 0x140ec8990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_lambda_9e2a24c8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_lambda_9e2a24c8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_lambda_9e2a24c8_operator_call

// @f4 0x140ec8a10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_lambda_7726eda2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_lambda_7726eda2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_lambda_7726eda2_operator_call

// @f4 0x140ec8a90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_lambda_e440df91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_lambda_e440df91_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_lambda_e440df91_operator_call

// @f4 0x140ec8b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_a65e0e57_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerCharacter_lambda_a65e0e57_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerCharacter_lambda_a65e0e57_operator_call

// @f4 0x140ec8b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_a65e0e57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool PlayerCharacter_lambda_a65e0e57_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_PlayerCharacter_lambda_a65e0e57_helper_func_cdecl

// @f4 0x140ec8b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_bd1639cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_lambda_bd1639cd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerCharacter_lambda_bd1639cd_operator_call

// @f4 0x140ec8be0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_lambda_bd1639cd_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140ec8c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_4310a0a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_lambda_4310a0a2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerCharacter_lambda_4310a0a2_operator_call

// @f4 0x140ec8cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_4310a0a2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_lambda_4310a0a2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerCharacter_lambda_4310a0a2_helper_func_cdecl

// @f4 0x140ec8d10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_0556d7b9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PlayerCharacter_lambda_0556d7b9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PlayerCharacter_lambda_0556d7b9_operator_call

// @f4 0x140ec8d30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_0556d7b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool PlayerCharacter_lambda_0556d7b9_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_PlayerCharacter_lambda_0556d7b9_helper_func_cdecl

// @f4 0x140ec8d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_f598849e_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PlayerCharacter_lambda_f598849e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PlayerCharacter_lambda_f598849e_operator_call

// @f4 0x140ec8d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_f598849e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool PlayerCharacter_lambda_f598849e_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_PlayerCharacter_lambda_f598849e_helper_func_cdecl

// @f4 0x140ec8e10  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_lambda_af2fce2c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PlayerCharacter_lambda_af2fce2c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_af2fce2c_operator_call

// @f4 0x140ec8e50  game/ai/AIProcess.h:1453
namespace ns_PlayerCharacter_lambda_1a2c2fe9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PlayerCharacter_lambda_1a2c2fe9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_1a2c2fe9_operator_call

// @f4 0x140ec8f60  game/ai/AIProcess.h:1458
namespace ns_PlayerCharacter_lambda_12f48140_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t PlayerCharacter_lambda_12f48140_operator_call(FloatTargetFunctor* functor, FloatTargetEvent* arEquippedWeapon)
{
    void* target = arEquippedWeapon->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_12f48140_operator_call

// @f4 0x140ec8fb0  game/ai/AIProcess.h:1458
namespace ns_PlayerCharacter_lambda_2e48f3f6_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t PlayerCharacter_lambda_2e48f3f6_operator_call(FloatTargetFunctor* functor, FloatTargetEvent* arEquippedWeapon)
{
    void* target = arEquippedWeapon->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_2e48f3f6_operator_call

// @f4 0x140ec9210  shared/tesforms/world/TESObjectREFR.h:1042
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);

uint32_t PlayerCharacter_lambda_1a84d0e7_operator_call(uint64_t self, uint64_t apContObj)
{
    if (!(apContObj == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(apContObj + 0x8);
        const uint32_t value181 = *reinterpret_cast<const uint32_t*>(apContObj);
        *reinterpret_cast<uint64_t*>(value111) = value141;
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value111 + 0x8);
        if (!(value241 == 0)) {
            *reinterpret_cast<uint32_t*>(value241 + 0x20) = (value181 < 1) ? 1 : value181;
        }
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value541);
        if (!(value611 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value571);
            const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value611 + 0x1a);
            const uint32_t value771 = *reinterpret_cast<const uint32_t*>(value691);
            if (!(static_cast<uint32_t>(value721) != value771)) {
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value571 + 0x8);
                const uint64_t callResult891 = BGSInventoryItem_SumStackCounts(value541);
                *reinterpret_cast<uint32_t*>(value821) = (*reinterpret_cast<const uint32_t*>(value821) + static_cast<uint32_t>(callResult891));
            }
        }
    }
    return 1;
}

// @f4 0x140ec9310  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_PlayerCharacter_lambda_e15454ee_operator_call {

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad030[0xe0 - 0x30];
    void* field_e0;
};

struct Target
{
    void* slot;     // 0
    void* sink;     // 8
};

struct Ctx
{
    float* value;
    void* sink;
};

struct Visitor
{
    Ctx* ctx;

    int PlayerCharacter_lambda_e15454ee_operator_call(void* unused, const uint32_t* handle);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference);
bool PerkUtilities_CheckComponentRadarDistance(Reference* ref, float value);
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
Reference** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* sink);
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

int Visitor::PlayerCharacter_lambda_e15454ee_operator_call(void* unused, const uint32_t* ahRef)
{
    Reference* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    Reference* reference = spref;
    if (reference)
    {
        Ctx* c = ctx;
        if (PerkUtilities_CheckComponentRadarDistance(reference, *c->value) && FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, reference->field_e0))
        {
            Reference** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(c->sink);
            if (slot)
                *slot = reference;
        }
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_e15454ee_operator_call

// @f4 0x140ec9460  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PlayerCharacter_lambda_1027b657_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
};

extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
Object6* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void*);
extern "C" unsigned char FavoritesManager_DoesItemProvideComponentForFavoritedItem(void*, void*, void*);

int PlayerCharacter_lambda_1027b657_operator_call(Object* apArg1, Object2* apContObj)
{
    int value9 = 1;
    if (apContObj != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apContObj->m0;
        apArg1->m0->m0 = apContObj->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object5* value4 = apArg1->m8;
        Object3* value5 = apArg1->m0;
        void* arg2 = value5->m0;
        unsigned char result = FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, arg2, value);
        int value8 = 1;
        if (result != 0)
        {
            void* value6 = value4->m8;
            Object6* result2 = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(value4->m0);
            if (result2 != 0)
            {
                result2->m0 = value6;
            }
            value8 = 0;
        }
        value9 = value8;
    }
    return value9;
}
}   // namespace ns_PlayerCharacter_lambda_1027b657_operator_call

// @f4 0x140ec9500  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_lambda_3f8bb3c3_operator_call {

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

uint32_t PlayerCharacter_lambda_3f8bb3c3_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_PlayerCharacter_lambda_3f8bb3c3_operator_call

// @f4 0x140ec9590  game/ai/AIProcess.h:1453
namespace ns_PlayerCharacter_lambda_65b6c220_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t PlayerCharacter_lambda_65b6c220_operator_call(FloatTargetFunctor2* functor, FloatTargetEvent* arEquippedItem)
{
    void* target = arEquippedItem->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_65b6c220_operator_call

// @f4 0x140ec95e0  game/ai/AIProcess.h:1453
namespace ns_PlayerCharacter_lambda_bb364c99_operator_call {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t PlayerCharacter_lambda_bb364c99_operator_call(FloatTargetFunctor2* functor, FloatTargetEvent* arEquippedItem)
{
    void* target = arEquippedItem->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_bb364c99_operator_call

// @f4 0x140ec9720  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_lambda_649e3229_operator_call {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int PlayerCharacter_lambda_649e3229_operator_call(ObjectData* object, SourceData* arEquippedItem)
{
    if (arEquippedItem->code->value == object->code->value)
    {
        void* target = arEquippedItem->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_649e3229_operator_call

// @f4 0x140ec9790  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_lambda_8f0ff677_operator_call {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int PlayerCharacter_lambda_8f0ff677_operator_call(ObjectData* object, SourceData* arEquippedItem)
{
    if (arEquippedItem->code->value == object->code->value)
    {
        void* target = arEquippedItem->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_8f0ff677_operator_call

// @f4 0x140ec9a30  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerXRawChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerXRawChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerXRawChannel

// @f4 0x140ec9aa0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerXSmoothedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerXSmoothedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerXSmoothedChannel

// @f4 0x140ec9b10  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerXSumChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerXSumChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerXSumChannel

// @f4 0x140ec9b80  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerYRawChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerYRawChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerYRawChannel

// @f4 0x140ec9bf0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerYSmoothedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerYSmoothedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerYSmoothedChannel

// @f4 0x140ec9c60  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerControllerYSumChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerControllerYSumChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerControllerYSumChannel

// @f4 0x140ec9cd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerDirectionSmoothedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerDirectionSmoothedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerDirectionSmoothedChannel

// @f4 0x140ec9d40  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerFirstSpeedSmoothedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerFirstSpeedSmoothedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerFirstSpeedSmoothedChannel

// @f4 0x140ec9db0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerPitchDeltaSmoothedChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};


// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_PlayerPitchDeltaSmoothedChannel(ScrapArray<RefPointer>* array, RefCountedObject* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_Add_PlayerPitchDeltaSmoothedChannel

// @f4 0x140ec9e20  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTEventSource_BSMovementDataChangedEvent {
// src: PC_PDB_2019 0x140ec9e20
// BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::Add<BShkbAnimationGraph*>(
//     BShkbAnimationGraph* aP0) (Game/AI/PlayerCharacter.cpp): appends the graph's movement-data event source.


// src: PC_PDB_2019 (BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator>, layout only)
class EventSinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};


class BSActiveGraphIfInactiveEvent;



// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U aP0)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&((T*)this->data)[uiIndex]) T(aP0);
        return uiIndex;
    }
};

template unsigned int BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>
    ::Add<BShkbAnimationGraph*>(BShkbAnimationGraph* aP0);
}   // namespace ns_BSTArray_Add_BSTEventSource_BSMovementDataChangedEvent

// @f4 0x140ec9ea0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTransformDeltaEvent {
// Stand-ins for the game types used by this array's element conversion.
class BSScrapArrayAllocator {
public:
    ScrapHeap* data;
};




// The array object's fields at their observed offsets.
struct EventSourceArray {
    BSScrapArrayAllocator allocator;                                // +0x00
    BSTEventSource<BSTransformDeltaEvent>** data;                   // +0x08
    uint32_t capacity;                                              // +0x10
    uint32_t pad14;                                                 // +0x14
    BSTArrayBase base;                                              // +0x18
};

unsigned int BSTArray_Add_BSTransformDeltaEvent(EventSourceArray* pthis, BShkbAnimationGraph* aP0) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&pthis->allocator);
    uint32_t index = pthis->base.AddUninitialized(functor, pthis->capacity, 8);

    if (index != (uint32_t)-1) {
        BSTEventSource<BSTransformDeltaEvent>** slot = pthis->data + index;
        if (slot) {
            BSTEventSource<BSTransformDeltaEvent>* value = aP0
                ? reinterpret_cast<BSTEventSource<BSTransformDeltaEvent>*>(reinterpret_cast<char*>(aP0) + 0x170)
                : 0;
            *slot = value;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTransformDeltaEvent

// @f4 0x140ec9f20  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_hknpBSMouseSpringAction {
// A reference-counted object's count word: the count sits in the low half and the handle
// flag word above it.  src: reasoned name
union RefWord {
    uint32_t raw;
    struct {
        uint16_t count;
        uint16_t handleFlags;
    };
};

struct hknpBSMouseSpringAction {
    void* typeInfo;  // 0x00
    RefWord word;    // 0x08
};

// The dynamic array of object pointers, held as a heap allocator block plus the element count.
struct RefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_hknpBSMouseSpringAction(hknpBSMouseSpringAction* object);
};

// Appends a pointer to the array, taking a handle reference on the object first.
uint32_t RefObjectArray::BSTArray_Add_hknpBSMouseSpringAction(hknpBSMouseSpringAction* aP0) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(hknpBSMouseSpringAction*));
    if (index != (uint32_t)-1) {
        hknpBSMouseSpringAction** slot = static_cast<hknpBSMouseSpringAction**>(data) + index;
        if (slot) {
            if (aP0 != 0 && aP0->word.handleFlags != 0) {
                uint32_t old, next;
                do {
                    old = aP0->word.raw;
                    next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&aP0->word.raw, next, old) != (long)old);
            }
            *slot = aP0;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hknpBSMouseSpringAction

// @f4 0x140ec9fb0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PlayerCharacter {
// BSTArray_Add_PlayerCharacter: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t BSTArray_Add_PlayerCharacter(ElementArray* array, const PointerHandle& aP0, float aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCharacter

// @f4 0x140eca020  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Ref
{
    Ref(const Ref& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~Ref() throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    NiRefObject* ptr;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    NiRefObject** data;// 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
    uint32_t BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(Ref* item);
};

uint32_t ScrapArray::BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode(Ref* aP0)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
    if (index != 0xffffffff)
    {
        NiRefObject* c = aP0->ptr;
        if (c)
            _InterlockedIncrement(&c->refCount);
        NiRefObject** slot = &data[index];
        if (slot)
            *slot = c;
        if (c && AtomicDecrement(&c->refCount) == 0)
            c->DeleteThis();
    }
    NiRefObject* p = aP0->ptr;
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_Add_NiPointer_NiNode

// @f4 0x140eca160  bscore/bstarrayalg.h:351
namespace ns_AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32 {
// addr: 0x140eca160
// src: public symbol PC_PDB_2019 0x140eca160
// AddUnique for a small array of MagicItem pointers: find the value, append it when absent

class MagicItem;

class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity; // 0x00, high bit set while the local buffer is in use
    union
    {
        MagicItem** pHeapBuffer; // 0x08
        MagicItem* LocalBuffer[4];
    };
};

class LocalBSTArray : public BSTSmallArrayHeapAllocator
{
public:
    // BSTArray::Add
    uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(MagicItem* const& arValue);

    uint32_t uiSize; // 0x28
};

uint32_t AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32(LocalBSTArray& arArray, MagicItem* const& arValue)
{
    uint32_t uiFound = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.uiSize && uiFound == (uint32_t)-1; ++i)
    {
        MagicItem* const* pBuffer = (arArray.uiCapacity & 0x80000000) ? arArray.LocalBuffer : arArray.pHeapBuffer;
        if (pBuffer[i] == arValue)
            uiFound = i;
    }
    uint32_t uiIndex = uiFound;
    if (uiIndex == (uint32_t)-1)
        uiIndex = arArray.BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(arValue);
    return uiIndex;
}
}   // namespace ns_AddUnique_MagicItem_BSTSmallArrayHeapAllocator_32

// @f4 0x140eca1d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESQuest_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESQuest_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_TESQuest_BSScrapArrayAllocator

// @f4 0x140eca280  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator {
struct Entry {
    uint64_t key;
    uint8_t tag;
};

struct EntryArray {
    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator(const Entry* wanted);
};

uint32_t BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(EntryArray* self, const Entry* wanted);

// Returns the index of the entry equal to *wanted, adding it when it is not present.
uint32_t EntryArray::AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator(const Entry* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    for (; i < size; ++i) {
        if (found != 0xFFFFFFFF) break;
        if (data[i].key == arValue->key && data[i].tag == arValue->tag) found = i;
    }
    uint32_t result = found;
    if (found == 0xFFFFFFFF) result = BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(this, arValue);
    return result;
}
}   // namespace ns_AddUnique_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator

// @f4 0x140eca320  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESFaction_PlayerCharacter: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESFaction_PlayerCharacter(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140eca340  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESFaction_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESFaction_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESFaction_BSIntToType

// @f4 0x140eca360  game/ai/combat/CombatUtilities.h:212
namespace ns_CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR {
extern "C" {
    float CombatUtilities_CalculateBoundDistanceSquared(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR(TargetObject* self, void* arArg1, void* arArg2) {
    float result_xmm0 = CombatUtilities_CalculateBoundDistanceSquared(arArg1, arArg2);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckBoundDistance_PlayerCharacter_TESObjectREFR

// @f4 0x140eca390  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A(TargetObject* self, void* arArg1, void* arArg2) {
    void* param_rax = *(void**)arArg1;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_NiPoint3(param_rax, arArg2);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckDistance_TESObjectREFR_NiPoint3A

// @f4 0x140eca730  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_MagicItem {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class BSString {
public:
  char *data;
  unsigned short length, capacity;
  BSString() : data(0), length(0), capacity(0) {}
};
extern int FormatBSString(BSString *, const char *, ...);
extern const char *sMiscUnknownEffect_uValue_str;
extern const char *sChemsWornOff_uValue_str;
class MagicItem;
struct PlayerCharacter {
  char referenceState[0x110];
  MagicTarget magicTarget;
};
extern PlayerCharacter *pPlayer_2;
extern bool MagicTarget_IsSpellTarget(MagicTarget *, MagicItem *);
extern void UIUtils_PlayMenuSound_char(const char *);
extern const char *TESFullName_GetFullName_TESForm(const MagicItem *);
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool);

enum VisitAction { Stop, Continue };
struct WornOffChem {
  VisitAction operator()(MagicItem *item, bool &remove) const {
    remove = !MagicTarget_IsSpellTarget(&pPlayer_2->magicTarget, item);
    return Continue;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[N];
  };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Iterator {
    T *current;
    Iterator(BSTArray &array, unsigned index) {
      current = !array.size ? 0
                            : (array.local ? reinterpret_cast<T *>(array.buffer)
                                           : static_cast<T *>(array.heap)) +
                                  index;
    }
    Iterator(const Iterator &other) : current(other.current) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        current = rhs.current;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140eca730
template <>
template <>
void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::ConditionalRemove<
    WornOffChem>(const WornOffChem &aFunctor, bool abRemoveFast) {
  VisitAction action = Continue;
  Iterator it(*this, 0);
  while (it != Iterator(*this, size) && action == Continue) {
    MagicItem *item = *it.current;
    bool remove;
    action = aFunctor(item, remove);
    if (remove) {
      {
        UIUtils_PlayMenuSound_char("UIHealthChemsWearOff");
        BSString message;
        const char *name = TESFullName_GetFullName_TESForm(item);
        FormatBSString(&message, sChemsWornOff_uValue_str,
                       name && *name ? name : sMiscUnknownEffect_uValue_str);
        char *text = message.data;
        SendHUDMessage_ShowHUDMessage(text ? text : "", 0, true, true);
        if (text) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          MemoryManager_Instance_cbuffer.Deallocate(text, false);
          message.data = 0;
        }
      }
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        unsigned after = size - index - 1;
        unsigned moved = after < 1 ? after : 1;
        unsigned source = size - moved;
        MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                         : static_cast<MagicItem **>(heap)),
                  index, source, moved, sizeof(MagicItem *));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        if (size == 1) {
          if ((local ? reinterpret_cast<MagicItem **>(buffer)
                     : heap))
            size = 0;
        } else {
          unsigned remaining = size - index - 1;
          MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                           : static_cast<MagicItem **>(heap)),
                    index, index + 1, remaining, sizeof(MagicItem *));
          --size;
        }
        it = Iterator(*this, index);
      }
    } else {
      ++it.current;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_MagicItem

// @f4 0x140ecab10  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_f7a89a05 {

extern "C" bool BGSInstancedQuestObjective_IsValid(BGSInstancedQuestObjective* item);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    BGSInstancedQuestObjective* Data() const { return static_cast<BGSInstancedQuestObjective*>(data); }

    BGSInstancedQuestObjective* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(BGSInstancedQuestObjective));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    BGSInstancedQuestObjective* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(BGSInstancedQuestObjective));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    BGSInstancedQuestObjective* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140ecab10
void Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    (void)aFunctor;
    BGSInstancedQuestObjective* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = !BGSInstancedQuestObjective_IsValid(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_f7a89a05

// @f4 0x140ecac60  bscore/BSTScatterTable.h:606
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x140ecad30  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x140ecae00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget

// @f4 0x140ecaef0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator

// @f4 0x140ecba40  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_PlayerCharacter {
struct Val {
    Val(const Val& o) : v(o.v) {}
    uint32_t v;
};

struct Entry {
    Entry(const Val& _a, float _b) : a(_a), b(_b) {}
    Val a;
    float b;
};

class Array {
public:
    Entry* data;
    void BSTArray_ConstructItems_BSPointerHandle_TESObjectREFR(uint32_t start, uint32_t count, const Val& val, float fval);
};

void Array::BSTArray_ConstructItems_BSPointerHandle_TESObjectREFR(uint32_t aiStartIndex, uint32_t aiCount, const Val& aP0, float aP1)
{
    Entry* p = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (p) Entry(aP0, aP1);
        ++p;
    }
}
}   // namespace ns_BSTArray_ConstructItems_PlayerCharacter

// @f4 0x140ecbcb0  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BSPointerHandle {
extern "C" void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2();
extern "C" void BSTScatterTableBase_KillTable_PlayerCharacter_2(void* self, void* fn, bool flag);
extern "C" void BSTScatterTableBase_ForEachImpl_VatsEffectTarget_BSTDefaultScrapScatterTable(void* self, void* ptr);

extern "C" void BSTHashMapBase_CopyTo_BSPointerHandle(void* self, void* arRhs)
{
    if (self == arRhs) {
        return;
    }
    BSTScatterTableBase_KillTable_PlayerCharacter_2(reinterpret_cast<uint8_t*>(arRhs) + 8, &BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2, true);
    void* tmp = arRhs;
    BSTScatterTableBase_ForEachImpl_VatsEffectTarget_BSTDefaultScrapScatterTable(reinterpret_cast<uint8_t*>(self) + 8, &tmp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_BSPointerHandle

// @f4 0x140ecbd00  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& arHandle) : iBits(arHandle.iBits) {}
    Unknown_Handle& operator=(const Unknown_Handle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    uint32_t iBits;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Handle* item) : item(item) {}
    Unknown_Handle& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Handle* item;
};

// A BSTArray of reference handles on the scrap heap.  src: PC_PDB_2019 BSScrapArray
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Handle& operator[](uint32_t index) { return static_cast<Unknown_Handle*>(pBuffer)[index]; }

    // src: f4decomp_symbols.json (BSTArray<BSPointerHandle<TESObjectREFR,...>,BSScrapArrayAllocator>::SetSize)
    bool BSTArray_SetSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t auiSize);
};

// A BSTArray of reference handles on the heap allocator.  src: PC_PDB_2019 0x140ecbd00
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Handle*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Handle*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every handle of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(Unknown_ScrapArray& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(Unknown_ScrapArray& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_SetSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(size);
        return true;
    } else {
        if (arDestArray.uiAllocSize < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Unknown_Handle))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.uiAllocSize, sizeof(Unknown_Handle));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Handle(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140ecbe90  bscore/bstarrayalg.h:197
namespace ns_Find_BobbleheadCollected_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_BobbleheadCollected_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BobbleheadCollected_Event_ArrayEqualFunctor

// @f4 0x140ecbee0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BobbleheadCollected_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BobbleheadCollected_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BobbleheadCollected_Event

// @f4 0x140ecbf30  bscore/bstarrayalg.h:197
namespace ns_Find_Bounty_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Bounty_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Bounty_Event_ArrayEqualFunctor

// @f4 0x140ecbf80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Bounty_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_Bounty_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Bounty_Event

// @f4 0x140ecbfd0  bscore/bstarrayalg.h:197
namespace ns_Find_ChestLooted_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ChestLooted_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ChestLooted_Event_ArrayEqualFunctor

// @f4 0x140ecc020  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ChestLooted_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ChestLooted_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ChestLooted_Event

// @f4 0x140ecc070  bscore/bstarrayalg.h:197
namespace ns_Find_CorpseEaten_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_CorpseEaten_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_CorpseEaten_Event_ArrayEqualFunctor

// @f4 0x140ecc0c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CorpseEaten_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CorpseEaten_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CorpseEaten_Event

// @f4 0x140ecc110  bscore/bstarrayalg.h:197
namespace ns_Find_CriticalHitEvent_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_CriticalHitEvent_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_CriticalHitEvent_Event_ArrayEqualFunctor

// @f4 0x140ecc160  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CriticalHitEvent_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CriticalHitEvent_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CriticalHitEvent_Event

// @f4 0x140ecc1b0  bscore/bstarrayalg.h:197
namespace ns_Find_CustomMarkerUpdate_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_CustomMarkerUpdate_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_CustomMarkerUpdate_Event_ArrayEqualFunctor

// @f4 0x140ecc200  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CustomMarkerUpdate_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CustomMarkerUpdate_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CustomMarkerUpdate_Event

// @f4 0x140ecc250  bscore/bstarrayalg.h:197
namespace ns_Find_DaysJailed_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_DaysJailed_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_DaysJailed_Event_ArrayEqualFunctor

// @f4 0x140ecc2a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DaysJailed_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_DaysJailed_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DaysJailed_Event

// @f4 0x140ecc2f0  bscore/bstarrayalg.h:197
namespace ns_Find_FatmanDeaths_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_FatmanDeaths_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_FatmanDeaths_Event_ArrayEqualFunctor

// @f4 0x140ecc340  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FatmanDeaths_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FatmanDeaths_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FatmanDeaths_Event

// @f4 0x140ecc390  bscore/bstarrayalg.h:197
namespace ns_Find_FinePaid_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_FinePaid_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_FinePaid_Event_ArrayEqualFunctor

// @f4 0x140ecc3e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FinePaid_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FinePaid_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FinePaid_Event

// @f4 0x140ecc430  bscore/bstarrayalg.h:197
namespace ns_Find_FirstThirdPersonSwitch_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_FirstThirdPersonSwitch_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_FirstThirdPersonSwitch_Event_ArrayEqualFunctor

// @f4 0x140ecc480  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FirstThirdPersonSwitch_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FirstThirdPersonSwitch_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FirstThirdPersonSwitch_Event

// @f4 0x140ecc4d0  bscore/bstarrayalg.h:197
namespace ns_Find_FusionCoreConsumed_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_FusionCoreConsumed_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_FusionCoreConsumed_Event_ArrayEqualFunctor

// @f4 0x140ecc520  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FusionCoreConsumed_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FusionCoreConsumed_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FusionCoreConsumed_Event

// @f4 0x140ecc570  bscore/bstarrayalg.h:197
namespace ns_Find_FusionCoreEjected_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_FusionCoreEjected_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_FusionCoreEjected_Event_ArrayEqualFunctor

// @f4 0x140ecc5c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FusionCoreEjected_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_FusionCoreEjected_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FusionCoreEjected_Event

// @f4 0x140ecc610  bscore/bstarrayalg.h:197
namespace ns_Find_HolotapeStateChanged_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_HolotapeStateChanged_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_HolotapeStateChanged_Event_ArrayEqualFunctor

// @f4 0x140ecc660  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HolotapeStateChanged_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HolotapeStateChanged_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HolotapeStateChanged_Event

// @f4 0x140ecc6b0  bscore/bstarrayalg.h:197
namespace ns_Find_InvestmentMade_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_InvestmentMade_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_InvestmentMade_Event_ArrayEqualFunctor

// @f4 0x140ecc700  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InvestmentMade_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_InvestmentMade_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_InvestmentMade_Event

// @f4 0x140ecc750  bscore/bstarrayalg.h:197
namespace ns_Find_ItemCrafted_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ItemCrafted_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ItemCrafted_Event_ArrayEqualFunctor

// @f4 0x140ecc7a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ItemCrafted_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ItemCrafted_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_ItemCrafted_Event

// @f4 0x140ecc7f0  bscore/bstarrayalg.h:197
namespace ns_Find_ItemPickpocketed_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ItemPickpocketed_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ItemPickpocketed_Event_ArrayEqualFunctor

// @f4 0x140ecc840  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ItemPickpocketed_Event {
struct Form;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int32_t Find_BSTEventSink_ItemPickpocketed_Event(const FormArray* arArray, Form* const& arValue)
{
    const uint32_t count = arArray->count;
    int32_t found = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
            {
                break;
            }
            Form* const* entry = reinterpret_cast<Form* const*>(
                reinterpret_cast<const unsigned char*>(arArray->entries) + byteOffset);
            if (*entry == arValue)
            {
                found = index;
            }
            ++index;
            byteOffset += sizeof(Form*);
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_BSTEventSink_ItemPickpocketed_Event

// @f4 0x140ecc890  bscore/bstarrayalg.h:197
namespace ns_Find_ItemSteal_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ItemSteal_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ItemSteal_Event_ArrayEqualFunctor

// @f4 0x140ecc8e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ItemSteal_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ItemSteal_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_ItemSteal_Event

// @f4 0x140ecc930  bscore/bstarrayalg.h:197
namespace ns_Find_JailEscape_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_JailEscape_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_JailEscape_Event_ArrayEqualFunctor

// @f4 0x140ecc980  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_JailEscape_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_JailEscape_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_JailEscape_Event

// @f4 0x140ecc9d0  bscore/bstarrayalg.h:197
namespace ns_Find_Jailing_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Jailing_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Jailing_Event_ArrayEqualFunctor

// @f4 0x140ecca20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Jailing_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_Jailing_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_Jailing_Event

// @f4 0x140ecca70  bscore/bstarrayalg.h:197
namespace ns_Find_JunkItemFound_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_JunkItemFound_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_JunkItemFound_Event_ArrayEqualFunctor

// @f4 0x140eccac0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_JunkItemFound_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_JunkItemFound_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_JunkItemFound_Event

// @f4 0x140eccb10  bscore/bstarrayalg.h:197
namespace ns_Find_LevelIncrease_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_LevelIncrease_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_LevelIncrease_Event_ArrayEqualFunctor

// @f4 0x140eccb60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LevelIncrease_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LevelIncrease_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_LevelIncrease_Event

// @f4 0x140eccbb0  bscore/bstarrayalg.h:197
namespace ns_Find_LocationMarkerArrayUpdate_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_LocationMarkerArrayUpdate_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_LocationMarkerArrayUpdate_Event_ArrayEqualFunctor

// @f4 0x140eccc00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocationMarkerArrayUpdate_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LocationMarkerArrayUpdate_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_LocationMarkerArrayUpdate_Event

// @f4 0x140eccc50  bscore/bstarrayalg.h:197
namespace ns_Find_MineDisarmed_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_MineDisarmed_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_MineDisarmed_Event_ArrayEqualFunctor

// @f4 0x140eccca0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MineDisarmed_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MineDisarmed_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_MineDisarmed_Event

// @f4 0x140ecccf0  bscore/bstarrayalg.h:197
namespace ns_Find_MysteriousStrangerVisits_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_MysteriousStrangerVisits_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_MysteriousStrangerVisits_Event_ArrayEqualFunctor

// @f4 0x140eccd40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MysteriousStrangerVisits_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MysteriousStrangerVisits_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_MysteriousStrangerVisits_Event

// @f4 0x140eccd90  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerActiveEffectChanged_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerActiveEffectChanged_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerActiveEffectChanged_Event_ArrayEqualFunctor

// @f4 0x140eccde0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerActiveEffectChanged_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerActiveEffectChanged_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_PlayerActiveEffectChanged_Event

// @f4 0x140ecce30  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerAddicted_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerAddicted_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerAddicted_Event_ArrayEqualFunctor

// @f4 0x140ecce80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerAddicted_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerAddicted_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_PlayerAddicted_Event

// @f4 0x140ecced0  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerCharacterQuestEvent_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerCharacterQuestEvent_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerCharacterQuestEvent_Event_ArrayEqualFunctor

// @f4 0x140eccf20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerCharacterQuestEvent_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerCharacterQuestEvent_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_PlayerCharacterQuestEvent_Event

// @f4 0x140eccf70  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerDifficultySettingChanged_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerDifficultySettingChanged_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerDifficultySettingChanged_Event_ArrayEqualFunctor

// @f4 0x140eccfc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerDifficultySettingChanged_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerDifficultySettingChanged_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}

}   // namespace ns_Find_BSTEventSink_PlayerDifficultySettingChanged_Event

// @f4 0x140ecd010  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerInDialogueChanged_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerInDialogueChanged_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerInDialogueChanged_Event_ArrayEqualFunctor

// @f4 0x140ecd060  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerInDialogueChanged_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerInDialogueChanged_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerInDialogueChanged_Event

// @f4 0x140ecd0b0  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerLifeStateChanged_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PlayerLifeStateChanged_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PlayerLifeStateChanged_Event_ArrayEqualFunctor

// @f4 0x140ecd100  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PlayerLifeStateChanged_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PlayerLifeStateChanged_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PlayerLifeStateChanged_Event

// @f4 0x140ecd150  bscore/bstarrayalg.h:197
namespace ns_Find_PoisonedWeapon_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_PoisonedWeapon_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_PoisonedWeapon_Event_ArrayEqualFunctor

// @f4 0x140ecd1a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PoisonedWeapon_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PoisonedWeapon_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PoisonedWeapon_Event

// @f4 0x140ecd1f0  bscore/bstarrayalg.h:197
namespace ns_Find_RelationshipChange_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_RelationshipChange_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_RelationshipChange_Event_ArrayEqualFunctor

// @f4 0x140ecd240  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RelationshipChange_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RelationshipChange_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RelationshipChange_Event

// @f4 0x140ecd290  bscore/bstarrayalg.h:197
namespace ns_Find_RicochetHit_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_RicochetHit_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_RicochetHit_Event_ArrayEqualFunctor

// @f4 0x140ecd2e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RicochetHit_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RicochetHit_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RicochetHit_Event

// @f4 0x140ecd330  bscore/bstarrayalg.h:197
namespace ns_Find_SandmanKill_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_SandmanKill_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_SandmanKill_Event_ArrayEqualFunctor

// @f4 0x140ecd380  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SandmanKill_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_SandmanKill_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SandmanKill_Event

// @f4 0x140ecd3d0  bscore/bstarrayalg.h:197
namespace ns_Find_SpeechChallengeSucceeded_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_SpeechChallengeSucceeded_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_SpeechChallengeSucceeded_Event_ArrayEqualFunctor

// @f4 0x140ecd420  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SpeechChallengeSucceeded_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_SpeechChallengeSucceeded_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SpeechChallengeSucceeded_Event

// @f4 0x140ecd470  bscore/bstarrayalg.h:197
namespace ns_Find_TerminalHacked_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_TerminalHacked_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_TerminalHacked_Event_ArrayEqualFunctor

// @f4 0x140ecd4c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TerminalHacked_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_TerminalHacked_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TerminalHacked_Event

// @f4 0x140ecd510  bscore/bstarrayalg.h:197
namespace ns_Find_TravelMarkerStateChange_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_TravelMarkerStateChange_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_TravelMarkerStateChange_Event_ArrayEqualFunctor

// @f4 0x140ecd560  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TravelMarkerStateChange_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_TravelMarkerStateChange_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TravelMarkerStateChange_Event

// @f4 0x140ecd5b0  bscore/bstarrayalg.h:197
namespace ns_Find_WeaponAttack_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_WeaponAttack_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_WeaponAttack_Event_ArrayEqualFunctor

// @f4 0x140ecd600  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_WeaponAttack_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_WeaponAttack_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_WeaponAttack_Event

// @f4 0x140ecd650  bscore/bstarrayalg.h:197
uint32_t Find_MagicItem(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x140ecd6b0  bscore/bstarrayalg.h:220
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x18];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arr, const uint64_t* key) {
    return arr->Find(key);
}

// @f4 0x140ecd710  bscore/bstarrayalg.h:197
int32_t Find_TESQuest_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140ecd760  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuest_BSScrapArrayAllocator_TESQuest {
struct ScrapHeap;

struct ScratchPointerArray
{
    ScrapHeap* heap;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_TESQuest_BSScrapArrayAllocator_TESQuest(void* const& key) const;
};

uint32_t ScratchPointerArray::Find_TESQuest_BSScrapArrayAllocator_TESQuest(void* const& arValue) const
{
    uint32_t position = UINT32_MAX;
    const uint32_t length = count;
    for (uint32_t index = 0; index < length; ++index)
    {
        if (position != UINT32_MAX)
            break;
        if (entries[index] == arValue)
            position = index;
    }
    return position;
}
}   // namespace ns_Find_TESQuest_BSScrapArrayAllocator_TESQuest

// @f4 0x140ecd7b0  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140ecd800  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_NiPointer_NiLight_bool_ArrayEqualFunctor {
struct Entry
{
    void* value;
    uint8_t unknown008;
    uint8_t unknown009[0x7];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint8_t unknown008;
};

int Find_BSTTuple_NiPointer_NiLight_bool_ArrayEqualFunctor(Container* arArray, SearchValue* arValue, unsigned int aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    unsigned int index = aiStartIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->entries[index].value == arValue->value &&
            arArray->entries[index].unknown008 == arValue->unknown008)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_BSTTuple_NiPointer_NiLight_bool_ArrayEqualFunctor

// @f4 0x140ecd860  bscore/bstarrayalg.h:220
namespace ns_Find_BSTTuple_NiPointer_NiLight_bool_BSTArray {
struct Pair
{
    void* object;               // 0x00
    uint8_t kind;               // 0x08
};

struct PairArray
{
    Pair* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index of the entry equal to the key, or -1.
int Find_BSTTuple_NiPointer_NiLight_bool_BSTArray(PairArray* arArray, const Pair* arValue)
{
    int index = -1;
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (arArray->data[i].object == arValue->object && arArray->data[i].kind == arValue->kind)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSTTuple_NiPointer_NiLight_bool_BSTArray

// @f4 0x140ecd8c0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool {
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool(SearchObject* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].key == arValue->key)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSBehaviorRootData_lambda_066cde1d_BSScrapArrayAllocator_bool

// @f4 0x140ecd910  bscore/bstarrayalg.h:197
uint32_t Find_PlayerCharacter(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x140ecd970  bscore/bstarrayalg.inl:262
void FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_TESObjectREFR(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool(apA, apB, apC, acBuffer);
}

// @f4 0x140ecd990  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool {
// src: PC_PDB_2019 0x140ecd990
// Donor: 0x1400cdf30 (FindFirstGreaterEqualSorted)

extern "C" TESObjectREFR* pPlayer_2;
extern "C" float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apThis, const TESObjectREFR* apTarget, bool abA, bool abB, bool abC);

struct Lambda_2a26719a3a9a1578481f7fae8dc7df56
{
    int operator()(const TESObjectREFR* apA, const TESObjectREFR* apB) const
    {
        TESObjectREFR* pPlayer = pPlayer_2;
        float fDistA = TESObjectREFR_GetDistanceSqFromReference(apA, pPlayer, false, false, true);
        float fDistB = TESObjectREFR_GetDistanceSqFromReference(apB, pPlayer, false, false, true);
        return static_cast<int>(fDistA - fDistB);
    }
};

unsigned int FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool(
    const BSTArray<TESObjectREFR*, BSScrapArrayAllocator>& arArray,
    TESObjectREFR* const& arValue,
    const Lambda_2a26719a3a9a1578481f7fae8dc7df56& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            TESObjectREFR* const* pData = static_cast<TESObjectREFR* const*>(arArray.data);
            int iComp = arFunctor(arValue, pData[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace ns_FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool

// @f4 0x140ecdba0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_247a5d98 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class IKeywordFormBase {public:virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const=0;};
class MagicItem {public:const IKeywordFormBase& Keywords()const{return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this)+128);}};
class ActiveEffect {public:
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectSetting* QEffectSetting()const;
};
class TESObjectREFR {public:ExtraDataList* ExtraData()const{return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+256);}};
class MagicTarget {public:void Dispel(const EffectSetting*,Actor*);};
class PlayerCharacter {public:MagicTarget& Target(){return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this)+272);}};
extern PlayerCharacter* pPlayer_2;struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct KeywordEffectDispelVisitor {
 BGSKeyword* const& keyword;TESObjectREFR* owner;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  MagicItem* item=entry.get()?entry.get()->Spell():0;
  if(item){
   TBO_InstanceData* instance=owner->ExtraData()->GetInstanceData();
   if(item->Keywords().HasKeyword(keyword,instance)){
    ActiveEffect* effect=entry.get();PlayerCharacter* player=pPlayer_2;
    EffectSetting* setting=effect->QEffectSetting();player->Target().Dispel(setting,0);
   }
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140ecdba0
// src: reasoned name for the keyword effect callback captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<KeywordEffectDispelVisitor>(const KeywordEffectDispelVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_247a5d98

// @f4 0x140ecdc70  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_247a5d98 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_247a5d98(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_247a5d98();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_247a5d98()
{
    unk18++;
    BSTArray_ForEach_lambda_247a5d98(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_247a5d98

// @f4 0x140ecdca0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_30fee536 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    TESForm* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult PlayerCharacter_lambda_f601dcb3_operator_call(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemTypeFilter
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->cFormType == *pFormType)
            return PlayerCharacter_lambda_f601dcb3_operator_call(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecdca0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemTypeFilter>(const EquippedItemTypeFilter& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_30fee536

// @f4 0x140ecdd40  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_4d534566 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int PlayerCharacter_lambda_4d534566_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_4d534566(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = PlayerCharacter_lambda_4d534566_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_4d534566

// @f4 0x140ecded0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_649e3229 {
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* functor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *functor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **functor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_649e3229

// @f4 0x140ecdf80  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c {
struct Item
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Element
{
    Item* item;       // 0x00
    void* extra;                // 0x08
};

struct Context
{
    const uint32_t* kind;       // 0x00
    int* total;                 // 0x08
};

int BGSInventoryItem_SumStackCounts(Element* e);

class Array
{
public:
    Element* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(Context* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(Context* functor)
{
    Element* it = begin();
    Element* last = end();
    for (; it != last; ++it)
    {
        if (it->item && it->item->kind == *functor->kind)
            *functor->total += BGSInventoryItem_SumStackCounts(it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c

// @f4 0x140ece000  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_6dd04e6c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_6dd04e6c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_6dd04e6c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6dd04e6c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6dd04e6c

// @f4 0x140ece0b0  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};



// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    BGSObjectInstance Item;
    const BGSEquipSlot* pSlot;
    uint8_t pad18[0x10];
};



class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arItem, uint32_t auiNumber, const BGSEquipSlot* apSlot,
                       uint32_t auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// Unequips every item of the actor that the game allows to be taken off.
struct UnequipAllFunctor
{
    Actor* pActor;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (pActor->CanUnequipObject(arItem.Item, arItem.pSlot))
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(pActor, arItem.Item, 1, arItem.pSlot, 0xFFFFFFFF, true, false, true, false, 0);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const T* GetData() const { return reinterpret_cast<const T*>(this->pBuffer); }
    const_iterator begin() const { return size == 0 ? 0 : GetData(); }
    const_iterator end() const { return size == 0 ? 0 : GetData() + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ece0b0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<UnequipAllFunctor>(const UnequipAllFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_81847629

// @f4 0x140ece190  shared/tesforms/world/BGSLoadedReferenceCollection.h:58
namespace ns_LoadedReferenceMap_ForEach_lambda_81a98a73 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_81a98a73(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_81a98a73(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_81a98a73((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_81a98a73

// @f4 0x140ece1e0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f0ff677 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* functor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *functor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **functor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f0ff677

// @f4 0x140ece280  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9c36b870 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int PlayerCharacter_lambda_9c36b870_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_9c36b870(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = PlayerCharacter_lambda_9c36b870_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9c36b870

// @f4 0x140ece2f0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a34b04ad

// @f4 0x140ece370  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int PlayerCharacter_lambda_a9a889ce_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = PlayerCharacter_lambda_a9a889ce_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_a9a889ce

// @f4 0x140ece3f0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c(ElementArray* array, Context* functor)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *functor->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor->receiver, element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_af2fce2c

// @f4 0x140ece490  bscore/BSTArray.h:700
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9 {
class Item;

class ItemVisitor
{
public:
    uint32_t PlayerCharacter_lambda_c4e693f9_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->PlayerCharacter_lambda_c4e693f9_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ForEach_lambda_c4e693f9

// @f4 0x140ece500  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BGSQuestObjective {
// src: PC_PDB_2019 0x140ece500 (BSTObjectArena<BGSQuestObjective*,BSTObjectArenaScrapAlloc,32>::ForEach<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class TESQuest;



// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class PlayerCharacter
{
public:
    unsigned char pad000[0x7d8];
    BSTArray<BGSInstancedQuestObjective> ObjectiveA;   // 0x7d8 (src: PC_PDB_2019 field offset 2008)
};


// src: PC_PDB_2019 (BSTObjectArena): pages of Count objects, each page followed by the next page's address
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Buffer[Count];
        Page* pNext;
    };

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    T* pCurrAddPos;        // 0x28
    T* pCurrHeadPos;       // 0x30
    unsigned int uiSize;   // 0x38
};

// The objective-insertion test of the player's quest objective list: stops at the instanced
// objective at the current index and says where a new one goes.
struct FindObjectiveInsertion
{
    BSContainer::ForEachResult operator()(BGSQuestObjective* apObjective) const
    {
        if (rPlayer.ObjectiveA[ruiCurrentIndex].pObjective != apObjective || rPlayer.ObjectiveA[ruiCurrentIndex].uiInstanceID != ruiInstanceID)
            return BSContainer::FOR_EACH_CONTINUE;
        if (rpSelectedObjective->usIndex > apObjective->usIndex)
        {
            ruiInsertionIndex = ruiCurrentIndex + 1;
        }
        else
        {
            ruiInsertionIndex = ruiCurrentIndex;
            rbInsertNew = false;
        }
        return BSContainer::FOR_EACH_STOP;
    }

    const PlayerCharacter& rPlayer;
    const unsigned int& ruiCurrentIndex;
    const unsigned int& ruiInstanceID;
    BGSQuestObjective* const& rpSelectedObjective;
    unsigned int& ruiInsertionIndex;
    bool& rbInsertNew;
};

class QuestObjectiveArena : public BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>
{
public:
    BSContainer::ForEachResult BSTObjectArena_ForEach_BGSQuestObjective(const FindObjectiveInsertion& aFunctor) const;
};

// Calls the functor on each object in order until it says stop.
BSContainer::ForEachResult QuestObjectiveArena::BSTObjectArena_ForEach_BGSQuestObjective(const FindObjectiveInsertion& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
    Page* pPage = pHead;
    BGSQuestObjective** ppEnd = pPage->Buffer + 32;
    BGSQuestObjective** ppIter = pCurrHeadPos;
    unsigned int uiRemaining = uiSize;
    while (uiRemaining)
    {
        --uiRemaining;
        if (eResult != BSContainer::FOR_EACH_CONTINUE)
            break;
        eResult = aFunctor(*ppIter);
        ++ppIter;
        if (ppIter >= ppEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                ppIter = pPage->Buffer;
                ppEnd = pPage->Buffer + 32;
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSTObjectArena_ForEach_BGSQuestObjective

// @f4 0x140ece640  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4 {
struct Entry {
    void* key;
    void* value;
};

struct EntryList {
    Entry* data;      // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Sink {
    void* a;
    void* b;
};

extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* sink);

static int Visit(Entry* e, Sink* sink)
{
    int result = 1;
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, e->key))
    {
        void* v = sink->b;
        void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(sink->a);
        if (slot)
            *slot = v;
        result = 0;
    }
    return result;
}

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(EntryList* list, Sink* functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(it, functor);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4

// @f4 0x140ece6f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_f1ce30c4 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_f1ce30c4(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_f1ce30c4(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f1ce30c4(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_f1ce30c4

// @f4 0x140ece900  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_StatInventoryVisitor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }

    uint32_t uiHandle;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class TESForm {
public:
    uint8_t unk00[0x14];
    unsigned int uiFormID;
};

extern TESForm* pPlayer_2;                 // the player character
extern const ObjectRefHandle hPlayer_2;    // the player's handle

namespace InventoryInterface {
    // src: PC_PDB_2019 (class and member names).  Reasoned field.
    class Handle {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject);

        unsigned int uiID;
    };

    // src: PC_PDB_2019 (class name).  Reasoned fields.
    struct CountChangedEvent {
        CountChangedEvent(unsigned int auiOwnerFormID, unsigned int auiItemID, unsigned int auiNewCount, unsigned int auiOldCount) :
            uiOwnerFormID(auiOwnerFormID), uiItemID(auiItemID), uiNewCount(auiNewCount), uiOldCount(auiOldCount)
        {
        }

        unsigned int uiOwnerFormID;
        unsigned int uiItemID;
        unsigned int uiNewCount;
        unsigned int uiOldCount;
    };
}

// InventoryInterface::Handle::~Handle (bound in the shared symbol map under another name)
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* apHandle);

// src: PC_PDB_2019 (class and member names)
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class BGSInventoryInterface {
public:
    uint8_t unk00[0x08];
    BSTEventSource<InventoryInterface::CountChangedEvent> kCountChangedSource;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface::pinstanceS

// Reports every item the player holds as a count change.  src: PC_PDB_2019 (class name)
class StatInventoryVisitor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        InventoryInterface::Handle kHandle(hPlayer_2, arItem.pObject);
        const unsigned int uiOwnerFormID = pPlayer_2->uiFormID;
        InventoryInterface::CountChangedEvent kEvent(uiOwnerFormID, kHandle.uiID, arItem.SumStackCounts(), 0);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->kCountChangedSource.Notify(kEvent);
        InventoryInterface_Handle_dtor(&kHandle);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece900
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(StatInventoryVisitor&) const;
}   // namespace ns_BSTArray_ForEach_StatInventoryVisitor

// @f4 0x140ece9c0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_StatInventoryVisitor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_StatInventoryVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_StatInventoryVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_StatInventoryVisitor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_StatInventoryVisitor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_StatInventoryVisitor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_StatInventoryVisitor

// @f4 0x140ecea10  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_247a5d98 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_247a5d98(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_247a5d98(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_247a5d98

// @f4 0x140eced80  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_09d1b657 {
// GridCellArray_ForEachAttachedCell_lambda_09d1b657: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to PlayerCharacter_lambda_09d1b657_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.


struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};


TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t PlayerCharacter_lambda_09d1b657_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_lambda_09d1b657(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = PlayerCharacter_lambda_09d1b657_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_09d1b657

// @f4 0x140ecee30  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_b3adb1ec {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_QueueReferences(uint64_t, uint64_t);
void TESObjectCELL_QueueGrassData(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_lambda_b3adb1ec(int64_t self,uint64_t arFunctor,int64_t apStartCell)

{
  int64_t value1;
  uint32_t iDimension2;
  int64_t *get;
  uint32_t index2;
  uint32_t index;

  iDimension2 = ((fields::GridCellArray *)self)->iDimension;
  index = 0;
  if (iDimension2 != 0) {
    do {
      index2 = 0;
      if (iDimension2 != 0) {
        do {
          get = (int64_t *)GridCellArray_Get((uint64_t)(self),(uint32_t)(index),(uint32_t)(index2));
          value1 = *get;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (apStartCell != 0) {
              if (apStartCell != value1) goto finish;
              apStartCell = 0;
            }
            TESObjectCELL_QueueReferences((uint64_t)(value1),(uint64_t)(0));
            TESObjectCELL_QueueGrassData((uint64_t)(value1));
          }
finish:
          index2 = index2 + 1;
        } while (index2 < ((fields::GridCellArray *)self)->iDimension);
      }
      iDimension2 = ((fields::GridCellArray *)self)->iDimension;
      index = index + 1;
    } while (index < iDimension2);
  }
  return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_b3adb1ec

// @f4 0x140eceee0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029 {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8d8ba3eb_lambda_0a768029

// @f4 0x140ecf290  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_3ab28a41 {
struct NiNode
{
    char pad[0x128];
    void** m_kChildren_m_pBase;        // 0x128
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;    // 0x132
};

struct Args
{
    void* a;
    void** b;
    void** c;
    void** d;
};

void PlayerCharacter_Generate1stTo3rdBoneMap(void* a, void* child, void* b, void* c, void* d);

int NiNode_ForEachChild_lambda_3ab28a41(NiNode* node, Args* aFunctor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= node->m_kChildren_m_usSize)
            done = true;
        else
        {
            void* child = node->m_kChildren_m_pBase[i];
            if (child)
                PlayerCharacter_Generate1stTo3rdBoneMap(aFunctor->a, child, *aFunctor->b, *aFunctor->c, *aFunctor->d);
            ++i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_3ab28a41

// @f4 0x140ecf360  game/ai/combat/CombatManager.h:183
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_CombatingAGuardFunctor {
struct Item;
struct Arg;
struct Target;

bool CombatGroup_IsTarget(Item* item, Arg* arg);
int CombatingAGuardFunctor_operator_call(Target* target, Item* item);

class Holder {
public:
    int Visit(Target* target, Arg* arg);

    uint8_t pad0[0x10];
    Item** items;
    uint16_t pad2;
    uint16_t count;
};

int Holder::Visit(Target* arFunctor, Arg* apTarget)
{
    int result = 1;
    for (uint32_t i = 0; i < count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = items[i];
        if (item && CombatGroup_IsTarget(item, apTarget))
        {
            result = CombatingAGuardFunctor_operator_call(arFunctor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_CombatingAGuardFunctor

// @f4 0x140ecf3f0  game/ai/combat/CombatManager.h:201
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3 {
struct Actor;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

struct QuestTarget;
bool CombatGroup_IsTarget(QuestTarget* target, void* data);
int32_t CombatGroup_ForEachMemberT_lambda_620b808c(QuestTarget* target, void* out, uint32_t flags);
void CombatGroup_RemoveTarget_Actor(QuestTarget* target, PlayerCharacter* player);

struct TargetArray {
    QuestTarget* GetAt(uint32_t index) const { return data[index]; }
    uint16_t GetSize() const { return size; }

    void* vtable;
    QuestTarget** data;
    uint16_t capacity;
    uint16_t size;
};

struct CombatManager {
    uint32_t CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3(void* data);

    uint64_t unk00;
    TargetArray targets;
};

// Updates every target that accepts the data and has a valid location.
uint32_t CombatManager::CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3(void* arTarget) {
    for (uint32_t i = 0; i < targets.GetSize(); ++i) {
        QuestTarget* target = targets.GetAt(i);
        if (target && CombatGroup_IsTarget(target, arTarget)) {
            uint8_t location[8];
            if (CombatGroup_ForEachMemberT_lambda_620b808c(target, location, 0)) {
                CombatGroup_RemoveTarget_Actor(target, pPlayer_2);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_lambda_22a6eea3

// @f4 0x140ecf480  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_1027b657 {
struct Rec24 { uint32_t count; uint32_t flagsB; void* value; };
struct BGSInventoryItem { void* first; Sink* sink; };
struct Pair { BGSInventoryItem* dest; BGSInventoryItem* extra; };
struct TESContainer { void* vtbl; Rec24** data; uint32_t size; };

extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* a);

static uint32_t StepRec(Rec24* e, Pair* pr)
{
    uint32_t r = 1;
    if (e) {
        uint32_t n = e->count;
        BGSInventoryItem* d = pr->dest;
        *(void**)d = e->value;
        if (d->sink) {
            if (n < 1) n = 1;
            *(uint32_t*)((char*)d->sink + 0x20) = n;
        }
        void* key = *(void**)pr->dest;
        BGSInventoryItem* x = pr->extra;
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, key)) {
            void* t = *(void**)x;
            void* v = *((void**)x + 1);
            void** p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(t);
            if (p) *p = v;
            r = 0;
        }
    }
    return r;
}

uint32_t TESContainer_ForEachContainerObject_lambda_1027b657(TESContainer* arr, Pair* arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < arr->size; ++i) {
        result = StepRec(arr->data[i], arFunc);
        if (result != 1) i = arr->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1027b657

// @f4 0x140ecf550  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_1a84d0e7 {
// addr: 0x140ecf550
// src: PC_PDB_2019 0x140ecf550
// src: public symbol name, PC_PDB_2019 0x140ecf550
// TESContainer::ForEachContainerObject for a functor that records each object
// into an inventory entry and sums stack counts of matching form types.

class TESBoundObject;
struct ContainerObject {
    uint32_t iCount;
    TESBoundObject* pObj;
};

struct StackData {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct Form {
    uint8_t pad[0x1A];
    uint8_t eType;
};

struct InventoryItemData {
    Form* pObject;
    StackData* pStack;
};

struct BGSInventoryItem : InventoryItemData {
    uint32_t SumStackCounts() const;
};

struct TypeRef {
    uint32_t* pType;
    uint32_t* pTotal;
};

struct ContainerFunc {
    BGSInventoryItem* pItem;
    TypeRef* pRef;
};

struct TESContainer {
    void* vtbl;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    uint32_t ForEachContainerObject(ContainerFunc& arFunc);
};

uint32_t TESContainer::ForEachContainerObject(ContainerFunc& arFunc) {
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            BGSInventoryItem* pItem = arFunc.pItem;
            pItem->pObject = (Form*)pObject->pObj;
            if (pItem->pStack) pItem->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            BGSInventoryItem* p2 = arFunc.pItem;
            TypeRef* pRef = arFunc.pRef;
            if (p2->pObject && p2->pObject->eType == *pRef->pType)
                *pRef->pTotal += p2->SumStackCounts();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1a84d0e7

// @f4 0x140ecf600  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b3337e21 {
class TESBoundObject;

template <int iFreeListBits, int iRefCountBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace InventoryInterface
{
    struct CountChangedEvent
    {
        CountChangedEvent(unsigned int auiInventoryOwnerID, unsigned int auiItemID, int aiNewCount, int aiOldCount) :
            uiInventoryOwnerID(auiInventoryOwnerID), uiItemID(auiItemID), iNewCount(aiNewCount), iOldCount(aiOldCount)
        {
        }

        unsigned int uiInventoryOwnerID;
        unsigned int uiItemID;
        int iNewCount;
        int iOldCount;
    };

    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aOwner, TESBoundObject* apObject) throw();
        ~Handle() throw();

        unsigned int uiID;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

class BGSInventoryInterface
{
public:
    unsigned char pad0[8];
    BSTEventSource<InventoryInterface::CountChangedEvent> CountChangedEventSource;

};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char pad0[0x20];
        unsigned int uiCount;
    };

    unsigned int SumStackCounts() const throw();

    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject
{
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

class BaseFormComponentStandIn
{
public:
    void* pVTable;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayer_2;
extern TESForm* pPlayer_2;

struct NotifyPlayerItemCounts
{
    BGSInventoryItem* pItem;

    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        const unsigned int uiCount = apObject->i_count;
        BGSInventoryItem& item = *pItem;
        item.pObject = apObject->pObj;
        if (item.spStackData)
            item.spStackData->uiCount = uiCount < 1 ? 1 : uiCount;

        const BGSInventoryItem& rItem = *pItem;
        InventoryInterface::Handle handle(hPlayer_2, rItem.pObject);
        const unsigned int uiOwnerID = pPlayer_2->iFormID;
        InventoryInterface::CountChangedEvent event(uiOwnerID, handle.uiID, rItem.SumStackCounts(), 0);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->CountChangedEventSource.Notify(event);
        return BSContainer::kContinue;
    }
};

class TESContainer : public BaseFormComponentStandIn
{
public:
    BSContainer::ForEachResult ForEachContainerObject(const NotifyPlayerItemCounts& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// Applies the functor to each container object until it asks to stop.
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const NotifyPlayerItemCounts& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects && eResult == BSContainer::kContinue; ++i) {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
            eResult = arFunc(pObject);
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b3337e21

// @f4 0x140ecf7d0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_65b6c220 {
// src: PC_PDB_2019 0x140ecf7d0
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.


// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};


// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>, reduced)
struct EquippedItemArray
{
    struct Allocator
    {
        EquippedItem* data;         // 00
        unsigned int capacity;      // 08
    };

    Allocator allocator;            // 00
    unsigned int size;              // 10
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};


// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_65b6c220(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : pArray->allocator.data;
        EquippedItem* pEnd = !pArray->size ? 0 : pArray->allocator.data + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_65b6c220

// @f4 0x140ecf8d0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_8f10229b {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_8f10229b(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8f10229b

// @f4 0x140ecf980  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_bb364c99 {
// src: PC_PDB_2019 0x140ecf980
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.


// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};


// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>)
struct EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};


// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_lambda_bb364c99(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data);
        EquippedItem* pEnd = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data) + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_bb364c99

// @f4 0x140ecfa80  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_d835c3fd {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_d835c3fd(void* container, uint8_t aeFormType, void* const* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == aeFormType) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_d835c3fd

// @f4 0x140ecfc20  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_f601dcb3 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.


struct EquippedItem {
    TESForm* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray {
    EquippedItem* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor;
struct LocalAIProcess;

uint32_t PlayerCharacter_lambda_f601dcb3_operator_call(const Functor& arFunctor, EquippedItem* apItem);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const LocalAIProcess* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(const LocalAIProcess* apProcess);

uint32_t AIProcess_ForEachEquippedItem_lambda_f601dcb3(const LocalAIProcess* apProcess, uint8_t aeFormType, const Functor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->cFormType == aeFormType) {
                eResult = PlayerCharacter_lambda_f601dcb3_operator_call(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f601dcb3

// @f4 0x140ecfd10  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_12f48140 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_65b6c220(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_12f48140(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_65b6c220(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_12f48140

// @f4 0x140ecfd30  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_bb364c99(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_bb364c99(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2e48f3f6

// @f4 0x140ecfd50  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_dce27d52(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_382ea6cf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_dce27d52(process, 0x2b, &slot);
}

// @f4 0x140ecfd70  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4c0ecf2a {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ffecb75a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4c0ecf2a

// @f4 0x140ecfe10  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_3ca1d188(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_a463d1e9(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_3ca1d188(process, 0x2b, &slot);
}

// @f4 0x140ecfe30  game/ai/ProcessLists.h:436
namespace ns_ProcessLists_ForEachHighActor_lambda_e5433ec1 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct ProcessLists {
    char unknown000[0x40];
    Member HighActorHandleArray;

    void ProcessLists_ForEachHighActor_lambda_e5433ec1(Arg* arg);
};

void BSTArray_ForEach_lambda_5f30213e(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void ProcessLists::ProcessLists_ForEachHighActor_lambda_e5433ec1(Arg* arFunctor)
{
    Arg* copy = arFunctor;
    BSTArray_ForEach_lambda_5f30213e(&HighActorHandleArray, &copy);
}
}   // namespace ns_ProcessLists_ForEachHighActor_lambda_e5433ec1

// @f4 0x140ecfe50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_VatsEffectTarget_BSTDefaultScrapScatterTable {
// src: PDB 1.10.155 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
struct VatsTargetHandle {
	unsigned int iBits;  // 00
};

// src: PDB 1.10.155 (BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>)
struct VatsEffectTargetPtr {
	void* pTarget;  // 00
};

// src: PDB 1.10.155 (BSTScatterTableEntry<...>)
struct VatsTargetEntry {
	VatsTargetHandle Key;        // 00
	VatsEffectTargetPtr Value;   // 08
	VatsTargetEntry* pNext;      // 10
};

// src: PDB 1.10.155 (BSTScatterTableBase<...>)
struct VatsTargetScatterTable {
	unsigned char gap00[4];      // 00
	unsigned int uiSize;         // 04
	unsigned char gap08[0x18];   // 08
	VatsTargetEntry* pTable;     // 20
};

// src: PDB 1.10.155 (BSTHashMapBase<...>)
struct VatsTargetScatterMap {
	unsigned char gap00[8];      // 00
	VatsTargetScatterTable table;  // 08
};

// src: PDB 1.10.155 (BSTHashMapBase<...>::CopyKV<...>)
struct VatsTargetCopyFunctor {
	VatsTargetScatterMap* pTarget;  // 00
};


void BSCRC32_GenerateCRC_2(unsigned int* pResult, unsigned int uiData, unsigned int uiSeed);  // BSCRC32::GenerateCRC
bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(VatsTargetScatterTable* table, VatsTargetEntry* pEntries, unsigned int uiHash,
                   const VatsTargetHandle* aKey, VatsEffectTargetPtr* aValue,
                   NoOpPreviousValueFunctor* previousValue);  // SetAt
void BSTScatterTableBase_Rehash_PlayerCharacter_2(VatsTargetScatterTable* table);            // Rehash

struct ScatterIterator {
	VatsTargetEntry* entry;  // 00
	VatsTargetEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(VatsTargetEntry* current, VatsTargetEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(VatsTargetScatterTable* table)
{
	VatsTargetEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// Copies every occupied entry of the source table into the target map.
void BSTScatterTableBase_ForEachImpl_VatsEffectTarget_BSTDefaultScrapScatterTable(VatsTargetScatterTable* table, const VatsTargetCopyFunctor* aFunctor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	VatsTargetHandle aKey;
	unsigned int aiCRC;
	unsigned int uiHash;
	NoOpPreviousValueFunctor previous;
	for (;;) {
		if (current.entry == last.entry)
			break;
		aKey = current.entry->Key;
		VatsTargetScatterTable* dest = &aFunctor->pTarget->table;
		VatsEffectTargetPtr* aValue = &current.entry->Value;
		BSCRC32_GenerateCRC_2(&aiCRC, aKey.iBits, 0);
		uiHash = aiCRC;
		while (!BSTScatterTableKernel_SetAt_PlayerCharacter_2(dest, dest->pTable, uiHash, &aKey, aValue, &previous))
			BSTScatterTableBase_Rehash_PlayerCharacter_2(dest);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_VatsEffectTarget_BSTDefaultScrapScatterTable

// @f4 0x140ecff90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_093ec977 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_093ec977db1ba9adb2da2755132eb589_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_093ec977(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_093ec977db1ba9adb2da2755132eb589_: the work done on each entry (its type has no name in C++).
struct Work093ec977 {
    // _lambda_093ec977db1ba9adb2da2755132eb589_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult PlayerCharacter_lambda_093ec977_operator_call(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return PlayerCharacter_lambda_093ec977_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::BSTScatterTableBase_ForEachImpl_lambda_093ec977<Work093ec977>(Work093ec977& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_093ec977

// @f4 0x140ed1090  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_PlayerCharacter(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140ed1100  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor

// @f4 0x140ed1160  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_VatsEffectTarget_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_VatsEffectTarget_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_VatsEffectTarget_NoOpPreviousValueFunctor

// @f4 0x140ed11c0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_PlayerCharacter_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140ed1230  shared/animation/animationsystemmanagerutils.h:63
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_BSTSmartPointer {
struct Inventory;
struct Form;
struct ScrapHeap;

struct ScrapAllocator
{
    ScrapHeap* heap;
    Form** entries;
    uint32_t capacity;

    ScrapAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ReserveFunctor
{
    const void* dispatch;
    ScrapAllocator* allocator;
};

struct InventoryVisitor
{
    ScrapAllocator* allocator;
    bool includeEquipped;
};

extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, ReserveFunctor* reserve, uint32_t capacity, uint32_t entrySize);
void BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(Inventory* inventory, InventoryVisitor* visitor);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);

struct FormArray
{
    ScrapAllocator allocator;
    uint32_t count;

    FormArray() : allocator()
    {
        BSTArrayBase_ctor(&count);
        ReserveFunctor reserve = {&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &allocator};
        BSTArrayBase_InitialReserve(&count, &reserve, 2, sizeof(Form*));
    }

    bool GetAt(uint32_t index, Form*& result) const
    {
        if (index >= count)
            return false;
        result = allocator.entries[index];
        return true;
    }

    void Release(Form** entries)
    {
        if (entries)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_BSTSmartPointer(Inventory* const* aspGraphManager, uint32_t auiGraph, Form** arpEventSource)
{
    bool found = false;
    FormArray tempArray;
    if (*aspGraphManager)
    {
        InventoryVisitor visitor = {&tempArray.allocator, false};
        BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(*aspGraphManager, &visitor);
    }
    if (tempArray.GetAt(auiGraph, *arpEventSource))
        found = true;
    tempArray.Release(tempArray.allocator.entries);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSAnimationGraphEvent_BSTSmartPointer

// @f4 0x140ed13a0  shared/animation/animationsystemmanagerutils.h:63
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_BSTSmartPointer {

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_BSTSmartPointer(ItemOwner* aspGraphManager, uint32_t auiGraph, void** arpEventSource)
{
    bool found = false;
    ScrapPointerArray tempArray;
    tempArray.allocator.heap = 0;
    tempArray.allocator.data = 0;
    tempArray.allocator.capacity = 0;
    BSTArrayBase_ctor(&tempArray.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&tempArray.allocator);
        BSTArrayBase_InitialReserve(&tempArray.base, functor, 2, 8);
    }
    if (aspGraphManager->source) {
        ItemCollector collector;
        collector.array = &tempArray;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(aspGraphManager->source, collector);
    }
    if (auiGraph < tempArray.base.size) {
        *arpEventSource = static_cast<void**>(tempArray.allocator.data)[auiGraph];
        found = true;
    }
    if (tempArray.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&tempArray.allocator);
        tempArray.base.size = 0;
    }
    BSTArrayBase_dtor(&tempArray.base);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSMovementDataChangedEvent_BSTSmartPointer

// @f4 0x140ed1510  shared/animation/animationsystemmanagerutils.h:63
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_BSTSmartPointer {


// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_BSTSmartPointer(ItemOwner* aspGraphManager, uint32_t auiGraph, void** arpEventSource)
{
    bool found = false;
    ScrapPointerArray tempArray;
    tempArray.allocator.heap = 0;
    tempArray.allocator.data = 0;
    tempArray.allocator.capacity = 0;
    BSTArrayBase_ctor(&tempArray.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&tempArray.allocator);
        BSTArrayBase_InitialReserve(&tempArray.base, functor, 2, 8);
    }
    if (aspGraphManager->source) {
        ItemCollector collector;
        collector.array = &tempArray;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(aspGraphManager->source, collector);
    }
    if (auiGraph < tempArray.base.size) {
        *arpEventSource = static_cast<void**>(tempArray.allocator.data)[auiGraph];
        found = true;
    }
    if (tempArray.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&tempArray.allocator);
        tempArray.base.size = 0;
    }
    BSTArrayBase_dtor(&tempArray.base);
    return found;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_BSTSmartPointer

// @f4 0x140ed15f0  shared/animation/animationsystemmanagerutils.h:81
namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_TESObjectREFR {

struct BSAnimationGraphManager
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t uiActiveGraph;                // 0xd8
};

struct TargetPtr
{
    BSAnimationGraphManager* target;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void V00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetTarget(TargetPtr* out);   // 0x20
};

struct TESObjectREFR
{
    char pad00[0x48];
    IAnimationGraphManagerHolder provider;    // 0x48

    bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_TESObjectREFR(void* arg, int id);
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_BSTSmartPointer(TargetPtr* target, uint32_t id, void* arg) throw();

bool TESObjectREFR::AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_TESObjectREFR(void* arpEventSource, int auiGraph)
{
    TargetPtr ptr;
    uint32_t targetId = 0;
    ptr.target = 0;
    provider.GetTarget(&ptr);
    if (auiGraph == -1)
    {
        if (ptr.target)
            targetId = ptr.target->uiActiveGraph;
        auiGraph = targetId;
    }
    bool result = AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_BSTSmartPointer(&ptr, auiGraph, arpEventSource);
    BSAnimationGraphManager* t = ptr.target;
    if (t && _InterlockedDecrement(&t->refCount) == 0)
        t->Destroy(1);
    return result;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointerFromGraph_BSTransformDeltaEvent_TESObjectREFR

// @f4 0x140ed1680  shared/animation/animationsystemmanagerutils.h:92
namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_BSMovementDataChangedEvent {
struct Result
{
    void* unknown000;
    bool unknown008;
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(void* object, Result* result);

bool AnimationSystemUtils_GetEventSourcePointersFromGraph_BSMovementDataChangedEvent(void* const& aspGraphManager, void* arpEventSourceA)
{
    void* object = aspGraphManager;
    if (object != NULL)
    {
        Result getSourcePointersFunctor;
        getSourcePointersFunctor.unknown000 = arpEventSourceA;
        Result* resultPtr = &getSourcePointersFunctor;
        getSourcePointersFunctor.unknown008 = false;
        BSAnimationGraphManager_ForEachAnimationGraph_BSMovementDataChangedEvent(object, resultPtr);
        return getSourcePointersFunctor.unknown008;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_BSMovementDataChangedEvent

// @f4 0x140ed16c0  shared/animation/animationsystemmanagerutils.h:92
namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_BSTransformDeltaEvent {
struct Inner;

struct Query
{
    void* argument;     // 0x00
    bool result;        // 0x08
};

struct Outer
{
    bool AnimationSystemUtils_GetEventSourcePointersFromGraph_BSTransformDeltaEvent(void* argument);

    Inner* inner;     // 0x00
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(Inner* inner, Query* query);

bool Outer::AnimationSystemUtils_GetEventSourcePointersFromGraph_BSTransformDeltaEvent(void* arpEventSourceA)
{
    if (inner)
    {
        Query getSourcePointersFunctor;
        getSourcePointersFunctor.argument = arpEventSourceA;
        getSourcePointersFunctor.result = false;
        BSAnimationGraphManager_ForEachAnimationGraph_BSTransformDeltaEvent(inner, &getSourcePointersFunctor);
        return getSourcePointersFunctor.result;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_BSTransformDeltaEvent

// @f4 0x140ed1720  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BobbleheadCollected_Event_ArrayEqualFunctor {
struct Item;

// A BSTArray<Item*> on the heap allocator.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool IsInArray_BobbleheadCollected(Item* const& item);
};

// Returns whether the array holds the given pointer.
bool ItemArray::IsInArray_BobbleheadCollected(Item* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Item**>(data)[i] == arValue)
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_BobbleheadCollected_Event_ArrayEqualFunctor

// @f4 0x140ed1780  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BobbleheadCollected_Event {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBobbleheadCollected_EventPtrArray& arArray, BSTEventSinkBobbleheadCollected_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBobbleheadCollected_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BobbleheadCollected_Event

// @f4 0x140ed17e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Bounty_Event_ArrayEqualFunctor {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Bounty::Event>*, BSTEventSink<Bounty::Event>*>: tells whether two items are the same.
struct BSTEventSinkBounty_EventEqualFunctor {
    bool operator()(const BSTEventSinkBounty_Event* a, const BSTEventSinkBounty_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& arArray, BSTEventSinkBounty_Event*& arValue, BSTEventSinkBounty_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBounty_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Bounty_Event_ArrayEqualFunctor

// @f4 0x140ed1840  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Bounty_Event {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& arArray, BSTEventSinkBounty_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBounty_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Bounty_Event

// @f4 0x140ed18a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ChestLooted_Event_ArrayEqualFunctor {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ChestLooted::Event>*, BSTEventSink<ChestLooted::Event>*>: tells whether two items are the same.
struct BSTEventSinkChestLooted_EventEqualFunctor {
    bool operator()(const BSTEventSinkChestLooted_Event* a, const BSTEventSinkChestLooted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& arArray, BSTEventSinkChestLooted_Event*& arValue, BSTEventSinkChestLooted_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkChestLooted_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ChestLooted_Event_ArrayEqualFunctor

// @f4 0x140ed1900  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ChestLooted_Event {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& arArray, BSTEventSinkChestLooted_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChestLooted_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ChestLooted_Event

// @f4 0x140ed1960  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CorpseEaten_Event_ArrayEqualFunctor {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CorpseEaten::Event>*, BSTEventSink<CorpseEaten::Event>*>: tells whether two items are the same.
struct BSTEventSinkCorpseEaten_EventEqualFunctor {
    bool operator()(const BSTEventSinkCorpseEaten_Event* a, const BSTEventSinkCorpseEaten_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& arArray, BSTEventSinkCorpseEaten_Event*& arValue, BSTEventSinkCorpseEaten_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCorpseEaten_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CorpseEaten_Event_ArrayEqualFunctor

// @f4 0x140ed19c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CorpseEaten_Event {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& arArray, BSTEventSinkCorpseEaten_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCorpseEaten_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_CorpseEaten_Event

// @f4 0x140ed1a20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CriticalHitEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CriticalHitEvent::Event>*, BSTEventSink<CriticalHitEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkCriticalHitEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkCriticalHitEvent_Event* a, const BSTEventSinkCriticalHitEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& arArray, BSTEventSinkCriticalHitEvent_Event*& arValue, BSTEventSinkCriticalHitEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCriticalHitEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CriticalHitEvent_Event_ArrayEqualFunctor

// @f4 0x140ed1a80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CriticalHitEvent_Event {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& arArray, BSTEventSinkCriticalHitEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCriticalHitEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_CriticalHitEvent_Event

// @f4 0x140ed1ae0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CustomMarkerUpdate_Event_ArrayEqualFunctor {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CustomMarkerUpdate::Event>*, BSTEventSink<CustomMarkerUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkCustomMarkerUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkCustomMarkerUpdate_Event* a, const BSTEventSinkCustomMarkerUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& arArray, BSTEventSinkCustomMarkerUpdate_Event*& arValue, BSTEventSinkCustomMarkerUpdate_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CustomMarkerUpdate_Event_ArrayEqualFunctor

// @f4 0x140ed1b40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CustomMarkerUpdate_Event {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& arArray, BSTEventSinkCustomMarkerUpdate_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_CustomMarkerUpdate_Event

// @f4 0x140ed1ba0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DaysJailed_Event_ArrayEqualFunctor {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysJailed::Event>*, BSTEventSink<DaysJailed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysJailed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysJailed_Event* a, const BSTEventSinkDaysJailed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& arArray, BSTEventSinkDaysJailed_Event*& arValue, BSTEventSinkDaysJailed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDaysJailed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DaysJailed_Event_ArrayEqualFunctor

// @f4 0x140ed1c00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DaysJailed_Event {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& arArray, BSTEventSinkDaysJailed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysJailed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DaysJailed_Event

// @f4 0x140ed1c60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FatmanDeaths_Event_ArrayEqualFunctor {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FatmanDeaths::Event>*, BSTEventSink<FatmanDeaths::Event>*>: tells whether two items are the same.
struct BSTEventSinkFatmanDeaths_EventEqualFunctor {
    bool operator()(const BSTEventSinkFatmanDeaths_Event* a, const BSTEventSinkFatmanDeaths_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& arArray, BSTEventSinkFatmanDeaths_Event*& arValue, BSTEventSinkFatmanDeaths_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFatmanDeaths_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FatmanDeaths_Event_ArrayEqualFunctor

// @f4 0x140ed1cc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FatmanDeaths_Event {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& arArray, BSTEventSinkFatmanDeaths_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFatmanDeaths_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FatmanDeaths_Event

// @f4 0x140ed1d20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FinePaid_Event_ArrayEqualFunctor {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FinePaid::Event>*, BSTEventSink<FinePaid::Event>*>: tells whether two items are the same.
struct BSTEventSinkFinePaid_EventEqualFunctor {
    bool operator()(const BSTEventSinkFinePaid_Event* a, const BSTEventSinkFinePaid_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& arArray, BSTEventSinkFinePaid_Event*& arValue, BSTEventSinkFinePaid_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFinePaid_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FinePaid_Event_ArrayEqualFunctor

// @f4 0x140ed1d80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FinePaid_Event {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& arArray, BSTEventSinkFinePaid_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFinePaid_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FinePaid_Event

// @f4 0x140ed1de0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FirstThirdPersonSwitch_Event_ArrayEqualFunctor {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTEventSink<FirstThirdPersonSwitch::Event>*>: tells whether two items are the same.
struct BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor {
    bool operator()(const BSTEventSinkFirstThirdPersonSwitch_Event* a, const BSTEventSinkFirstThirdPersonSwitch_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFirstThirdPersonSwitch_EventPtrArray& arArray, BSTEventSinkFirstThirdPersonSwitch_Event*& arValue, BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FirstThirdPersonSwitch_Event_ArrayEqualFunctor

// @f4 0x140ed1e40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FirstThirdPersonSwitch_Event {
// Private type for IsInArray_FirstThirdPersonSwitch (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_FirstThirdPersonSwitch(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_FirstThirdPersonSwitch_Event

// @f4 0x140ed1ea0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FusionCoreConsumed_Event_ArrayEqualFunctor {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreConsumed::Event>*, BSTEventSink<FusionCoreConsumed::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreConsumed_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreConsumed_Event* a, const BSTEventSinkFusionCoreConsumed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& arArray, BSTEventSinkFusionCoreConsumed_Event*& arValue, BSTEventSinkFusionCoreConsumed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFusionCoreConsumed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FusionCoreConsumed_Event_ArrayEqualFunctor

// @f4 0x140ed1f00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FusionCoreConsumed_Event {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& arArray, BSTEventSinkFusionCoreConsumed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreConsumed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FusionCoreConsumed_Event

// @f4 0x140ed1f60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FusionCoreEjected_Event_ArrayEqualFunctor {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreEjected::Event>*, BSTEventSink<FusionCoreEjected::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreEjected_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreEjected_Event* a, const BSTEventSinkFusionCoreEjected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& arArray, BSTEventSinkFusionCoreEjected_Event*& arValue, BSTEventSinkFusionCoreEjected_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFusionCoreEjected_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FusionCoreEjected_Event_ArrayEqualFunctor

// @f4 0x140ed1fc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FusionCoreEjected_Event {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& arArray, BSTEventSinkFusionCoreEjected_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreEjected_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FusionCoreEjected_Event

// @f4 0x140ed2020  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HolotapeStateChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeStateChanged::Event>*, BSTEventSink<HolotapeStateChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeStateChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeStateChanged_Event* a, const BSTEventSinkHolotapeStateChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHolotapeStateChanged_EventPtrArray& arArray, BSTEventSinkHolotapeStateChanged_Event*& arValue, BSTEventSinkHolotapeStateChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHolotapeStateChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HolotapeStateChanged_Event_ArrayEqualFunctor

// @f4 0x140ed2080  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HolotapeStateChanged_Event {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHolotapeStateChanged_EventPtrArray& arArray, BSTEventSinkHolotapeStateChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeStateChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HolotapeStateChanged_Event

// @f4 0x140ed20e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InvestmentMade_Event_ArrayEqualFunctor {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InvestmentMade::Event>*, BSTEventSink<InvestmentMade::Event>*>: tells whether two items are the same.
struct BSTEventSinkInvestmentMade_EventEqualFunctor {
    bool operator()(const BSTEventSinkInvestmentMade_Event* a, const BSTEventSinkInvestmentMade_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkInvestmentMade_EventPtrArray& arArray, BSTEventSinkInvestmentMade_Event*& arValue, BSTEventSinkInvestmentMade_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkInvestmentMade_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_InvestmentMade_Event_ArrayEqualFunctor

// @f4 0x140ed2140  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InvestmentMade_Event {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInvestmentMade_EventPtrArray& arArray, BSTEventSinkInvestmentMade_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInvestmentMade_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InvestmentMade_Event

// @f4 0x140ed21a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ItemCrafted_Event_ArrayEqualFunctor {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ItemCrafted::Event>*, BSTEventSink<ItemCrafted::Event>*>: tells whether two items are the same.
struct BSTEventSinkItemCrafted_EventEqualFunctor {
    bool operator()(const BSTEventSinkItemCrafted_Event* a, const BSTEventSinkItemCrafted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkItemCrafted_EventPtrArray& arArray, BSTEventSinkItemCrafted_Event*& arValue, BSTEventSinkItemCrafted_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkItemCrafted_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ItemCrafted_Event_ArrayEqualFunctor

// @f4 0x140ed2200  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ItemCrafted_Event {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkItemCrafted_EventPtrArray& arArray, BSTEventSinkItemCrafted_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkItemCrafted_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ItemCrafted_Event

// @f4 0x140ed2260  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ItemPickpocketed_Event_ArrayEqualFunctor {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ItemPickpocketed::Event>*, BSTEventSink<ItemPickpocketed::Event>*>: tells whether two items are the same.
struct BSTEventSinkItemPickpocketed_EventEqualFunctor {
    bool operator()(const BSTEventSinkItemPickpocketed_Event* a, const BSTEventSinkItemPickpocketed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkItemPickpocketed_EventPtrArray& arArray, BSTEventSinkItemPickpocketed_Event*& arValue, BSTEventSinkItemPickpocketed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkItemPickpocketed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ItemPickpocketed_Event_ArrayEqualFunctor

// @f4 0x140ed22c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ItemPickpocketed_Event {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkItemPickpocketed_EventPtrArray& arArray, BSTEventSinkItemPickpocketed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkItemPickpocketed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ItemPickpocketed_Event

// @f4 0x140ed2320  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ItemSteal_Event_ArrayEqualFunctor {
// Returns whether the pointer array holds the given pointer.

struct PointerArray
{
	bool IsInArray_ItemSteal_Event_ArrayEqualFunctor(void* const& a_item);

	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

bool PointerArray::IsInArray_ItemSteal_Event_ArrayEqualFunctor(void* const& arValue)
{
	return IndexOf(arValue) != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_ItemSteal_Event_ArrayEqualFunctor

// @f4 0x140ed2380  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ItemSteal_Event {
// Private type for IsInArray_BSTEventSink_ItemSteal_Event (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BSTEventSink_ItemSteal_Event(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ItemSteal_Event

// @f4 0x140ed23e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_JailEscape_Event_ArrayEqualFunctor {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<JailEscape::Event>*, BSTEventSink<JailEscape::Event>*>: tells whether two items are the same.
struct BSTEventSinkJailEscape_EventEqualFunctor {
    bool operator()(const BSTEventSinkJailEscape_Event* a, const BSTEventSinkJailEscape_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJailEscape_EventPtrArray& arArray, BSTEventSinkJailEscape_Event*& arValue, BSTEventSinkJailEscape_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkJailEscape_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_JailEscape_Event_ArrayEqualFunctor

// @f4 0x140ed2440  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_JailEscape_Event {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJailEscape_EventPtrArray& arArray, BSTEventSinkJailEscape_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJailEscape_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_JailEscape_Event

// @f4 0x140ed24a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Jailing_Event_ArrayEqualFunctor {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Jailing::Event>*, BSTEventSink<Jailing::Event>*>: tells whether two items are the same.
struct BSTEventSinkJailing_EventEqualFunctor {
    bool operator()(const BSTEventSinkJailing_Event* a, const BSTEventSinkJailing_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJailing_EventPtrArray& arArray, BSTEventSinkJailing_Event*& arValue, BSTEventSinkJailing_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkJailing_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Jailing_Event_ArrayEqualFunctor

// @f4 0x140ed2500  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Jailing_Event {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJailing_EventPtrArray& arArray, BSTEventSinkJailing_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJailing_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Jailing_Event

// @f4 0x140ed2560  bscore/bstarrayalg.h:305
namespace ns_IsInArray_JunkItemFound_Event_ArrayEqualFunctor {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<JunkItemFound::Event>*, BSTEventSink<JunkItemFound::Event>*>: tells whether two items are the same.
struct BSTEventSinkJunkItemFound_EventEqualFunctor {
    bool operator()(const BSTEventSinkJunkItemFound_Event* a, const BSTEventSinkJunkItemFound_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkJunkItemFound_EventPtrArray& arArray, BSTEventSinkJunkItemFound_Event*& arValue, BSTEventSinkJunkItemFound_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkJunkItemFound_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_JunkItemFound_Event_ArrayEqualFunctor

// @f4 0x140ed25c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_JunkItemFound_Event {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkJunkItemFound_EventPtrArray& arArray, BSTEventSinkJunkItemFound_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkJunkItemFound_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_JunkItemFound_Event

// @f4 0x140ed2620  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LevelIncrease_Event_ArrayEqualFunctor {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LevelIncrease::Event>*, BSTEventSink<LevelIncrease::Event>*>: tells whether two items are the same.
struct BSTEventSinkLevelIncrease_EventEqualFunctor {
    bool operator()(const BSTEventSinkLevelIncrease_Event* a, const BSTEventSinkLevelIncrease_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLevelIncrease_EventPtrArray& arArray, BSTEventSinkLevelIncrease_Event*& arValue, BSTEventSinkLevelIncrease_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLevelIncrease_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LevelIncrease_Event_ArrayEqualFunctor

// @f4 0x140ed2680  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LevelIncrease_Event {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLevelIncrease_EventPtrArray& arArray, BSTEventSinkLevelIncrease_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLevelIncrease_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LevelIncrease_Event

// @f4 0x140ed26e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocationMarkerArrayUpdate_Event_ArrayEqualFunctor {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTEventSink<LocationMarkerArrayUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocationMarkerArrayUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocationMarkerArrayUpdate_Event* a, const BSTEventSinkLocationMarkerArrayUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray& arArray, BSTEventSinkLocationMarkerArrayUpdate_Event*& arValue, BSTEventSinkLocationMarkerArrayUpdate_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocationMarkerArrayUpdate_Event_ArrayEqualFunctor

// @f4 0x140ed2740  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocationMarkerArrayUpdate_Event {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray& arArray, BSTEventSinkLocationMarkerArrayUpdate_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocationMarkerArrayUpdate_Event

// @f4 0x140ed27a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MineDisarmed_Event_ArrayEqualFunctor {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MineDisarmed::Event>*, BSTEventSink<MineDisarmed::Event>*>: tells whether two items are the same.
struct BSTEventSinkMineDisarmed_EventEqualFunctor {
    bool operator()(const BSTEventSinkMineDisarmed_Event* a, const BSTEventSinkMineDisarmed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMineDisarmed_EventPtrArray& arArray, BSTEventSinkMineDisarmed_Event*& arValue, BSTEventSinkMineDisarmed_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMineDisarmed_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MineDisarmed_Event_ArrayEqualFunctor

// @f4 0x140ed2800  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MineDisarmed_Event {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMineDisarmed_EventPtrArray& arArray, BSTEventSinkMineDisarmed_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMineDisarmed_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MineDisarmed_Event

// @f4 0x140ed2860  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MysteriousStrangerVisits_Event_ArrayEqualFunctor {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTEventSink<MysteriousStrangerVisits::Event>*>: tells whether two items are the same.
struct BSTEventSinkMysteriousStrangerVisits_EventEqualFunctor {
    bool operator()(const BSTEventSinkMysteriousStrangerVisits_Event* a, const BSTEventSinkMysteriousStrangerVisits_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMysteriousStrangerVisits_EventPtrArray& arArray, BSTEventSinkMysteriousStrangerVisits_Event*& arValue, BSTEventSinkMysteriousStrangerVisits_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MysteriousStrangerVisits_Event_ArrayEqualFunctor

// @f4 0x140ed28c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MysteriousStrangerVisits_Event {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMysteriousStrangerVisits_EventPtrArray& arArray, BSTEventSinkMysteriousStrangerVisits_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MysteriousStrangerVisits_Event

// @f4 0x140ed2920  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerActiveEffectChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTEventSink<PlayerActiveEffectChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerActiveEffectChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerActiveEffectChanged_Event* a, const BSTEventSinkPlayerActiveEffectChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerActiveEffectChanged_EventPtrArray& arArray, BSTEventSinkPlayerActiveEffectChanged_Event*& arValue, BSTEventSinkPlayerActiveEffectChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerActiveEffectChanged_Event_ArrayEqualFunctor

// @f4 0x140ed2980  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerActiveEffectChanged_Event {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerActiveEffectChanged_EventPtrArray& arArray, BSTEventSinkPlayerActiveEffectChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerActiveEffectChanged_Event

// @f4 0x140ed29e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerAddicted_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerAddicted::Event>*, BSTEventSink<PlayerAddicted::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerAddicted_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerAddicted_Event* a, const BSTEventSinkPlayerAddicted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerAddicted_EventPtrArray& arArray, BSTEventSinkPlayerAddicted_Event*& arValue, BSTEventSinkPlayerAddicted_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerAddicted_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerAddicted_Event_ArrayEqualFunctor

// @f4 0x140ed2a40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerAddicted_Event {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerAddicted_EventPtrArray& arArray, BSTEventSinkPlayerAddicted_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerAddicted_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerAddicted_Event

// @f4 0x140ed2aa0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerCharacterQuestEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTEventSink<PlayerCharacterQuestEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerCharacterQuestEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerCharacterQuestEvent_Event* a, const BSTEventSinkPlayerCharacterQuestEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray& arArray, BSTEventSinkPlayerCharacterQuestEvent_Event*& arValue, BSTEventSinkPlayerCharacterQuestEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerCharacterQuestEvent_Event_ArrayEqualFunctor
