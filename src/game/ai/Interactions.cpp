// Functions of game/ai/Interactions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PointerEntry.h"
#include "shared/PoolState.h"
#include "shared/RefCounted.h"
#include "shared/HandleManager.h"
#include "shared/BSTDerivedCreator.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/SyncQueueObj.h"
#include "enums/BSContainer.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x140e93870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Interactions_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_3917b636_operator_call

// @f4 0x140e938c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Interactions_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Interactions_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Interactions_lambda_4b841932_operator_call

// @f4 0x140e93910  game/ai/Interactions.cpp:42
namespace ns_MountInteraction_ctor_Interactions {
struct MountInteraction;
struct Object2;

struct MountInteraction
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char MountInteraction_vftable[];
void RefrInteraction_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);

void* MountInteraction_ctor_Interactions(MountInteraction* apArg1)
{
    StackObj20 tmp;
    RefrInteraction_ctor(apArg1);
    apArg1->m0 = MountInteraction_vftable;
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object2* sub = (Object2*)&apArg1->m20;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 8 - 6, 8);
    return apArg1;
}
}   // namespace ns_MountInteraction_ctor_Interactions

// @f4 0x140e93990  game/ai/Interactions.cpp:47
namespace ns_MountInteraction_ctor_Actor {
// The vtable of MountInteraction.  src: symbol map
extern "C" char MountInteraction_vftable[];

// Constructs the base interaction from its two handles.  src: reasoned name
extern "C" void RefrInteraction_ctor_Actor(void* aSelf, void* aHandle, void* aOther);

// Constructs the array's allocator.  src: reasoned name
extern "C" void* BSTArrayHeapAllocator_ctor(void* aAllocator);

// Constructs the array's base.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aBase);

// Allocates the array's initial capacity.  src: reasoned name
extern "C" bool BSTArrayBase_InitialReserve(void* aBase, void* aFunctor, unsigned int aCount, unsigned int aItemSize);

// The interaction's element array.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The interaction object.  src: reasoned name
struct MountInteraction
{
    void* m_pVtable;         // 0x00
    char pad008[0x18];
    ElementArray m_array;    // 0x20
};

// Constructs a mount interaction.
// src: reasoned name
void* MountInteraction_ctor_Actor(MountInteraction* self, void* arRider, void* arTargetMount)
{
    RefrInteraction_ctor_Actor(self, arRider, arTargetMount);
    self->m_pVtable = MountInteraction_vftable;

    ElementArray* array = &self->m_array;
    BSTArrayHeapAllocator_ctor(&array->alloc);
    BSTArrayBase_ctor(&array->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->alloc);
    BSTArrayBase_InitialReserve(&array->base, &functor, 2, 8);

    return self;
}
}   // namespace ns_MountInteraction_ctor_Actor

// @f4 0x140e93a10  game/ai/Interactions.cpp:62
namespace ns_MountInteraction_QInteractMethod {
class MountInteraction;

int MountInteraction_QInteractMethod(const MountInteraction*)
{
    return 0;
}
}   // namespace ns_MountInteraction_QInteractMethod

// @f4 0x140e93a20  game/ai/Interactions.cpp:423
class MountInteraction;

// src: RTTI (slot 4 of MountInteraction's vtable); the function's name is not known. It returns true.
bool MountInteraction_CanInteractionTeleport(MountInteraction* object)
{
    return true;
}

// @f4 0x140e93a30  game/ai/Interactions.cpp:66
namespace ns_MountInteraction_QExpectedSitSleepState {
class MountInteraction;

unsigned int MountInteraction_QExpectedSitSleepState(const MountInteraction*)
{
    return SIT_SLEEP_WAITING_FOR_SIT_ANIM;
}
}   // namespace ns_MountInteraction_QExpectedSitSleepState

// @f4 0x140e93a40  game/ai/Interactions.cpp:71
struct Self {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned — copies the field at 0x14 through an out pointer
int* MountInteraction_GetTargetActorHandle(Self* self, int* out)
{
    *out = self->value;
    return out;
}

// @f4 0x140e93a50  game/ai/Interactions.cpp:55
namespace ns_MountInteraction_CanBeginInteractionImpl {
class Actor;
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class Actor {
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
    virtual void Slot161();
    virtual void Slot162();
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
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(int unk);  // slot 192

    uint8_t unk008[0x18];
    NiRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t uiFlags;               // 43C

    bool IsFlag2() const
    {
        return ((uiFlags >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    Actor* object;

    void Release()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool RefrInteraction_GetTargetAsActor(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool MountInteraction_CanBeginInteractionImpl(MountInteraction* interaction, Actor* unused)
{
    MountActorPointer sptarget;
    sptarget.object = 0;
    bool result = RefrInteraction_GetTargetAsActor(interaction, sptarget) && sptarget.object->IsFlag2() && !sptarget.object->IsDead(0);
    sptarget.Release();
    return result;
}
}   // namespace ns_MountInteraction_CanBeginInteractionImpl

// @f4 0x140e93e90  game/ai/Interactions.cpp:158
void MountInteraction_EndMountState();

void MountInteraction_EndInteractionFinalizeImpl(void)
{
    MountInteraction_EndMountState();
    return;
}

// @f4 0x140e93ea0  game/ai/Interactions.cpp:165
namespace ns_MountInteraction_SyncImpl {
struct NiRefObject
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESFileArray;
struct Actor
{
    void* vtable;
    TESFileArray* SourceFiles;
    void* baseObject;
    void* state;
    NiRefObject reference;
};

struct ScenePointer
{
    Actor* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct MountInteraction;
struct RequestPointer
{
    MountInteraction* request;
    explicit RequestPointer(MountInteraction* value);
    void Release(unsigned flags);
};

struct MountInteraction
{
    virtual void Destroy(unsigned flags);
    long uiRefCount;
    uint32_t state;
    void* subject;

    unsigned MountInteraction_SyncImpl();
};

RequestPointer::RequestPointer(MountInteraction* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->uiRefCount);
}

void RequestPointer::Release(unsigned flags)
{
    MountInteraction* value = request;
    if (value && _InterlockedDecrement(&value->uiRefCount) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void** subject, ScenePointer* output);
bool RefrInteraction_GetTargetAsActor(MountInteraction* request, ScenePointer* output);
bool RefrInteraction_GetTargetHas3D(MountInteraction* request);
void ProcessLists_AddToSyncQueue(RequestQueue* queue, RequestPointer* request);
unsigned MountInteraction_SyncWithMount(MountInteraction* request, const ScenePointer* subject, const ScenePointer* target);

// src: PC_PDB_2019 0x140e93ea0
unsigned MountInteraction::MountInteraction_SyncImpl()
{
    unsigned result = 2;
    ScenePointer spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&subject, &spactor);
    ScenePointer spmount;
    if (spactor.IsPresent())
    {
        if (RefrInteraction_GetTargetAsActor(this, &spmount))
        {
            if (!RefrInteraction_GetTargetHas3D(this))
            {
                RequestPointer queued(this);
                ProcessLists_AddToSyncQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = MountInteraction_SyncWithMount(this, &spactor, &spmount);
            }
        }
        spmount.Release();
        spactor.object->reference.Release();
    }
    return result;
}
}   // namespace ns_MountInteraction_SyncImpl

// @f4 0x140e94150  game/ai/Interactions.cpp:222
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);
extern "C" void ExtraDataList_SetInteraction(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x14];
    uint8_t unk14[0xec];
    void* unk100;
};

extern "C" void MountInteraction_AssignInteractionImpl(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk14, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        ExtraDataList_SetInteraction(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100), arg);
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x68 / 8])(ptr, 0x80000000U);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}

// @f4 0x140e946d0  game/ai/Interactions.cpp:301
namespace ns_MountInteraction_BeginMountState {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData[0x18];
  ExtraDataList *spExtraList;
  bool IsAnOwner(const Actor *, bool, bool) const throw();
  TESForm *GetOwner() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList {
public:
  bool GetOwnedNoCrime() const throw();
  TBO_InstanceData *GetInstanceData() const throw();
};
class IMovementSetPlayerControls {
public:
  virtual ~IMovementSetPlayerControls();
  virtual void SetSpeed(float) throw();
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Shutdown();
  virtual IMovementSetPlayerControls *GetInterface(const void *);
  void SetControlsDriven() throw();
  void SetAIDriven() throw();
};
class Actor : public TESObjectREFR {
public:
  float GetLooking() const throw();
  void SetLooking(float) throw();
  void StealAlarm(TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *,
                  bool) throw();
  ActorHandle GetActorHandle() throw();
  bool QSupportsMountDirectControl() const throw();
};
extern MovementControllerNPC *const &Actor_QMovementControllerNPC(const Actor *) throw();
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[284];
    void (PlayerCharacter::*SetLastRiddenMount)(ActorHandle) throw();
    ActorHandle (PlayerCharacter::*QLastRiddenMount)() const throw();
  } *methods;
  ActorHandle Actor_GetActorHandle() throw();
};
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float fHorseControlsDampenTimeMultiplierS_uValue_str;
extern const char IMovementSetPlayerControls_TypeString;
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern bool BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *, bool) throw();
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *) throw();
class PlayerCamera {
public:
  char cameraState[0x64];
  ActorHandle hCameraTarget;
  void StartMountMode(const NiPointer<Actor> &) throw();
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
class RefrInteraction {
public:
  char syncState[0x10];
  ActorHandle hActor;
  bool GetTargetAsActor(NiPointer<Actor> &) const throw();
};
class MountInteraction : public RefrInteraction {
  void BeginMountState() throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
// src: PC_PDB_2019 0x140e946d0
void MountInteraction::BeginMountState() throw() {
  NiPointer<Actor> spactor;
  ActorHandles::GetSmartPointer(hActor, spactor);
  NiPointer<Actor> spmount;
  if (!spactor.ptr || !GetTargetAsActor(spmount))
    return;
  ExtraDataList *extra = spmount.ptr->spExtraList;
  TESForm *base = spmount.ptr->pObjectReference;
  BGSObjectInstance objInstance(base, extra->GetInstanceData());
  bool owned = spmount.ptr->IsAnOwner(spactor.ptr, true, false);
  if (!owned && !spmount.ptr->spExtraList->GetOwnedNoCrime()) {
    Actor *mount = spmount.ptr;
    spactor.ptr->StealAlarm(mount, &objInstance, 1, 0, mount->GetOwner(),
                            false);
  }
  if (spactor.ptr == TESObjectREFR_pPlayerRefr) {
    if (owned) {
      NiPointer<Actor> pprev(
          (pPlayer_2->*pPlayer_2->methods->QLastRiddenMount)());
      if (pprev.ptr != spmount.ptr) {
        if (pprev.ptr)
          BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, pprev.ptr, pPlayer_2, false);
        BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, spmount.ptr, pPlayer_2);
      }
      PlayerCharacter *player = pPlayer_2;
      (player->*player->methods->SetLastRiddenMount)(
          spmount.ptr->GetActorHandle());
    }
    PlayerCamera *camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    if (pPlayer_2->Actor_GetActorHandle().value == camera->hCameraTarget.value)
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->StartMountMode(spmount);
    if (Actor_QMovementControllerNPC(spmount.ptr) &&
        spmount.ptr->QSupportsMountDirectControl()) {
      Actor_QMovementControllerNPC(spmount.ptr)->SetControlsDriven();
      IMovementSetPlayerControls *control =
          Actor_QMovementControllerNPC(spmount.ptr)->GetInterface(&IMovementSetPlayerControls_TypeString);
      if (control)
        control->SetSpeed(fHorseControlsDampenTimeMultiplierS_uValue_str);
    }
  } else
    Actor_QMovementControllerNPC(spactor.ptr)->SetAIDriven();
  Actor *mount = spmount.ptr;
  mount->SetLooking(spactor.ptr->GetLooking());
}
}   // namespace ns_MountInteraction_BeginMountState

// @f4 0x140e94b40  game/ai/AIProcess.h:1380
namespace ns_Interactions_lambda_378f78f5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Interactions_lambda_378f78f5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Interactions_lambda_378f78f5_operator_call

// @f4 0x140e94b70  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Interactions_lambda_087166ea_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140e94ba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Interactions_lambda_2b82992e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_2b82992e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_2b82992e_operator_call

// @f4 0x140e94c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Interactions_lambda_1e21093c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Interactions_lambda_1e21093c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Interactions_lambda_1e21093c_operator_call

// @f4 0x140e94cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Interactions_lambda_687f6c1d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Interactions_lambda_687f6c1d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Interactions_lambda_687f6c1d_operator_call

// @f4 0x140e94cd0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Interactions_lambda_687f6c1d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e94d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Interactions_lambda_01417fc1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Interactions_lambda_01417fc1_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Interactions_lambda_01417fc1_operator_call

// @f4 0x140e94d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Interactions_lambda_01417fc1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Interactions_lambda_01417fc1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Interactions_lambda_01417fc1_helper_func_cdecl

// @f4 0x140e94e10  game/ai/AIProcess.h:1441
namespace ns_Interactions_lambda_fda10884_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Interactions_lambda_fda10884_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Interactions_lambda_fda10884_operator_call

// @f4 0x140e94e50  game/ai/AIProcess.h:1453
namespace ns_Interactions_lambda_aa9c08e9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Interactions_lambda_aa9c08e9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Interactions_lambda_aa9c08e9_operator_call

// @f4 0x140e94e90  game/ai/AIProcess.h:1441
namespace ns_Interactions_lambda_6a542c0e_operator_call {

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

uint32_t Interactions_lambda_6a542c0e_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Interactions_lambda_6a542c0e_operator_call

// @f4 0x140e94f40  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_int_ActorCopyGraphVariableChannel {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_int_ActorCopyGraphVariableChannel(RefArray* array, RefCounted* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_int_ActorCopyGraphVariableChannel

// @f4 0x140e94fb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel(RefArray* array, RefCounted* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_ActorCopyGraphVariableChannel

// @f4 0x140e950a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MountInteraction {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MountInteraction[];
extern const void* const AutoRegisterCreator_vftable_MountInteraction[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_RefrInteraction();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MountInteraction(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MountInteraction(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MountInteraction;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(BSTSingletonImplicit_QInstance_RefrInteraction()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MountInteraction;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MountInteraction

// @f4 0x140e950f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MountInteraction {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_MountInteraction;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_RefrInteraction();
void BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_MountInteraction(RegisterObject *self, void *aIdentifier)
{
    self->vtable = &AutoRegisterFactory_vftable_MountInteraction;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_PassengerInteraction_2(&BSTSingletonImplicit_QInstance_RefrInteraction()->unk008, aIdentifier, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_MountInteraction

// @f4 0x140e95140  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_int {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_int

// @f4 0x140e951a0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_float_ActorCopyGraphVariableChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_float_ActorCopyGraphVariableChannel

// @f4 0x140e95200  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140e952d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_Interactions {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct BSAnimationGraphChannel {
    virtual ~BSAnimationGraphChannel();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_Interactions(RefCountedItemArray* array)
{
    BSAnimationGraphChannel** items = static_cast<BSAnimationGraphChannel**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                BSAnimationGraphChannel* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_Interactions

// @f4 0x140e95360
namespace ns_MountInteraction_dtor {
// MountInteraction_dtor: runs BSTArray_dtor_Interactions on its part at +0x20, then RefrInteraction_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_Interactions();
};

struct MountInteraction {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void RefrInteraction_dtor();
    void MountInteraction_dtor();
};

void MountInteraction::MountInteraction_dtor()
{
    part.BSTArray_dtor_Interactions();
    RefrInteraction_dtor();
}
}   // namespace ns_MountInteraction_dtor

// @f4 0x140e95380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MountInteraction {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MountInteraction(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterCreator_scalar_deleting_dtor_MountInteraction(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MountInteraction

// @f4 0x140e953d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MountInteraction {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MountInteraction(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterFactory_scalar_deleting_dtor_MountInteraction(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MountInteraction

// @f4 0x140e95420
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_int_ActorCopyGraphVariableChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_int(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_int_ActorCopyGraphVariableChannel

// @f4 0x140e95490
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_float_ActorCopyGraphVariableChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140e95500
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MountInteraction;

class RefrInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VRefrInteraction@@@@)
template <>
struct IBSTCreator<RefrInteraction> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMountInteraction@@VRefrInteraction@@@@)
template <>
struct BSTDerivedCreator<MountInteraction, RefrInteraction> : public IBSTCreator<RefrInteraction> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MountInteraction, RefrInteraction>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_scalar_deleting_dtor

// @f4 0x140e95550
namespace ns_MountInteraction_scalar_deleting_dtor {
// MountInteraction_scalar_deleting_dtor: MountInteraction, virtual function slot 0 (deleting destructor): tears down
// the member at +0x20 and the base interaction, then returns the object to the small-block
// pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MountInteractionData
{
    void BSTArray_dtor_Interactions();
};

struct MountInteraction
{
    MountInteraction* MountInteraction_scalar_deleting_dtor(unsigned int a_flags);
    void RefrInteraction_dtor();

    unsigned char pad00[0x20];
    MountInteractionData data;
};

MountInteraction* MountInteraction::MountInteraction_scalar_deleting_dtor(unsigned int a_flags)
{
    data.BSTArray_dtor_Interactions();
    RefrInteraction_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_MountInteraction_scalar_deleting_dtor

// @f4 0x140e955f0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSAnimationGraphChannel(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140e95630  bscore/BSTArray.inl:1188
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_Interactions(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140e956b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Create {
class MemoryManager;
class MountInteraction;
class RefrInteraction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MountInteraction* MountInteraction_ctor_Interactions(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MountInteraction, RefrInteraction> {
public:
    virtual ~BSTDerivedCreator();
    virtual MountInteraction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MountInteraction* BSTDerivedCreator<MountInteraction, RefrInteraction>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MountInteraction_ctor_Interactions(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Create

// @f4 0x140e95700  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MountInteraction;




// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountInteraction, RefrInteraction>* creator, RefrInteraction* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MountInteraction_RefrInteraction_Destroy

// @f4 0x140e95720  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Interactions {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_Interactions(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_Interactions

// @f4 0x140e95770  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_Interactions {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_Interactions(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_Interactions(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_Interactions

// @f4 0x140e957b0  bsanimation/BSAnimationGraphChannel.h:119
uint64_t ActorCopyGraphVariableChannel_Actor_int_operator_call(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint32_t BSTAnimationGraphDataChannel_PollChannelUpdateImpl_int_ActorCopyGraphVariableChannel(uint64_t self, uint64_t abAllowEventQueuesC)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    ActorCopyGraphVariableChannel_Actor_int_operator_call((self + 0x20), self + 0x10, static_cast<uint32_t>(static_cast<uint8_t>(abAllowEventQueuesC)), value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(self + 0x18) = value3;
    return value3;
}

// @f4 0x140e957f0  bsanimation/BSAnimationGraphChannel.h:119
extern "C" void ActorCopyGraphVariableChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_float_ActorCopyGraphVariableChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCopyGraphVariableChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}

// @f4 0x140e95880  bsanimation/BSAnimationGraphChannel.h:126
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_int(BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>* object)
{
}

// @f4 0x140e95890  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel(BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_float_ActorCopyGraphVariableChannel

// @f4 0x142aa9840  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions

// @f4 0x142aa9870  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Interactions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa9880  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions);
}

// @f4 0x142aa9890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions

// @f4 0x142aa98a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions

// @f4 0x142aa98b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions

// @f4 0x142aa98c0  bscore/bscoremath.h:47
extern float DEG_1_Interactions;
extern float real_41700000;
extern float DEG_15_Interactions;

void init_DEG_15_Interactions()
{
	DEG_15_Interactions = real_41700000 * DEG_1_Interactions;
}

// @f4 0x142aa98e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Interactions {
extern float DEG_TO_RAD_Interactions;
extern float DEG_1_Interactions;

void init_DEG_1_Interactions()
{
    DEG_1_Interactions = DEG_TO_RAD_Interactions;
}
}   // namespace ns_init_DEG_1_Interactions

// @f4 0x142aa9900  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Interactions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Interactions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Interactions, 0);
}

// @f4 0x142aa9910  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Interactions {
extern float fHk2BSScaleSC_Interactions;
extern float fBS2HkScaleSC_Interactions;

float init_bhkConvert_fBS2HkScaleSC_Interactions()
{
    fBS2HkScaleSC_Interactions = 1.0f / fHk2BSScaleSC_Interactions;
    return 1.0f / fHk2BSScaleSC_Interactions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Interactions

// @f4 0x142aa99a0  bspathfinding/MovementDefines.h:247
extern float DEG_15_Interactions;
extern float fMaxAngleToConsiderForwardC_Interactions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Interactions()
{
    fMaxAngleToConsiderForwardC_Interactions = DEG_15_Interactions;
}

// @f4 0x142aa99c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions {
extern float DEG_15_Interactions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions = DEG_15_Interactions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Interactions

// @f4 0x142aa99e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Interactions {
extern float DEG_1_Interactions;
extern float fSmallAngleS_Interactions;

void init_Movement_Constants_fSmallAngleS_Interactions()
{
    fSmallAngleS_Interactions = DEG_1_Interactions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Interactions

// @f4 0x142aa9a00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Interactions {
extern float DEG_1_Interactions;
extern float fSmallAngleSpeedS_Interactions;

void init_Movement_Constants_fSmallAngleSpeedS_Interactions()
{
    fSmallAngleSpeedS_Interactions = DEG_1_Interactions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Interactions

// @f4 0x142aa9a20  game/ai/Interactions.cpp:39
struct BSTScatterTable {
    uint8_t pad[0xd8];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* registerMountInteraction;

    extern const void* AutoRegisterCreator_vftable_MountInteraction[];
    void atexit_registerMountInteraction();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_RefrInteraction();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_PassengerInteraction(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_RefrInteraction(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_RefrInteraction(table);
        } while (!BSTScatterTableKernel_SetAt_PassengerInteraction(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142aa9a20
int InitCreator() {
    {
        uint32_t key = 0;
        void* creator = &registerMountInteraction;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_RefrInteraction();
        InsertEntry(&mgr.table, key, creator);
        registerMountInteraction = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_MountInteraction));
    }
    return atexit(atexit_registerMountInteraction);
}

// @f4 0x142aa9ae0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_Interactions;
extern float vBS2HkScaleSC_Interactions;
extern float vBS2HkScaleSC_m128_f32_1_Interactions;
extern float vBS2HkScaleSC_m128_f32_2_Interactions;

void init_bhkConvert_vBS2HkScaleSC_Interactions()
{
	vBS2HkScaleSC_Interactions = fBS2HkScaleSC_Interactions;
	vBS2HkScaleSC_m128_f32_1_Interactions = fBS2HkScaleSC_Interactions;
	vBS2HkScaleSC_m128_f32_2_Interactions = fBS2HkScaleSC_Interactions;
}

// @f4 0x142aa9b10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Interactions {
extern float fHk2BSScaleSC_Interactions;
extern float vHk2BSScaleSC_Interactions;
extern float vHk2BSScaleSC_m128_f32_1_Interactions;
extern float vHk2BSScaleSC_m128_f32_2_Interactions;

void init_bhkConvert_vHk2BSScaleSC_Interactions()
{
	vHk2BSScaleSC_Interactions = fHk2BSScaleSC_Interactions;
	vHk2BSScaleSC_m128_f32_1_Interactions = fHk2BSScaleSC_Interactions;
	vHk2BSScaleSC_m128_f32_2_Interactions = fHk2BSScaleSC_Interactions;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Interactions

// @f4 0x142be0120
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions {
// An object held by the handle table: the reference count sits just past its vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the object pointer and the handle value.
struct HandleTableEntry
{
    BSHandleRefObject* object;  // 0x00
    uint64_t handleData;        // 0x08
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Drops the table's reference to every object, last slot first, deleting those that reach zero.
// src: reasoned name (exit-time release of every reference held by the handle table)
void ReleaseHandleTableObjects()
{
    int slot = 0x1fffff;
    HandleTableEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; slot >= 0; --slot)
    {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object)
        {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Interactions

// @f4 0x142be0180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Interactions

// @f4 0x142be0190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Interactions

// @f4 0x142be01a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Interactions()
{
}

// @f4 0x142be01b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Interactions

// @f4 0x142be0200
namespace ns_atexit_registerMountInteraction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_RefrInteraction_vftable;
extern void* registerMountInteraction;

void atexit_registerMountInteraction()
{
    registerMountInteraction = &IBSTCreator_RefrInteraction_vftable;
}
}   // namespace ns_atexit_registerMountInteraction
