// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <new>
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "shared/ArenaPage.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnerStandIn.h"
#include "shared/Page.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/RefCounted.h"
#include "hknpCollisionTypes.h"
#include "BSPointerHandle.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/HandleManager.h"
#include "havok_base.h"
#include "fields/TrapEntry.h"
#include "types/hknpEvent.h"
#include "types/MemoryManager.h"
#include "types/hknpEventHandlerInput.h"

// @f4 0x1406407f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrapListener_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTrapListener_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTrapListener_lambda_3917b636_operator_call

// @f4 0x140640840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrapListener_lambda_4b841932_operator_call {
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

bool TESTrapListener_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTrapListener_lambda_4b841932_operator_call

// @f4 0x140640890  shared/havok/TESTrapListener.cpp:59
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t);

void TrapEntry_Run(int64_t self,uint64_t arWorld,uint64_t abShouldDelete)

{

  int64_t *value1;

  int64_t *value2;

  value2 = *(int64_t * *)&((fields::TrapEntry *)self)->pTargets;

  while (value2 != (int64_t *)0x0) {

    value1 = (int64_t *)value2[2];

    (*reinterpret_cast<const StoredCallback1*>((*value2 + 8)))((uint64_t)(value2), (uint64_t)(arWorld), (uint64_t)(self), (uint64_t)(abShouldDelete));

    value2 = value1;

  }

  return;

}

// @f4 0x140640900  shared/havok/TESTrapListener.cpp:81
namespace ns_TrapTargetEntry_Run {
class ZoneEntry;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);

struct TrapTargetEntry {
    uint8_t unk00[0x1c];
    uint32_t hRef;
};

extern "C" void TrapTargetEntry_Run(TrapTargetEntry* self, void* a2, ZoneEntry* apTrap, bool* arbShouldDelete)
{
    uint32_t handle = self->hRef;
    void* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spref);
    void* ptr = spref;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0x71])(ptr, apTrap, self);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    } else {
        *arbShouldDelete = true;
    }
}
}   // namespace ns_TrapTargetEntry_Run

// @f4 0x140640d40  shared/havok/TESTrapListener.cpp:606
namespace ns_ActiveTriggers_ClearCurrentRefs {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);
extern "C" void BSTArray_ConditionalRemove_ActiveTriggers(void* self, void* ptr, bool flag);
extern "C" BSSpinLock ActiveTriggers_TriggerDataLock;
extern "C" char ActiveTriggers_ActiveTriggersA;
extern "C" volatile long ActiveTriggers_TriggerDataLock_uiLockCount;

extern "C" void ActiveTriggers_ClearCurrentRefs(void* self)
{
    uint32_t value = *reinterpret_cast<uint32_t*>(self);
    BSSpinLock_Lock(&ActiveTriggers_TriggerDataLock, 0);
    BSTArray_ConditionalRemove_ActiveTriggers(&ActiveTriggers_ActiveTriggersA, &value, false);
    long count = ActiveTriggers_TriggerDataLock_uiLockCount;
    long next = count - 1;
    if (next == 0) {
        ActiveTriggers_TriggerDataLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&ActiveTriggers_TriggerDataLock_uiLockCount, next, count);
    } else {
        _InterlockedDecrement(&ActiveTriggers_TriggerDataLock_uiLockCount);
    }
}
}   // namespace ns_ActiveTriggers_ClearCurrentRefs

// @f4 0x140640ef0  shared/havok/TESTrapListener.cpp:635
extern __declspec(thread) uint64_t ActiveTriggers_pIgnoreTriggerExitRefr;

void ActiveTriggers_IgnoreActiveTriggerDeletion(uint64_t apRefr)
{
    ActiveTriggers_pIgnoreTriggerExitRefr = apRefr;
}

// @f4 0x140640f20  shared/havok/TESTrapListener.cpp:666
namespace ns_TESTrapListener_ctor {
// src: PC_PDB_2019 0x140640f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BGSZoneTargetListener
{
public:
    BGSZoneTargetListener();
    virtual ~BGSZoneTargetListener();
    uint8_t pad08[0x8];
};

class bhkTrapListener
{
public:
    bhkTrapListener() : pWorld(0) {}
    virtual ~bhkTrapListener();

    uint64_t pWorld;   // 08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
public:
    TESTrapListener();

    bool bForceUpdateAll;   // 20
};

TESTrapListener::TESTrapListener()
    : BGSZoneTargetListener(), bForceUpdateAll(false)
{
}
}   // namespace ns_TESTrapListener_ctor

// @f4 0x140641000  shared/havok/TESTrapListener.cpp:820
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);

struct Cell {
    uint8_t unk00[0xB8];
    void* cell;
};

extern "C" void* TESTrapListener_GetListener(Cell* self)
{
    if (self != nullptr) {
        void* cell = self->cell;
        if (cell != nullptr) {
            void* world = TESObjectCELL_GetbhkWorld(cell);
            if (world != nullptr) {
                void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x160);
                if (p != nullptr) {
                    return reinterpret_cast<uint8_t*>(p) - 0x10;
                }
            }
        }
    }
    return nullptr;
}

// @f4 0x140641050  shared/havok/TESTrapListener.cpp:899
// The state object reached through the owner's slot at 0xe0.  src: reasoned name
struct TargetState {
    char pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The owner of one target state.  src: reasoned name
struct TargetOwner {
    char pad00[0xe0];
    TargetState* target;  // 0xe0
};

extern "C" bool TESObjectACTI_GetCanInteract(void* arg, TargetOwner* owner);

// Hands the check to the target's own handler for the interactive kind, otherwise succeeds.  src: reasoned name
bool TargetOwner_Check(TargetOwner* owner, void* arg)
{
    if (owner->target->kind == 0x1b)
        return TESObjectACTI_GetCanInteract(arg, owner);
    return true;
}

// @f4 0x1406411d0  shared/havok/TESTrapListener.cpp:921
namespace ns_TESTrapListener_Revert {
// src: PC_PDB_2019 0x1406411d0
// static void TESTrapListener::Revert() (Shared/Havok/TESTrapListener.cpp): under the active-trigger lock, forgets
// every active trap trigger.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;   // the active trap triggers
extern BSSpinLock ActiveTriggers_TriggerDataLock;                                                         // their lock

// src: PC_PDB_2019 (TESTrapListener, reduced)
class TESTrapListener
{
public:
    static void Revert();
};

void TESTrapListener::Revert()
{
    ActiveTriggers_TriggerDataLock.Lock();
    ActiveTriggers_ActiveTriggersA.Clear(true);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace ns_TESTrapListener_Revert

// @f4 0x1406412a0  shared/havok/TESTrapListener.cpp:682
namespace ns_TESTrapListener_contactPointAddedCallback {
class TESObjectREFR;
class hknpBSWorld;
class ZoneEntry;


template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // +0x00
        uint32_t m_shapeKey;                    // +0x04
        uint16_t m_shapeMaterialId;             // +0x08
        uint32_t m_shapeCollisionFilterInfo;    // +0x0c
        uint64_t m_shapeUserData;               // +0x10
    };

    char m_position[0x10];              // 0x00 hkVector4f
    char m_normal[0x10];                // 0x10 hkVector4f
    float m_fraction;                   // 0x20 hkPadSpu<float>
    BodyInfo m_queryBodyInfo;           // 0x28
    BodyInfo m_hitBodyInfo;             // 0x40
    uint32_t m_queryType;               // 0x58
    uint32_t m_hitResult;               // 0x5c
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;          // 0xe0 (data.objectReference)
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arActivator, TESObjectREFR& arActionRef);
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class bhkWorld
{
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;                // 0x60
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arCollision, ObjectRefHandle aZone, ObjectRefHandle aTarget, unsigned int auiFlags, bool abAdded);

    ZoneEntry* pad08;
};

class bhkTrapListener
{
public:
    virtual ~bhkTrapListener();
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision) = 0;
public:
    bhkWorld* pWorld;                   // 0x08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision);
public:
    bool bForceUpdateAll;               // 0x20
};

// src: PC_PDB_2019 0x1406412a0
bool TESTrapListener::contactPointAddedCallback(const hknpCollisionResult& arCollision)
{
    const hknpBSWorld& world = *pWorld->pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_queryBodyInfo.m_bodyId);
    bool bResult = false;
    if (pTrap && pTarget) {
        TESObjectREFR* pActor = pTarget->formType == 0x41 ? pTarget : 0;
        if (pActor && (pTrap->pObjectReference->formType != 0x1b || TESObjectACTI::GetCanInteract(*pTarget, *pTrap)))
            bResult = AddZoneTargetPair(world, arCollision, pTrap->GetHandle(), pTarget->GetHandle(), 0, true) != 0;
    }
    return bResult;
}
}   // namespace ns_TESTrapListener_contactPointAddedCallback

// @f4 0x140641510  shared/havok/TESTrapListener.cpp:751
namespace ns_TESTrapListener_onBodyRemovedSignalImpl {
// src: PC_PDB_2019 0x140641510
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

// src: Havok body and material layouts
class hknpBody {
public:
    hkTransformf m_transform;
    std::aligned_storage<48, 16>::type m_collisionState;
    uint16_t m_materialId;
    std::aligned_storage<16, 16>::type m_motionState;
};

class hknpMaterial {
public:
    std::aligned_storage<16, 8>::type m_surfaceProperties;
    uint8_t m_triggerType;
    std::aligned_storage<56, 8>::type m_responseProperties;
};

class hknpMaterialLibrary {
public:
    const hknpMaterial& getEntry(uint16_t id) const { return m_entries[id]; }

    std::aligned_storage<40, 8>::type m_libraryState;
    const hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: PC_PDB_2019 0x1416a52e0
class hkSignal {
public:
    hkBool unsubscribeInternal(void* object, const void* callback, int callbackSize);
};

template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal {
public:
    template <class Object, class Callback>
    bool hasSubscription(Object* object, Callback callback);

    void unsubscribe(void* object, void (*callback)(Arg1, Arg2)) {
        unsubscribeInternal(object, &callback, sizeof(callback));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventType {
    enum Enum { CONTACT };
};

class hknpWorld {
public:
    const hknpBody& getBody(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    const hknpMaterialLibrary* getMaterialLibrary() const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMaterialLibrary* library = m_materialLibrary;
        m_threadSafetyCheck.releaseReadAccess();
        return library;
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);

    std::aligned_storage<32, 8>::type m_worldObjectState;
    hknpBody* m_bodies;
    std::aligned_storage<1440, 8>::type m_simulationState;
    const hknpMaterialLibrary* m_materialLibrary;
    std::aligned_storage<192, 8>::type m_libraryAndDispatchState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

// src: PC_PDB_2019 0x140640ae0, 0x140641850, 0x1406426a0

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

namespace ActiveTriggers {
void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

struct TrapBodiesStorage {
    uint32_t capacity;
    union {
        hknpBodyId* heapBodies;
        uint32_t inlineBodies[2];
    };
};

struct TrapTriggerInfo {
    BSPointerHandle<TESObjectREFR> trigger;
    TrapBodiesStorage bodiesStorage;
    uint32_t bodyCount;
    uint64_t triggerState;

    int FindBody(hknpBodyId id) const {
        int found = -1;
        for (uint32_t index = 0; index < bodyCount && found == -1; ++index) {
            const uint32_t* bodies = bodiesStorage.inlineBodies;
            if ((bodiesStorage.capacity & 0x80000000) == 0)
                bodies = reinterpret_cast<const uint32_t*>(bodiesStorage.heapBodies);
            if (bodies[index] == id.value())
                found = index;
        }
        return found;
    }
};

class TrapTriggerInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const TrapTriggerInfo* begin() const {
        const auto* first = static_cast<const TrapTriggerInfo*>(data);
        if (!size)
            first = nullptr;
        return first;
    }

    const TrapTriggerInfo* end() const {
        if (!size)
            return nullptr;
        return static_cast<const TrapTriggerInfo*>(data) + size;
    }
};
}

extern ActiveTriggers::TrapTriggerInfoArray ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;


struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    explicit BSTObjectArenaScrapAlloc(uint32_t alignment) : allocationCount(0), alignment(alignment) {}

    void* Allocate(unsigned int bytes) const;

    uint32_t allocationCount;
    uint32_t alignment;
};

// src: PC_PDB_2019 0x1400ab100, 0x1403dded0
template <class T>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, int NodeSize, int Flags>
class BSTBTreePolicy : public Allocator {
public:
    struct Node {
        std::aligned_storage<32, 8>::type keys;
        Node* child;
        std::aligned_storage<64, 8>::type entries;
        uint32_t count;
    };

    BSTBTreePolicy() : Allocator(8), root(0), lastNode(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->child = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

    Node* root;
    Node* lastNode;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTBTreePolicy<ObjectRefHandle, ObjectRefHandle, BSTScrapSet<ObjectRefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> TriggerSet;

// src: PC_PDB_2019 0x140642cc0
struct RemoveBodyFromTrigger {
    const hknpBody& body;
};

template <class Callback>
struct TriggerVisitor {
    const Callback& callback;
};

void BSTBTreePolicy_IterateNode_BSPointerHandle(TriggerSet::Node* node, const void* visitor);
void BSTBTreePolicy_dtor_BSPointerHandle(TriggerSet* set);

// src: PC_PDB_2019 0x140641510
class TESTrapListener {
protected:
    virtual void onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641510
void TESTrapListener::onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID) {
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialLibrary* materials = apWorld->getMaterialLibrary();
    if (materials->getEntry(body.m_materialId).m_triggerType != 0) {
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::CONTACT, aBodyID);
        if (signal.hasSubscription(static_cast<void*>(0), ActiveTriggers::ContactEvent))
            signal.unsubscribe(0, ActiveTriggers::ContactEvent);
    }

    ActiveTriggers_TriggerDataLock.Lock();
    TriggerSet triggerSet;
    auto entry = ActiveTriggers_ActiveTriggersA.begin();
    const auto end = ActiveTriggers_ActiveTriggersA.end();
    for (; entry != end; ++entry) {
        if (entry->FindBody(aBodyID) != -1)
            triggerSet.SetAtImpl(entry->trigger, entry->trigger);
    }

    const RemoveBodyFromTrigger removeBody = {body};
    TriggerVisitor<RemoveBodyFromTrigger> visitor = {removeBody};
    if (triggerSet.root)
        BSTBTreePolicy_IterateNode_BSPointerHandle(triggerSet.root, &visitor);
    BSTBTreePolicy_dtor_BSPointerHandle(&triggerSet);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace ns_TESTrapListener_onBodyRemovedSignalImpl

// @f4 0x140641740  shared/havok/TESTrapListener.cpp:786
namespace ns_TESTrapListener_onBodyAddedSignalImpl {
struct hknpBodyId
{
    int m_serialAndIndex;
};


namespace hknpEventType
{
    enum Enum
    {
        kContactImpulse = 0
    };
}

namespace ActiveTriggers
{
    void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
}

template <class A, class B>
class hkSignal2
{
public:
    struct Slot;

    template <class T, class Fn>
    bool hasSubscription(T* object, Fn func);

    template <class Fn>
    Slot* subscribe(Fn func, const char* name);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};


struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags_m_storage;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned short m_materialId;
    unsigned short unk72;
    unsigned int unk74;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};


struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId bodyId)
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[bodyId.m_serialAndIndex];
    }

    const hknpMaterialPalette* getMaterialPalette()
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class hknpBSWorld : public hknpWorld
{
};

class bhkCollisionFilter
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long m_trapLayerMask;
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

class TESTrapListener
{
protected:
    virtual void onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641740
void TESTrapListener::onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID)
{
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialPalette* palette = apWorld->getMaterialPalette();
    if (palette->m_entries[body.m_materialId].m_triggerType != 0)
    {
        unsigned int filterInfo = body.m_collisionFilterInfo;
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContactImpulse, aBodyID);
        unsigned int layer = filterInfo & 0x7f;
        if ((BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->m_trapLayerMask & (1ULL << layer)) != 0)
        {
            if (!signal.hasSubscription<void>(0, &ActiveTriggers::ContactEvent))
            {
                signal.subscribe(&ActiveTriggers::ContactEvent, "TrapListener");
            }
        }
    }
}
}   // namespace ns_TESTrapListener_onBodyAddedSignalImpl

// @f4 0x140641850  shared/havok/TESTrapListener.cpp:298
namespace ns_ActiveTriggers_CompareTrapTriggerInfo {
struct TrapTriggerInfo
{
    uint32_t component1;
    uint32_t component2;
};

bool ActiveTriggers_CompareTrapTriggerInfo(const TrapTriggerInfo& arOne, const TrapTriggerInfo& arTwo)
{
    return (arOne.component2 == arTwo.component2)
        && (arOne.component1 == arTwo.component1);
}
}   // namespace ns_ActiveTriggers_CompareTrapTriggerInfo

// @f4 0x140642200  shared/havok/TESTrapListener.cpp:528
namespace ns_TESTrapListener_lambda_aa2890f4_operator_call {
struct Object;
struct Object2;
struct Actor;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct hknpClosestHitCollector;
struct Object9;

struct Object
{
    hknpClosestHitCollector* m0;
    Actor* m8;
};

struct Object2
{
    int m0;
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
    virtual unsigned char IsDead(unsigned char, int);
};

struct Object4
{
    int m0;
};

struct Object5
{
    uint8_t pad0[0x44];
    int m44;
    void* m48;
    uint8_t pad50[0x20];
    unsigned short m70;
    uint8_t pad72[0x16];
    void* m88;
};

struct Object6
{
    uint8_t pad0[0x150];
    Object7* m150;
    uint8_t pad158[0x538];
    unsigned char m690;
};

struct Object7
{
    uint8_t pad0[0x5e8];
    void* m5e8;
};

struct hknpClosestHitCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual unsigned char hasHit();
};

struct Object9
{
    uint8_t pad0[0x1a0];
    uint64_t m1a0[128];
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x2];
    int mc;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    float m28;
    uint8_t pad2c[0x4];
    void* m30;
};

extern Object9* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
unsigned char hkSignal2_hasSubscription(void*, int, void (*)());
void ActiveTriggers_ContactEvent();
void hknpThreadSafetyCheck_acquireReadAccess(void*) throw();
void hknpThreadSafetyCheck_releaseReadAccess(void*) throw();
void* hknpWorld_getEventSignal_hknpBodyId(Object6*, int, int);
void hknpWorld_getClosestPoints(Object6*, void*, Object5*, void*);
Object5* bhkNPCollisionObject_GetBody(void*);
Object4* bhkNPCollisionObject_GetBodyId(void*, void*);
Object6* bhkNPCollisionObject_AccessWorld(void*);
Object2* bhkNPCollisionObject_GetCollisionFilterInfo(void*, void*);
unsigned char bhkNPCollisionObject_HasInstance(void*);

struct ReadAccessGuard
{
    void* m0;
    ReadAccessGuard(void* p) : m0(p) { hknpThreadSafetyCheck_acquireReadAccess(m0); }
    ~ReadAccessGuard() { hknpThreadSafetyCheck_releaseReadAccess(m0); }
};

int TESTrapListener_lambda_aa2890f4_operator_call(Object* apArg1, void* apColObj)
{
    __int64 tmp;
    StackObj20 query;
    unsigned char result;
    Object2* result2;
    uint64_t value3;
    unsigned char result3;
    Object6* result4;
    Object4* result5;
    void* result6;
    unsigned char result7;
    Object5* result8;
    void* value10;
    void* value12;
    void* value14;
    unsigned char result12;
    result = bhkNPCollisionObject_HasInstance(apColObj);
    if (result != 0)
    {
        result2 = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &tmp);
        uint32_t layer = result2->m0 & 0x7f;
        value3 = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->m1a0[layer];
        result3 = apArg1->m8->IsDead(1, layer);
        if ((result3 != 0 && (0x100000000 & value3) != 0) || (value3 & 0x100) != 0)
        {
            result4 = bhkNPCollisionObject_AccessWorld(apColObj);
            result5 = bhkNPCollisionObject_GetBodyId(apColObj, &tmp);
            result6 = hknpWorld_getEventSignal_hknpBodyId(result4, 0, result5->m0);
            result7 = hkSignal2_hasSubscription(result6, 0, ActiveTriggers_ContactEvent);
            if (result7 != 0)
            {
                result8 = bhkNPCollisionObject_GetBody(apColObj);
                query.mc = 0;
                query.m10 = 0;
                query.m0 = 0;
                query.m18 = 0;
                query.m8 = 0xffff;
                query.m8 = result8->m70;
                query.mc = result8->m44;
                query.m10 = result8->m88;
                value10 = result8->m48;
                query.m30 = result8;
                query.m28 = 0.0f;
                query.m20 = value10;
                {
                    ReadAccessGuard guard(&result4->m690);
                    value12 = result4->m150->m5e8;
                }
                value14 = apArg1->m0;
                query.m0 = value12;
                hknpWorld_getClosestPoints(result4, &query, result8, value14);
            }
        }
    }
    result12 = apArg1->m0->hasHit();
    return (result12 != 0);
}
}   // namespace ns_TESTrapListener_lambda_aa2890f4_operator_call

// @f4 0x140642430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrapListener_lambda_ab145ef4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTrapListener_lambda_ab145ef4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTrapListener_lambda_ab145ef4_operator_call

// @f4 0x1406424b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrapListener_lambda_6557c2b7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESTrapListener_lambda_6557c2b7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESTrapListener_lambda_6557c2b7_operator_call

// @f4 0x140642540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrapListener_lambda_aaeaa437_operator_call {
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

bool TESTrapListener_lambda_aaeaa437_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTrapListener_lambda_aaeaa437_operator_call

// @f4 0x140642590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrapListener_lambda_aaeaa437_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTrapListener_lambda_aaeaa437_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESTrapListener_lambda_aaeaa437_helper_func_cdecl

// @f4 0x140642610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrapListener_lambda_637d7fad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESTrapListener_lambda_637d7fad_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTrapListener_lambda_637d7fad_operator_call

// @f4 0x140642630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrapListener_lambda_637d7fad_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESTrapListener_lambda_637d7fad_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTrapListener_lambda_637d7fad_helper_func_cdecl

// @f4 0x1406426a0  bscore/bstarrayalg.h:351
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add(const unsigned int& a_value);
	unsigned int AddUnique_hknpBodyId_BSTSmallArrayHeapAllocator_4(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray::AddUnique_hknpBodyId_BSTSmallArrayHeapAllocator_4(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add(a_value);
	return index;
}

// @f4 0x1406429c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ActiveTriggers {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<unsigned, 1> TriggerValues;
extern void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(TriggerValues*, const TriggerValues&) throw();
template<> inline TriggerValues::BSTSmallArray(const TriggerValues& other) throw()
{
    BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(this, other);
}

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<> template<>
// src: PC_PDB_2019 0x1406429c0
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::ConstructItems<const TrapTriggerInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const TrapTriggerInfo& aP0)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrapTriggerInfo(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ActiveTriggers

// @f4 0x140642a70  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// Element type: only the dword key at +0x60 is read.  src: reasoned layout
struct KeyedObject {
    uint8_t unk00[0x60];
    uint32_t key;
};

// src: reasoned name (index of the element whose key at +0x60 equals *key, in read order; -1 when absent)
int SegmentedPointerArray_IndexOfKey(SegmentedPointerArray* array, const uint32_t* key)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (((KeyedObject*)*current)->key == *key)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x140642b40  bscore/bstarrayalg.h:197
namespace ns_Find_ActiveTriggers {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned char triggerData[40];
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x140642b40
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool TriggerPredicate(const ActiveTriggers::TrapTriggerInfo&, const ActiveTriggers::TrapTriggerInfo&);
template unsigned Find<ActiveTriggers::TrapTriggerInfo, TriggerPredicate, BSTArrayHeapAllocator, ActiveTriggers::TrapTriggerInfo>(
    const BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>&, const ActiveTriggers::TrapTriggerInfo&, unsigned, TriggerPredicate&);
}   // namespace ns_Find_ActiveTriggers

// @f4 0x140642bb0  bscore/bstarrayalg.h:197
struct IdArray
{
    uint32_t capacityAndFlags;
    union
    {
        uint32_t* allocated;
        uint32_t inlineEntries[2];
    };
    uint32_t count;

};

uint32_t Find_hknpBodyId_4(const IdArray* array, const uint32_t& value, uint32_t start)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = start; index < array->count && found == uint32_t(-1); ++index)
    {
        const uint32_t* data = array->capacityAndFlags & 0x80000000u ? array->inlineEntries : array->allocated;
        if (data[index] == value)
            found = index;
    }
    return found;
}

// @f4 0x140642c10  bscore/bstarrayalg.h:220
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_hknpBodyId_BSTSmallArrayHeapAllocator_4_hknpBodyId(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}

// @f4 0x140642c70  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_BSPointerHandle(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_ForEach(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_BSPointerHandle(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x140642cc0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_BSPointerHandle {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if ((c & 0x3ff) == 0)
            DeleteThis();
        return c;
    }

    long m_uiRefCount;
};

class TESFileArray;
class TESObjectREFR
{
public:
    void* unk00;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    NiRefObject refCounted;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <unsigned int Index, unsigned int Age>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handleEntryIndex;
};



template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace ActiveTriggers
{
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arRefr);
}

struct Lambda
{
    const hknpBody* body;
};

struct Shim
{
    const Lambda* lambda;
};

struct SetNode
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > entries[8];
    SetNode* children[9];
    unsigned int count;
};

// src: PC_PDB_2019 0x140642cc0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_BSPointerHandle(const SetNode* apNode, const Shim& arFunctor)
{
    unsigned int count = apNode->count;
    if (count != 0)
    {
        SetNode* const* child = apNode->children;
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_BSPointerHandle(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const Lambda& lam = *arFunctor.lambda;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = *entry;
            NiPointer<TESObjectREFR> refr;
            refr.m_pObject = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, refr);
            ActiveTriggers::BodyLeftTrigger(*lam.body, refr);
            if (refr.m_pObject)
                refr.m_pObject->refCounted.DecRefCount();
            ++entry;
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_BSPointerHandle(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_BSPointerHandle

// @f4 0x140642da0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESTrapListener_lambda_aa2890f4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESTrapListener_lambda_aa2890f4_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4

// @f4 0x140642e80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_ctor

// @f4 0x140642ea0  bscore/BSTArray.inl:102
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener {

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const hknpBodyId* item) : item(item) {}
    const hknpBodyId& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const hknpBodyId* item;
};

// A BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> >.  src: PC_PDB_2019 0x140642ea0
class Unknown_Array {
public:
    hknpBodyId* GetData()
    {
        hknpBodyId* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<hknpBodyId*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }
    const hknpBodyId* GetData() const
    {
        const hknpBodyId* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const hknpBodyId*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown_Iterator begin() const
    {
        const hknpBodyId* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const hknpBodyId* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(hknpBodyId));
    }

    void Add(const hknpBodyId& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(hknpBodyId));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&GetData()[index]) hknpBodyId(item);
        }
    }

    // Copies aCopy.
    Unknown_Array* BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        hknpBodyId* heap;
        uint8_t local[4];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener

// @f4 0x140642fc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener_2 {
// The base constructor is not declared in BSTArray.h yet; call it here by its
// placeholder name as a free function taking the object pointer.
void BSTArrayBase_ctor(BSTArrayBase* base);

// A container whose first word is a sentinel index and whose element count is
// kept in an array base at offset 0x10.  src: reasoned name
struct IndexedArray {
    int index;              // +0x00
    uint32_t unk04;         // +0x04
    uint32_t unk08;         // +0x08
    uint32_t unk0c;         // +0x0c
    BSTArrayBase array;     // +0x10
};

IndexedArray* BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener_2(IndexedArray* self)
{
    self->index = 0x80000000;
    BSTArrayBase_ctor(&self->array);
    return self;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener_2

// @f4 0x140643030  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140643070  bscore/BSTSmallArray.inl:165
namespace ns_BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener {
void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(void* apThis);

void* BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener(void* apThis)
{
	BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener

// @f4 0x140643090  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener_2 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_hknpBodyId_1_ctor_TESTrapListener_2

// @f4 0x140643110  shared/havok/TESTrapListener.h:140
uint64_t ZoneEntry_ctor(uint64_t, uint64_t);

extern unsigned char TrapEntry_vftable[];

uint64_t TrapEntry_ctor(uint64_t self, uint64_t ahRef)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahRef);
    outputValue1 = value1;
    ZoneEntry_ctor(self, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TrapEntry_vftable);
    return self;
}

// @f4 0x140643140
namespace ns_ActiveTriggers_TrapTriggerInfo_ctor_TESTrapListener {
struct Arg1;
struct TrapTriggerInfo;

struct Member8_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	Member8_Arg1 k8;
	unsigned __int64 u20;
};

struct Member8_Object
{
	char data[0x18];
};

struct TrapTriggerInfo
{
	unsigned int u0;
	unsigned int u4;
	Member8_Object k8;
	unsigned __int64 u20;
};

void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(void*, void*);

TrapTriggerInfo* ActiveTriggers_TrapTriggerInfo_ctor_TESTrapListener(TrapTriggerInfo* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(&apThis->k8, &apArg1->k8);
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace ns_ActiveTriggers_TrapTriggerInfo_ctor_TESTrapListener

// @f4 0x140643180  shared/havok/TESTrapListener.cpp:243
namespace ns_ActiveTriggers_TrapTriggerInfo_ctor_BSPointerHandle {
uint64_t BSPrecisionTimer_GetTimer();
void BSTArrayBase_ctor(BSTArrayBase* base);

// Small-buffer allocator of a BSTSmallArray with 8 bytes of inline storage (bit 31 of capacity: inline in use).
struct SmallArrayAllocator
{
    uint32_t capacity;
    union
    {
        void* heap;
        char local[8];
    };

    void Init() { capacity = 0x80000000; }
};

struct SmallArray
{
    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

struct TrapTriggerInfo
{
    uint32_t key;
    uint32_t value;
    SmallArray items;
    uint64_t start;

    TrapTriggerInfo* ActiveTriggers_TrapTriggerInfo_ctor_BSPointerHandle(const uint32_t& entryKey, const uint32_t& entryValue);
};

TrapTriggerInfo* TrapTriggerInfo::ActiveTriggers_TrapTriggerInfo_ctor_BSPointerHandle(const uint32_t& ahTriggerRef, const uint32_t& ahHitRef)
{
    key = ahTriggerRef;
    value = ahHitRef;
    uint32_t* slot = &items.allocator.capacity;
    *slot = 0x80000000;
    BSTArrayBase_ctor(&items.base);
    start = BSPrecisionTimer_GetTimer();
    start = BSPrecisionTimer_GetTimer();
    return this;
}
}   // namespace ns_ActiveTriggers_TrapTriggerInfo_ctor_BSPointerHandle

// @f4 0x140643320  bscore/BSTArray.inl:155
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x140643320
// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::~BSTArray() (Shared/Havok/TESTrapListener.cpp):
// destroys the trigger infos (each frees its small array), frees the heap block, then the BSTArrayBase and
// BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

template class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1406433c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_dtor

// @f4 0x140643420  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140643540
namespace ns_BSTSmallArray_hknpBodyId_1_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_hknpBodyId_1_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_hknpBodyId_1_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_hknpBodyId_1_dtor

// @f4 0x140643590
namespace ns_ActiveTriggers_TrapTriggerInfo_dtor {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct TrapTriggerInfo
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Inner* inner);
void BSTArrayBase_dtor(uint32_t* value);

void ActiveTriggers_TrapTriggerInfo_dtor(TrapTriggerInfo* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        inner->value = 0;
    }
    BSTArrayBase_dtor(&inner->value);
}
}   // namespace ns_ActiveTriggers_TrapTriggerInfo_dtor

// @f4 0x1406435e0  shared/havok/TESTrapListener.cpp:426
namespace ns_ActiveTriggers_hknpBSSpecificBodiesCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void ActiveTriggers_hknpBSSpecificBodiesCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_ActiveTriggers_hknpBSSpecificBodiesCollector_operator_delete

// @f4 0x140643710  bscore/bstscrapset.h:125
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_fcd86065_operator_call {
// src: PC_PDB_2019 0x140643710
// BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>::SetForEachConstShimFunctor<<lambda_fcd86065518896d613a06576ac24d166>>::operator()

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }


struct RefrHandle { unsigned int m_bits; };

struct SmartPtr;

extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefrHandle& aHandle, SmartPtr& aOut);
    void ActiveTriggers_BodyLeftTrigger(hknpBody const& aBody, SmartPtr& aRef);
}

struct RefCounted
{
    void** m_vtable;
    volatile long m_refCount;
};
struct TESObjectREFR
{
    char m_pad[0x20];
    RefCounted m_refCounted;
};
struct SmartPtr
{
    TESObjectREFR* m_p;
    SmartPtr() : m_p(0) {}
    ~SmartPtr();
};
inline SmartPtr::~SmartPtr()
{
    if (m_p)
    {
        RefCounted* rc = &m_p->m_refCounted;
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0)
            ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
    }
}

struct BodyHolder { hknpBody* m_pBody; };

// Named functor type carrying the lambda tag in its decorated name.
template<class Lambda> struct SetForEachConstShimFunctor
{
    BodyHolder* m_pHolder;
    BSContainer::ForEachResult operator()(RefrHandle const& akKey, RefrHandle const&) const;
};

struct lambda_fcd86065518896d613a06576ac24d166 {};

template<class Lambda>
BSContainer::ForEachResult SetForEachConstShimFunctor<Lambda>::operator()(RefrHandle const& akKey, RefrHandle const&) const
{
    BodyHolder* holder = m_pHolder;
    RefrHandle key;
    key.m_bits = *(unsigned int const*)&akKey;
    SmartPtr sp;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, sp);
    ActiveTriggers_BodyLeftTrigger(*holder->m_pBody, sp);
    return BSContainer::kContinue;
}

// Force instantiation so the decorated name is emitted.
template struct SetForEachConstShimFunctor<lambda_fcd86065518896d613a06576ac24d166>;
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_fcd86065_operator_call

// @f4 0x140643780  shared/havok/TESTrapListener.cpp:316
namespace ns_ActiveTriggers_RemoveFoundTrigger_operator_call {
struct SmartPtr {
    void* ptr;
};

struct TrapTriggerInfo {
    uint32_t hTriggerRef;
    uint32_t hHitRef;
    uint8_t pad08[24];
    uint32_t timer;
};

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* key, SmartPtr* result);
void TESObjectREFR_Events_SendTriggerLeave(const SmartPtr& hit, const SmartPtr& trigger);

namespace ActiveTriggers {
struct RemoveFoundTrigger {
    uint32_t hRemoveTrigger;

    // src: PC_PDB_2019 0x140643780
    int operator()(const TrapTriggerInfo& arOne, bool& arbDelete);
};
}

int ActiveTriggers::RemoveFoundTrigger::operator()(const TrapTriggerInfo& arOne, bool& arbDelete)
{
    SmartPtr sphitref;
    SmartPtr sptrigger;
    bool equal = (arOne.hTriggerRef == hRemoveTrigger);
    arbDelete = equal;
    if (equal == true) {
        sphitref.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&arOne.hTriggerRef, &sphitref);
        sptrigger.ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&arOne.hHitRef, &sptrigger);

        if (sphitref.ptr != 0 && sptrigger.ptr != 0)
            TESObjectREFR_Events_SendTriggerLeave(sphitref, sptrigger);

        if (sptrigger.ptr != 0) {
            NiRefObject* target = (NiRefObject*)((uint8_t*)sptrigger.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->m_uiRefCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->DeleteThis();
        }

        if (sphitref.ptr != 0) {
            NiRefObject* target = (NiRefObject*)((uint8_t*)sphitref.ptr + 0x20);
            if ((_InterlockedExchangeAdd(&target->m_uiRefCount, (long)-1) - 1) & 0x3ff)
                ;
            else
                target->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_ActiveTriggers_RemoveFoundTrigger_operator_call

// @f4 0x140643840
namespace ns_TESTrapListener_scalar_deleting_dtor {
struct ZoneTarget;

struct TESTrapListener
{
    const void* zoneListenerVtable;
    ZoneTarget* activeTargets;
    const void* trapListenerVtable;
};

extern const void* TESTrapListener_vftable_BGSZoneTargetListener[];
extern const void* TESTrapListener_vftable_bhkTrapListener[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSZoneTargetListener_dtor(TESTrapListener* listener);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

TESTrapListener* TESTrapListener_scalar_deleting_dtor(TESTrapListener* listener, uint32_t flags)
{
    listener->zoneListenerVtable = TESTrapListener_vftable_BGSZoneTargetListener;
    listener->trapListenerVtable = TESTrapListener_vftable_bhkTrapListener;
    BGSZoneTargetListener_dtor(listener);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, listener, false);
    }
    return listener;
}
}   // namespace ns_TESTrapListener_scalar_deleting_dtor

// @f4 0x1406438b0
namespace ns_TrapEntry_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ZoneEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TrapEntry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ZoneEntry_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TrapEntry_scalar_deleting_dtor

// @f4 0x140643910
namespace ns_ActiveTriggers_TrapTriggerInfo_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallPointerAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

// Heap object holding a small pointer array.
struct TrapTriggerInfo
{
    void* owner;
    SmallPointerArray items;  // 0x08

    TrapTriggerInfo* ActiveTriggers_TrapTriggerInfo_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
TrapTriggerInfo* TrapTriggerInfo::ActiveTriggers_TrapTriggerInfo_scalar_deleting_dtor(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_ActiveTriggers_TrapTriggerInfo_scalar_deleting_dtor

// @f4 0x1406439a0
namespace ns_ActiveTriggers_hknpBSSpecificBodiesCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * ActiveTriggers_hknpBSSpecificBodiesCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace ns_ActiveTriggers_hknpBSSpecificBodiesCollector_scalar_deleting_dtor

// @f4 0x1406439e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Add {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];

struct EntryTail {
    uint32_t unk00;
    uint32_t unk04;
};

struct TrapTriggerInfo {
    uint32_t id;
    uint32_t value;
    char unk08[0x18];
    uint64_t extra;
};

void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(void* dest, const void* src);

class EntryArray {
public:
    uint32_t Add(const TrapTriggerInfo& src);

    TrapTriggerInfo* items;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase array;
};

uint32_t EntryArray::Add(const TrapTriggerInfo& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = array.AddUninitialized(functor, capacity, 0x28);
    *(void**)&functor = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        TrapTriggerInfo* entry = &items[index];
        if (entry) {
            entry->id = aValue.id;
            entry->value = aValue.value;
            BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_ctor_TESTrapListener(&entry->unk08, &aValue.unk08);
            entry->extra = aValue.extra;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Add

// @f4 0x140643a80  bscore/BSTArray.inl:584
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Add

// @f4 0x140643b00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActiveTriggers {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveTriggers_TrapTriggerInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ActiveTriggers

// @f4 0x140643b40  bscore/BSTArray.inl:731
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_AddUninitialized

// @f4 0x140643b80  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140643bf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Clear {
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    unsigned int pad04;
    void* buffer;                       // heap block, or the inline storage
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();          // BSTArrayBase::~BSTArrayBase

struct SmallArray {
    BSTSmallArrayHeapAllocatorCore core;    // 0x00
    BSTArrayBase base;                      // 0x10
    uint32_t pad14;

    ~SmallArray() throw()
    {
        void* data = core.uiUsingInternalBuffer ? (void*)&core.buffer : core.buffer;
        if (data)
        {
            core.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct TrapTriggerInfo {
    uint64_t handle;                    // 0x00
    SmallArray triggers;      // 0x08
    uint64_t pad20;
};

struct TrapTriggerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140643bf0
void TrapTriggerArray::Clear(bool abFreeMemory)
{
    TrapTriggerInfo* items = (TrapTriggerInfo*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            TrapTriggerInfo* it = items;
            for (size_t remaining = count; remaining; --remaining, ++it)
                it->triggers.~SmallArray();
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140643c90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Clear {
// BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray {
    void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_Clear

// @f4 0x140643cd0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140643e20  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140643eb0  shared/havok/TESTrapListener.h:201
namespace ns_TESTrapListener_CreateZoneEntry {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


struct Handle {
    uint32_t value;
    Handle(const Handle& o) : value(o.value) {}
};

class TrapBase_ZoneEntry_ctor {
public:
    TrapBase_ZoneEntry_ctor(Handle handle, hknpBodyId flags) throw();
    virtual ~TrapBase_ZoneEntry_ctor();
    char pad08[0x28 - 0x8];
};

class TrapEntry : public TrapBase_ZoneEntry_ctor {
public:
    TrapEntry(Handle handle, hknpBodyId flags) throw() : TrapBase_ZoneEntry_ctor(handle, flags) {}
    virtual ~TrapEntry();
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

// src: RTTI (TESTrapListener, virtual slot 1)
class TESTrapListener {
public:
    virtual void Unknown000();
    TrapEntry* CreateZoneEntry(const Handle* handle, hknpBodyId flags);
};

TrapEntry* TESTrapListener::CreateZoneEntry(const Handle* ahRef, hknpBodyId aBodyId)
{
    return new TrapEntry(*ahRef, aBodyId);
}
}   // namespace ns_TESTrapListener_CreateZoneEntry

// @f4 0x140643f40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ActiveTriggers {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<4>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<>
// src: PC_PDB_2019 0x140643f40
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~TrapTriggerInfo();
}
}   // namespace ns_BSTArray_DestructItems_ActiveTriggers

// @f4 0x140643fd0  bscore/BSPrecisionTimer.h:65
// src: reasoned name — seconds-per-tick scale factor.
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;

// src: reasoned name — reads the performance counter.
extern "C" int64_t BSPrecisionTimer_GetTimer() throw();

struct BSPrecisionTimeStamp
{
    int64_t iTimeStamp;                     // 0x00
    float ElapsedTime();
};

float BSPrecisionTimeStamp::ElapsedTime()
{
    float scale = BSPrecisionTimer_fFrequencyMSRecip;
    int64_t now = BSPrecisionTimer_GetTimer();
    return (float)(now - iTimeStamp) * scale;
}

// @f4 0x1406440d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, aiReserveSize, 0x4);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_InitialReserve

// @f4 0x140644110  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_MoveItems {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ActiveTriggers_TrapTriggerInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x140644140  bscore/BSTArray.inl:1478
namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_MoveItems {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_MoveItems(Array* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, aiDestIndex, aiSrcIndex, aiCount, 4);
}
}   // namespace ns_BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_MoveItems

// @f4 0x140644210  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Remove {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<4>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

extern void BSTArray_DestructItems_ActiveTriggers(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140644210
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~TrapTriggerInfo();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_ActiveTriggers(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(TrapTriggerInfo));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Remove

// @f4 0x1406442e0  bscore/BSTArray.inl:1076
extern void BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveAt(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_Remove(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}

// @f4 0x140644370  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
extern void BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_uint(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(uint8_t** self, uint8_t** outIt, uint8_t* const* aWhere)
{
    ptrdiff_t idx = (*aWhere - *self) / 40;
    BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_uint(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140644400  bscore/BSTArray.inl:1146
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_uint {
struct StringBuffer;
struct Record
{
    void* key;
    uint32_t stringFlags;
    StringBuffer* string;
    void* values;
    uint32_t valueCapacity;
    uint32_t valueCount;
};

struct RecordArray
{
    Record* records;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void BSTArray_DestructItems_ActiveTriggers(RecordArray* array, uint32_t index, uint32_t count);
void BSTArrayBase_MoveItems(uint32_t* size, Record* records, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_uint(RecordArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t following = array->count - aiIndex - aiHowMany;
    const uint32_t moveCount = following < aiHowMany ? following : aiHowMany;
    BSTArray_DestructItems_ActiveTriggers(array, aiIndex, aiHowMany);
    BSTArrayBase_MoveItems(&array->count, array->records, aiIndex, array->count - moveCount, moveCount, sizeof(Record));
    array->count -= aiHowMany;
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140644480  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}

// @f4 0x1406444e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140644560  shared/havok/TESTrapListener.cpp:431
struct FormatState {
    uint8_t unk00[0x90];
    void* formatter;
};

struct FormatArg {
    uint8_t unk00[0x40];
    uint32_t data;
};

extern "C" int Find_hknpBody_lambda_3510f43e_BSTObjectArenaScrapAlloc_hknpBodyId_32(void* formatter, void* arg, uint32_t* outCode);
extern "C" void hknpAnyHitCollector_addHit(FormatState* state, void* arg);

void ActiveTriggers_hknpBSSpecificBodiesCollector_addHit(FormatState* state, void* arg)
{
    uint32_t code;
    if (Find_hknpBody_lambda_3510f43e_BSTObjectArenaScrapAlloc_hknpBodyId_32(state->formatter, (uint8_t*)arg + 0x40, &code) != -1)
        hknpAnyHitCollector_addHit(state, arg);
}

// @f4 0x1406445f0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x140644660  bshavok/bhkWorld.h:868
namespace ns_bhkTrapListener_contactPointAddedCallback {
class bhkTrapListener;

bool bhkTrapListener_contactPointAddedCallback(const bhkTrapListener*)
{
    return false;
}
}   // namespace ns_bhkTrapListener_contactPointAddedCallback

// @f4 0x140644670  bshavok/bhkWorld.h:869
namespace ns_bhkTrapListener_contactPointRemovedCallback {
class bhkTrapListener;

bool bhkTrapListener_contactPointRemovedCallback(const bhkTrapListener*)
{
    return false;
}
}   // namespace ns_bhkTrapListener_contactPointRemovedCallback

// @f4 0x140644680  bscore/BSTArray.inl:308
namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 5) * 8);
	return apArg1;
}
}   // namespace ns_BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_end

// @f4 0x1406446b0  bscore/BSTArray.inl:297
struct Cls {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint32_t size;
};

extern "C" void** BSTArray_hknpBodyId_BSTSmallArrayHeapAllocator_4_end(Cls* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* target;
    if (self->flags & 0x80000000U) {
        target = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        target = self->data;
    }
    *result = static_cast<uint8_t*>(target) + (static_cast<uint64_t>(count) << 2);
    return result;
}

// @f4 0x1406446f0  bscore/BSTObjectArena.h:551
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}

// @f4 0x140644730  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:52
namespace ns_hknpQueryFilterData_setFromBody {
struct hknpBody;
struct hknpQueryFilterData;

struct hknpBody
{
	char pad00[0x44];
	unsigned int m_collisionFilterInfo;
	char pad48[0x28];
	unsigned short m_materialId;
	char pad72[0x16];
	unsigned __int64 m_userData;
};

struct hknpQueryFilterData
{
	unsigned short m_materialId;
	char pad02[0x2];
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
    void setFromBody(const hknpBody& apArg1);
};

void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
	m_materialId = (unsigned short)body.m_materialId;
	m_collisionFilterInfo = body.m_collisionFilterInfo;
	unsigned __int64 u882 = body.m_userData;
	m_userData = u882;
}
}   // namespace ns_hknpQueryFilterData_setFromBody

// @f4 0x1429d9d80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener

// @f4 0x1429d9db0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrapListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9dc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener

// @f4 0x1429d9dd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener

// @f4 0x1429d9de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener

// @f4 0x1429d9df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener

// @f4 0x1429d9e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener

// @f4 0x1429d9e10  shared/havok/TESTrapListener.cpp:264
extern unsigned char ActiveTriggers_ActiveTriggersA[];
extern unsigned char ActiveTriggers_ActiveTriggersA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ActiveTriggers_ActiveTriggersA();

void init_ActiveTriggers_ActiveTriggersA()
{
    BSTArrayHeapAllocator_ctor(ActiveTriggers_ActiveTriggersA);
    BSTArrayBase_ctor(ActiveTriggers_ActiveTriggersA_iSize);
    atexit_atonexit(atexit_ActiveTriggers_ActiveTriggersA);
}

// @f4 0x1429d9e40  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESTrapListener {
extern uint8_t atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSAttachTechniques_AttachTechniqueM_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESTrapListener

// @f4 0x1429d9e50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float real_41700000;
extern float DEG_15_TESTrapListener;

void init_DEG_15_TESTrapListener()
{
	DEG_15_TESTrapListener = real_41700000 * DEG_1_TESTrapListener;
}
}   // namespace ns_init_DEG_15_TESTrapListener

// @f4 0x1429d9e70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESTrapListener {
extern float DEG_TO_RAD_TESTrapListener;
extern float DEG_1_TESTrapListener;

void init_DEG_1_TESTrapListener()
{
    DEG_1_TESTrapListener = DEG_TO_RAD_TESTrapListener;
}
}   // namespace ns_init_DEG_1_TESTrapListener

// @f4 0x1429d9e90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESTrapListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTrapListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESTrapListener, 0);
}

// @f4 0x1429d9ea0  shared/havok/TESTrapListener.cpp:267
namespace ns_init_ActiveTriggers_TriggerDataLock {
extern int ActiveTriggers_TriggerDataLock_uiLockCount;

void init_ActiveTriggers_TriggerDataLock()
{
    ActiveTriggers_TriggerDataLock_uiLockCount = 0;
}
}   // namespace ns_init_ActiveTriggers_TriggerDataLock

// @f4 0x1429d9eb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrapListener {
extern float fHk2BSScaleSC_TESTrapListener;
extern float fBS2HkScaleSC_TESTrapListener;

float init_bhkConvert_fBS2HkScaleSC_TESTrapListener()
{
    fBS2HkScaleSC_TESTrapListener = 1.0f / fHk2BSScaleSC_TESTrapListener;
    return 1.0f / fHk2BSScaleSC_TESTrapListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrapListener

// @f4 0x1429d9ed0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener {
extern float DEG_15_TESTrapListener;
extern float fMaxAngleToConsiderForwardC_TESTrapListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener()
{
    fMaxAngleToConsiderForwardC_TESTrapListener = DEG_15_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener

// @f4 0x1429d9ef0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float fSmallAngleS_TESTrapListener;

void init_Movement_Constants_fSmallAngleS_TESTrapListener()
{
    fSmallAngleS_TESTrapListener = DEG_1_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTrapListener

// @f4 0x1429d9f10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float fSmallAngleSpeedS_TESTrapListener;

void init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener()
{
    fSmallAngleSpeedS_TESTrapListener = DEG_1_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener

// @f4 0x1429da010  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrapListener {
extern float fBS2HkScaleSC_TESTrapListener;
extern float vBS2HkScaleSC_TESTrapListener;
extern float vBS2HkScaleSC_m128_f32_1_TESTrapListener;
extern float vBS2HkScaleSC_m128_f32_2_TESTrapListener;

void init_bhkConvert_vBS2HkScaleSC_TESTrapListener()
{
	vBS2HkScaleSC_TESTrapListener = fBS2HkScaleSC_TESTrapListener;
	vBS2HkScaleSC_m128_f32_1_TESTrapListener = fBS2HkScaleSC_TESTrapListener;
	vBS2HkScaleSC_m128_f32_2_TESTrapListener = fBS2HkScaleSC_TESTrapListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrapListener

// @f4 0x1429da040  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrapListener {
extern float fHk2BSScaleSC_TESTrapListener;
extern float vHk2BSScaleSC_TESTrapListener;
extern float vHk2BSScaleSC_m128_f32_1_TESTrapListener;
extern float vHk2BSScaleSC_m128_f32_2_TESTrapListener;

void init_bhkConvert_vHk2BSScaleSC_TESTrapListener()
{
	vHk2BSScaleSC_TESTrapListener = fHk2BSScaleSC_TESTrapListener;
	vHk2BSScaleSC_m128_f32_1_TESTrapListener = fHk2BSScaleSC_TESTrapListener;
	vHk2BSScaleSC_m128_f32_2_TESTrapListener = fHk2BSScaleSC_TESTrapListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrapListener

// @f4 0x142b70690
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct NiRefObject {
    virtual void v0();
    virtual void Destroy();
    long m_uiRefCount;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    NiRefObject* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot BSTSingletonSDMBase_pinstanceS_Pathing;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        NiRefObject* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->m_uiRefCount) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener

// @f4 0x142b706f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrapListener

// @f4 0x142b70700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrapListener

// @f4 0x142b70710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrapListener

// @f4 0x142b70720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrapListener

// @f4 0x142b70730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrapListener

// @f4 0x142b70740
namespace ns_atexit_ActiveTriggers_ActiveTriggersA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActiveTriggers_ActiveTriggersA;
void BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_dtor(void *object);

void atexit_ActiveTriggers_ActiveTriggersA() { BSTArray_ActiveTriggers_TrapTriggerInfo_BSTArrayHeapAllocator_dtor(&ActiveTriggers_ActiveTriggersA); }
}   // namespace ns_atexit_ActiveTriggers_ActiveTriggersA

// @f4 0x142b70750
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_TESTrapListener;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_TESTrapListener); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener
