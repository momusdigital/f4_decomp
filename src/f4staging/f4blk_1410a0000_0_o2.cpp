// src/f4staging/f4blk_1410a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1410a0030
namespace f4m_1410a0030 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt_1410a0030 {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool FUN_1410a0030(BSTArrayInt_1410a0030* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = FUN_141b10e10(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_1410a0030

// @f4 0x1410a00a0
namespace f4m_1410a00a0 {
struct Element_1410a00a0
{
    Element_1410a00a0(const Element_1410a00a0& other) : a(other.a), b(other.b) {}

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_1410a00a0* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1410a00a0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1410a00a0(ScrapArray_1410a00a0* array, uint32_t index, const Element_1410a00a0* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t capacity = array->capacity;
    Element_1410a00a0* data = array->data;
    bool inserted = FUN_141b10e10(&array->base, functor, data, capacity, index, sizeof(Element_1410a00a0));
    if (inserted)
        new (array->data + index) Element_1410a00a0(*value);
    return inserted;
}
}   // namespace f4m_1410a00a0

// @f4 0x1410a0120
namespace f4m_1410a0120 {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool FUN_1410a0120(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace f4m_1410a0120

// @f4 0x1410a01b0
namespace f4m_1410a01b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410a01b0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1410a01b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_1410a01b0

// @f4 0x1410a01f0
namespace f4m_1410a01f0 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1410a01f0(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_1410a01f0

// @f4 0x1410a0230
namespace f4m_1410a0230 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410a0230(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1410a0230(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace f4m_1410a0230

// @f4 0x1410a0270
namespace f4m_1410a0270 {
struct Navmesh;
struct SearchContext;
struct TunnelGoalPolicy;

struct NavmeshCandidate
{
    const Navmesh* mesh;
    uint16_t triangle;
};

struct SearchVisit
{
    const void* dispatch;
    NavmeshCandidate candidate;
};

struct NavmeshSearch
{
    std::aligned_storage<0x1c0, 8>::type searchState;
    const SearchVisit* deferredVisit;
    uintptr_t searchFlags;
    SearchContext* context;
    NavmeshCandidate goal;
    std::aligned_storage<0x10, 8>::type tunnelState;
    TunnelGoalPolicy* tunnel;
};

uint8_t FUN_1410925f0(TunnelGoalPolicy*, const NavmeshCandidate&, SearchContext*);
void FUN_1411e6ac0(NavmeshSearch*, const SearchVisit&);
void FUN_14086baf0(NavmeshSearch*);

bool FUN_1410a0270(NavmeshSearch* search, const SearchVisit& visit)
{
    enum CandidateResult { Rejected = 0, Accepted = 1, Deferred = 2, UpdateSearch = 5 };

    TunnelGoalPolicy* tunnel = search->tunnel;
    const NavmeshCandidate& candidate = visit.candidate;
    uint8_t result;
    if (tunnel)
        result = FUN_1410925f0(tunnel, candidate, search->context);
    else
        result = candidate.mesh == search->goal.mesh && candidate.triangle == search->goal.triangle
            ? Accepted : Rejected;

    const unsigned status = result;
    if (status == UpdateSearch)
    {
        FUN_1411e6ac0(search, visit);
        FUN_14086baf0(search);
    }
    else if (status == Deferred)
    {
        search->deferredVisit = &visit;
    }
    return status == Accepted;
}
}   // namespace f4m_1410a0270

// @f4 0x1410a0310
namespace f4m_1410a0310 {
// FUN_1410a0310: tests whether a search node is the goal. The goal policy part at +0x1d0 rates the node's key: its
// goal object (at +0x28 of the part) rates it (FUN_1410925f0, also given the part's first value), or without one the
// key must equal the part's key (status 1, else 0). Status 5: the node is taken over (FUN_1411e6ac0) and
// FUN_14086baf0 runs; status 2: the node is kept at +0x1c0. The answer is whether the status is 1. The class names are from RTTI (its vtable holds this
// function in slot 2); its fields, the node, its key and the goal object are private stand-ins named by offset.

// A node key: an 8-byte reference and a 16-bit index.
struct NodeKey
{
    bool operator==(const NodeKey& other) const { return unknown000 == other.unknown000 && unknown008 == other.unknown008; }

    void* unknown000;
    uint16_t unknown008;
};

class SearchNode
{
public:
    uint8_t unknown000[0x8];
    NodeKey unknown008;
};

class GoalObject
{
public:
    uint8_t FUN_1410925f0(const NodeKey& key, void* value);
};

// The goal policy part of the search (at +0x1d0): rates a node's key.
struct GoalPolicyPart
{
    uint8_t Rate(const NodeKey& key)
    {
        if (unknown028)
            return unknown028->FUN_1410925f0(key, unknown000);
        return key == unknown008;
    }

    void* unknown000;
    NodeKey unknown008;
    uint8_t unknown018[0x10];
    GoalObject* unknown028;
};

// src: RTTI (class names)
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicyType, class SearchPolicyType>
class CombatNavmeshSearchT
{
public:
    bool FUN_1410a0310(const SearchNode* node);
    void FUN_1411e6ac0(const SearchNode* node);
    void FUN_14086baf0();

    uint8_t unknown000[0x1c0];
    const SearchNode* unknown1c0;
    uint8_t unknown1c8[0x8];
    GoalPolicyPart unknown1d0;
};

template <class GoalPolicyType, class SearchPolicyType>
bool CombatNavmeshSearchT<GoalPolicyType, SearchPolicyType>::FUN_1410a0310(const SearchNode* node)
{
    uint32_t status = unknown1d0.Rate(node->unknown008);
    if (status == 5)
    {
        FUN_1411e6ac0(node);
        FUN_14086baf0();
    }
    else if (status == 2)
    {
        unknown1c0 = node;
    }
    return status == 1;
}

template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                                   CombatPathingSearchPolicyStandard>::FUN_1410a0310(const SearchNode* node);
}   // namespace f4m_1410a0310

// @f4 0x1410a0450
namespace f4m_1410a0450 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

class CombatNavmeshSearch;
class CombatPathingRequest;

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: find a target location.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spTargetLocationSearch = static_cast<CombatTargetLocationSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown1410a0450SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1410a0450SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410a0450
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410a0450

// @f4 0x1410a0b90
namespace f4m_1410a0b90 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1410a0b90HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1410a0b90SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1410a0b90SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1410a0b90HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

// Goal policy: find a target location.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spTargetLocationSearch = static_cast<CombatTargetLocationSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410a0b90
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410a0b90

// @f4 0x1410a0c00
namespace f4m_1410a0c00 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}
}   // namespace f4m_1410a0c00

// @f4 0x1410a0c30
namespace f4m_1410a0c30 {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArcArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace f4m_1410a0c30

// @f4 0x1410a0c60
namespace f4m_1410a0c60 {
// Does nothing (an empty override or callback).
void FUN_1410a0c60()
{
}
}   // namespace f4m_1410a0c60

// @f4 0x1410a0c70
namespace f4m_1410a0c70 {
// FUN_1410a0c70: returns the 32-bit handle at +0x140 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1410a0c70 {
    Handle_1410a0c70(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1410a0c70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t handle;  // 140

    Handle_1410a0c70 FUN_1410a0c70();
};

Handle_1410a0c70 Object_1410a0c70::FUN_1410a0c70()
{
    return Handle_1410a0c70(handle);
}
}   // namespace f4m_1410a0c70

// @f4 0x1410a0c80
namespace f4m_1410a0c80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_1410a0c80(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_1410a0c80

// @f4 0x1410a0c90
namespace f4m_1410a0c90 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1410a0c90(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1410a0c90

// @f4 0x1410a0ca0
namespace f4m_1410a0ca0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1410a0ca0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1410a0ca0

// @f4 0x1410a0cb0
namespace f4m_1410a0cb0 {
struct UnkObject {
    float unk00;
};

float FUN_1410a0cb0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1410a0cb0

// @f4 0x1410a0cc0
namespace f4m_1410a0cc0 {
struct UnkObject {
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
    uint32_t unk50;
    uint8_t unk54;
};

void* FUN_1410a0cc0(UnkObject* self) {
    return &self->unk54;
}
}   // namespace f4m_1410a0cc0

// @f4 0x1410a0cd0
namespace f4m_1410a0cd0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1410a0cd0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1410a0cd0

// @f4 0x1410a0ce0
namespace f4m_1410a0ce0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1410a0ce0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1410a0ce0

// @f4 0x1410a0cf0
namespace f4m_1410a0cf0 {
struct Self1410a0cf0 {
    void* f000; int f008;
    float value;
};

// src: reasoned - float accessor at offset 0xc
float FUN_1410a0cf0(Self1410a0cf0* self)
{
    return self->value;
}
}   // namespace f4m_1410a0cf0

// @f4 0x1410a0d00
namespace f4m_1410a0d00 {
bool FUN_1410a0d00(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x10) == nullptr;
}
}   // namespace f4m_1410a0d00

// @f4 0x1410a0d10
namespace f4m_1410a0d10 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_1410a0d10(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_1410a0d10

// @f4 0x1410a0d20
namespace f4m_1410a0d20 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_1410a0d20(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_1410a0d20

// @f4 0x1410a0d30
namespace f4m_1410a0d30 {
// FUN_1410a0d30: returns address 0x168 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_1410a0d30(void* self) { return (char*)self + 0x168; }
}   // namespace f4m_1410a0d30

// @f4 0x1410a0d40
namespace f4m_1410a0d40 {
extern void* DAT_145ad8390;

void* FUN_1410a0d40()
{
    return DAT_145ad8390;
}
}   // namespace f4m_1410a0d40

// @f4 0x1410a0d50
namespace f4m_1410a0d50 {
extern void* DAT_145ad8390;

void* FUN_1410a0d50()
{
    return DAT_145ad8390;
}
}   // namespace f4m_1410a0d50

// @f4 0x1410a0d60
namespace f4m_1410a0d60 {
void* FUN_1410a0d60(void* value)
{
    return value;
}
}   // namespace f4m_1410a0d60

// @f4 0x1410a0d70
namespace f4m_1410a0d70 {
void* FUN_1410a0d70(void* value)
{
    return value;
}
}   // namespace f4m_1410a0d70

// @f4 0x1410a0d80
namespace f4m_1410a0d80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1410a0d80(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1410a0d80

// @f4 0x1410a0d90
namespace f4m_1410a0d90 {
struct Self1410a0d90 {
    void* f00;
    void* f08;
    int value;
};

// src: reasoned — copies the field at 0x10 through an out pointer
int* FUN_1410a0d90(Self1410a0d90* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace f4m_1410a0d90

// @f4 0x1410a0da0
namespace f4m_1410a0da0 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_1410a0da0(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1410a0da0

// @f4 0x1410a0db0
namespace f4m_1410a0db0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1410a0db0(Obj* self) { return self ? (Obj*)((char*)self + 0x200) : 0; }
}   // namespace f4m_1410a0db0

// @f4 0x1410a0dc0
namespace f4m_1410a0dc0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1410a0dc0(Obj* self) { return self ? (Obj*)((char*)self + 0x200) : 0; }
}   // namespace f4m_1410a0dc0

// @f4 0x1410a0dd0
namespace f4m_1410a0dd0 {
// FUN_1410a0dd0: returns address 0x198 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_1410a0dd0(void* self) { return (char*)self + 0x198; }
}   // namespace f4m_1410a0dd0

// @f4 0x1410a0de0
namespace f4m_1410a0de0 {
// The object whose float at 8 is read.
struct ShortFloatHolder
{
    uint64_t unk00;
    float value;
};

float FUN_1410a0de0(ShortFloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_1410a0de0

// @f4 0x1410a0df0
namespace f4m_1410a0df0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_1410a0df0(const UnknownRecord* record)
{
    return record->unk14;
}
}   // namespace f4m_1410a0df0

// @f4 0x1410a0e00
namespace f4m_1410a0e00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
int FUN_1410a0e00(const UnknownRecord* record)
{
    return record->unk50;
}
}   // namespace f4m_1410a0e00

// @f4 0x1410a0e10
namespace f4m_1410a0e10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1410a0e10(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1410a0e10

// @f4 0x1410a0e20
namespace f4m_1410a0e20 {
extern char DAT_1437c9a28;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1410a0e20() const;
};

const void* BGSProcedureRangeExecState::FUN_1410a0e20() const
{
    return &DAT_1437c9a28;
}
}   // namespace f4m_1410a0e20

// @f4 0x1410a0e30
namespace f4m_1410a0e30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410a0e30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410a0e30

// @f4 0x1410a0e40
namespace f4m_1410a0e40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410a0e40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410a0e40

// @f4 0x1410a0e50
namespace f4m_1410a0e50 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float FUN_1410a0e50(C* self)
{
    return self->unk04;
}
}   // namespace f4m_1410a0e50

// @f4 0x1410a0e60
namespace f4m_1410a0e60 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_1410a0e60(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1410a0e60

// @f4 0x1410a0eb0
namespace f4m_1410a0eb0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1410a0eb0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 272);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1410a0eb0

// @f4 0x1410a0f10
namespace f4m_1410a0f10 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1410a0f10(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 216);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1410a0f10

// @f4 0x1410a0f70
namespace f4m_1410a0f70 {
struct PathRequest;
struct CombatPathingManager;
typedef void (*DestroyPathRequest)(PathRequest* request, uint32_t flags);

struct PathRequest
{
    const DestroyPathRequest* vtable;
    long referenceCount;
};

struct CombatPathingContext
{
    uint8_t combatState[0xb8];
    PathRequest* request;
};

struct PathRequestReference
{
    PathRequest* request;

    void Release()
    {
        PathRequest* current = request;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
        {
            current->vtable[0](current, 1);
        }
    }
};

extern CombatPathingManager* DAT_145a5c770;
bool FUN_1411de900(CombatPathingManager* manager, CombatPathingContext* context,
                   PathRequestReference* request);

bool FUN_1410a0f70(CombatPathingContext* context)
{
    PathRequestReference reference = {context->request};
    if (reference.request)
    {
        _InterlockedIncrement(&reference.request->referenceCount);
    }

    const bool success = FUN_1411de900(DAT_145a5c770, context, &reference);
    reference.Release();
    return success;
}
}   // namespace f4m_1410a0f70

// @f4 0x1410a0fd0
namespace f4m_1410a0fd0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1410a0fd0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 128);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1410a0fd0
