// Functions of game/ai/Actor_Interaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefObject.h"
#include "shared/Handler.h"
#include "shared/RefCounted.h"
#include "enums/BSContainer.h"

// @f4 0x140e0ea00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_Interaction_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Interaction_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Actor_Interaction_lambda_3917b636_operator_call

// @f4 0x140e0ea50  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Interaction_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140e0f6f0  game/ai/Actor_Interaction.cpp:434
namespace ns_Actor_IsMountable {
extern float fAIHorseSearchDistance_uValue_str;  // maximum mount distance

class TESObjectREFR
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
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabledRefs, bool abIgnoreWorldspace, bool abIgnoreZ) const;
};

class Actor : public TESObjectREFR
{
public:
	virtual bool IsDead(bool abNotEssential) const;  // 600

	bool IsMountable(const Actor* apMount, bool abInstant);
	bool SeatAvailableOnMount(const Actor* apMount) const;

	bool CanBeMounted() const { return ((uiBoolBits >> 1) & 1) != 0; }
	bool IsOnMount() const { return ((uiBoolBits >> 3) & 1) != 0; }
	uint32_t GetSitSleepState() const { return (uiFlags130 >> 14) & 7; }

	uint8_t unk008[0x128];
	uint32_t uiFlags130;   // 130
	uint8_t unk134[0x308];
	uint32_t uiBoolBits;   // 43C
};

// src: PC_PDB_2019 0x140e0f6f0
bool Actor::IsMountable(const Actor* apMount, bool abInstant)
{
	if (apMount && apMount->CanBeMounted() && !apMount->IsDead(false)) {
		const uint32_t uiState = apMount->GetSitSleepState();
		if ((uiState == 0 || uiState == 5 || abInstant) && SeatAvailableOnMount(apMount) && !IsOnMount()) {
			if (!abInstant) {
				const float fMax = fAIHorseSearchDistance_uValue_str;
				if (apMount->GetDistanceSqFromReference(this, false, false, true) > fMax * fMax)
					return false;
			}
			return true;
		}
	}
	return false;
}
}   // namespace ns_Actor_IsMountable

// @f4 0x140e0f7d0  game/ai/Actor_Interaction.cpp:443
namespace ns_Actor_IsDismountable {
// src: PC_PDB_2019 0x140e0f7d0
struct ActorFlags
{
    unsigned : 14;
    unsigned mode : 3;
    unsigned : 15;
};
struct Actor
{
    unsigned char unknown[0x130];
    union { ActorFlags bits; volatile unsigned raw; } flags;
};

bool IsDismountable(Actor* self)
{
    unsigned mode = self->flags.bits.mode;
    bool yes = false;
    if (mode == 0 || mode == 5) yes = true;
    else if ((self->flags.raw & 0x1c000) == 0xc000) yes = true;
    return yes;
}
}   // namespace ns_Actor_IsDismountable

// @f4 0x140e0f8e0  game/ai/Actor_Interaction.cpp:396
namespace ns_Actor_GetControllingActor_Actor_Interaction {
// addr: 0x140e0f8e0
// src: reasoned, PC_PDB_2019 0x140e0f8e0

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct Actor;

struct RefrInteraction
{
    virtual void Destroy(unsigned int flags) throw();
    virtual void QueuedSync() throw();
    virtual void GetTargetActorHandle() throw();
    virtual int GetType() const throw();
    volatile long m_refCount;

};

struct NiPointer
{
    Actor* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw();
    operator Actor*() const throw() { return m_pObject; }
};

struct BSTSmartPointer
{
    RefrInteraction* m_ptr;
    BSTSmartPointer() throw() : m_ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        RefrInteraction* released = m_ptr;
        if (released && _InterlockedDecrement(&released->m_refCount) == 0)
            released->Destroy(1);
    }
    operator bool() const throw() { return m_ptr != 0; }
    RefrInteraction* operator->() const throw() { return m_ptr; }
};

struct Actor
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }

    Actor* Actor_GetControllingActor_Actor_Interaction() throw();
};

bool TESObjectREFR_GetInteraction(const Actor* refr, BSTSmartPointer& interaction) throw();
bool RefrInteraction_GetTargetAsActor(const RefrInteraction* interaction, NiPointer& actor) throw();

inline NiPointer::~NiPointer() throw()
{
    if (m_pObject)
        m_pObject->DecRefCount();
}

Actor* Actor::Actor_GetControllingActor_Actor_Interaction() throw()
{
    NiPointer spmount;
    BSTSmartPointer spinteraction;
    if (TESObjectREFR_GetInteraction(this, spinteraction) && spinteraction && spinteraction->GetType() != 1)
        RefrInteraction_GetTargetAsActor(spinteraction.m_ptr, spmount);
    return spmount ? spmount : this;
}
}   // namespace ns_Actor_GetControllingActor_Actor_Interaction

// @f4 0x140e0f990  game/ai/Actor_Interaction.cpp:409
// src: Bethesda's BSPointerHandle (a 32-bit handle; copying is not trivial, so it is returned through memory)
struct ObjectRefHandle
{
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) { handle = other.handle; return *this; }
    uint32_t handle;
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle

// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class Actor_GetInteractionHandle_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount; // 0x08
    uint32_t      unk0C;
};

// src: Gamebryo NiPointer
template <class T>
struct LocalNiPointer
{
    LocalNiPointer() : object(NULL) {}
    ~LocalNiPointer()
    {
        T* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
    T* object;
};

struct Actor_GetInteractionHandle_Process
{
    ObjectRefHandle AIProcess_GetOccupiedFurniture() throw(); // the handle of the current target
};

class Actor_GetInteractionHandle_Target : public Actor_GetInteractionHandle_RefObject
{
public:
    uint32_t                  unk10;
    ObjectRefHandle handle; // 0x14
};

// Reasoned: the actor's target handle, or the handle held by its fallback object.
struct Actor_GetInteractionHandle_Actor
{
    bool Actor_IsOnMount() throw();
    bool TESObjectREFR_GetInteraction(LocalNiPointer<Actor_GetInteractionHandle_Target>& out) throw();
    ObjectRefHandle Actor_GetInteractionHandle();

    uint8_t                unk000[0x300];
    Actor_GetInteractionHandle_Process* process; // 0x300
};

ObjectRefHandle Actor_GetInteractionHandle_Actor::Actor_GetInteractionHandle()
{
    ObjectRefHandle result(process ? ObjectRefHandle(process->AIProcess_GetOccupiedFurniture()) : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));
    if (!result.handle && Actor_IsOnMount())
    {
        LocalNiPointer<Actor_GetInteractionHandle_Target> target;
        if (TESObjectREFR_GetInteraction(target))
            result = target.object->handle;
    }
    return result;
}

// @f4 0x140e0fa30  game/ai/Actor_Interaction.cpp:505
namespace ns_Actor_SeatAvailableOnMount {
struct TESObjectREFR {
    virtual void Vfunc0();
    virtual bool Evaluate(void* subject, void* extra);
};

struct Actor {
    char pad[0x50];
    TESObjectREFR condition;
};


bool Actor_IsBeingRidden(Actor* ref);
void* InteractionUtils_GetPassengerMountKeyword();
bool PassengerInteraction_SeatIsAvailable(Handler* handler, Actor* ref, int flags);

bool Actor_SeatAvailableOnMount(Handler* handler, Actor* apMount)
{
    if (Actor_IsBeingRidden(apMount)) {
        void* subject = InteractionUtils_GetPassengerMountKeyword();
        if (!apMount->condition.Evaluate(subject, 0) || !PassengerInteraction_SeatIsAvailable(handler, apMount, 0))
            return false;
    }
    return true;
}
}   // namespace ns_Actor_SeatAvailableOnMount

// @f4 0x140e0fd50  game/ai/Actor_Interaction.cpp:515
namespace ns_Actor_IsSeatOccupied {
class BGSKeyword;
extern BSSpinLock ExtraInteraction_Lock;

struct TESObjectREFR {
    virtual void Dummy0();
    virtual bool Query(void* key, uint32_t flags);      // slot 1
};

struct Node {
    char pad00[0x18];
    char list[8];               // 0x18
};

struct Capture {
    void** argp;
    bool* resultp;
};

struct Actor {
    char pad00[0x50];
    TESObjectREFR provider;    // 0x50

    bool Actor_IsSeatOccupied(void* arg);
};

void* InteractionUtils_GetPassengerMountKeyword(Actor* self);
Node* PassengerInteraction_GetInteractionExtra(Actor* self);
void BSTArray_ForEach_lambda_7d285814(void* list, Capture** fn);

bool Actor::Actor_IsSeatOccupied(void* apSeatKeyword) {
    bool boccupied = false;
    if (apSeatKeyword) {
        void* key = InteractionUtils_GetPassengerMountKeyword(this);
        if (provider.Query(key, 0)) {
            Capture capture = { &apSeatKeyword, &boccupied };
            Node* node = PassengerInteraction_GetInteractionExtra(this);
            if (node) {
                Capture* fn = &capture;
                ExtraInteraction_Lock.Lock();
                BSTArray_ForEach_lambda_7d285814(node->list, &fn);
                ExtraInteraction_Lock.Unlock();
            }
        }
    }
    return boccupied;
}
}   // namespace ns_Actor_IsSeatOccupied

// @f4 0x140e0fef0  game/ai/AIProcess.h:1380
namespace ns_Actor_Interaction_lambda_734ed0b0_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Interaction_lambda_734ed0b0_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Interaction_lambda_734ed0b0_operator_call

// @f4 0x140e0ff20  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Interaction_lambda_349d272e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140e0ff60  game/ai/Actor_Interaction.cpp:521
namespace ns_Actor_Interaction_lambda_1947092a_operator_call {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refObj;
    uint8_t pad30[0x104];
    uint32_t flags134;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

class RefrInteraction {
public:
    uint8_t pad00[0x20];
    void* target20;
    bool GetActor(NiPointer<Actor>& out) const;
};

struct Functor {
    void** targetPtr;
    bool* found;
};

extern "C" uint32_t Actor_Interaction_lambda_1947092a_operator_call(Functor* fn, const RefrInteraction* arInteraction) {
    NiPointer<Actor> actor;
    if (arInteraction->target20 == *fn->targetPtr) {
        if (arInteraction->GetActor(actor) && actor.ptr) {
            if ((actor.ptr->flags134 & 0xC0000) == 0x80000) {
                *fn->found = true;
            }
        }
    }
    return (*fn->found == false) ? 1 : 0;
}
}   // namespace ns_Actor_Interaction_lambda_1947092a_operator_call

// @f4 0x140e10010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Actor_Interaction_lambda_48d4baaa_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_Interaction_lambda_48d4baaa_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_Interaction_lambda_48d4baaa_operator_call

// @f4 0x140e10090  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Interaction_lambda_fba2d57f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140e10120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Interaction_lambda_4e7817fc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_Interaction_lambda_4e7817fc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Actor_Interaction_lambda_4e7817fc_operator_call

// @f4 0x140e10140  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_Interaction_lambda_4e7817fc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e10190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Interaction_lambda_849df976_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Actor_Interaction_lambda_849df976_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Actor_Interaction_lambda_849df976_operator_call

// @f4 0x140e101e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Actor_Interaction_lambda_849df976_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Interaction_lambda_849df976_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Actor_Interaction_lambda_849df976_helper_func_cdecl

// @f4 0x140e102c0  game/ai/AIProcess.h:1441
namespace ns_Actor_Interaction_lambda_0be0a69a_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Actor_Interaction_lambda_0be0a69a_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Actor_Interaction_lambda_0be0a69a_operator_call

// @f4 0x140e10300  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_Interaction_lambda_b5edd4a0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140e10330  game/ai/PassengerInteraction.h:53
namespace ns_Actor_Interaction_lambda_7d285814_operator_call {
extern "C" int Actor_Interaction_lambda_1947092a_operator_call(void* self, void* other);

struct Cls {
    void* unk00;
};


extern "C" int Actor_Interaction_lambda_7d285814_operator_call(Cls* self, void** aspInteraction)
{
    void* rcx = *aspInteraction;
    int result = 1;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[3])(rcx);
        if (r == result) {
            void* rdx = *aspInteraction;
            if (rdx != nullptr) {
                result = Actor_Interaction_lambda_1947092a_operator_call(self->unk00, rdx);
            }
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(*aspInteraction);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_Actor_Interaction_lambda_7d285814_operator_call

// @f4 0x140e103c0  game/ai/AIProcess.h:1441
namespace ns_Actor_Interaction_lambda_dfaec0af_operator_call {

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

uint32_t Actor_Interaction_lambda_dfaec0af_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Actor_Interaction_lambda_dfaec0af_operator_call

// @f4 0x140e104c0  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_7d285814 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_7d285814(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_7d285814(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_7d285814

// @f4 0x140e10530  game/ai/PassengerInteraction.h:46
extern "C" {
extern BSSpinLock ExtraInteraction_Lock;
void* __fastcall PassengerInteraction_GetInteractionExtra(const void* mount);
void __fastcall BSTArray_ForEach_lambda_7d285814(void* list, const void** fn);
}

// src: PC_PDB_2019 0x140e10530
void __fastcall ForEachPassengerInteraction(const void* arMount, const void* arFunctor) {
    void* mgr = PassengerInteraction_GetInteractionExtra(arMount);
    if (mgr) {
        const void* fn = arFunctor;
        BSAutoLock<BSSpinLock> guard(ExtraInteraction_Lock);
        BSTArray_ForEach_lambda_7d285814((char*)mgr + 0x18, &fn);
    }
}

// @f4 0x140e105b0  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_Actor_Interaction(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_Actor_Interaction(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140e105f0  game/ai/camera/PlayerCamera.h:105
extern "C" void* PlayerCamera_PopState(void* param);
extern "C" void TESCamera_SetState(void* param, void* param2);

void PlayerCamera_ReturnToLastTempState(void* param)
{
    void* result = PlayerCamera_PopState(param);
    TESCamera_SetState(param, result);
}

// @f4 0x142aa6f90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction

// @f4 0x142aa6fc0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Interaction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa6fd0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa7020  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction);
}

// @f4 0x142aa7030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction

// @f4 0x142aa7040  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction);
}

// @f4 0x142aa7050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction

// @f4 0x142aa7060  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction);
}

// @f4 0x142aa7070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction

// @f4 0x142aa7080  bscore/bscoremath.h:47
extern float DEG_1_Actor_Interaction;
extern float real_41700000;
extern float DEG_15_Actor_Interaction;

void init_DEG_15_Actor_Interaction()
{
	DEG_15_Actor_Interaction = real_41700000 * DEG_1_Actor_Interaction;
}

// @f4 0x142aa70a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Actor_Interaction {
extern float DEG_TO_RAD_Actor_Interaction;
extern float DEG_1_Actor_Interaction;

void init_DEG_1_Actor_Interaction()
{
    DEG_1_Actor_Interaction = DEG_TO_RAD_Actor_Interaction;
}
}   // namespace ns_init_DEG_1_Actor_Interaction

// @f4 0x142aa70c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Actor_Interaction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Interaction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_Interaction, 0);
}

// @f4 0x142aa70d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Interaction {
extern float fHk2BSScaleSC_Actor_Interaction;
extern float fBS2HkScaleSC_Actor_Interaction;

float init_bhkConvert_fBS2HkScaleSC_Actor_Interaction()
{
    fBS2HkScaleSC_Actor_Interaction = 1.0f / fHk2BSScaleSC_Actor_Interaction;
    return 1.0f / fHk2BSScaleSC_Actor_Interaction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Interaction

// @f4 0x142aa70f0  bspathfinding/MovementDefines.h:247
extern float DEG_15_Actor_Interaction;
extern float fMaxAngleToConsiderForwardC_Actor_Interaction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Interaction()
{
    fMaxAngleToConsiderForwardC_Actor_Interaction = DEG_15_Actor_Interaction;
}

// @f4 0x142aa7110  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction {
extern float DEG_15_Actor_Interaction;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction = DEG_15_Actor_Interaction;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction

// @f4 0x142aa7130  bspathfinding/MovementDefines.h:205
extern float DEG_1_Actor_Interaction;
extern float fSmallAngleS_Actor_Interaction;

void init_Movement_Constants_fSmallAngleS_Actor_Interaction()
{
    fSmallAngleS_Actor_Interaction = DEG_1_Actor_Interaction;
}

// @f4 0x142aa7150  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction {
extern float DEG_1_Actor_Interaction;
extern float fSmallAngleSpeedS_Actor_Interaction;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction()
{
    fSmallAngleSpeedS_Actor_Interaction = DEG_1_Actor_Interaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction

// @f4 0x142aa7170  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_Actor_Interaction;
extern float vBS2HkScaleSC_Actor_Interaction;
extern float vBS2HkScaleSC_m128_f32_1_Actor_Interaction;
extern float vBS2HkScaleSC_m128_f32_2_Actor_Interaction;

void init_bhkConvert_vBS2HkScaleSC_Actor_Interaction()
{
	vBS2HkScaleSC_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
	vBS2HkScaleSC_m128_f32_1_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
	vBS2HkScaleSC_m128_f32_2_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
}

// @f4 0x142aa71a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Interaction {
extern float fHk2BSScaleSC_Actor_Interaction;
extern float vHk2BSScaleSC_Actor_Interaction;
extern float vHk2BSScaleSC_m128_f32_1_Actor_Interaction;
extern float vHk2BSScaleSC_m128_f32_2_Actor_Interaction;

void init_bhkConvert_vHk2BSScaleSC_Actor_Interaction()
{
	vHk2BSScaleSC_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
	vHk2BSScaleSC_m128_f32_1_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
	vHk2BSScaleSC_m128_f32_2_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Interaction

// @f4 0x142bdecc0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bded20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction

// @f4 0x142bded30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction()
{
}

// @f4 0x142bded40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction

// @f4 0x142bded50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction()
{
}

// @f4 0x142bded60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction

// @f4 0x142bded70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction()
{
}
