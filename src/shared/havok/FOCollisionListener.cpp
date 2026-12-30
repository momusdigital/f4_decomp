// Functions of shared/havok/FOCollisionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/OwnerStandIn.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/HandleEntry.h"
#include "types/ActorCause.h"
#include "types/bhkNPCollisionObject.h"
#include "TESObjectREFR.h"

// @f4 0x140630aa0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FOCollisionListener_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140630ac0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FOCollisionListener_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::FOCollisionListener_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140630b00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_FOCollisionListener(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x140630b20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FOCollisionListener_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140630b30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOCollisionListener_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FOCollisionListener_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_FOCollisionListener_lambda_3917b636_operator_call

// @f4 0x140630b80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOCollisionListener_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool FOCollisionListener_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOCollisionListener_lambda_4b841932_operator_call

// @f4 0x140630bd0  shared/havok/FOCollisionListener.cpp:57
namespace ns_FOCollisionListener_ctor {
// src: PC_PDB_2019 0x140630bd0

class FOCollisionListener;

extern "C" FOCollisionListener* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* p);

struct SingletonStandIn {
    char pad[8];

    SingletonStandIn(FOCollisionListener* self);
};

struct DamageStandIn {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    DamageStandIn() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class FOCollisionListener : public SingletonStandIn {
public:
    FOCollisionListener();

    virtual void update() {}

    DamageStandIn damage;
};

FOCollisionListener::FOCollisionListener() : SingletonStandIn(this) {}

inline SingletonStandIn::SingletonStandIn(FOCollisionListener* self) {
    SingletonStandIn* base = reinterpret_cast<SingletonStandIn*>(reinterpret_cast<char*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_FOCollisionListener = static_cast<FOCollisionListener*>(base);
}
}   // namespace ns_FOCollisionListener_ctor

// @f4 0x140630c30  shared/havok/FOCollisionListener.cpp:61
namespace ns_FOCollisionListener_dtor {
struct FOCollisionListener;

struct FOCollisionListener
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern void* FOCollisionListener_vftable[];
unsigned __int64 FOCollisionListener_ClearDamageImpacts();
unsigned __int64 BSTArray_dtor_FOCollisionListener(void*);

void FOCollisionListener_dtor(FOCollisionListener* apThis)
{
	apThis->pVtable = FOCollisionListener_vftable;
	unsigned __int64 clearDamageImpacts = FOCollisionListener_ClearDamageImpacts();
	unsigned __int64 v0 = clearDamageImpacts;
	unsigned __int64 k102 = BSTArray_dtor_FOCollisionListener(&apThis->k10);
	unsigned __int64 v1 = k102;
	BSTSingletonSDMBase_pinstanceS_FOCollisionListener = 0;
}
}   // namespace ns_FOCollisionListener_dtor

// @f4 0x1406311d0  shared/havok/FOCollisionListener.cpp:67
namespace ns_FOCollisionListener_DealObjectDamage {
class ActorValueInfo;

struct NiAVObjectBase : NiRefObject { NiAVObjectBase* m_pkParent; };

struct ActorCause {
    uint32_t actorHandle;
    void DecRefCount() throw();
};


struct TESForm {
    virtual ~TESForm();
    char pad0[0x8];
    uint32_t flags;
    char pad1[0x20 - 0x14];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject) throw();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void SetLastHitCause(ActorCause* apCause) throw();
};
struct TESObjectREFRPtr {
    TESObjectREFR* p;
    TESObjectREFRPtr(TESObjectREFR* r) throw() : p(r) { p->IncRefCount(); }
    ~TESObjectREFRPtr() throw() { p->DecRefCount(); }
};
enum PLAYER_ACTION { PLAYER_ACTION_DESTROY_OBJECT = 9 };
class PlayerCharacter {
public: void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apRefr) throw(); };
class TaskQueueInterface {
public: void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRefr, float afDamage, const ActorValueInfo* apAV, bool abForce) throw(); };

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern uint32_t hPlayer_2;
extern PlayerCharacter* pPlayer_2;

struct ObjectDamageImpactData {
    NiAVObjectBase* spObject;
    float fDamage;
    ActorCause* pCause;
};

struct DamageArray {
    ObjectDamageImpactData* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct FOCollisionListener {
    void DealObjectDamage() throw();
    char pad[0x10];
    DamageArray DamageImpactA;
};

// src: PC_PDB_2019 0x1406311d0
void FOCollisionListener::DealObjectDamage() throw()
{
    ObjectDamageImpactData* first;
    if (!DamageImpactA.size) first = 0; else first = DamageImpactA.data;
    ObjectDamageImpactData* last;
    if (!DamageImpactA.size) last = 0; else last = DamageImpactA.data + DamageImpactA.size;
    for (ObjectDamageImpactData* it = first; it != last; ++it) {
        if (it->spObject && !(0.0f >= it->fDamage) && it->spObject->m_pkParent) {
            TESObjectREFR* found = TESObjectREFR::FindReferenceFor3D((NiAVObject*)it->spObject->m_pkParent);
            if (found) {
                TESObjectREFRPtr refr(found);
                refr.p->SetLastHitCause(it->pCause);
                TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(refr.p, it->fDamage, 0, false);
                if (((uint8_t)(refr.p->flags >> 23) & 1)) {
                    if (it->pCause && it->pCause->actorHandle == hPlayer_2)
                        pPlayer_2->AddPlayerAction(PLAYER_ACTION_DESTROY_OBJECT, refr.p);
                }
            }
        }
    }
    if (DamageImpactA.data) {
        uint32_t count = DamageImpactA.size;
        if (count) {
            ObjectDamageImpactData* p = DamageImpactA.data;
            uint64_t n = count;
            do {
                if (p->pCause) p->pCause->DecRefCount();
                NiAVObjectBase* obj = p->spObject;
                if (obj) obj->DecRefCount();
                ++p;
                --n;
            } while (n);
        }
        DamageImpactA.size = 0;
    }
}
}   // namespace ns_FOCollisionListener_DealObjectDamage

// @f4 0x140631350  shared/havok/FOCollisionListener.cpp:132
namespace ns_FOCollisionListener_ClearDamageImpacts {
// addr: 0x140631350
// src: reasoned; PC_PDB_2019 0x140631350 (FOCollisionListener::ClearDamageImpacts)


class bhkRigidBody : public NiRefObject
{
};

// The cause of a hit; its release is out of line.
void ActorCause_DecRefCount(ActorCause* apThis);

// Releases the hit cause through the out of line routine.
struct ActorCausePtr
{
    ~ActorCausePtr() throw()
    {
        if (m_pObject)
            ActorCause_DecRefCount(m_pObject);
    }

    ActorCause* m_pObject;
};

template <class T>
struct NiPointer
{
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// One queued damage impact: the hit body, its damage and the cause.
struct ObjectDamageImpactData
{
    NiPointer<bhkRigidBody> spRigidBody; // +0x00
    float fDamage;                                           // +0x08
    uint32_t unk0C;                                          // +0x0C
    ActorCausePtr spActorCause; // +0x10
};

template <class T>
struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

typedef ImpactArray<ObjectDamageImpactData> DamageImpactArray;

class FOCollisionListener
{
public:
    void* m_vtable;                            // +0x00
    uint64_t m_unk08;                          // +0x08
    DamageImpactArray DamageImpactA; // +0x10

    void FOCollisionListener_ClearDamageImpacts();
};

void FOCollisionListener::FOCollisionListener_ClearDamageImpacts()
{
    ObjectDamageImpactData* items = (ObjectDamageImpactData*)DamageImpactA.data;
    if (items) {
        uint32_t count = DamageImpactA.size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~ObjectDamageImpactData();
            ++items;
        }
        DamageImpactA.size = 0;
    }
}
}   // namespace ns_FOCollisionListener_ClearDamageImpacts

// @f4 0x1406313c0  shared/havok/FOCollisionListener.cpp:259
// src: reasoned (the actor queries used here: slots 182 and 199)
class Actor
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual void Unk140();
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
    virtual void Unk161();
    virtual void Unk162();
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
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void* GetProcess();  // slot 182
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
    virtual bool  IsReady();     // slot 199
};

void GrenadeProjectile_ReportCollision(Actor* actor, void* a, void* b, void* c);

// src: reasoned
struct Owner
{
    void FOCollisionListener_ReportProjectileImpact(Actor* actor, void* a, void* b, void* c);
};

// Passes the request on for an actor that has a process and is ready.
void Owner::FOCollisionListener_ReportProjectileImpact(Actor* actor, void* a, void* b, void* c)
{
    if (actor && actor->GetProcess() && actor->IsReady())
        GrenadeProjectile_ReportCollision(actor, a, b, c);
}

// @f4 0x140631430  shared/havok/FOCollisionListener.cpp:98
// src: PC_PDB_2019 0x140631430
// FOCollisionListener::StoreObjectDamage: a collision fast enough to do damage records it for both sides (each
// body/reference as the one hit by the other).

extern float fPhysicsDamageSpeedMin_uValue_str;  // minimum projected speed for collision damage (500)


class FOCollisionListener
{
protected:
    void StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject* apBodyA, bhkNPCollisionObject* apBodyB,
                           TESObjectREFR* apRefA, TESObjectREFR* apRefB);
    void StoreObjectDamageHelper(float afProjectedVelocity, bhkNPCollisionObject* apBodyA,
                                 bhkNPCollisionObject* apBodyB, TESObjectREFR* apRefA, TESObjectREFR* apRefB);
};

void FOCollisionListener::StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject* apBodyA,
                                            bhkNPCollisionObject* apBodyB, TESObjectREFR* apRefA,
                                            TESObjectREFR* apRefB)
{
    const float fSpeed = afProjectedVelocity < 0 ? -afProjectedVelocity : afProjectedVelocity;
    if (fSpeed >= fPhysicsDamageSpeedMin_uValue_str)
    {
        StoreObjectDamageHelper(fSpeed, apBodyA, apBodyB, apRefA, apRefB);
        StoreObjectDamageHelper(fSpeed, apBodyB, apBodyA, apRefB, apRefA);
    }
}

// @f4 0x140631620  shared/havok/FOCollisionListener.cpp:52
namespace ns_FOCollisionListener_ObjectDamageImpactData_dtor {
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
uint64_t ActorCause_DecRefCount(uint64_t);

void FOCollisionListener_ObjectDamageImpactData_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        if (value2 == 0) {
            return;
        }
        const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue3 != 0) {
            return;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<NiRefObject*>(value2)->DeleteThis();
        return;
    }
    ActorCause_DecRefCount(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    if (value3 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<NiRefObject*>(value3)->DeleteThis();
    return;
}
}   // namespace ns_FOCollisionListener_ObjectDamageImpactData_dtor

// @f4 0x140631670  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FOCollisionListener_lambda_744f803c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1406316f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FOCollisionListener_lambda_295e3406_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FOCollisionListener_lambda_295e3406_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_FOCollisionListener_lambda_295e3406_operator_call

// @f4 0x140631780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOCollisionListener_lambda_0c4ab59e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool FOCollisionListener_lambda_0c4ab59e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FOCollisionListener_lambda_0c4ab59e_operator_call

// @f4 0x1406317a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOCollisionListener_lambda_0c4ab59e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FOCollisionListener_lambda_0c4ab59e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FOCollisionListener_lambda_0c4ab59e_helper_func_cdecl

// @f4 0x1406317f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FOCollisionListener_lambda_c60bbe2b_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool FOCollisionListener_lambda_c60bbe2b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_FOCollisionListener_lambda_c60bbe2b_operator_call

// @f4 0x140631840  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FOCollisionListener_lambda_c60bbe2b_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406318c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_FOCollisionListener {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_FOCollisionListener(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_FOCollisionListener

// @f4 0x1406319d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FOCollisionListener {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void ActorCause_DecRefCount(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);

void BSTArray_dtor_FOCollisionListener(Object* apArg1)
{
    Object2* value10 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value8 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m10 != 0)
                {
                    ActorCause_DecRefCount(cur->m10);
                }
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value10 = value8;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_FOCollisionListener

// @f4 0x140631aa0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkNPCollisionObject_operator_assign_FOCollisionListener(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140631b20
namespace ns_FOCollisionListener_scalar_deleting_dtor {
struct FOCollisionListener;

struct FOCollisionListener
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char FOCollisionListener_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
void* FOCollisionListener_ClearDamageImpacts(FOCollisionListener*, int);
void* BSTArray_dtor_FOCollisionListener(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* FOCollisionListener_scalar_deleting_dtor(FOCollisionListener* apArg1, int apArg2)
{
    apArg1->m0 = FOCollisionListener_vftable;
    FOCollisionListener_ClearDamageImpacts(apArg1, apArg2);
    BSTArray_dtor_FOCollisionListener(&apArg1->m10);
    BSTSingletonSDMBase_pinstanceS_FOCollisionListener = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FOCollisionListener_scalar_deleting_dtor

// @f4 0x140631ba0
namespace ns_FOCollisionListener_ObjectDamageImpactData_scalar_deleting_dtor {
struct bhkNPCollisionObject
{
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* address, bool aligned);
void ActorCause_DecRefCount(void* data);

struct ObjectDamageImpactData
{
    bhkNPCollisionObject* spBody;
    uint64_t state;
    void* spCause;

    ObjectDamageImpactData* FOCollisionListener_ObjectDamageImpactData_scalar_deleting_dtor(uint32_t deletionFlags);
};

ObjectDamageImpactData* ObjectDamageImpactData::FOCollisionListener_ObjectDamageImpactData_scalar_deleting_dtor(uint32_t deletionFlags)
{
    if (spCause)
    {
        ActorCause_DecRefCount(spCause);
    }
    bhkNPCollisionObject* previous = spBody;
    if (previous && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
    {
        previous->DeleteThis();
    }
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_FOCollisionListener_ObjectDamageImpactData_scalar_deleting_dtor

// @f4 0x140631c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FOCollisionListener {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject
{
    virtual void Unused() throw();
    virtual void Destroy() throw();
    volatile long refCount;     // 0x08
};

void ActorCause_DecRefCount(void* handle) throw();

struct Ptr
{
    NiRefObject* object;
    ~Ptr() throw()
    {
        NiRefObject* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Destroy();
    }
};

struct Handle
{
    void* handle;
    ~Handle() throw()
    {
        if (handle)
            ActorCause_DecRefCount(handle);
    }
};

struct Element
{
    Ptr first;        // 0x00
    uint64_t pad08;
    Handle second;    // 0x10
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void BSTArray_Clear_FOCollisionListener(bool deallocate);
};

void Array::BSTArray_Clear_FOCollisionListener(bool abFreeMemory)
{
    Element* element = (Element*)data;
    if (element)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t i = count;
            do
            {
                element->~Element();
                ++element;
                --i;
            } while (i);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FOCollisionListener

// @f4 0x140631cb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_FOCollisionListener {
// Destroys a run of 0x18-byte array elements in place: releases each element's handle at +10, then its counted
// reference at +0.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

void ActorCause_DecRefCount(void* a_handle);  // releases a handle

struct PairedElement
{
	void Destroy()
	{
		if (handle)
			ActorCause_DecRefCount(handle);
		NiRefObject* held = object;
		if (held && _InterlockedDecrement(&held->refCount) == 0)
			held->DeleteThis();
	}

	NiRefObject* object;  // 00
	uint64_t unk08;       // 08
	void* handle;         // 10
};

struct PairedElementArray
{
	void BSTArray_DestructItems_FOCollisionListener(uint32_t a_index, uint32_t a_count);

	PairedElement* data;  // 00
};

void PairedElementArray::BSTArray_DestructItems_FOCollisionListener(uint32_t aiStartIndex, uint32_t aiCount)
{
	PairedElement* element = &data[aiStartIndex];
	for (uint32_t i = 0; i < aiCount; ++i) {
		element->Destroy();
		++element;
	}
}
}   // namespace ns_BSTArray_DestructItems_FOCollisionListener

// @f4 0x140631df0  Havok/physics/physics/dynamics/solver/event/hknpSolverEvents.inl:42
namespace ns_hknpContactSolverEvent_getShapeKeyA {
uint64_t hknpStreamContactJacobianUtil_getJacModHdr(uint64_t);
uint64_t hknpStreamContactJacobianUtil_getJacModMfoldData(uint64_t);

uint32_t hknpContactSolverEvent_getShapeKeyA(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x19);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2)) * 8) + 0x10);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t callResult1 = hknpStreamContactJacobianUtil_getJacModHdr(value2);
    const uint64_t callResult2 = hknpStreamContactJacobianUtil_getJacModMfoldData(callResult1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(callResult2);
    return value5;
}
}   // namespace ns_hknpContactSolverEvent_getShapeKeyA

// @f4 0x140631e30  Havok/physics/physics/dynamics/solver/event/hknpSolverEvents.inl:59
namespace ns_hknpContactSolverEvent_getShapeKeyB {
uint64_t hknpStreamContactJacobianUtil_getJacModHdr(uint64_t);
uint64_t hknpStreamContactJacobianUtil_getJacModMfoldData(uint64_t);

uint32_t hknpContactSolverEvent_getShapeKeyB(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x19);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2)) * 8) + 0x14);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t callResult1 = hknpStreamContactJacobianUtil_getJacModHdr(value2);
    const uint64_t callResult2 = hknpStreamContactJacobianUtil_getJacModMfoldData(callResult1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(callResult2 + 0x4);
    return value5;
}
}   // namespace ns_hknpContactSolverEvent_getShapeKeyB

// @f4 0x1429d8ff0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener

// @f4 0x1429d9020  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOCollisionListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener

// @f4 0x1429d9040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener

// @f4 0x1429d9050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener

// @f4 0x1429d9060  bscore/bscoremath.h:47
extern float DEG_1_FOCollisionListener;
extern float real_41700000;
extern float DEG_15_FOCollisionListener;

void init_DEG_15_FOCollisionListener()
{
	DEG_15_FOCollisionListener = real_41700000 * DEG_1_FOCollisionListener;
}

// @f4 0x1429d9080  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FOCollisionListener {
extern float DEG_TO_RAD_FOCollisionListener;
extern float DEG_1_FOCollisionListener;

void init_DEG_1_FOCollisionListener()
{
    DEG_1_FOCollisionListener = DEG_TO_RAD_FOCollisionListener;
}
}   // namespace ns_init_DEG_1_FOCollisionListener

// @f4 0x1429d90a0  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_FOCollisionListener;
extern void SubgraphIdentifier_ctor_uint64(void*, int);

void init_SubgraphDataUtils_EmptyIdentifierSC_FOCollisionListener()
{
    SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_FOCollisionListener, 0);
}

// @f4 0x1429d90b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_FOCollisionListener {
extern float fHk2BSScaleSC_FOCollisionListener;
extern float fBS2HkScaleSC_FOCollisionListener;

float init_bhkConvert_fBS2HkScaleSC_FOCollisionListener()
{
    fBS2HkScaleSC_FOCollisionListener = 1.0f / fHk2BSScaleSC_FOCollisionListener;
    return 1.0f / fHk2BSScaleSC_FOCollisionListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FOCollisionListener

// @f4 0x1429d90d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_FOCollisionListener;
extern float fMaxAngleToConsiderForwardC_FOCollisionListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FOCollisionListener()
{
    fMaxAngleToConsiderForwardC_FOCollisionListener = DEG_15_FOCollisionListener;
}

// @f4 0x1429d9160  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FOCollisionListener {
extern float DEG_1_FOCollisionListener;
extern float fSmallAngleS_FOCollisionListener;

void init_Movement_Constants_fSmallAngleS_FOCollisionListener()
{
    fSmallAngleS_FOCollisionListener = DEG_1_FOCollisionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FOCollisionListener

// @f4 0x1429d9180  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener {
extern float DEG_1_FOCollisionListener;
extern float fSmallAngleSpeedS_FOCollisionListener;

void init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener()
{
    fSmallAngleSpeedS_FOCollisionListener = DEG_1_FOCollisionListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOCollisionListener

// @f4 0x1429d91a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_FOCollisionListener {
extern float fBS2HkScaleSC_FOCollisionListener;
extern float vBS2HkScaleSC_FOCollisionListener;
extern float vBS2HkScaleSC_m128_f32_1_FOCollisionListener;
extern float vBS2HkScaleSC_m128_f32_2_FOCollisionListener;

void init_bhkConvert_vBS2HkScaleSC_FOCollisionListener()
{
	vBS2HkScaleSC_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
	vBS2HkScaleSC_m128_f32_1_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
	vBS2HkScaleSC_m128_f32_2_FOCollisionListener = fBS2HkScaleSC_FOCollisionListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FOCollisionListener

// @f4 0x1429d91d0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_FOCollisionListener;
extern float vHk2BSScaleSC_FOCollisionListener;
extern float vHk2BSScaleSC_m128_f32_1_FOCollisionListener;
extern float vHk2BSScaleSC_m128_f32_2_FOCollisionListener;

void init_bhkConvert_vHk2BSScaleSC_FOCollisionListener()
{
	vHk2BSScaleSC_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
	vHk2BSScaleSC_m128_f32_1_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
	vHk2BSScaleSC_m128_f32_2_FOCollisionListener = fHk2BSScaleSC_FOCollisionListener;
}

// @f4 0x142b700c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener {

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct NiRefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing[];

// Releases every object still held by the global handle table.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i)
    {
        --slot;
        NiRefObject* object = (NiRefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->m_uiRefCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOCollisionListener

// @f4 0x142b70120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FOCollisionListener

// @f4 0x142b70130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FOCollisionListener

// @f4 0x142b70140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FOCollisionListener
