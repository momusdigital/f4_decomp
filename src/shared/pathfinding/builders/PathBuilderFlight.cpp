// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <algorithm>
#include <type_traits>
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "Setting.h"
#include "shared/Point3.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/NiQuaternion.h"
#include "types/PathingRequestFly.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x14079b400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathBuilderFlight_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathBuilderFlight_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathBuilderFlight_lambda_3917b636_operator_call

// @f4 0x14079b450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathBuilderFlight_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathBuilderFlight_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PathBuilderFlight_lambda_4b841932_operator_call

// @f4 0x14079b4b0  game/ai/AIProcess.h:1380
namespace ns_PathBuilderFlight_lambda_29b99ba2_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PathBuilderFlight_lambda_29b99ba2_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_29b99ba2_operator_call

// @f4 0x14079b4e0  game/ai/AIProcess.h:1395
namespace ns_PathBuilderFlight_lambda_214aefa3_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PathBuilderFlight_lambda_214aefa3_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_214aefa3_operator_call

// @f4 0x1407a1010  shared/pathfinding/builders/PathBuilderFlight.cpp:1574
extern "C" void* BSPathingLocation_GetCell(void* self);

struct Cls {
    uint8_t unk00[0x10];
};

extern "C" bool PathBuilderFlight_GetMaximumHeightAtLocation(Cls* self, void* arLocation, float afRadius, void* afOutHeight)
{
    void* r = BSPathingLocation_GetCell(&self->unk00[0x10]);
    RefCounted* rbx = *reinterpret_cast<RefCounted**>(r);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    void* local = nullptr;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*, void**)>(vtbl[6])(rbx, &local);
    void* rcx = local;
    void** vtbl2 = *reinterpret_cast<void***>(rcx);
    bool result = reinterpret_cast<bool(*)(void*, void*, float, void*)>(vtbl2[2])(rcx, arLocation, afRadius, afOutHeight);
    RefCounted* rcx2 = static_cast<RefCounted*>(local);
    if (rcx2 != nullptr) {
        if (_InterlockedDecrement(&rcx2->refCount) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rcx2);
            reinterpret_cast<void(*)(void*, int)>(vtbl3[3])(rcx2, 1);
        }
    }
    if (_InterlockedDecrement(&rbx->refCount) == 0) {
        void** vtbl4 = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl4[0])(rbx, 1);
    }
    return result;
}

// @f4 0x1407a13b0  shared/pathfinding/builders/PathBuilderFlight.cpp:1643
namespace ns_PathBuilderFlight_SmoothPositions {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point) {
        x=point.x;
        y=point.y;
        z=point.z;
        return *this;
    }
    float x, y, z;
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class RefCountPolicy> class BSTSmartPointer {
public:
    T* pPtr;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
namespace PathBuilderFlight {
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
}
// src: PC_PDB_2019 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA) {
    unsigned int count=arPositionsA.size;
    if (count<=2)
        return;
    const char* request=reinterpret_cast<const char*>(aspRequest.pPtr);
    const NiPoint3 destPos=*reinterpret_cast<const NiPoint3*>(request+0x58);
    const float startHeight=*reinterpret_cast<const float*>(request+0x18);
    if (destPos.z>=startHeight)
        return;
    for (unsigned int index=count-1; index>0; --index) {
        NiPoint3 position=arPositionsA[index];
        const NiPoint3& next=index==arPositionsA.size-1 ? destPos : arPositionsA[index+1];
        if (next.z>position.z) {
            position.z=(next.z+arPositionsA[index-1].z)*0.5f;
            arPositionsA[index]=position;
        }
    }
}
}   // namespace ns_PathBuilderFlight_SmoothPositions

// @f4 0x1407a1a70  shared/pathfinding/builders/PathBuilderFlight.cpp:198
namespace ns_PathBuilderFlight_GetMaxSpeeds {
struct QueryData {
    uint32_t queryState[28];
};


struct ShapeQuery;
typedef bool (*ReadShape)(ShapeQuery*, QueryData&);

struct ShapeQuery {
    struct Dispatch {
        void (*baseOperations[10])();
        ReadShape readShape;
    };
    const Dispatch* dispatch;
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleState;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&handleState, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    std::aligned_storage<0x1a, 2>::type formState;
    uint8_t cFormType;
    NiRefObject reference;
};

struct ObjectPtr {
    TESObjectREFR* object;

    void Release() const { object->reference.Release(); }
};

struct Actor : TESObjectREFR {
    std::aligned_storage<0xf8, 8>::type actorState;
    ShapeQuery shape;
};

struct IMovementParameters {
    virtual ~IMovementParameters();
    virtual float GetScale();
};

struct PathingRequestFly {
    uint64_t queryState[32];
    IMovementParameters* spDefaultParameters;
    uint64_t handleState[7];
    uint32_t hRef;
};

struct ActorQuery {
    PathingRequestFly* state;
    void PathBuilderFlight_GetMaxSpeeds(float& height, float& offset);
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, ObjectPtr* reference);
float IMovementState_GetMaxSpeed(ShapeQuery*);
float IMovementState_DenormalizeSpeed(ShapeQuery*, float scale);
void IMovementState_GetMaxRotationSpeed(ShapeQuery*, const QueryData& data, Point3& result);

void ActorQuery::PathBuilderFlight_GetMaxSpeeds(float& arfMaxSpeed, float& arfMaxTurnSpeed)
{
    arfMaxSpeed = 0.0f;
    arfMaxTurnSpeed = 0.0f;
    ObjectPtr reference = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&state->hRef, &reference);
    Actor* actor = 0;
    if (reference.object) {
        ObjectPtr retained = reference;
        IMovementParameters* settings = state->spDefaultParameters;
        if (retained.object->cFormType == 0x41)
            actor = static_cast<Actor*>(retained.object);
        ShapeQuery* shape = &actor->shape;
        const float actorHeight = settings ? IMovementState_DenormalizeSpeed(shape, settings->GetScale())
                                           : IMovementState_GetMaxSpeed(shape);

        QueryData maxSpeeds;
        std::fill_n(maxSpeeds.queryState, 28, 0u);
        const ShapeQuery::Dispatch* dispatch = shape->dispatch;
        arfMaxSpeed = actorHeight;
        dispatch->readShape(shape, maxSpeeds);
        Point3 maxRotationSpeed;
        IMovementState_GetMaxRotationSpeed(shape, maxSpeeds, maxRotationSpeed);
        arfMaxTurnSpeed = maxRotationSpeed.z;
        retained.Release();
    }
}
}   // namespace ns_PathBuilderFlight_GetMaxSpeeds

// @f4 0x1407a1ba0  shared/pathfinding/builders/PathBuilderFlight.cpp:249
namespace ns_PathBuilderFlight_AddAvoidNodesForLandingActors {


template <class Interface>
class BSPointerHandleSmartPointer;

class BSPathingAvoidNodeArray;

template <class T>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }

    T* end() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }

    template <class Functor>
    void ForEach(Functor&& arFunctor) {
        T* pIter = begin();
        T* pEnd = end();
        for (; pIter != pEnd; ++pIter) {
            T handle = *pIter;
            if (arFunctor(handle) != 1) {
                break;
            }
        }
    }
};

struct ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ActorHandleArray<uint32_t> highActorHandles;
};

struct LandingActorFunctor {
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& ref;
    BSPathingAvoidNodeArray& avoidNodes;

    LandingActorFunctor(
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
        BSPathingAvoidNodeArray& arAvoidNodeA)
        : ref(arspRef), avoidNodes(arAvoidNodeA) {}

    uint32_t operator()(uint32_t& arHandle) const;
};

extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" uint32_t PathBuilderFlight_lambda_1db7676f_operator_call(const LandingActorFunctor* apFunctor, uint32_t* apHandle);

inline uint32_t LandingActorFunctor::operator()(uint32_t& arHandle) const {
    return PathBuilderFlight_lambda_1db7676f_operator_call(this, &arHandle);
}

namespace PathBuilderFlight {
// src: PC_PDB_2019 0x1407a1ba0
void AddAvoidNodesForLandingActors(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
    BSPathingAvoidNodeArray& arAvoidNodeA) {
    ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    pLists->highActorHandles.ForEach(LandingActorFunctor(arspRef, arAvoidNodeA));
}
}
}   // namespace ns_PathBuilderFlight_AddAvoidNodesForLandingActors

// @f4 0x1407a2000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathBuilderFlight_lambda_14507834_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathBuilderFlight_lambda_14507834_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathBuilderFlight_lambda_14507834_operator_call

// @f4 0x1407a2080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathBuilderFlight_lambda_465b419e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathBuilderFlight_lambda_465b419e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathBuilderFlight_lambda_465b419e_operator_call

// @f4 0x1407a2110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathBuilderFlight_lambda_9a35fde6_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PathBuilderFlight_lambda_9a35fde6_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PathBuilderFlight_lambda_9a35fde6_operator_call

// @f4 0x1407a2160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathBuilderFlight_lambda_9a35fde6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathBuilderFlight_lambda_9a35fde6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PathBuilderFlight_lambda_9a35fde6_helper_func_cdecl

// @f4 0x1407a21e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathBuilderFlight_lambda_5683a629_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathBuilderFlight_lambda_5683a629_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathBuilderFlight_lambda_5683a629_operator_call

// @f4 0x1407a2200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathBuilderFlight_lambda_5683a629_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathBuilderFlight_lambda_5683a629_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathBuilderFlight_lambda_5683a629_helper_func_cdecl

// @f4 0x1407a2270  game/ai/AIProcess.h:1441
namespace ns_PathBuilderFlight_lambda_16c74d9f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PathBuilderFlight_lambda_16c74d9f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_16c74d9f_operator_call

// @f4 0x1407a22b0  game/ai/AIProcess.h:1453
namespace ns_PathBuilderFlight_lambda_625ab797_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PathBuilderFlight_lambda_625ab797_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_625ab797_operator_call

// @f4 0x1407a22f0  game/ai/AIProcess.h:1441
namespace ns_PathBuilderFlight_lambda_db265b39_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PathBuilderFlight_lambda_db265b39_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_db265b39_operator_call

// @f4 0x1407a23a0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_PathBuilderFlight {
// src: PC_PDB_2019 0x1407a23a0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(NiPoint3 const& aOther) : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(NiPoint3 aPosition, float aRadius, float aHeight)
        : position(aPosition), fRadius(aRadius), fHeight(aHeight), uiFlags(0) {}

    NiPoint3 position;   // 0x00
    NiPoint3 normal;     // 0x0c
    float fRadius;       // 0x18
    float fHeight;       // 0x1c
    uint32_t uiFlags;    // 0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A, class B, class C>
    void ConstructItem(uint32_t index, A aP0, B aP1, C aP2)
    {
        T* pEntry = static_cast<T*>(data) + index;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1))
            ConstructItem(index, aP0, aP1, aP2);
        return index;
    }

    BSTArrayBase base;  // 0x10
};

template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3, float, float>(NiPoint3, float, float);
}   // namespace ns_BSTArray_Add_PathBuilderFlight

// @f4 0x1407a2450  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_PathBuilderFlight {
// src: PC_PDB_2019 0x1407a2450
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::ConstructItems<PathBuilderFlight::ActionInfo const&>
// (Shared/Pathfinding/Builders/PathBuilderFlight.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};


class TESIdleForm;

namespace PathBuilderFlight {
class ActionInfo {
public:
    const TESIdleForm* pIdle;
    NiPoint3 Translation;
    NiQuaternion Rotation;
    float fDuration;
    float fAverageSpeed;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::ConstructItems<const PathBuilderFlight::ActionInfo&>(unsigned int, unsigned int, const PathBuilderFlight::ActionInfo&);
}   // namespace ns_BSTArray_ConstructItems_PathBuilderFlight

// @f4 0x1407a2650  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_BSPathingAvoidNode_PathBuilderFlight {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x1407a2650
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, float, float>(
    unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingAvoidNode_PathBuilderFlight

// @f4 0x1407a27b0  bscore/BSTArray.h:712
class Visitor
{
public:
    uint32_t PathBuilderFlight_lambda_1db7676f_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_1db7676f(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_1db7676f(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->PathBuilderFlight_lambda_1db7676f_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1407a2830  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFly {
class PathingRequestFly;
class PathBuilderFlight
{
public:
    class PathBuilderFlyPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFly

// @f4 0x1407a28f0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyAction {
void* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(void* table, void* nodes, unsigned int hash, unsigned int* key, void** value, void* slot);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(void* table);

// One node of the pathing factory's class map.
struct PathBuilderFactoryNode {
    unsigned int key;
    void* value;
    PathBuilderFactoryNode* next;
};

// Open bucket table whose 64 nodes are stored inline in the object.
class PathBuilderFactoryTable {
public:
    unsigned int unk00;
    unsigned int bucketCount;
    unsigned int freeCount;
    unsigned int unk0C;
    PathBuilderFactoryNode* sentinel;
    PathBuilderFactoryNode nodes[64];
    PathBuilderFactoryNode* nodesPtr;
};

class PathingFactoryManager {
public:
    BSSpinLock lock;
    PathBuilderFactoryTable table;
};

// Vtable of AutoRegisterPathBuilderFactory<PathingRequestFlyAction,
// PathBuilderFlight::PathBuilderFlyActionPath>.  src: RTTI
extern char AutoRegisterPathBuilderFactory_vftable_PathingRequestFlyAction;

__forceinline bool InsertWithGrow(PathBuilderFactoryTable* table, unsigned int hash, unsigned int* key, void** value)
{
    bool slot;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(table, table->nodesPtr, hash, key, value, &slot))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(table);
    }
    return true;
}

// Installs the fly-action path-builder factory vtable and registers the class id
// with the pathing factory manager's class map.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyAction, PathBuilderFlight::PathBuilderFlyActionPath>)
void* RegisterFlyActionPathBuilderFactory(void* object, unsigned int aIdentifier)
{
    unsigned int hashKey = aIdentifier;
    *(void**)object = &AutoRegisterPathBuilderFactory_vftable_PathingRequestFlyAction;
    void* self = object;
    PathingFactoryManager* manager = (PathingFactoryManager*)BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
    PathBuilderFactoryTable* table = &manager->table;
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, hashKey, 0);
    InsertWithGrow(table, hash, &aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyAction

// @f4 0x1407a29b0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyHover {
class PathingRequestFlyHover;
class PathBuilderFlight
{
public:
    class PathBuilderFlyHoverPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyHover

// @f4 0x1407a2a70  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyLand {
class PathingRequestFlyLand;
class PathBuilderFlight
{
public:
    class PathBuilderFlyLandPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyLand

// @f4 0x1407a2b30  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyOrbit {
class PathingRequestFlyOrbit;
class PathBuilderFlight
{
public:
    class PathBuilderFlyOrbitPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyOrbit

// @f4 0x1407a2bf0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyTakeOff {
class PathingRequestFlyTakeOff;
class PathBuilderFlight
{
public:
    class PathBuilderFlyTakeOffPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyTakeOff

// @f4 0x1407a2cb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_PathBuilderFlight_ActionInfo_ctor {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* size);
bool BSTArrayBase_InitialReserve(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* BSScrapArray_PathBuilderFlight_ActionInfo_ctor(ScrapRecordArray* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    BSTArrayBase_InitialReserve(array, &allocator, auiReserveSize, elementSize);
    return array;
}
}   // namespace ns_BSScrapArray_PathBuilderFlight_ActionInfo_ctor

// @f4 0x1407a2d20  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_NiPoint3_ctor_uint_PathBuilderFlight {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPoint3>: a BSTArray<NiPoint3, BSScrapArrayAllocator>.
class NiPoint3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapArray* NiPoint3ScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace ns_BSScrapArray_NiPoint3_ctor_uint_PathBuilderFlight

// @f4 0x1407a2d90  bscore/BSScrapArray.inl:48
void BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint(void* apThis);

void* BSScrapArray_NiPoint3_ctor_uint(void* apThis)
{
	BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint(apThis);
	return apThis;
}

// @f4 0x1407a2dc0  bscore/BSTArray.inl:56
namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
class PathBuilderFlight_ActionInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathBuilderFlight_ActionInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathBuilderFlight_ActionInfoScrapBSTArray* PathBuilderFlight_ActionInfoScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
    return this;
}
}   // namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_ctor

// @f4 0x1407a2e30  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint_PathBuilderFlight {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
class NiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapBSTArray* NiPoint3ScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint_PathBuilderFlight

// @f4 0x1407a2ea0  bscore/BSTArray.inl:72
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint_PathBuilderFlight_2 {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 12)) {
        if (aiInitialSize != 0) {
            size = aiInitialSize;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ctor_uint_PathBuilderFlight_2

// @f4 0x1407a31c0
namespace ns_BSScrapArray_PathBuilderFlight_ActionInfo_dtor {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_PathBuilderFlight_ActionInfo_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PathBuilderFlight_ActionInfoArrayScrap::BSScrapArray_PathBuilderFlight_ActionInfo_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_PathBuilderFlight_ActionInfo_dtor

// @f4 0x1407a31f0
namespace ns_BSScrapList_PathBuilderFlight_ActionPathData_dtor {
extern "C" void BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void BSScrapList_PathBuilderFlight_ActionPathData_dtor(void* self)
{
    BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace ns_BSScrapList_PathBuilderFlight_ActionPathData_dtor

// @f4 0x1407a3250  bscore/BSTArray.inl:155
namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_dtor

// @f4 0x1407a3280  bscore/bstlist.inl:138
namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_dtor {
extern "C" void BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_dtor(void* self)
{
    BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_dtor

// @f4 0x1407a3340
namespace ns_BSPathingAvoidNodeArray_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct BSPathingAvoidNodeArray {
    void BSPathingAvoidNodeArray_dtor();

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys the list.
void BSPathingAvoidNodeArray::BSPathingAvoidNodeArray_dtor() {
    Clear();
    Clear();
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSPathingAvoidNodeArray_dtor

// @f4 0x1407a3430
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFly {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFly(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFly

// @f4 0x1407a3480
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyAction {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyAction(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyAction

// @f4 0x1407a34d0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyHover(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyHover

// @f4 0x1407a3520
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyLand {
struct MemoryManager;
struct PathBuilderFactoryVTable;

struct FlyLandPathBuilderFactory
{
    const PathBuilderFactoryVTable* vtable;

    FlyLandPathBuilderFactory* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyLand(uint32_t deletionFlags);
};

extern const PathBuilderFactoryVTable IPathBuilderFactoryBase_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

FlyLandPathBuilderFactory* FlyLandPathBuilderFactory::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyLand(uint32_t deletionFlags)
{
    vtable = &IPathBuilderFactoryBase_vftable;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyLand

// @f4 0x1407a3570
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyOrbit {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyOrbit(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyOrbit

// @f4 0x1407a35c0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x1407a3610
namespace ns_BSPathingNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSPathingNode_dtor(void*);

// BSPathingNode scalar deleting destructor  // src: PDB 1.10.155
void* BSPathingNode_scalar_deleting_dtor(void* self, unsigned int flags)
{
    BSPathingNode_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)self, 0);
    }
    return self;
}
}   // namespace ns_BSPathingNode_scalar_deleting_dtor

// @f4 0x1407a3680  bscore/BSTArray.inl:602
namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_PathBuilderFlight {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::Add(uint&&) (0x140126580); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_float_BSScrapArrayAllocator_Add_PathBuilderFlight(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::BSTArray_float_BSScrapArrayAllocator_Add_PathBuilderFlight(uint32_t&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(amValue);
    return index;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_PathBuilderFlight

// @f4 0x1407a36e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Add {
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern "C" void BSTArray_ConstructItems_PathBuilderFlight(void* self, uint32_t index, uint32_t count, void* item);

struct BSScrapArrayAllocator {
    uint8_t unk00[0x10];
    uint32_t size;
    uint32_t pad14;
    BSTArrayBase array;
};

extern "C" uint32_t BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Add(BSScrapArrayAllocator* self, void* aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    *(void**)&functor = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t index = self->array.AddUninitialized(functor, self->size, 0x30);
    if (index != 0xFFFFFFFFU) {
        BSTArray_ConstructItems_PathBuilderFlight(self, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Add

// @f4 0x1407a3780  bscore/bstlist.inl:311
namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_AddBack {
extern "C" bool BSTList_CreateList_PathBuilderFlight(void* self);
extern "C" void* BSTList_CreateNode_PathBuilderFlight(void* self, void* value);

// One node of the circular doubly linked list.  src: reasoned name
struct LinkNode
{
    LinkNode* m_pNext;       // 0x00
    LinkNode* m_pPrev;       // 0x08
};

// An entry of the list.  src: reasoned name
struct ActionPathData
{
    LinkNode m_kNode;        // 0x00
};

// The list head holder.  src: reasoned name
struct LinkList
{
    LinkNode* m_pHead;       // 0x00
};

// src: reasoned name — appends the new entry before the head.
bool BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_AddBack(LinkList* self, ActionPathData* aValue)
{
    if (self->m_pHead || BSTList_CreateList_PathBuilderFlight(self))
    {
        LinkNode* node = (LinkNode*)BSTList_CreateNode_PathBuilderFlight(self, aValue);
        if (node)
        {
            node->m_pNext = self->m_pHead;
            node->m_pPrev = self->m_pHead->m_pPrev;
            self->m_pHead->m_pPrev->m_pNext = node;
            self->m_pHead->m_pPrev = node;
            return true;
        }
    }

    return false;
}
}   // namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_AddBack

// @f4 0x1407a37f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_float_BSScrapArrayAllocator_AddUninitialized {
class ScrapHeap;

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(float) */);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1407a3830  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PathBuilderFlight {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathBuilderFlight_ActionInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PathBuilderFlight

// @f4 0x1407a3870  bscore/bsscraplist.h:51
namespace ns_BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, 72, 8);
}
}   // namespace ns_BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Allocate

// @f4 0x1407a3e20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_PathBuilderFlight_ActionInfo_BSScrapArrayAllocator_Clear

// @f4 0x1407a3e50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Clear {
extern "C" void BSPathingNode_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSPathingNode_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingNode_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Clear

// @f4 0x1407a3ec0  bscore/bstlist.inl:970
namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear(int64_t *self)

{
  int64_t *value1;
  uint64_t threadScrapHeap;
  int64_t *value3;

  value1 = (int64_t *)*self;
  if (value1 != (int64_t *)0x0) {
    value3 = (int64_t *)*value1;
    if (value3 != value1) {
      do {
        value1 = (int64_t *)*value3;
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
        ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value3));
        value3 = value1;
      } while (value1 != (int64_t *)*self);
    }
    *(int64_t *)(*self + 8) = *self;
    *(int64_t *)*self = *self;
  }
  return;
}
}   // namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Clear

// @f4 0x1407a3f40  bspathfinding/BSPathingSolution.h:655
struct Element {
    uint8_t unk00[0x48];
};

struct BSPathingSolution {
    uint8_t unk00[0x88];
    uint64_t unk88;
    BSTArrayHeapAllocator allocator;
    uint32_t CurrentPathingNodes_iSize;
    void ClearCurrentDetailedPath();
};

void BSPathingNode_dtor(Element* element);
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

void BSPathingSolution::ClearCurrentDetailedPath()
{
    Element* data = (Element*)allocator.data;
    if (data != 0)
    {
        uint32_t count = CurrentPathingNodes_iSize;
        for (uint32_t i = 0; i < count; i++)
            BSPathingNode_dtor(&data[i]);
        BSTArrayHeapAllocator_Deallocate(&allocator);
        CurrentPathingNodes_iSize = 0;
    }
    unk88 = 0xffffffffffffffff;
}

// @f4 0x1407a4050  bscore/bstlist.inl:1057
namespace ns_BSTList_CreateList_PathBuilderFlight {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

extern "C" bool BSTList_CreateList_PathBuilderFlight(Node** self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    Node* node = static_cast<Node*>(ScrapHeap_Allocate(heap, 0x48, 8));
    *self = node;
    if (node != nullptr) {
        node->next = node;
        node = *self;
        node->prev = node;
    }
    return *self != nullptr;
}
}   // namespace ns_BSTList_CreateList_PathBuilderFlight

// @f4 0x1407a40c0  bscore/bstlist.inl:1095
namespace ns_BSTList_CreateNode_PathBuilderFlight {
namespace PathBuilderFlight
{
// One leg of a flight path: entry/action directions and positions and the
// distance travelled to reach it. // src: PC_PDB_2019 0x1407a40c0
class ActionPathData
{
public:
    NiPoint3 EntryDir;      // 0x00
    NiPoint3 EntryPos;      // 0x0C
    NiPoint3 ActionDir;     // 0x18
    NiPoint3 ActionEndPos;  // 0x24
    float fEntryDist;       // 0x30
};
} // namespace PathBuilderFlight

// src: PC_PDB_2019 0x1407a40c0
class BSTListScrapAllocator
{
};

// Node of an intrusive list, payload first allocated in a scrap heap. // src: PDB 1.10.155
template <class T>
class BSTListNode
{
public:
    BSTListNode<T>* pNext;  // 0x00
    BSTListNode<T>* pPrev;  // 0x08
    T Data;                 // 0x10
};

// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
class BSTList : public Alloc
{
public:
    BSTListNode<T>* pList;  // 0x00

    // src: PC_PDB_2019 0x1407a40c0
    BSTListNode<T>* CreateNode(const T& aP0);
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(unsigned char*, unsigned int*);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);
extern "C" void* ScrapHeap_Allocate(void*, size_t, size_t);

// Allocates a node in the thread's scrap heap and copies the payload into it.
// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
BSTListNode<T>* BSTList<T, Alloc>::CreateNode(const T& aP0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTListNode<T>* node = (BSTListNode<T>*)ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer),
        sizeof(BSTListNode<T>), __alignof(BSTListNode<T>));
    if (node != nullptr)
    {
        T* data = &node->Data;
        if (data != nullptr)
            *data = aP0;
    }
    return node;
}

template class BSTList<PathBuilderFlight::ActionPathData, BSTListScrapAllocator>;
}   // namespace ns_BSTList_CreateNode_PathBuilderFlight

// @f4 0x1407a4180  bscore/bsscraplist.h:58
namespace ns_BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Deallocate(ScrapAllocator*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apNode);
}
}   // namespace ns_BSTListScrapAllocator_PathBuilderFlight_ActionPathData_Deallocate

// @f4 0x1407a41d0  bscore/bstlist.inl:1077
namespace ns_BSTList_DestroyList_PathBuilderFlight {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTList_DestroyList_PathBuilderFlight(void** self)
{
    void* ptr = *self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace ns_BSTList_DestroyList_PathBuilderFlight

// @f4 0x1407a4250  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_DestructItems {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void BSPathingNode_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPathingNode_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407a42d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_PathBuilderFlight {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_PathBuilderFlight(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_PathBuilderFlight(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 48);
}
}   // namespace ns_BSTArray_InitialReserve_PathBuilderFlight

// @f4 0x1407a4310  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPoint3_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPoint3_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 12);
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_InitialReserve

// @f4 0x1407a4350  bscore/BSTArray.inl:1495
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_InitialSetup

// @f4 0x1407a43d0  bscore/bstlist.inl:622
namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Insert {
class ScrapHeap;

struct Data {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct Node {
    Node* previous;
    Node* next;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

bool BSTList_CreateList_PathBuilderFlight(void* source);
void MemoryManager_UpdateInitState(void* lock, void* state);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

Node** BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Insert(Node** source, Node** out, Node** aBefore, const Data* aValue)
{
    if (*source == 0)
    {
        if (!BSTList_CreateList_PathBuilderFlight(source))
        {
            *out = *source;
            return out;
        }
        *aBefore = *source;
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    Node* node = (Node*)ScrapHeap_Allocate(heap, 0x48, 8);
    if (node == 0)
    {
        *out = *source;
        return out;
    }

    uint32_t* fields = &node->unk10;
    if (fields != 0)
    {
        fields[0] = aValue->unk00;
        fields[1] = aValue->unk04;
        fields[2] = aValue->unk08;
        fields[3] = aValue->unk0c;
        fields[4] = aValue->unk10;
        fields[5] = aValue->unk14;
        fields[6] = aValue->unk18;
        fields[7] = aValue->unk1c;
        fields[8] = aValue->unk20;
        fields[9] = aValue->unk24;
        fields[10] = aValue->unk28;
        fields[11] = aValue->unk2c;
        fields[12] = aValue->unk30;
    }

    Node* head = *aBefore;
    *out = node;
    node->previous = head;
    node->next = head->next;
    head->next->previous = node;
    head->next = node;
    return out;
}
}   // namespace ns_BSTList_PathBuilderFlight_ActionPathData_BSTListScrapAllocator_Insert

// @f4 0x1407a44e0  bspathfinding/BSPathingSolution.h:407
namespace ns_BSPathingSolution_PresizePathingNodes {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
// src: REASONED from the nested heap array and reserve call.
bool ReserveNestedHeapArray(uint8_t* fields, uint32_t auiSize) {
    uint8_t* array = fields + 0x90;
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(array);
    auto* entries = reinterpret_cast<BSTArrayBase*>(array + 0x10);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array};
    return BSTArrayBase_SetAllocSize(entries, callback, storage->capacity, auiSize, 72);
}
}   // namespace ns_BSPathingSolution_PresizePathingNodes

// @f4 0x1407a4520  bspathfinding/BSPathingSolution.h:303
namespace ns_BSPathingSolution_PresizeVirtualPathingNodes {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray : public BSTSmallArrayHeapAllocator<0x70>
{
    BSTArrayBase base;          // 0x78
};

struct BSPathingSolution
{
    char pad00[8];
    SmallArray VirtualPathingNodes; // 0x08

    void BSPathingSolution_PresizeVirtualPathingNodes(uint32_t newSize);
};

void BSPathingSolution::BSPathingSolution_PresizeVirtualPathingNodes(uint32_t auiSize)
{
    SmallArray* self = &VirtualPathingNodes;
    uint32_t capacity = self->capacity & ~0x80000000;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x70> > functor(self);
    BSTArrayBase_SetAllocSize(&self->base, functor, capacity, auiSize, 0x38);
}
}   // namespace ns_BSPathingSolution_PresizeVirtualPathingNodes

// @f4 0x1407a46d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 72);
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1407a4710  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSVirtualPathingNode {
struct BSVirtualPathingNode;  // BSVirtualPathingNode

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>
struct BSVirtualPathingNodeArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSVirtualPathingNodeArraySmall112::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 56  /* sizeof(BSVirtualPathingNode) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BSVirtualPathingNode

// @f4 0x142a66930  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathBuilderFlight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathBuilderFlight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathBuilderFlight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathBuilderFlight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathBuilderFlight

// @f4 0x142a66960  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PathBuilderFlight()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a66970  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight

// @f4 0x142a66980  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight

// @f4 0x142a66990  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight

// @f4 0x142a669a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight

// @f4 0x142a669b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderFlight {
extern float DEG_1_PathBuilderFlight;
extern float DEG_15_PathBuilderFlight;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderFlight()
{
    DEG_15_PathBuilderFlight = DEG_1_PathBuilderFlight * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderFlight

// @f4 0x142a669d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathBuilderFlight {
extern float DEG_TO_RAD_PathBuilderFlight;
extern float DEG_1_PathBuilderFlight;

void init_DEG_1_PathBuilderFlight()
{
    DEG_1_PathBuilderFlight = DEG_TO_RAD_PathBuilderFlight;
}
}   // namespace ns_init_DEG_1_PathBuilderFlight

// @f4 0x142a669f0  bscore/bscoremath.h:58
extern float DEG_1_PathBuilderFlight;
extern float DEG_360_PathBuilderFlight;

// Derives one global setting from another at startup.
void init_DEG_360_PathBuilderFlight()
{
    DEG_360_PathBuilderFlight = DEG_1_PathBuilderFlight * 360.0f;
}

// @f4 0x142a66a10  bscore/bscoremath.h:52
namespace ns_init_DEG_90_PathBuilderFlight {
extern float DEG_1_PathBuilderFlight;
extern float DEG_90_PathBuilderFlight;

// Derives one global setting from another at startup.
void init_DEG_90_PathBuilderFlight()
{
    DEG_90_PathBuilderFlight = DEG_1_PathBuilderFlight * 90.0f;
}
}   // namespace ns_init_DEG_90_PathBuilderFlight

// @f4 0x142a66a30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PathBuilderFlight[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathBuilderFlight()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathBuilderFlight, 0);
}

// @f4 0x142a66a40  shared/pathfinding/builders/PathBuilderFlight.cpp:173
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath {

extern unsigned char PathBuilderFlight_autoRegisterPathBuilderFlyActionPath[];

uint32_t PathingRequestFlyAction_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyAction(void*, uint32_t);
void atexit_atonexit(void (*)());
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath();

void init_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath()
{
    AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyAction(PathBuilderFlight_autoRegisterPathBuilderFlyActionPath, PathingRequestFlyAction_GetClassType());
    atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath

// @f4 0x142a66a70  shared/pathfinding/builders/PathBuilderFlight.cpp:174
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath;
int PathingRequestFlyHover_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyHover(void* apThis, int aiValue);
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyHover(&PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath, PathingRequestFlyHover_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath

// @f4 0x142a66aa0  shared/pathfinding/builders/PathBuilderFlight.cpp:176
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyLandPath;
int PathingRequestFlyLand_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyLand(void* apThis, int aiValue);
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyLand(&PathBuilderFlight_autoRegisterPathBuilderFlyLandPath, PathingRequestFlyLand_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath

// @f4 0x142a66ad0  shared/pathfinding/builders/PathBuilderFlight.cpp:175
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath;
int PathingRequestFlyOrbit_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyOrbit(void* apThis, int aiValue);
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyOrbit(&PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath, PathingRequestFlyOrbit_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath

// @f4 0x142a66b00  shared/pathfinding/builders/PathBuilderFlight.cpp:172
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyPath {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyPath;
int PathingRequestFly_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFly(void* apThis, int aiValue);
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlight_autoRegisterPathBuilderFlyPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFly(&PathBuilderFlight_autoRegisterPathBuilderFlyPath, PathingRequestFly_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyPath

// @f4 0x142a66b30  shared/pathfinding/builders/PathBuilderFlight.cpp:177
namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath;
int PathingRequestFlyTakeOff_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyTakeOff(void* apThis, int aiValue);
void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFlyTakeOff(&PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath, PathingRequestFlyTakeOff_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath);
}
}   // namespace ns_init_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath

// @f4 0x142a66b60  shared/pathfinding/builders/PathBuilderFlight.cpp:53
namespace ns_init_bFlightFavorXYCorrectionOnPathFailure {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFlightFavorXYCorrectionOnPathFailure;   // INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFlightFavorXYCorrectionOnPathFailure();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the key of the setting at bFlightFavorXYCorrectionOnPathFailure)
void InitINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFlightFavorXYCorrectionOnPathFailure);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFlightFavorXYCorrectionOnPathFailure);
}
}   // namespace ns_init_bFlightFavorXYCorrectionOnPathFailure

// @f4 0x142a66bc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PathBuilderFlight {
extern float fHk2BSScaleSC_PathBuilderFlight;
extern float fBS2HkScaleSC_PathBuilderFlight;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PathBuilderFlight()
{
    fBS2HkScaleSC_PathBuilderFlight = 1.0f / fHk2BSScaleSC_PathBuilderFlight;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PathBuilderFlight

// @f4 0x142a66c50  shared/pathfinding/builders/PathBuilderFlight.cpp:49
namespace ns_init_fFlightPathDefaultTurnSpeed {
extern float DEG_90_PathBuilderFlight;
extern float fFlightPathDefaultTurnSpeed;

void init_fFlightPathDefaultTurnSpeed()
{
    fFlightPathDefaultTurnSpeed = DEG_90_PathBuilderFlight;
}
}   // namespace ns_init_fFlightPathDefaultTurnSpeed

// @f4 0x142a66c70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderFlight {
extern float DEG_15_PathBuilderFlight;
extern float fMaxAngleToConsiderForwardC_PathBuilderFlight;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderFlight()
{
    fMaxAngleToConsiderForwardC_PathBuilderFlight = DEG_15_PathBuilderFlight;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderFlight

// @f4 0x142a66c90  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PathBuilderFlight {
extern float DEG_15_PathBuilderFlight;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PathBuilderFlight;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PathBuilderFlight()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PathBuilderFlight = DEG_15_PathBuilderFlight;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PathBuilderFlight

// @f4 0x142a66cb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderFlight {
extern float DEG_1_PathBuilderFlight;
extern float fSmallAngleS_PathBuilderFlight;

void init_Movement_Constants_fSmallAngleS_PathBuilderFlight()
{
    fSmallAngleS_PathBuilderFlight = DEG_1_PathBuilderFlight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderFlight

// @f4 0x142a66cd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderFlight {
extern float DEG_1_PathBuilderFlight;
extern float fSmallAngleSpeedS_PathBuilderFlight;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderFlight()
{
    fSmallAngleSpeedS_PathBuilderFlight = DEG_1_PathBuilderFlight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderFlight

// @f4 0x142a66cf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PathBuilderFlight {
extern float fBS2HkScaleSC_PathBuilderFlight;
extern float vBS2HkScaleSC_PathBuilderFlight;
extern float vBS2HkScaleSC_m128_f32_1_PathBuilderFlight;
extern float vBS2HkScaleSC_m128_f32_2_PathBuilderFlight;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PathBuilderFlight()
{
    vBS2HkScaleSC_PathBuilderFlight = fBS2HkScaleSC_PathBuilderFlight;
    vBS2HkScaleSC_m128_f32_1_PathBuilderFlight = fBS2HkScaleSC_PathBuilderFlight;
    vBS2HkScaleSC_m128_f32_2_PathBuilderFlight = fBS2HkScaleSC_PathBuilderFlight;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PathBuilderFlight

// @f4 0x142a66d20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PathBuilderFlight {
extern float fHk2BSScaleSC_PathBuilderFlight;
extern float vHk2BSScaleSC_PathBuilderFlight;
extern float vHk2BSScaleSC_m128_f32_1_PathBuilderFlight;
extern float vHk2BSScaleSC_m128_f32_2_PathBuilderFlight;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PathBuilderFlight()
{
    vHk2BSScaleSC_PathBuilderFlight = fHk2BSScaleSC_PathBuilderFlight;
    vHk2BSScaleSC_m128_f32_1_PathBuilderFlight = fHk2BSScaleSC_PathBuilderFlight;
    vHk2BSScaleSC_m128_f32_2_PathBuilderFlight = fHk2BSScaleSC_PathBuilderFlight;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PathBuilderFlight

// @f4 0x142bbe660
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

// @f4 0x142bbe6c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathBuilderFlight

// @f4 0x142bbe6d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathBuilderFlight

// @f4 0x142bbe6e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PathBuilderFlight

// @f4 0x142bbe6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PathBuilderFlight

// @f4 0x142bbe700
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyActionPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyActionPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyActionPath

// @f4 0x142bbe710
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath

// @f4 0x142bbe720
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyLandPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyLandPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyLandPath

// @f4 0x142bbe730
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath

// @f4 0x142bbe740
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyPath

// @f4 0x142bbe750
namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath;

void atexit_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath

// @f4 0x142bbe760
namespace ns_atexit_bFlightFavorXYCorrectionOnPathFailure {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".
extern SettingT<INISettingCollection> bFlightFavorXYCorrectionOnPathFailure;

// Exit-time destructor of the INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".  src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the setting's key)
void DestroyINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    bFlightFavorXYCorrectionOnPathFailure.~SettingT();
}
}   // namespace ns_atexit_bFlightFavorXYCorrectionOnPathFailure
