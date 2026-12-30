// Functions of game/ai/detection/DetectionManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedRef.h"
#include "shared/PointerEntry.h"
#include "shared/RefBase.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "havok_base.h"
#include "shared/Form.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "types/ActorKnowledge.h"
#include "types/ActorKnowledgeCompare.h"
#include "types/DetectionListener.h"
#include "AITimeStamp.h"
#include "enums/BSContainer.h"

// @f4 0x140f5f9b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectionManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DetectionManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DetectionManager_lambda_3917b636_operator_call

// @f4 0x140f5fa00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectionManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DetectionManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DetectionManager_lambda_4b841932_operator_call

// @f4 0x140f5fa80  game/ai/detection/DetectionManager.cpp:51
namespace ns_DetectionManager_Create {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~MemoryScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Object;
Object* DetectionManager_ctor(void* memory) throw();
extern Object* pDetectionManager;

void DetectionManager_Create()
{
    Object* object;
    {
        MemoryScope scope(0x56);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x50, 0, false);
        object = memory ? DetectionManager_ctor(memory) : 0;
    }
    pDetectionManager = object;
}
}   // namespace ns_DetectionManager_Create

// @f4 0x140f5fb20  game/ai/detection/DetectionManager.cpp:59
namespace ns_DetectionManager_Destroy {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t pDetectionManager;
void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(uint64_t);
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void DetectionManager_Destroy(void)

{
  int64_t value1;

  value1 = pDetectionManager;
  if (pDetectionManager != 0) {
    BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor((uint64_t)(pDetectionManager + 0x38));
    BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor((uint64_t)(value1 + 0x20));
    BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  pDetectionManager = 0;
  return;
}
}   // namespace ns_DetectionManager_Destroy

// @f4 0x140f5ff40  game/ai/detection/DetectionManager.cpp:66
namespace ns_DetectionManager_Clear {

namespace Detection
{
// The engine's dynamic array on the shared allocator and base; only Clear is needed here.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys every element and frees the block.
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
}


class DetectionState : public NiRefObject
{
};

class DetectionManager
{
public:
    void Clear();

    Detection::BSTArray<NiPointer<ActorKnowledge> > DetectionQueue;           // 0x00 (the heap of the priority queue)
    BSSpinLock DetectionQueueLock;                                            // 0x18
    Detection::BSTArray<NiPointer<DetectionState> > UpdatedDetectionStates;   // 0x20
    Detection::BSTArray<NiPointer<DetectionState> > DetectionStateCache;      // 0x38
};

// src: PC_PDB_2019 0x140f5ff40
void DetectionManager::Clear()
{
    DetectionQueue.Clear();
    UpdatedDetectionStates.Clear();
    DetectionStateCache.Clear();
}
}   // namespace ns_DetectionManager_Clear

// @f4 0x140f60040  game/ai/detection/DetectionManager.cpp:243
namespace ns_DetectionManager_CheckLightVisibility {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct NiLight {
    char pad00[0x70];
    NiPoint3 worldDirection;
    char pad7C[0x24];
    NiPoint3 worldTranslate;
    char padAC[0x8C];
    float radius;
};

struct BSLight {
    virtual void VFunc00() = 0;
    virtual void DeleteThis() = 0;
    virtual void SetLight() = 0;
    virtual void GetIsShadowLight() = 0;
    virtual void GetProjection() = 0;
    virtual void GetIsFrustumLight() = 0;
    virtual bool IsDirectional() = 0;

    char pad08[0xB0];
    NiLight* niLight;
};

struct TES;

struct CFilter {
    uint16_t flags;
    uint16_t systemGroup;
};


struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void VFunc08();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();

    union {
        struct {
            uint16_t refCount16;
            uint16_t memSizeAndFlags16;
        };
        long refCountAndFlags;
    };

    void RemoveReference() {
        if (memSizeAndFlags16 != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = static_cast<uint32_t>(refCountAndFlags);
                newVal = (oldVal & 0xFFFF0000u) | ((oldVal - 1u) & 0xFFFFu);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                         &refCountAndFlags, static_cast<long>(newVal), static_cast<long>(oldVal))) != oldVal);
            if ((newVal & 0xFFFFu) == 0) {
                DeleteThisReferencedObject();
            }
        }
    }
};

struct __declspec(align(16)) SpecificItemCollector {
    void* vftable;
    char pad08[0x98];

    ~SpecificItemCollector() {
        reinterpret_cast<hkBaseObject*>(this)->hkBaseObject::~hkBaseObject();
    }
};

struct __declspec(align(16)) bhkPickData {
    char pad00[0xC0];
    hkReferencedObject* hitObject;
    char padC8[0x8];
    SpecificItemCollector* collector;
    uint32_t pickType;
    char padDC[0x4];

    ~bhkPickData() {
        if (hitObject) {
            hitObject->RemoveReference();
        }
    }
};

extern "C" {
extern TES* tes_2;
CFilter* Actor_GetCollisionFilter(TESObjectREFR* ref, CFilter* outFilter);
bhkPickData* bhkPickData_ctor_NiPoint3(bhkPickData* self, uint32_t filterInfo, const NiPoint3* from, const NiPoint3* to);
SpecificItemCollector* SpecificItemCollector_ctor(SpecificItemCollector* self, TESObjectREFR* target);
NiAVObject* TES_Pick(TES* tes, bhkPickData* pickData);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* obj);
}

// Checks whether a BSLight reaches targetPos on target without physics occlusion.
// src: reasoned name
bool CheckLightLineOfSight(void* self, BSLight* light, TESObjectREFR* apActor, const NiPoint3* arLocation) {
    (void)self;
    bool result;
    NiLight* niLight = light->niLight;
    if (!niLight) {
        result = true;
    } else {
        result = true;
        float radius = FLT_MAX;
        NiPoint3 lightLocation;
        if (light->IsDirectional()) {
            NiPoint3 dir = niLight->worldDirection;
            lightLocation = *arLocation - dir * 4096.0f;
        } else {
            lightLocation = niLight->worldTranslate;
            radius = niLight->radius;
        }

        if ((*arLocation - lightLocation).SqrLength() > radius * radius) {
            return false;
        }

        CFilter filter;
        CFilter* filterPtr = Actor_GetCollisionFilter(apActor, &filter);
        bhkPickData pickRes;
        bhkPickData_ctor_NiPoint3(&pickRes, (static_cast<uint32_t>(filterPtr->systemGroup) << 16) | 0x29u, &lightLocation, arLocation);
        SpecificItemCollector collector;
        SpecificItemCollector_ctor(&collector, apActor);
        pickRes.collector = &collector;
        pickRes.pickType = 1;

        NiAVObject* hitObj = TES_Pick(tes_2, &pickRes);
        TESObjectREFR* hitRef = hitObj ? TESObjectREFR_FindReferenceFor3D(hitObj) : nullptr;
        if (hitRef != apActor && hitObj != nullptr) {
            result = false;
        }
    }
    return result;
}
}   // namespace ns_DetectionManager_CheckLightVisibility

// @f4 0x140f60250  game/ai/detection/DetectionManager.cpp:45
namespace ns_DetectionManager_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class ActorKnowledge;
class DetectionState;

// A BSTArray<NiPointer<T>, BSTArrayHeapAllocator>.
class Unknown_Array {
public:
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(void*));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTDefaultBinaryHeap>: a heap kept in an array.
class Unknown_Queue : public Unknown_Array {
public:
    Unknown_Queue()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, 0, sizeof(void*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
};

// A BSSpinLock that starts unlocked.
struct Unknown_Lock : BSSpinLock {
    Unknown_Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The queue of actor knowledge waiting for a detection update and the detection states.
// src: PC_PDB_2019 DetectionManager (layout)
class DetectionManager {
public:
    // src: PC_PDB_2019 0x140f60250
    DetectionManager();

    Unknown_Queue DetectionQueue;
    Unknown_Lock DetectionQueueLock;
    Unknown_Array UpdatedDetectionStates;
    Unknown_Array DetectionStateCache;
};

DetectionManager::DetectionManager()
{
    DetectionStateCache.InitialReserve(128);
}
}   // namespace ns_DetectionManager_ctor

// @f4 0x140f60620  game/ai/detection/DetectionManager.cpp:205
namespace ns_DetectionManager_CanRunDetection {
class Actor;
class TESObjectREFR;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESObjectREFR* pPlayer_2;
extern float real_3f800000;
extern float fSneakFlyingDistanceMult_uValue_str;
extern Setting* pMaxDetectionDistanceArray[2][2];

class TESForm {
public:
    virtual ~TESForm();
    char formHeader[0x8];
    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    unsigned formFlags;
};

class BGSWorldLocation {
public:
    float GetDistanceSquared(const BGSWorldLocation& arWorldLocation) const throw();
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm {
public:
    BGSWorldLocation GetWorldLocation() const throw();
    char referenceState[0x130 - 0x18];
};

class Actor : public TESObjectREFR {
public:
    volatile unsigned stateFlags;
    char actorData[0x484 - 0x134];
    unsigned nVisFlags;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = spInstanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int;
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...) throw();
};

class DetectionManager {
public:
    bool CanRunDetection(Actor& arActor, Actor& arTarget) const;
    char detectionData[0x50];
};

static inline bool IsStillOrSleeping(const Actor& arActor)
{
    unsigned state = (arActor.stateFlags >> 14) & 7;
    return state == 0 || state == 5;
}

// src: PC_PDB_2019 0x140f60620
bool DetectionManager::CanRunDetection(Actor& arActor, Actor& arTarget) const
{
    if ((arActor.stateFlags & 0x1e0000) == 0x60000 || arTarget.IsDisabled() || arTarget.IsDeleted())
        return false;
    bool bFlag = (arActor.nVisFlags & 7) == 7 || (arTarget.nVisFlags & 7) == 7;
    bool bPlayer = &arActor == TESObjectREFR_pPlayerRefr || &arTarget == TESObjectREFR_pPlayerRefr;
    float fRange = (IsStillOrSleeping(arActor) && IsStillOrSleeping(arTarget)) ? real_3f800000 : fSneakFlyingDistanceMult_uValue_str;
    float fActorRange = fRange * pMaxDetectionDistanceArray[bFlag][bPlayer]->uValue.f;
    float fPlayerRange = fRange * pMaxDetectionDistanceArray[bFlag][1]->uValue.f;
    BGSWorldLocation ownerWorldLoc = arActor.GetWorldLocation();
    if (ownerWorldLoc.GetDistanceSquared(pPlayer_2->GetWorldLocation()) > fPlayerRange * fPlayerRange)
        return false;
    if (ownerWorldLoc.GetDistanceSquared(arTarget.GetWorldLocation()) > fActorRange * fActorRange)
        return false;
    float fundetectable = 0.0f;
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x80), &arTarget, &actorInstance, &fundetectable);
    return !(fundetectable > 0.0f);
}
}   // namespace ns_DetectionManager_CanRunDetection

// @f4 0x140f60a40  game/ai/AIProcess.h:1380
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t DetectionManager_lambda_9910d7d4_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}

// @f4 0x140f60a70  game/ai/AIProcess.h:1395
namespace ns_DetectionManager_lambda_2f9be478_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t DetectionManager_lambda_2f9be478_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_DetectionManager_lambda_2f9be478_operator_call

// @f4 0x140f60aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectionManager_lambda_f9526f6e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool DetectionManager_lambda_f9526f6e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_DetectionManager_lambda_f9526f6e_operator_call

// @f4 0x140f60b20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DetectionManager_lambda_dcf31e28_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DetectionManager_lambda_dcf31e28_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DetectionManager_lambda_dcf31e28_operator_call

// @f4 0x140f60bd0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DetectionManager_lambda_32f0e184_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140f60bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectionManager_lambda_32f0e184_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DetectionManager_lambda_32f0e184_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DetectionManager_lambda_32f0e184_helper_func_cdecl

// @f4 0x140f60c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectionManager_lambda_2c5fce7e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DetectionManager_lambda_2c5fce7e_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DetectionManager_lambda_2c5fce7e_operator_call

// @f4 0x140f60c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DetectionManager_lambda_2c5fce7e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DetectionManager_lambda_2c5fce7e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DetectionManager_lambda_2c5fce7e_helper_func_cdecl

// @f4 0x140f60d10  game/ai/AIProcess.h:1441
namespace ns_DetectionManager_lambda_0ab4827b_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t DetectionManager_lambda_0ab4827b_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_DetectionManager_lambda_0ab4827b_operator_call

// @f4 0x140f60d50  game/ai/AIProcess.h:1453
namespace ns_DetectionManager_lambda_5a83f995_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int DetectionManager_lambda_5a83f995_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_DetectionManager_lambda_5a83f995_operator_call

// @f4 0x140f60d90  game/ai/AIProcess.h:1441
namespace ns_DetectionManager_lambda_f114b8ba_operator_call {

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

uint32_t DetectionManager_lambda_f114b8ba_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_DetectionManager_lambda_f114b8ba_operator_call

// @f4 0x140f60f50  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_DetectionManager(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140f60fa0  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_ActorKnowledge_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_ActorKnowledge_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_ActorKnowledge_BSTArray

// @f4 0x140f60ff0  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor_uint {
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
PointerEntryArray* BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140f61050  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint {
// The two base constructors of the array pair are not declared in BSTArray.h yet;
// they are called here as free functions taking the object pointer.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

// A container that owns its block through a heap allocator (0x00) and keeps the
// element count in the array base (0x10).
struct BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint_Storage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint_Storage* BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint(BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint_Storage* storage, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(&storage->allocator);
    BSTArrayBase_ctor(&storage->array);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, &functor, aiReserveSize, 8);

    return storage;
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140f610b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_DetectionManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_DetectionManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_ctor_DetectionManager

// @f4 0x140f610e0  bscore/bstbinaryheap.inl:42
namespace ns_BSTBinaryHeap_ctor_NiPointer {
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
PointerEntryArray* BSTBinaryHeap_ctor_NiPointer(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTBinaryHeap_ctor_NiPointer

// @f4 0x140f61140  bscore/bstbinaryheap.h:143
namespace ns_BSTDefaultBinaryHeap_NiPointer_ActorKnowledge_ActorKnowledgeCompare_ctor {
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
PointerEntryArray* BSTDefaultBinaryHeap_NiPointer_ActorKnowledge_ActorKnowledgeCompare_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTDefaultBinaryHeap_NiPointer_ActorKnowledge_ActorKnowledgeCompare_ctor

// @f4 0x140f611a0  bscore/bstpriorityqueue.h:91
namespace ns_BSTPriorityQueue_ctor_NiPointer {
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
PointerEntryArray* BSTPriorityQueue_ctor_NiPointer(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTPriorityQueue_ctor_NiPointer

// @f4 0x140f61200  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor

// @f4 0x140f612b0
namespace ns_DetectionManager_dtor {
struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct DetectionManager
{
	char pad00[0x20];
	Member20 UpdatedDetectionStates;
	Member38 DetectionStateCache;
};
void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(void* apThis);
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(DetectionManager* apThis);

void DetectionManager_dtor(DetectionManager* apThis)
{
	BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(&apThis->DetectionStateCache);
	BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(&apThis->UpdatedDetectionStates);
	BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(apThis);
}
}   // namespace ns_DetectionManager_dtor

// @f4 0x140f612e0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_ActorKnowledge_operator_assign_DetectionManager(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140f61320  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_DetectionState_operator_assign_DetectionManager(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140f613b0
namespace ns_NiPointer_DetectionState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct DetectionState {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    DetectionState* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* NiPointer_DetectionState_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    DetectionState* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_NiPointer_DetectionState_scalar_deleting_dtor

// @f4 0x140f61420
namespace ns_DetectionManager_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct DetectionManager
{
	char pad00[0x20];
	Member20 UpdatedDetectionStates;
	Member38 DetectionStateCache;
};
void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(void* apThis);
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(DetectionManager* apThis);

DetectionManager* DetectionManager_scalar_deleting_dtor(DetectionManager* apThis, unsigned int auiFlags)
{
	BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(&apThis->DetectionStateCache);
	BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_dtor(&apThis->UpdatedDetectionStates);
	BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_DetectionManager_scalar_deleting_dtor

// @f4 0x140f61490  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Add {



// BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
struct ActorKnowledgeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ActorKnowledge>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ActorKnowledgeNiPtrArray::Add(const NiPointer<ActorKnowledge>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ActorKnowledge>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ActorKnowledge>*>(data)[index]) NiPointer<ActorKnowledge>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Add

// @f4 0x140f61500  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Add {

// src: RTTI (class key)
class DetectionState : public NiRefObject {
};


// BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>
struct DetectionStateNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<DetectionState>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t DetectionStateNiPtrArray::Add(const NiPointer<DetectionState>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<DetectionState>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<DetectionState>*>(data)[index]) NiPointer<DetectionState>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Add

// @f4 0x140f61570  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerDetectionState;  // NiPointer<DetectionState>

// BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator>
struct NiPointerDetectionStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerDetectionStateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<DetectionState>) */);
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140f615c0  bscore/bstbinaryheap.inl:411
namespace ns_BSTBinaryHeap_AdjustPriorityHelper_NiPointer {
struct Container
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

uint32_t BSTBinaryHeap_MoveUp_NiPointer();
void BSTBinaryHeap_MoveDown_NiPointer(Container* container, uint32_t index);

bool BSTBinaryHeap_AdjustPriorityHelper_NiPointer(Container* container, uint32_t auiHeapPosition)
{
    if (auiHeapPosition < container->unknown010)
    {
        if (BSTBinaryHeap_MoveUp_NiPointer() == auiHeapPosition)
            BSTBinaryHeap_MoveDown_NiPointer(container, auiHeapPosition);
        return true;
    }
    return false;
}
}   // namespace ns_BSTBinaryHeap_AdjustPriorityHelper_NiPointer

// @f4 0x140f61610  bscore/bstbinaryheap.inl:270
namespace ns_BSTBinaryHeap_AdjustPriorityImpl_NiPointer {
// A pointer that keeps the object it holds alive.  src: RTTI
template <class T>
class NiPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};




// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
public:
    BSTArray<T, Allocator> HeapArray; // 0x00

protected:
    bool AdjustPriorityImpl(const T& arElement);
    uint32_t MoveUp(uint32_t aiIndex);
    uint32_t MoveDown(uint32_t aiIndex);
};

// Moves the entry that matches arElement to the position its priority now calls for, and reports whether the entry was
// in the heap at all.  src: PC_PDB_2019 0x140f61610
bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::AdjustPriorityImpl(
    const NiPointer<ActorKnowledge>& arElement)
{
    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < uiHeapSize && uiIndex == (uint32_t)-1; i++)
    {
        if (HeapArray[i].m_pObject == arElement.m_pObject)
            uiIndex = i;
    }

    if (uiIndex < uiHeapSize)
    {
        if (MoveUp(uiIndex) == uiIndex)
            MoveDown(uiIndex);
        return true;
    }
    return false;
}
}   // namespace ns_BSTBinaryHeap_AdjustPriorityImpl_NiPointer

// @f4 0x140f61690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_Clear

// @f4 0x140f61730  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_DestructItems

// @f4 0x140f617a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140f617e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_InitialReserve: reserves room for a_capacity pointer-sized elements in a heap array.

bool BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, uint32_t a_capacity,
                   uint32_t a_valueSize);

struct HeapPointerArray
{
    bool BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_InitialReserve(uint32_t a_capacity);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool HeapPointerArray::BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, &functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140f61820  bscore/bstbinaryheap.inl:353
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTBinaryHeap_MoveDown_NiPointer {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no
// member names are gaps named by their offset)
class ActorKnowledge;
class DetectionState;
enum FIGHT_REACTION;

// src: PDB 1.10.155 (the class template, from its instance BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
// (the parameter names are ours), base, members at their offsets, the size, 0x18)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int aiIndex) { return static_cast<TElement*>(QBuffer())[aiIndex]; }
    const TElement& operator[](unsigned int aiIndex) const { return QBuffer()[aiIndex]; }
};


// src: PDB 1.10.155 (the class, operator float(), members at their offsets, the size, 0x4)
class AITimeStamp
{
public:
    operator float() const { return fTimeStamp; }

    float fTimeStamp;
};

// src: PDB 1.10.155 (base, the constructors, members at their offsets, static members, the size, 0x58)
class ActorKnowledge : public NiRefObject
{
public:
    ActorKnowledge(Actor* apOwner, Actor* apTarget);
    ActorKnowledge();
    AITimeStamp QDetectionQueuedTimeStamp();

    static BSSpinLock QueuedDetectionListenerLock;
    static BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> QueuedDetectionListenerArray;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    NiPointer<DetectionState> spDetectionState;
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
    BSSpinLock Lock;
};

// src: PDB 1.10.155
inline AITimeStamp ActorKnowledge::QDetectionQueuedTimeStamp()
{
    return fDetectionQueuedTimeStamp;
}

// src: PDB 1.10.155 (the class, operator(), parameter names, the size, 0x1)
class ActorKnowledgeCompare
{
public:
    bool operator()(const NiPointer<ActorKnowledge>& arElement1, const NiPointer<ActorKnowledge>& arElement2)
    {
        return arElement1->QDetectionQueuedTimeStamp() > arElement2->QDetectionQueuedTimeStamp();
    }
};

// src: PDB 1.10.155 (the class template, from its instance BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare,
// BSTArrayHeapAllocator> (the parameter names are ours), base, the destructor, the constructors, the copy assignment,
// parameter names, members at their offsets, the size, 0x18)
// src: PC_PDB_2019 0x140f61820 (function name, parameter and locals)
template <class TElement, class TCompare, class TAllocator>
class BSTBinaryHeap : private TCompare
{
public:
    BSTBinaryHeap(const BSTBinaryHeap<TElement, TCompare, TAllocator>&);
    BSTBinaryHeap(unsigned int aiReserveSize);
    ~BSTBinaryHeap();
    const BSTBinaryHeap<TElement, TCompare, TAllocator>& operator=(const BSTBinaryHeap<TElement, TCompare, TAllocator>&);

    BSTArray<TElement, TAllocator> HeapArray;

protected:
    unsigned int MoveDown(unsigned int aiIndex);
};

template <>
unsigned int BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::MoveDown(unsigned int aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    char tempBuffer[sizeof(NiPointer<ActorKnowledge>)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>));

    unsigned int uiOriginalIndex = aiIndex;
    while (aiIndex < (HeapArray.size >> 1))
    {
        unsigned int uiLeftChildIndex = (aiIndex << 1) + 1;
        unsigned int uiChildIndex = uiLeftChildIndex;
        if (uiLeftChildIndex < HeapArray.size - 1 && operator()(HeapArray[uiLeftChildIndex], HeapArray[uiLeftChildIndex + 1]))
            uiChildIndex = uiLeftChildIndex + 1;
        if (operator()(HeapArray[uiChildIndex], *reinterpret_cast<NiPointer<ActorKnowledge>*>(&tempBuffer)))
            break;
        memcpy_s(&HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>), &HeapArray[uiChildIndex], sizeof(NiPointer<ActorKnowledge>));
        aiIndex = uiChildIndex;
    }
    if (aiIndex != uiOriginalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>), tempBuffer, sizeof(NiPointer<ActorKnowledge>));
    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_NiPointer
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f61930  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f61960  bscore/bstbinaryheap.inl:313
namespace ns_BSTBinaryHeap_MoveUp_NiPointer {
// src: PC_PDB_2019 0x140f61960

// An entry's ordering key, at offset 0x4C of ActorKnowledge.  The heap orders entries by the float value.
union AITimeStamp
{
    float fValue;
    unsigned int fTimeStamp;
};

// One piece of actor knowledge held by the detection manager.
class ActorKnowledge
{
public:
    char m_pad[0x4C];
    AITimeStamp m_key;
};

// A reference counted pointer to an ActorKnowledge.  Only the raw pointer is modelled.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pPointer; }

    T* m_pPointer;
};

// Orders two knowledge entries by their key: both keys are copied whole, then their values compared.
class ActorKnowledgeCompare
{
public:
    bool operator()(const NiPointer<ActorKnowledge>& aLHS, const NiPointer<ActorKnowledge>& aRHS) const
    {
        AITimeStamp lhsKey;
        AITimeStamp rhsKey;
        lhsKey.fTimeStamp = aLHS->m_key.fTimeStamp;
        rhsKey.fTimeStamp = aRHS->m_key.fTimeStamp;
        return lhsKey.fValue > rhsKey.fValue;
    }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PC_PDB_2019 0x140f61960
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

public:
    BSTArray<T, Allocator> HeapArray;
};

// Moves the entry at aiIndex up while its key orders before its parent's, and returns its new index.
template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
    {
        return 0;
    }

    T tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int uiOriginalIndex = aiIndex;

    while (aiIndex > 0)
    {
        unsigned int uiParentIndex = (aiIndex - 1) >> 1;
        if (!Compare()(HeapArray[uiParentIndex], tempBuffer))
        {
            break;
        }

        memcpy_s(&HeapArray[aiIndex], sizeof(T), &HeapArray[uiParentIndex], sizeof(T));
        aiIndex = uiParentIndex;
    }

    if (aiIndex != uiOriginalIndex)
    {
        memcpy_s(&HeapArray[aiIndex], sizeof(T), &tempBuffer, sizeof(T));
    }

    return aiIndex;
}

template class BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>;
}   // namespace ns_BSTBinaryHeap_MoveUp_NiPointer

// @f4 0x140f61a30  bscore/bstpriorityqueue.h:105
namespace ns_BSTPriorityQueue_Peek_NiPointer {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct ActorKnowledge;

struct Object
{
    Object3* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    ActorKnowledge* m0;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct ActorKnowledge
{
    virtual void vf0();
    virtual void DeleteThis(void*, void*);
    int m_uiRefCount;
};

bool BSTPriorityQueue_Peek_NiPointer(Object* arElement, Object2* apArg1)
{
    if (arElement->m10 == 0)
    {
        return false;
    }
    Object3* value3 = arElement->m0;
    if (apArg1->m0 != (void*)value3->m0)
    {
        void* value4 = value3->m0;
        ActorKnowledge* value5 = apArg1->m0;
        if (value3->m0 != 0)
        {
            void* value2 = apArg1->m0;
            void* value6 = value3->m0;
            _InterlockedIncrement((long*)&value3->m0->m8);
            value4 = value6;
            value5 = (ActorKnowledge*)value2;
        }
        apArg1->m0 = (ActorKnowledge*)value4;
        if (value5 != 0)
        {
            long result = _InterlockedExchangeAdd((long*)&value5->m_uiRefCount, -1);
            if ((result - 1) == 0)
            {
                value5->DeleteThis(value4, apArg1);
            }
        }
    }
    return true;
}
}   // namespace ns_BSTPriorityQueue_Peek_NiPointer

// @f4 0x140f61a80  bscore/bstbinaryheap.inl:132
namespace ns_BSTBinaryHeap_PeekImpl_NiPointer {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct ActorKnowledge;

struct Object
{
    Object3* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    ActorKnowledge* m0;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct ActorKnowledge
{
    virtual void vf0();
    virtual void DeleteThis(void*, void*);
    int m_uiRefCount;
};

// BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::PeekImpl in the 2019 PC symbols; placeholder name kept (template: BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::PeekImpl)
bool BSTBinaryHeap_PeekImpl_NiPointer(Object* arElement, Object2* apArg1)
{
    if (arElement->m10 == 0)
    {
        return false;
    }
    Object3* value3 = arElement->m0;
    if (apArg1->m0 != (void*)value3->m0)
    {
        void* value4 = value3->m0;
        ActorKnowledge* value5 = apArg1->m0;
        if (value3->m0 != 0)
        {
            void* value2 = apArg1->m0;
            void* value6 = value3->m0;
            _InterlockedIncrement((long*)&value3->m0->m8);
            value4 = value6;
            value5 = (ActorKnowledge*)value2;
        }
        apArg1->m0 = (ActorKnowledge*)value4;
        if (value5 != 0)
        {
            long result = _InterlockedExchangeAdd((long*)&value5->m_uiRefCount, -1);
            if ((result - 1) == 0)
            {
                value5->DeleteThis(value4, apArg1);
            }
        }
    }
    return true;
}
}   // namespace ns_BSTBinaryHeap_PeekImpl_NiPointer

// @f4 0x140f61ae0  bscore/bstbinaryheap.inl:106
namespace ns_BSTBinaryHeap_PopImpl_NiPointer {
// What the detection manager remembers about one actor.  src: PDB 2019-10-20
class ActorKnowledge
{
public:
    virtual ~ActorKnowledge();
    virtual void DeleteThis();

    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

private:
    long m_uiRefCount; // 0x08
};

// A pointer that keeps the object it holds alive.  src: RTTI
template <class T>
class NiPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }

    // Drops this pointer's reference, destroying the object when it was the last one.
    void Release()
    {
        T* pObject = m_pObject;
        if (pObject) {
            if (pObject->DecRefCount() == 0)
                pObject->DeleteThis();
        }
    }
};


// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }

    // Removes aiCount elements starting at aiFirst and closes the gap.  0x140f61c50
    void RemoveFast(uint32_t aiFirst, uint32_t aiCount);
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex); // 0x140f61820
    bool PopImpl();

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Removes the top of the heap: the last element takes its place and sinks to where it belongs, and the heap
// gives up its reference to the element it removed.
// src: PC_PDB_2019 0x140f61ae0
bool BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::PopImpl()
{
    if (HeapArray.size == 0)
        return false;

    if (HeapArray.size == 1) {
        HeapArray.RemoveFast(0, 1);
        return true;
    }

    NiPointer<ActorKnowledge>* pBottom = &HeapArray[HeapArray.size - 1];
    ActorKnowledge* pTop = HeapArray[0].m_pObject;
    HeapArray[0].m_pObject = HeapArray[HeapArray.size - 1].m_pObject;
    pBottom->m_pObject = pTop;
    HeapArray[HeapArray.size - 1].Release();
    --HeapArray.size;
    MoveDown(0);
    return true;
}
}   // namespace ns_BSTBinaryHeap_PopImpl_NiPointer

// @f4 0x140f61b70  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_NiPointer {
// Vtables the array's growth callback carries: the heap allocator's functor and its base.  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::MoveUp  // src: PDB 1.10.155
extern void BSTBinaryHeap_MoveUp_NiPointer(void * apHeap, uint32_t auiIndex);

// ActorKnowledge: what the detection manager remembers about one actor.  Only its reference count is used here.
// src: PDB 1.10.155
class ActorKnowledge
{
public:
    void * pVtbl;         // 0x00
    long m_uiRefCount;    // 0x08
};

// NiPointer<T>: the engine's reference-counted pointer.  Copying one takes a reference on the object it names.
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer & operator=(const NiPointer & arOther)
    {
        m_pObject = arOther.m_pObject;
        T * pObject = arOther.m_pObject;
        if (pObject != nullptr)
            _InterlockedIncrement(&pObject->m_uiRefCount);
        m_pObject = pObject;
        return *this;
    }

    T * m_pObject;
};



// BSTBinaryHeap<T,TCompare,TAllocator>: a comparer and the heap's array.  src: PDB 1.10.155
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
public:
    bool PushImpl(const T & arElement);

protected:
    BSTArray<T, TAllocator> HeapArray;
};

// The callback BSTArrayBase::AddUninitialized grows the heap's array through: the functor's vtable and the
// allocator it grows.  // src: PDB 1.10.155
class ArrayAllocatorFunctor
{
public:
    const void * pVftable;               // 0x00
    BSTArrayHeapAllocator * pAllocator;  // 0x08
};

// Pushes one entry onto the heap and restores the heap order; false when the array cannot grow.
// src: PC_PDB_2019 0x140f61b70
template <class T, class TCompare, class TAllocator>
bool BSTBinaryHeap<T, TCompare, TAllocator>::PushImpl(const T & arElement)
{
    ArrayAllocatorFunctor arrayFunctor;
    arrayFunctor.pVftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    arrayFunctor.pAllocator = &this->HeapArray;
    uint32_t uiIndex = this->HeapArray.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(arrayFunctor), this->HeapArray.capacity, 8);
    arrayFunctor.pVftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (uiIndex != 0xFFFFFFFFu)
    {
        T * pSlot = static_cast<T *>(this->HeapArray.data) + uiIndex;
        if (pSlot != nullptr)
            *pSlot = arElement;
    }

    bool bPushed = uiIndex != 0xFFFFFFFFu;
    if (bPushed)
        BSTBinaryHeap_MoveUp_NiPointer(this, uiIndex);
    return bPushed;
}

template class BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>;
}   // namespace ns_BSTBinaryHeap_PushImpl_NiPointer

// @f4 0x140f61c50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_RemoveFast {
extern "C" long _InterlockedDecrement(long volatile* value);



template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140f61c50
void BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<ActorKnowledge> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140f61cf0  bscore/BSTArray.inl:1173
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_RemoveLast {
// A reference-counted engine object with the count at +0x08.  src: reasoned name
struct NiRefObject
{
    virtual void Unknown0();  // +0x00
    virtual void Destroy();   // +0x08
    volatile long refCount;   // +0x08
};

// A count-prefixed array of reference-counted pointers.  src: reasoned name
struct PointerArray
{
    NiRefObject** m_pData;   // +0x00
    uint32_t m_uiUnused08;  // +0x08
    uint32_t m_uiUnused0c;  // +0x0c
    uint32_t m_uiCount;     // +0x10

    void Pop();
};

// Releases the last element and shrinks the array by one.  src: reasoned name
void PointerArray::Pop()
{
    NiRefObject* p = m_pData[m_uiCount - 1];
    if (p)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Destroy();
    }
    --m_uiCount;
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_RemoveLast

// @f4 0x140f61d20  bscore/BSTArray.inl:1173
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_RemoveLast {
struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Container
{
    NiRefObject** elements;
    uint8_t DeleteThis[8];
    uint32_t count;
};

void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_RemoveLast(Container* container)
{
    uint32_t index = container->count - 1;
    NiRefObject* element = container->elements[index];
    if (element != NULL)
    {
        if (_InterlockedDecrement(&element->m_uiRefCount) == 0)
            element->DeleteThis();
    }
    --container->count;
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_RemoveLast

// @f4 0x140f61d50  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_SetAllocSize {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_SetAllocSize(HeapArrayForResize* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&(*array), allocator, capacity, aiAllocSize, 0x8);
}
}   // namespace ns_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142ab28c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionManager

// @f4 0x142ab28f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DetectionManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab2900  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager);
}

// @f4 0x142ab2910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager

// @f4 0x142ab2920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager

// @f4 0x142ab2930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager

// @f4 0x142ab2940  bscore/bscoremath.h:47
extern float DEG_1_DetectionManager;
extern float DEG_15_DetectionManager;

// Derives one global setting from another at startup.
void init_DEG_15_DetectionManager()
{
    DEG_15_DetectionManager = DEG_1_DetectionManager * 15.0f;
}

// @f4 0x142ab2960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DetectionManager {
extern float DEG_TO_RAD_DetectionManager;
extern float DEG_1_DetectionManager;

void init_DEG_1_DetectionManager()
{
    DEG_1_DetectionManager = DEG_TO_RAD_DetectionManager;
}
}   // namespace ns_init_DEG_1_DetectionManager

// @f4 0x142ab2980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DetectionManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DetectionManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DetectionManager, 0);
}

// @f4 0x142ab2990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DetectionManager {
extern float fHk2BSScaleSC_DetectionManager;
extern float fBS2HkScaleSC_DetectionManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DetectionManager()
{
    fBS2HkScaleSC_DetectionManager = 1.0f / fHk2BSScaleSC_DetectionManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DetectionManager

// @f4 0x142ab29b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_DetectionManager;
extern float fMaxAngleToConsiderForwardC_DetectionManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DetectionManager()
{
    fMaxAngleToConsiderForwardC_DetectionManager = DEG_15_DetectionManager;
}

// @f4 0x142ab29d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DetectionManager {
extern float DEG_15_DetectionManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_DetectionManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DetectionManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_DetectionManager = DEG_15_DetectionManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DetectionManager

// @f4 0x142ab29f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DetectionManager {
extern float DEG_1_DetectionManager;
extern float fSmallAngleS_DetectionManager;

void init_Movement_Constants_fSmallAngleS_DetectionManager()
{
    fSmallAngleS_DetectionManager = DEG_1_DetectionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DetectionManager

// @f4 0x142ab2a10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DetectionManager {
extern float DEG_1_DetectionManager;
extern float fSmallAngleSpeedS_DetectionManager;

void init_Movement_Constants_fSmallAngleSpeedS_DetectionManager()
{
    fSmallAngleSpeedS_DetectionManager = DEG_1_DetectionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DetectionManager

// @f4 0x142ab2a30  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_DetectionManager;
extern float vBS2HkScaleSC_DetectionManager;
extern float vBS2HkScaleSC_m128_f32_1_DetectionManager;
extern float vBS2HkScaleSC_m128_f32_2_DetectionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_DetectionManager()
{
    vBS2HkScaleSC_DetectionManager = fBS2HkScaleSC_DetectionManager;
    vBS2HkScaleSC_m128_f32_1_DetectionManager = fBS2HkScaleSC_DetectionManager;
    vBS2HkScaleSC_m128_f32_2_DetectionManager = fBS2HkScaleSC_DetectionManager;
}

// @f4 0x142ab2a60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DetectionManager {
extern float fHk2BSScaleSC_DetectionManager;
extern float vHk2BSScaleSC_DetectionManager;
extern float vHk2BSScaleSC_m128_f32_1_DetectionManager;
extern float vHk2BSScaleSC_m128_f32_2_DetectionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_DetectionManager()
{
    vHk2BSScaleSC_DetectionManager = fHk2BSScaleSC_DetectionManager;
    vHk2BSScaleSC_m128_f32_1_DetectionManager = fHk2BSScaleSC_DetectionManager;
    vHk2BSScaleSC_m128_f32_2_DetectionManager = fHk2BSScaleSC_DetectionManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DetectionManager

// @f4 0x142be6da0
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

// @f4 0x142be6e00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DetectionManager

// @f4 0x142be6e10
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DetectionManager()
{
}

// @f4 0x142be6e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DetectionManager

// @f4 0x142be6e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DetectionManager
