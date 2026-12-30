// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatTargetLocationAngle.h"
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/NullPtr_.h"
#include "shared/ObjectRegistration.h"
#include "shared/OwnedObject.h"
#include "shared/OwnedRef.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"
#include "shared/RemovedEntry.h"
#include "shared/Zero_.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/ScatterEntry.h"
#include "BSTArray_inst.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "Actor.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatSharedPathT.h"
#include "shared/IBSTCreator.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathBuilder.h"
#include "BSPointerHandle.h"
#include "shared/CombatPathRequestStandard.h"
#include "types/ScrapHeap.h"
#include "types/CombatTargetArc.h"
#include "types/CombatRayCastPath.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "shared/HandleManager.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x141091de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatTargetMap_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatTargetMap_lambda_3917b636_operator_call

// @f4 0x141091e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatTargetMap_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatTargetMap_lambda_4b841932_operator_call

// @f4 0x141091ec0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatTargetMap_lambda_b43050f7_operator_call {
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

uint32_t CombatTargetMap_lambda_b43050f7_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatTargetMap_lambda_b43050f7_operator_call

// @f4 0x141091f30  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatTargetMap_lambda_a0ee68b5_operator_call {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t CombatTargetMap_lambda_a0ee68b5_operator_call(const ConditionContext* context, const ConditionOperand* arShape)
{
    if (!(arShape->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->kind][operand->kind](arShape, operand);
        const bool expected = (arShape->flags & 1) != 0;
        if (result == expected)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_a0ee68b5_operator_call

// @f4 0x141091fa0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatTargetMap_lambda_7a4c49ee_operator_call {
typedef bool (*CombatTargetMap_lambda_7a4c49ee_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatTargetMap_lambda_7a4c49ee_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatTargetMap_lambda_7a4c49ee_operator_call(unsigned char** owner, unsigned char* arShape)
{
    if (arShape[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape[2]][other[2]](arShape, other);
        if (result != (unsigned char)(arShape[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_7a4c49ee_operator_call

// @f4 0x141092000  game/ai/combat/CombatTargetMap.cpp:61
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    float f00;
    float f04;
    float f08;
    float f0c;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatTargetLocationAngle_SaveGame(Src* src, Dst* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f00;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f04;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f08;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    idx += 4;
    f = src->f0c;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;
}

// @f4 0x1410920d0  game/ai/combat/CombatTargetMap.cpp:71
namespace ns_CombatTargetLocationAngle_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t CombatTargetLocationAngle_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x8, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0xc, 4, 4);
}
}   // namespace ns_CombatTargetLocationAngle_LoadGame

// @f4 0x141092150  game/ai/combat/CombatTargetMap.cpp:84
namespace ns_CombatTargetLocation_dtor {
struct CombatTargetLocation;

struct CombatTargetLocation
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern void* CombatTargetLocation_vftable[];
void CombatTargetMap_UnreserveTarget(unsigned __int64, CombatTargetLocation*);
void CombatObjectBase_dtor(CombatTargetLocation*);

void CombatTargetLocation_dtor(CombatTargetLocation* apThis)
{
	apThis->pVtable = CombatTargetLocation_vftable;
	CombatTargetMap_UnreserveTarget(BSTSingletonSDMBase_pinstanceS_CombatTargetMap, apThis);
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatTargetLocation_dtor

// @f4 0x1410923d0  game/ai/combat/CombatTargetMap.cpp:136
namespace ns_CombatTargetLocation_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t CombatTargetLocationAngle_LoadGame(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatTargetMap_ReserveTarget_CombatTargetLocation(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

uint64_t CombatTargetLocation_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x10);
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, self + 0x14);
    CombatTargetLocationAngle_LoadGame(self + 0x18, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x28, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
    return CombatTargetMap_ReserveTarget_CombatTargetLocation(value5, self);
}
}   // namespace ns_CombatTargetLocation_LoadGame

// @f4 0x141092440  game/ai/combat/CombatTargetMap.cpp:41
namespace ns_CombatTargetLocation_GetObjectType {
extern uint32_t CombatTargetLocation_GetClassType_local_static_guard, CombatTargetLocation_GetClassType_uiclassType;
extern const char str_CombatTargetLocation[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t CombatTargetLocation_GetObjectType() {
    if (!(CombatTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        return CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocation);
    }
    return CombatTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocation_GetObjectType

// @f4 0x1410925f0  game/ai/combat/CombatTargetMap.cpp:324
namespace ns_CombatTargetLocationSearch_FindGoal {
class CombatTargetLocationSearchResult;
class ScrapHeap;

// src: RTTI for BSTArrayBase::IAllocatorFunctor
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable;

// src: reasoned from the two navmesh virtual slots
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

// src: reasoned from the triangle key calculation
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 0x1410925f0
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// src: reasoned from the path node's location and parent link
struct CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation TriangleLocation;
    NiPoint3 EntryLocation;
    uint32_t uiFlags;
};

// src: reasoned from the navmesh triangle and edge indices
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t usEdge;
};

// src: PC_PDB_2019 0x1411e6a60
template <class Node, class Edge>
struct AStarNode {
    uint64_t uiKey;
    Node Data;
    Edge Link;
    float fCost;
    float fHeuristic;
    const AStarNode* pParent;
};

// src: reasoned from the allocator and size subobjects
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: reasoned from the search's node arena and map
template <class Node, class Edge, unsigned int Links>
class AStarSearch {
protected:
    typedef AStarNode<Node, Edge> PathNode;

    virtual ~AStarSearch();

    struct NodeArena {
        void* pActiveBlock;
        void* pFreeBlock;
        uint32_t uiBlockCount;
        uint32_t uiFreeCount;
    };

    struct NodeMap {
        void* pRoot;
        void* pFirstLeaf;
        NodeArena BranchArena;
        NodeArena LeafArena;
        uint32_t uiSize;
        uint32_t uiHeight;
    };

    NodeArena SearchNodes;
    NodeMap SearchNodeMap;
    BSTArray<const PathNode*> OpenListArray;
    BSTArray<const PathNode*> ClosedListArray;
    BSTArray<const PathNode*> GoalListArray;
    Node StartNode;
    Node GoalNode;
    const PathNode* pCurrentNode;
    const PathNode* pLastSearchedNode;
    const PathNode* pBestNode;
    const PathNode* pGoalNode;
    uint32_t uiExpandedNodeCount;
    uint32_t uiSearchLimit;
    const PathNode* pStartNode;
    const PathNode* pNextNode;
    BSTArray<Edge> LinkArray;
    float fBestCost;
    float fSearchCost;
};

// src: reasoned from the reference count and request start position
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    uint32_t uiRefCount;
    uint32_t uiFlags;
    NiPoint3 Start;
};

// src: PC_PDB_2019 0x1410925f0
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    const PathNode* GetLastSearchedNode() const { return pLastSearchedNode; }

    CombatPathBuilder* pBuilder;
    const CombatPathingRequest* spRequest;
    BSTArray<CombatNavmeshSearchNode> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle> LinkArray;
    BSTArray<CombatNavmeshSearchNode> WaypointArray;
    const PathNode* pAlternateGoalNode;
    uint32_t eState;
};

// src: reasoned from the cached triangle key and point
struct CombatTargetLocationData {
    uint32_t uiTriangleKey;
    NiPoint3 TargetLocation;
    float fRadius;
    NiPoint3 Location;
};

// src: reasoned from the polymorphic, reference-counted combat object
class CombatObject {
protected:
    virtual ~CombatObject();
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x1410925f0
class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE { kSearching };

    bool FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation, const CombatNavmeshSearch* apSearch);
    bool ReserveGoalLocation(uint32_t index);

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<uint32_t> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData> GoalLocationArray;
    uint32_t hActor;
    uint32_t hTarget;
    uint32_t uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    uint32_t uiGoalLocationIndex;
    BSSpinLock ResultLock;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                  uint32_t itemSize);
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                  uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), pData(nullptr), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 0x141097d80
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<float, uint32_t> LocationIndexDistance;

// src: reasoned from the distance-sorted scratch array
class LocationDistanceArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit LocationDistanceArray(uint32_t count) {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                      sizeof(LocationIndexDistance));
    }

    void Clear() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }

    LocationIndexDistance& operator[](uint32_t index) {
        return static_cast<LocationIndexDistance*>(pData)[index];
    }

    void Insert(uint32_t index, float distance, uint32_t locationIndex) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const bool inserted = BSTArrayBase_InsertUninitialized(this, functor, pData, uiCapacity, index,
                                             sizeof(LocationIndexDistance));
        // Restore the base dispatch table when the allocator functor leaves scope.
        // The shared functor declaration has a trivial destructor.
        const void* baseVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        memcpy(&functor, &baseVtable, sizeof(baseVtable));
        if (inserted) {
            LocationIndexDistance* slot = static_cast<LocationIndexDistance*>(pData) + index;
            if (slot) {
                new (slot) LocationIndexDistance(distance, locationIndex);
            }
        }
    }
};

// src: PC_PDB_2019 0x141097c60
template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return left > right; }
};

// src: PC_PDB_2019 0x141097d80
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& left, const BSTTuple<First, Second>& right) const {
        return left.first > right.first;
    }
};
}

// src: PC_PDB_2019 0x141097c60
template <class Array, class Value, class Compare>
inline uint32_t FindFirstGreaterEqualSorted(Array& array, Value& value, Compare& compare, bool* exact = nullptr) {
    const uint32_t count = array.GetSize();
    uint32_t index = UINT32_MAX;
    if (exact)
        *exact = false;
    if (count == 0) {
        index = 0;
    } else {
        int last = static_cast<int>(count) - 1;
        int first = 0;
        while (first <= last && index == UINT32_MAX) {
            const int middle = first + ((last - first) >> 1);
            const Value& element = array[middle];
            if (!compare(value, element)) {
                if (compare(element, value)) {
                    last = middle - 1;
                } else {
                    index = middle;
                    if (exact)
                        *exact = true;
                }
            } else {
                first = middle + 1;
            }
        }
        if (index == UINT32_MAX)
            index = first;
    }
    return index;
}

// src: PC_PDB_2019 0x1410925f0
bool CombatTargetLocationSearch::FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation,
                                          const CombatNavmeshSearch* apSearch) {
    if (eState == kSearching) {
        uint32_t triangleKey = (arTriangleLocation.pNavMesh->QNavmeshID() << 16) |
                                     arTriangleLocation.usTriangle;
        bool exact;
        ArrayQuickSortFunctor<uint32_t> compareKeys;
        const uint32_t keyIndex = FindFirstGreaterEqualSorted(GoalTriangleKeyArray, triangleKey, compareKeys, &exact);
        if ((exact ? keyIndex : UINT32_MAX) != UINT32_MAX) {
            const auto* parent = apSearch->GetLastSearchedNode()->pParent;
            const NiPoint3& origin = parent ? parent->Data.TriangleLocation.Location : apSearch->spRequest->Start;
            const float originX = origin.x;
            const float originY = origin.y;
            const float originZ = origin.z;

            LocationDistanceArray LocationIndexDistanceArray(GoalLocationArray.GetSize());
            for (uint32_t index = 0; index < GoalLocationArray.GetSize(); ++index) {
                if (GoalLocationArray[index].uiTriangleKey == triangleKey) {
                    const CombatTargetLocationData& location = GoalLocationArray[index];
                    const float dx = location.Location.x - originX;
                    const float dy = location.Location.y - originY;
                    const float dz = location.Location.z - originZ;
                    float distance = dx * dx;
                    distance += dy * dy;
                    distance += dz * dz;
                    LocationIndexDistance entry(distance, index);
                    TupleUtils::FirstObjectSortingFunctor<float, uint32_t> compareDistances;
                    const uint32_t position =
                        FindFirstGreaterEqualSorted(LocationIndexDistanceArray, entry, compareDistances);
                    if (position != UINT32_MAX)
                        LocationIndexDistanceArray.Insert(position, distance, index);
                }
            }

            for (uint32_t index = 0; index < LocationIndexDistanceArray.GetSize(); ++index) {
                if (ReserveGoalLocation(LocationIndexDistanceArray[index].second))
                    break;
            }
            LocationIndexDistanceArray.Clear();
        }
    }
    return eState != kSearching;
}
}   // namespace ns_CombatTargetLocationSearch_FindGoal

// @f4 0x141093470  game/ai/combat/CombatTargetMap.cpp:171
namespace ns_CombatTargetLocationSearch_ClearSearchResult {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct CombatTargetLocationSearch {
    uint8_t unk00[0x10];
    uint64_t pTargetLocationSearchResult;
    uint8_t unk18[0x58];
    BSSpinLock lock;
    void ClearSearchResult();
};

void CombatTargetLocationSearch::ClearSearchResult() {
    LockGuard guard(&lock);
    pTargetLocationSearchResult = 0;
}
}   // namespace ns_CombatTargetLocationSearch_ClearSearchResult

// @f4 0x1410934d0  game/ai/combat/CombatTargetMap.cpp:390
namespace ns_CombatTargetLocationSearch_CalculateActorSize {
// The larger of two scaled values of the object: Actor_GetRadius times the constant real_40000000 and the setting at
// fCombatTargetLocationRadiusSizeMult_uValue_str, or Actor_GetWidth times the setting at fCombatTargetLocationWidthSizeMult_uValue_str. Real names unknown.

extern float fCombatTargetLocationRadiusSizeMult_uValue_str;
extern float fCombatTargetLocationWidthSizeMult_uValue_str;
extern const float real_40000000;

struct Object;
float Actor_GetRadius(Object* object);
float Actor_GetWidth(Object* object);

float CombatTargetLocationSearch_CalculateActorSize(Object* apActor)
{
    float firstScale = fCombatTargetLocationRadiusSizeMult_uValue_str;
    float first = Actor_GetRadius(apActor) * real_40000000 * firstScale;
    float secondScale = fCombatTargetLocationWidthSizeMult_uValue_str;
    float second = Actor_GetWidth(apActor) * secondScale;
    return first > second ? first : second;
}
}   // namespace ns_CombatTargetLocationSearch_CalculateActorSize

// @f4 0x1410938e0  game/ai/combat/CombatTargetMap.cpp:435
namespace ns_CombatTargetLocationSearch_LoadGame {
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) { LoadDataEndian(&value, sizeof(T), sizeof(T)); }
  void Read(NiPoint3 &value) { LoadDataEndian(&value, sizeof(value), sizeof(float)); }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> __forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

class CombatObject : public NiRefObject {};
class CombatTargetLocationSearchResult : public CombatObject {};
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *);
struct CombatTargetLocationAngle {
  float fAngle, fWidth, fStart, fEnd;
  void LoadGame(BGSLoadGameBuffer *b) {
    b->Read(fAngle);
    b->Read(fWidth);
    b->Read(fStart);
    b->Read(fEnd);
  }
};
struct CombatTargetLocationData {
  unsigned uiKey;
  CombatTargetLocationAngle Angle;
  NiPoint3 Location;
};
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  bool SetSize(unsigned count) {
    if (!count) {
      if (data)
        size = 0;
    } else if (count != size && count > capacity) {
      bool ok = !capacity ? Allocate(count, sizeof(T)) : Reallocate(count, size, 0, 0, sizeof(T));
      if (!ok)
        return false;
    }
    size = count;
    return true;
  }
};
template <> bool BSTArray<unsigned>::SetSize(unsigned);
class CombatTargetLocationSearch : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  CombatTargetLocationSearchResult *pTargetLocationSearchResult;
  BSTArray<unsigned> GoalTriangleKeyArray;
  BSTArray<CombatTargetLocationData> GoalLocationArray;
  ActorHandle hActor, hTarget;
  unsigned uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  unsigned eState, uiGoalLocationIndex;
  BSSpinLock ResultLock;
};
// src: PC_PDB_2019 0x1410938e0
void CombatTargetLocationSearch::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  pTargetLocationSearchResult =
      static_cast<CombatTargetLocationSearchResult *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  unsigned keys = apLoadGameBuffer->LoadVariableSizedValue();
  GoalTriangleKeyArray.SetSize(keys);
  for (unsigned i = 0; i < keys; ++i)
    apLoadGameBuffer->Read(GoalTriangleKeyArray[i]);
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  GoalLocationArray.SetSize(locations);
  for (unsigned i = 0; i < locations; ++i) {
    CombatTargetLocationData &loc = GoalLocationArray[i];
    apLoadGameBuffer->Read(loc.uiKey);
    loc.Angle.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(loc.Location);
  }
  LoadHandle(apLoadGameBuffer, hActor);
  LoadHandle(apLoadGameBuffer, hTarget);
  apLoadGameBuffer->LoadFormID(uiTargetID);
  apLoadGameBuffer->Read(TargetLocation);
  apLoadGameBuffer->Read(fDistance);
  apLoadGameBuffer->Read(fActorSize);
  apLoadGameBuffer->Read(eState);
  apLoadGameBuffer->Read(uiGoalLocationIndex);
}
}   // namespace ns_CombatTargetLocationSearch_LoadGame

// @f4 0x141093be0  game/ai/combat/CombatTargetMap.cpp:42
namespace ns_CombatTargetLocationSearch_GetObjectType {
extern uint32_t CombatTargetLocationSearch_GetClassType_local_static_guard, CombatTargetLocationSearch_GetClassType_uiclassType;
extern const char str_CombatTargetLocationSearch[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t CombatTargetLocationSearch_GetObjectType() {
    if (!(CombatTargetLocationSearch_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocationSearch);
    }
    return CombatTargetLocationSearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearch_GetObjectType

// @f4 0x141093c20  game/ai/combat/CombatTargetMap.cpp:463
namespace ns_CombatTargetLocationSearchResult_ctor {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char NiRefObject_vftable[];

// CombatTargetLocationSearchResult vtable.  src: RTTI
extern "C" char CombatTargetLocationSearchResult_vftable[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// The reference-counted argument.  src: reasoned name
struct CombatTargetLocationSearch {
    uint8_t m_pad000[8];
    volatile long m_lCount;   // +0x08
    uint8_t m_pad00c[4];
    void* pTargetLocationSearchResult;          // +0x10
};

// The search result.  src: RTTI (CombatTargetLocationSearchResult)
struct CombatTargetLocationSearchResult {
    void* m_pVTable;         // +0x00
    uint32_t m_uField08;     // +0x08
    uint32_t m_pad00c;
    CombatTargetLocationSearch* m_pField10;   // +0x10
    uint64_t m_uField18;     // +0x18
};

// Constructs the search result.  src: RTTI (CombatTargetLocationSearchResult)
CombatTargetLocationSearchResult* CombatTargetLocationSearchResult_ctor(
    CombatTargetLocationSearchResult* self, CombatTargetLocationSearch* apSearch)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = NiRefObject_vftable;
    self->m_uField08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    *pVTable = CombatTargetLocationSearchResult_vftable;
    self->m_pField10 = apSearch;
    if (apSearch)
        _InterlockedIncrement(&apSearch->m_lCount);

    uint64_t* pField18 = &self->m_uField18;
    *pField18 = 0;

    self->m_pField10->pTargetLocationSearchResult = self;
    return self;
}
}   // namespace ns_CombatTargetLocationSearchResult_ctor

// @f4 0x141093c70  game/ai/combat/CombatTargetMap.cpp:469
namespace ns_CombatTargetLocationSearchResult_dtor {
// Keeps the decrement result in a local, as the engine's DecRefCount does.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

// Reference-counted object released through virtual slot 1.
class NiRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

// Smart pointer member: releases its object when destroyed.
template <class T>
struct RefPtr
{
    ~RefPtr() throw()
    {
        T* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    T* object;
};

class CombatTargetLocationSearchResult;

// The search the result belongs to: it points back at the result under its lock.
class CombatTargetLocationSearch : public NiRefObject
{
public:
    CombatTargetLocationSearchResult* result;   // 0x10
    char pad18[0x70 - 0x18];
    BSSpinLock lock;                            // 0x70
};

// Base class stand-in; its destructor is CombatObjectBase_dtor.
class Base_CombatObjectBase_dtor
{
public:
    virtual ~Base_CombatObjectBase_dtor() throw();

    void* data08;
};

// src: RTTI (class name)
class CombatTargetLocationSearchResult : public Base_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetLocationSearchResult() throw();

    RefPtr<CombatTargetLocationSearch> search;     // 0x10
    RefPtr<NiRefObject> other;                       // 0x18
};

// Detaches the result from its search under the search's lock, then releases both references.
CombatTargetLocationSearchResult::~CombatTargetLocationSearchResult() throw()
{
    CombatTargetLocationSearch* owner = search.object;
    BSAutoLock guard(&owner->lock);
    owner->result = 0;
}
}   // namespace ns_CombatTargetLocationSearchResult_dtor

// @f4 0x141093df0  game/ai/combat/CombatTargetMap.cpp:493
namespace ns_CombatTargetLocationSearchResult_SaveGame {
struct CombatTargetLocationSearchResult;

struct CombatTargetLocationSearchResult
{
	char pad00[0x10];
	unsigned __int64 spTargetLocationSearch;
	unsigned __int64 spTargetLocation;
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatTargetLocationSearchResult_SaveGame(const CombatTargetLocationSearchResult* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spTargetLocationSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spTargetLocation);
}
}   // namespace ns_CombatTargetLocationSearchResult_SaveGame

// @f4 0x141093e30  game/ai/combat/CombatTargetMap.cpp:501
namespace ns_CombatTargetLocationSearchResult_LoadGame {
class BGSLoadGameBuffer;
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

class CombatTargetLocationSearch;
class CombatTargetLocation;
struct CombatTargetLocationSearchResult {
    uint8_t unk00[0x10];
    void* spTargetLocationSearch;
    void* spTargetLocation;
};

struct RefCounted {
    volatile long refCount;
};

static inline void AssignRef(void** slot, void* obj)
{
    void* old = *slot;
    if (old == obj) {
        return;
    }
    if (obj != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(obj) + 8)->refCount);
    }
    *slot = obj;
    if (old != nullptr) {
        long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(old) + 8)->refCount);
        if (v == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
        }
    }
}

extern "C" void CombatTargetLocationSearchResult_LoadGame(CombatTargetLocationSearchResult* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    void* rbx = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spTargetLocationSearch, rbx);
    void* rsi = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spTargetLocation, rsi);
}
}   // namespace ns_CombatTargetLocationSearchResult_LoadGame

// @f4 0x141093ec0  game/ai/combat/CombatTargetMap.cpp:43
namespace ns_CombatTargetLocationSearchResult_GetObjectType {
extern uint32_t CombatTargetLocationSearchResult_GetClassType_local_static_guard, CombatTargetLocationSearchResult_GetClassType_uiclassType;
extern const char str_CombatTargetLocationSearchResult[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t CombatTargetLocationSearchResult_GetObjectType() {
    if (!(CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocationSearchResult);
    }
    return CombatTargetLocationSearchResult_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearchResult_GetObjectType

// @f4 0x141093f00  game/ai/combat/CombatTargetMap.cpp:513
namespace ns_CombatTargetReservation_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The actors that reserved one combat target.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatTargetReservation {
public:
    CombatTargetReservation(uint32_t targetHandle);

    uint32_t targetHandle;
    BSTArray reservations;
};

// src: modding community (Buffout 4 PDB)
CombatTargetReservation::CombatTargetReservation(uint32_t targetHandle) : targetHandle(targetHandle)
{
}
}   // namespace ns_CombatTargetReservation_ctor

// @f4 0x141094960  game/ai/combat/CombatTargetMap.cpp:674
struct KeyedEntry {
    uint64_t unk00;
    uint64_t unk08;
    void* key;
};

struct KeyedArray {
    KeyedEntry* data;
    uint64_t unk08;
    uint32_t size;
};

void CombatTargetReservationUtilities_ClearReservation_BSTArray(KeyedArray* array, uint32_t index);

struct KeyedList {
    uint64_t unk00;
    KeyedArray entries;
};

// Removes the entry for key; true when the list is then empty.
bool CombatTargetReservation_UnreserveTarget(KeyedList* list, void* key) {
    for (uint32_t i = 0; i < list->entries.size; ++i) {
        if (list->entries.data[i].key == key) {
            CombatTargetReservationUtilities_ClearReservation_BSTArray(&list->entries, i);
            break;
        }
    }
    return list->entries.size == 0;
}

// @f4 0x141094be0  game/ai/combat/CombatTargetMap.cpp:717
namespace ns_CombatTargetReservation_GetReservedAngle {

struct CombatTargetLocation  // src: PDB 1.10.155
{
    unsigned char pad[0x10];
    unsigned int uiTargetID;
};

struct CombatTargetArc : CombatTargetLocationAngle  // src: PDB 1.10.155
{
    CombatTargetLocation* pTargetLocation;
};

struct CombatTargetArcArray  // src: PDB 1.10.155 (BSTArray<CombatTargetArc,BSTArrayHeapAllocator>)
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatTargetReservation  // src: PDB 1.10.155
{
    unsigned int uiTargetID;
    CombatTargetArcArray ArcArray;
    char GetReservedAngle(unsigned int* ahActor, CombatTargetLocationAngle& arAngle);
};

// Returns the angle reserved for the given actor, if any.  // src: PDB 1.10.155
char CombatTargetReservation::GetReservedAngle(unsigned int* ahActor, CombatTargetLocationAngle& arAngle)
{
    unsigned int iSize = ArcArray.base.size;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        CombatTargetArc* pArc = (CombatTargetArc*)ArcArray.allocator.data + i;
        CombatTargetLocation* pTarget = pArc->pTargetLocation;
        if (pTarget != nullptr && pTarget->uiTargetID == *ahActor)
        {
            CombatTargetLocationAngle angle = *pArc;
            arAngle = angle;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatTargetReservation_GetReservedAngle

// @f4 0x141094ee0  game/ai/combat/CombatTargetMap.cpp:773
namespace ns_CombatTargetReservation_GetReservedTargetLocation {

template <uint32_t Bits, uint32_t Offset>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    uint32_t handle;
};


class CombatTargetLocation {
public:
    uint8_t pad0[0x10];
    uint32_t hOwner;
    int32_t uiTargetID;
    uint8_t pad18[0x20];
};

struct CombatTargetArc {
    uint8_t pad0[0x10];
    CombatTargetLocation* location;

    bool IsReservedBy(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
        return location && location->hOwner == ahActor.handle;
    }
};


class CombatTargetReservation {
public:
    uint32_t uiTargetID;
    int32_t pad04;
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;

    CombatTargetLocation* GetReservedTargetLocation(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};

// src: PC_PDB_2019 0x141094ee0
CombatTargetLocation* CombatTargetReservation::GetReservedTargetLocation(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    uint32_t foundIndex;
    foundIndex = 0xFFFFFFFFu;
    for (unsigned int i = 0; i < ArcArray.size && 0xFFFFFFFFu == foundIndex; ++i) {
        CombatTargetArc* arcs = static_cast<CombatTargetArc*>(ArcArray.data);
        if (arcs[i].IsReservedBy(ahActor)) {
            foundIndex = i;
        }
    }
    return foundIndex < 0xFFFFFFFFu ? static_cast<CombatTargetArc*>(ArcArray.data)[foundIndex].location : nullptr;
}
}   // namespace ns_CombatTargetReservation_GetReservedTargetLocation

// @f4 0x1410952d0  game/ai/combat/CombatTargetMap.cpp:879
namespace ns_CombatTargetMap_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern char BSTScatterTableKernel_deadbeef_CombatTargetReservation[];

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock
{
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

#pragma pack(push, 1)
struct CombatTargetMap
{
    CombatTargetMap* CombatTargetMap_ctor();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t ReservationMap_uiLastFree;           // 0x1c
    const void* ReservationMap_pTerminator;      // 0x20
    char pad28[8];
    uint64_t ReservationMap_pTable;           // 0x30
    BSSpinLock_BSReadWriteLock_ctor lock;  // 0x38
};
#pragma pack(pop)

CombatTargetMap* CombatTargetMap::CombatTargetMap_ctor()
{
    BSTSingletonSDMBase_pinstanceS_CombatTargetMap = this;
    a14 = 0;
    ReservationMap_uiLastFree = 0;
    ReservationMap_pTerminator = BSTScatterTableKernel_deadbeef_CombatTargetReservation;
    ReservationMap_pTable = 0;
    lock.BSSpinLock_BSReadWriteLock_ctor::BSSpinLock_BSReadWriteLock_ctor();
    return this;
}
}   // namespace ns_CombatTargetMap_ctor

// @f4 0x141095320  game/ai/combat/CombatTargetMap.cpp:884
namespace ns_CombatTargetMap_dtor {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct CombatTargetMap {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer(void* list, void** removed, void* extra);   // takes from the list
void BSTScatterTableBase_dtor_CombatTargetReservation(void* list);                                // then finishes it
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;                                     // cleared afterwards

// src: the function's name is not known. Runs BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer (into a local) and BSTScatterTableBase_dtor_CombatTargetReservation on the +0x10 list, then clears
// BSTSingletonSDMBase_pinstanceS_CombatTargetMap.
void CombatTargetMap_dtor(CombatTargetMap* owner)
{
    void* list = owner->list;
    void* removed;
    BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer(list, &removed, 0);
    BSTScatterTableBase_dtor_CombatTargetReservation(list);
    BSTSingletonSDMBase_pinstanceS_CombatTargetMap = 0;
}
}   // namespace ns_CombatTargetMap_dtor

// @f4 0x141095a70  game/ai/combat/CombatTargetMap.cpp:997
namespace ns_CombatTargetMap_GetReservedAngle {

template <uint32_t Bits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) {
        this->handle = rhs.handle;
    }
};

class CombatTargetReservation {
public:
    bool GetReservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiData, uint32_t auiInit);
}


struct ReservationEntry {
    uint32_t key;
    CombatTargetReservation* value;
    ReservationEntry* next;
};

struct ReservationScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    ReservationEntry* sentinel;
    uint64_t unk20;
    ReservationEntry* entries;

    ReservationEntry* Find(uint32_t key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!entries) {
            return 0;
        }
        ReservationEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
};

class CombatTargetMap {
public:
    uint64_t unk00;
    ReservationScatterTable ReservationMap;
    mutable BSReadWriteLock Lock;

    bool GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    void Enter(BSReadWriteLock& lock) { pLock = &lock; pLock->LockForRead(); }
    void Leave() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x141095a70
bool CombatTargetMap::GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const {
    BSAutoReadLock autoLock;
    autoLock.Enter(Lock);

    bool result;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, auiTargetID, 0);
    ReservationEntry* found = 0;
    if (ReservationMap.entries) {
        ReservationEntry* entry = &ReservationMap.entries[hash & (ReservationMap.capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == auiTargetID) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ReservationMap.sentinel);
        }
    }
    CombatTargetReservation* reservation = 0;
    if (found) {
        reservation = found->value;
    }
    if (reservation) {
        result = reservation->GetReservedAngle(ahActor, arAngle);
    } else {
        result = false;
    }

    autoLock.Leave();
    return result;
}
}   // namespace ns_CombatTargetMap_GetReservedAngle

// @f4 0x141095ce0  game/ai/combat/CombatTargetMap.cpp:1031
namespace ns_CombatTargetMap_GetReservedTargetLocation {
// addr: 0x141095ce0
// src: public symbol PC_PDB_2019 0x141095ce0
// CombatTargetMap::GetReservedTargetLocation(auiTargetID, ahActor)

class CombatTargetLocation;
class LocalCombatTargetReservation;
class BSReadWriteLock;

template <int ID, int Version>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() { iHandle = other.iHandle; }
};

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self) throw();
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed) throw();
// CombatTargetReservation::GetReservedTargetLocation
extern CombatTargetLocation* CombatTargetReservation_GetReservedTargetLocation(const LocalCombatTargetReservation* self, BSPointerHandle<Actor> ahActor) throw();

class BSReadWriteLock
{
public:
    void LockForRead() throw() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() throw() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock* lock;
};

struct BSTTuple
{
    uint32_t key;                                   // 0x00
    LocalCombatTargetReservation* value;       // 0x08
};

struct BSTScatterTableEntry : public BSTTuple
{
    BSTScatterTableEntry* next;           // 0x10
};

struct BSTScatterTableIterator
{
    BSTScatterTableIterator(BSTScatterTableEntry* e) throw() : entry(e) {}
    bool operator!=(const BSTScatterTableIterator& rhs) const throw() { return entry != rhs.entry; }
    BSTScatterTableEntry* operator->() const throw() { return entry; }
    BSTScatterTableEntry* entry;
};

class CombatTargetMap
{
public:
    BSTScatterTableEntry* FindEntry(unsigned int key, uint32_t hash) const throw()
    {
        if (!ReservationMap_pTable)
            return 0;
        BSTScatterTableEntry* entry = &ReservationMap_pTable[hash & (ReservationMap_uiSize - 1)];
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->next;
        } while (entry && entry != ReservationMap_pTerminator);
        return 0;
    }

    CombatTargetLocation* CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor) const;

    char pad00[0x14];
    uint32_t ReservationMap_uiSize;                              // 0x14
    char pad18[8];
    BSTScatterTableEntry* ReservationMap_pTerminator;       // 0x20
    char pad28[8];
    BSTScatterTableEntry* ReservationMap_pTable;        // 0x30
    BSReadWriteLock Lock;                 // 0x38
};

CombatTargetLocation* CombatTargetMap::CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor) const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&Lock));
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, auiTargetID, 0);
    BSTScatterTableIterator it(FindEntry(auiTargetID, hash));
    if (it != BSTScatterTableIterator(0) && it->value)
        return CombatTargetReservation_GetReservedTargetLocation(it->value, ahActor);
    return 0;
}
}   // namespace ns_CombatTargetMap_GetReservedTargetLocation

// @f4 0x141096280  game/ai/combat/CombatTargetMap.cpp:1184
namespace ns_CombatPathingGoalPolicyFindTargetLocation_IsGoal {
struct CombatPathingGoalPolicyFindTargetLocation;
struct CombatNavmeshSearchNode;

struct CombatPathingGoalPolicyFindTargetLocation
{
	unsigned __int64 pSearch;
	unsigned __int64 Goal_pNavMesh;
	unsigned short Goal_usTriangle;
	char pad12[0x16];
	unsigned __int64 spTargetLocationSearch;
    unsigned char IsGoal(CombatNavmeshSearchNode* apArg1);
};

struct CombatNavmeshSearchNode
{
	unsigned __int64 pNavMesh;
	unsigned short usTriangle;
};

unsigned char CombatTargetLocationSearch_FindGoal(unsigned __int64, CombatNavmeshSearchNode*, unsigned __int64);

unsigned char CombatPathingGoalPolicyFindTargetLocation::IsGoal(CombatNavmeshSearchNode* arNode)
{
	unsigned __int64 u282 = spTargetLocationSearch;
	if (u282)
	{
	return CombatTargetLocationSearch_FindGoal(u282, arNode, pSearch);

	}
	if (arNode->pNavMesh == Goal_pNavMesh)
	{
	unsigned short u102 = Goal_usTriangle;
	if (arNode->usTriangle == (unsigned short)u102)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_IsGoal

// @f4 0x1410962c0  game/ai/combat/CombatTargetMap.cpp:1199
uint8_t CombatPathingGoalPolicyFindTargetLocation_GetGoalLocation(uint64_t self, uint64_t arGoalLocation)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x6c);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x14);
        *reinterpret_cast<uint32_t*>(arGoalLocation) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x18);
        *reinterpret_cast<uint32_t*>(arGoalLocation + 0x4) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x1c);
        *reinterpret_cast<uint32_t*>(arGoalLocation + 0x8) = value8;
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    *reinterpret_cast<uint32_t*>(arGoalLocation) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(self + 0x1c);
    *reinterpret_cast<uint32_t*>(arGoalLocation + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    *reinterpret_cast<uint32_t*>(arGoalLocation + 0x8) = value6;
    return 1;
}

// @f4 0x141096310  game/ai/combat/CombatTargetMap.cpp:1214
namespace ns_CombatPathingGoalPolicyFindTargetLocation_SaveGame {
struct CombatPathingGoalPolicyFindTargetLocation {
    char m_pad_0[0x28];
    CombatTargetLocationSearch* spTargetLocationSearch;
    void SaveGame(unsigned __int64 a);
};

extern "C" void CombatObjectT_Save_CombatObject(unsigned __int64, void*);
void CombatPathingGoalPolicyFindTargetLocation::SaveGame(unsigned __int64 apSaveGameBuffer) { CombatObjectT_Save_CombatObject(apSaveGameBuffer, spTargetLocationSearch); }
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_SaveGame

// @f4 0x141096330  game/ai/combat/CombatTargetMap.cpp:1221
namespace ns_CombatPathingGoalPolicyFindTargetLocation_LoadGame {
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t CombatPathingGoalPolicyFindTargetLocation_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    const uint64_t callResult121 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value171 == callResult121) {
        return callResult121;
    } else {
        if (!(callResult121 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult121)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x28) = callResult121;
        if (value171 == 0) {
            return callResult121;
        } else {
            const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value171)->value));
            if (atomicValue441 != 0) {
                return callResult121;
            } else {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value171);
                return reinterpret_cast<NiRefObject*>(value171)->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_LoadGame

// @f4 0x1410964f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_a681f73b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetMap_lambda_a681f73b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatTargetMap_lambda_a681f73b_operator_call

// @f4 0x141096570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_01f09b00_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetMap_lambda_01f09b00_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatTargetMap_lambda_01f09b00_operator_call

// @f4 0x141096600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_45b89d20_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatTargetMap_lambda_45b89d20_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_45b89d20_operator_call

// @f4 0x141096620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_45b89d20_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatTargetMap_lambda_45b89d20_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_45b89d20_helper_func_cdecl

// @f4 0x141096670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_648ee4cc_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatTargetMap_lambda_648ee4cc_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatTargetMap_lambda_648ee4cc_operator_call

// @f4 0x1410966c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_648ee4cc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetMap_lambda_648ee4cc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTargetMap_lambda_648ee4cc_helper_func_cdecl

// @f4 0x141096730  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatTargetMap_lambda_0151eece_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096730
int CombatTargetMap_lambda_0151eece_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_0151eece_operator_call

// @f4 0x141096800  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatTargetMap_lambda_ce0e782e_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096800
int CombatTargetMap_lambda_ce0e782e_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.pointer));

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_ce0e782e_operator_call

// @f4 0x141096960  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_CombatTargetLocationData {
struct CombatTargetLocationAngle {
    float fAngle;
    float fWidth;
};

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct CombatTargetLocationData {
    unsigned int id;
    CombatTargetLocationAngle angle;
    uint32_t Angle_fStart;
    uint32_t Angle_fEnd;
    NiPoint3 point;
};

struct TypedHeader {
    CombatTargetLocationData* data;
    uint32_t capacity;
};

struct Array {
    union {
        BSTArrayHeapAllocator allocator;
        TypedHeader typed;
    };
    BSTArrayBase base;
};

struct AllocatorStorage {
    void* unk00;
    BSTArrayHeapAllocator* allocator;
};

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];

void CombatTargetLocationAngle_ctor(CombatTargetLocationAngle* angle, float first, float second);


// src: PC_PDB_2019 0x141096960
uint32_t BSTArray_Add_CombatTargetLocationData(Array* array, unsigned int aP0, float aP1, float aP2, const NiPoint3* aP3)
{
    AllocatorStorage allocator;
    void* derivedVtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    allocator.allocator = &array->allocator;
    allocator.unk00 = derivedVtable;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator),
        (&array->allocator.capacity)[0],
        sizeof(CombatTargetLocationData));

    void* baseVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
    allocator.unk00 = baseVtable;

    if (index != (uint32_t)-1) {
        float pointX = aP3->x;
        float pointY = aP3->y;
        float pointZ = aP3->z;
        uint32_t slot = index;
        CombatTargetLocationData* item = array->typed.data + slot;
        if (item != 0) {
            item->id = aP0;
            CombatTargetLocationAngle_ctor(&item->angle, aP1, aP2);
            (&item->point.x)[0] = pointX;
            (&item->point.y)[0] = pointY;
            (&item->point.z)[0] = pointZ;
        }
    }

    return index;
}
}   // namespace ns_BSTArray_Add_CombatTargetLocationData

// @f4 0x141096a70  bscore/BSTArray.inl:641
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_CombatTargetLocationAngle(uint64_t, uint32_t, uint32_t, float, float);

uint32_t BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float(uint64_t self, float aP0, float aP1)
{
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(self));
    const uint32_t callResult651 = reinterpret_cast<BSTArrayBase*>((self + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value251), static_cast<uint32_t>(16));
    if (!(callResult651 == 0xffffffffu)) {
        BSTArray_ConstructItems_CombatTargetLocationAngle(self, callResult651, 1, aP0, aP1);
    }
    return callResult651;
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float

// @f4 0x141096fa0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_0151eece {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_0151eece(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_0151eece

// @f4 0x1410971b0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ce0e782e {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_ce0e782e(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ce0e782e

// @f4 0x1410973c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation {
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
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation

// @f4 0x141097490  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatTargetMap {
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, unsigned int> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141097490
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CombatTargetMap

// @f4 0x141097680  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatTargetLocationAngle {
// addr: 0x141097680
// src: reasoned layout from PC_PDB_2019 0x141097680, BSTArray ConstructItems of CombatTargetLocationAngle

extern const float DEG_360_CombatTargetMap;

struct LocalCombatTargetLocationAngle
{
    float fAngle;
    float fRange;
    float fMin;
    float fMax;
};

struct ScrapArray
{
    void* heap;
    LocalCombatTargetLocationAngle* data;
};

void BSTArray_ConstructItems_CombatTargetLocationAngle(ScrapArray* self, unsigned int aiStartIndex, unsigned int aiCount, float aP0, float aP1)
{
    LocalCombatTargetLocationAngle* p = self->data + aiStartIndex;
    if (aiCount == 0)
        return;
    const float fPeriod = DEG_360_CombatTargetMap;
    for (unsigned int i = 0; i != aiCount; ++i, ++p)
    {
        if (p)
        {
            p->fAngle = aP0;
            p->fRange = aP1;
            float r = fmodf(aP0 - aP1 * 0.5f, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            p->fMin = r;
            r = fmodf(aP1 * 0.5f + aP0, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            p->fMax = r;
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatTargetLocationAngle

// @f4 0x141097780  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap {
class CombatTargetArc
{
public:
    void* pTarget;
    float fData[4];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141097780
template <>
template <>
bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::CopyTo<CombatTargetArc, BSScrapArrayAllocator>(BSTArray<CombatTargetArc, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap

// @f4 0x1410978e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2 {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1410978e0
template <>
template <>
bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::CopyTo<CombatTargetArc, BSTArrayHeapAllocator>(BSTArray<CombatTargetArc, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2

// @f4 0x141097b30  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ab4ca9c6 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_ab4ca9c6(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_ab4ca9c6

// @f4 0x141097b80  bscore/bstarrayalg.h:197
namespace ns_Find_CombatTargetArc {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

// A 32-bit handle to an actor.  src: modding community
class ActorHandle {
public:
    ActorHandle(const ActorHandle& other) : handle(other.handle) {}
    bool operator==(const ActorHandle& other) const { return handle == other.handle; }

    uint32_t handle;
};

struct CombatTarget {
    uint8_t unk00[0x10];
    ActorHandle targetHandle;
};

// src: RTTI (template argument)
struct CombatTargetArc {
    uint8_t unk00[0x10];
    CombatTarget* target;
};

struct MatchesTargetFunctor {
    bool operator()(const CombatTargetArc& arc, ActorHandle handle) const {
        return arc.target && arc.target->targetHandle == handle;
    }
};

template <class T, class F, class V>
uint32_t Find(const BSTArray<T>& arArray, const V& arValue, uint32_t aiStartIndex, const F& arFunctor) {
    uint32_t result = static_cast<uint32_t>(-1);
    for (uint32_t i = aiStartIndex; i < arArray.size && result == static_cast<uint32_t>(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: RTTI (Find<CombatTargetArc, lambda, BSTArrayHeapAllocator, BSPointerHandle<Actor>>)
uint32_t Find_CombatTargetArc(const BSTArray<CombatTargetArc>& arArray, const ActorHandle& arValue, uint32_t aiStartIndex,
                       const MatchesTargetFunctor& arFunctor) {
    return Find(arArray, arValue, aiStartIndex, arFunctor);
}
}   // namespace ns_Find_CombatTargetArc

// @f4 0x141097be0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_uint {

// BSTArray<uint32_t, BSTArrayHeapAllocator>
template <>
class BSTArray<uint32_t, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<uint32_t, ArrayQuickSortFunctor<uint32_t>, BSTArrayHeapAllocator, uint32_t>(BSTArray<uint32_t, BSTArrayHeapAllocator>& array, uint32_t& key, ArrayQuickSortFunctor<uint32_t>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            uint32_t& item = static_cast<uint32_t*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_uint

// @f4 0x141097c60  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141097c60
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef unsigned int SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor_bool

// @f4 0x141097d00  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_CombatTargetMap {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, uint32_t>, TupleUtils::FirstObjectSortingFunctor<float, uint32_t>, BSScrapArrayAllocator, BSTTuple<float, uint32_t>>(BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator>& array, BSTTuple<float, uint32_t>& key, TupleUtils::FirstObjectSortingFunctor<float, uint32_t>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, uint32_t>& item = static_cast<BSTTuple<float, uint32_t>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_CombatTargetMap

// @f4 0x141097d80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};


// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141097d80
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<float, unsigned int> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, unsigned int>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, unsigned int>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool

// @f4 0x141097e20  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_7a4c49ee {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_7a4c49ee2d70286ddc6d5994f45b445b_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest7a4c49ee2d70286ddc6d5994f45b445b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_7a4c49ee2d70286ddc6d5994f45b445b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_7a4c49ee(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_7a4c49ee<ShapeTest7a4c49ee2d70286ddc6d5994f45b445b>(ShapeTest7a4c49ee2d70286ddc6d5994f45b445b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7a4c49ee

// @f4 0x141097ef0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a0ee68b5 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_a0ee68b5986b4cc3303fca2722f3fbfd_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_a0ee68b5986b4cc3303fca2722f3fbfd_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_a0ee68b5(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_a0ee68b5<ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd>(ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0ee68b5

// @f4 0x141097fc0  bscore/BSTArray.h:712
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858 {
struct Element
{
    uint8_t unknown000[0x18];
};

class Visitor
{
public:
    uint32_t CombatTargetMap_lambda_cbda6858_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatTargetMap_lambda_cbda6858_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858

// @f4 0x141098070  game/ai/combat/CombatTargetMap.cpp:1044
namespace ns_CombatTargetMap_ForEachTargetArc_lambda_cbda6858 {
// src: PC_PDB_2019 0x141098070

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}


struct ArcEntry {
    unsigned int key;
    unsigned int pad;
    void* arcs;
    ArcEntry* next;
};

struct CombatTargetMap {
    char pad00[0x14];
    unsigned int count;
    char pad18[0x08];
    ArcEntry* mapEnd;
    char pad28[0x08];
    ArcEntry* table;
    BSReadWriteLock Lock;
};

extern "C" void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(void* arcs, void const* functor);

struct WLock { BSReadWriteLock* p; };

struct Result { ArcEntry* e; bool ok; };
static inline void CallArcs(Result const& r, void const* f) {
    if (r.ok) BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858((char*)r.e->arcs + 8, f);
}

extern "C" void CombatTargetMap_ForEachTargetArc_lambda_cbda6858(CombatTargetMap* self, unsigned int auiTargetID, void const* arFunctor)
{
    WLock lr = { &self->Lock };
    lr.p->LockForRead();
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiTargetID, 0);
    ArcEntry* found = 0;
    ArcEntry* tbl = self->table;
    if (tbl) {
        ArcEntry* e = tbl + ((unsigned __int64)(self->count - 1) & (unsigned __int64)crc);
        if (e && e->next != found) {
            do {
                if (e->key == auiTargetID) { found = e; break; }
                e = e->next;
                if (!e) break;
                if (e == self->mapEnd) break;
            } while (e);
        }
    }
    Result r = { found, found != 0 };
    CallArcs(r, arFunctor);
    if (lr.p) lr.p->UnlockRead();
}
}   // namespace ns_CombatTargetMap_ForEachTargetArc_lambda_cbda6858

// @f4 0x141098130  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_CombatTargetMap(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x1410981a0  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return CombatPathBuilderStandard_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderStandard_GetClassType_uiclassType;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> FindTargetRequest;

// src: PC_PDB_2019 0x1410981a0
template <>
unsigned int GetBuilderType<const FindTargetRequest>(const FindTargetRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098200  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindTargetLocation {
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;
extern int CombatPathBuilderStandard_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindTargetLocation()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard = CombatPathBuilderStandard_GetClassType_local_static_guard | 1;
        int result;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = result;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098250  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindTargetLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindTargetLocationType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFindTargetLocation", nullptr, nullptr);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410982c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_CombatTargetReservation {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_CombatTargetReservation(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_CombatTargetReservation

// @f4 0x1410984b0  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();

void CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult(void*, Arg1* arpCombatObject)
{
	unsigned __int64 combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();
	unsigned __int64 v0 = combatObjectSaveLoadManager;
	arpCombatObject->u0 = v0;
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult

// @f4 0x1410984d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor

// @f4 0x141098640  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatTargetReservation(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatTargetReservation(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableKernel

// @f4 0x1410986d0  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_uint_ArrayQuickSortFunctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int>)
unsigned int SortedFind_uint_ArrayQuickSortFunctor(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_uint_ArrayQuickSortFunctor

// @f4 0x141098760  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_unsigned_int_BSTArrayHeapAllocator {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,BSTArrayHeapAllocator> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,BSTArrayHeapAllocator>)
unsigned int SortedFind_unsigned_int_BSTArrayHeapAllocator(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_unsigned_int_BSTArrayHeapAllocator

// @f4 0x1410987f0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_uint_ArrayQuickSortFunctor {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor(const SortedArray* entries, const uint32_t& entry);
extern void BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const uint32_t& entry);

int32_t SortedInsert_uint_ArrayQuickSortFunctor(SortedArray* arArray, const uint32_t& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor(arArray, arValue);
    if (index != -1)
        BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_uint_ArrayQuickSortFunctor

// @f4 0x1410988d0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_float_uint_FirstObjectSortingFunctor {
int FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils(void* object, void* value);
void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert(void* object, int index, void* value);

int SortedInsert_float_uint_FirstObjectSortingFunctor(void* arArray, void* arValue)
{
    int index = FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils(arArray, arValue);
    if (index != -1)
        BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_float_uint_FirstObjectSortingFunctor

// @f4 0x141098920  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_4;

uint32_t CombatPathT_GetClassType_CombatTargetMap();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatTargetMap();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_4;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410989e0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_7;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_4;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_7;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_4;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x141098aa0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_4;
extern char AutoRegisterCombatObject_vftable;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_4;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x141098b60  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_3;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_3;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098c20  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocation_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocation;
extern char AutoRegisterCombatObject_CombatTargetLocation_vftable;
extern unsigned int CombatTargetLocation_GetClassType_uiclassType;
extern unsigned int CombatTargetLocation_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocation_ctor(Registrant* object)
{
    if ((CombatTargetLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocation");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocation_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocation;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocation_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocation_ctor

// @f4 0x141098d10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocationSearch;
extern char AutoRegisterCombatObject_CombatTargetLocationSearch_vftable;
extern unsigned int CombatTargetLocationSearch_GetClassType_uiclassType;
extern unsigned int CombatTargetLocationSearch_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocationSearch_ctor(Registrant* object)
{
    if ((CombatTargetLocationSearch_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearch");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocationSearch_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocationSearch;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocationSearch_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_ctor

// @f4 0x141098e00  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocationSearchResult;
extern char AutoRegisterCombatObject_CombatTargetLocationSearchResult_vftable;
extern unsigned int CombatTargetLocationSearchResult_GetClassType_uiclassType;
extern unsigned int CombatTargetLocationSearchResult_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor(Registrant* object)
{
    if ((CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearchResult");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocationSearchResult_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocationSearchResult;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocationSearchResult_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor

// @f4 0x141098ef0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_17;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_18;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_19;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_20;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_21;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_22;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_17;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_18;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_19;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_20;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_21;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_22;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098f80
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_13;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_14;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_15;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_16;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_13;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_14;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_15;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_16;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099000  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
class Class;

extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
extern char AutoRegisterCreator_vftable_CombatPathDestinationActor;
extern void* BSTSingletonImplicit_QInstance_CombatObjectBase(Class*, void*);
extern void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void*, void*, Class**);

// Stand-in for the registered factory object (Q5 flagged until include/ has the class).
class Class {
public:
    void* vtbl;              // +0x00
};

void* AutoRegisterCreator_ctor_CombatPathDestinationActor(Class* self, void* arIdentifier)
{
    self->vtbl = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
    Class* tmp = self;
    void* r = BSTSingletonImplicit_QInstance_CombatObjectBase(self, arIdentifier);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((char*)r + 8, arIdentifier, &tmp);
    self->vtbl = &AutoRegisterCreator_vftable_CombatPathDestinationActor;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x141099050  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationActor;
template <class Path>
class CombatSharedPathT;
template <class Goal, class Search>
class CombatPathRequestGeneric;
template <class Shared, class Request, class Destination>
class CombatPathT;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

// The self-registering factory of one concrete type.  src: RTTI
template <class Type, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Type, typename Manager::BaseType>, Manager> {
public:
    AutoRegisterCreator(const typename Manager::KeyType& key);

    virtual typename Manager::BaseType* Create();
};

// src: RTTI (the two vtables this constructor installs)
template <class Type, class Manager>
AutoRegisterCreator<Type, Manager>::AutoRegisterCreator(const typename Manager::KeyType& key)
    : AutoRegisterFactory<BSTDerivedCreator<Type, typename Manager::BaseType>, Manager>(key)
{
}

template AutoRegisterCreator<
    CombatPathT<CombatSharedPathT<CombatPath>,
                CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                CombatPathDestinationActor>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >::AutoRegisterCreator(const uint32_t& key);
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x1410990a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410990f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099140  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099190  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocation;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetLocation

// @f4 0x1410991e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetLocationSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocationSearch;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetLocationSearch

// @f4 0x141099230  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatTargetLocationSearchResult {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatTargetLocationSearchResult;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatTargetLocationSearchResult

// @f4 0x141099280  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410992d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationActor;
template <class Path>
class CombatSharedPathT;
template <class Goal, class Search>
class CombatPathRequestGeneric;
template <class Shared, class Request, class Destination>
class CombatPathT;
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->factories.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

// src: RTTI (the vtable this constructor installs)
template AutoRegisterFactory<
    BSTDerivedCreator<
        CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationActor>,
        CombatObjectBase>,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> >::AutoRegisterFactory(const uint32_t& key);
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x141099320  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x141099370  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x1410993c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
class CombatPathingGoalPolicyFindTargetLocation;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,
    CombatPathingSearchPolicyStandard> FindTargetLocationRequest;

struct PathingFactoryMap;
typedef BSTDerivedCreator<FindTargetLocationRequest, BSPathingRequest> FindTargetLocationCreator;

template <class Product, int BucketCount>
class BSTSmartPointerPathingFactoryManager;

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<FindTargetLocationCreator, PathingFactoryManager> FindTargetLocationFactory;

struct PathingFactoryMap
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(const uint32_t& key, FindTargetLocationFactory* const& factory);
};

template <class Product, int BucketCount>
class BSTSmartPointerPathingFactoryManager
{
public:
    const void* dispatch;
    PathingFactoryMap factories;

    static BSTSmartPointerPathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BSPathingRequest()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, this);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(const uint32_t& key);
};

template <>
FindTargetLocationFactory* FindTargetLocationFactory::AutoRegisterFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(const uint32_t& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099410  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetLocation {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocation;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetLocation

// @f4 0x141099460  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetLocationSearch {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetLocationSearch;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetLocationSearch

// @f4 0x1410994b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatTargetLocationSearchResult {
class CombatTargetLocationSearchResult;
class CombatObjectBase;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t   unk00;
    CreatorMap creators; // 0x08
};

BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512>* BSTSingletonImplicit_QInstance_CombatObjectBase();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& id);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>,
                            BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > SearchResultCreator;

void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CreatorMap* creators, const uint32_t& id, SearchResultCreator** creator);

// Registers this creator with the combat object factory under the given id.
template <>
SearchResultCreator::AutoRegisterFactory(const uint32_t& id)
{
    AutoRegisterFactory* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&BSTSingletonImplicit_QInstance_CombatObjectBase()->creators, id, &self);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatTargetLocationSearchResult

// @f4 0x141099500  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1410995c0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindTargetLocation;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindTargetLocation;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099680  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,uint>>: a BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>.
class BSTTupleFloatUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapArray* BSTTupleFloatUintScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_ctor

// @f4 0x1410996f0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatTargetArc_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_CombatTargetArc_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_CombatTargetArc_ctor

// @f4 0x141099720  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatTargetLocationAngle_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_CombatTargetLocationAngle_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_CombatTargetLocationAngle_ctor

// @f4 0x141099750  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
class BSTTupleFloatUintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapBSTArray* BSTTupleFloatUintScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x1410997c0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410997e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor {
// Constructs the element count of a BSTArray (sets it to zero).
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

// Stand-in: two pointers and a count, followed by an array count block at +0x18.
struct LocalStand {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase unk18;

    LocalStand* BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor();
};

LocalStand* LocalStand::BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor()
{
    unk00 = 0;
    unk08 = 0;
    unk10 = 0;
    BSTArrayBase_ctor(&unk18);
    return this;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor

// @f4 0x141099810  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141099830  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor

// @f4 0x141099b20  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation {
// src: PC_PDB_2019 0x141099b20 (Game/AI/Combat/CombatTargetMap.cpp)

class CombatNavmeshSearch;

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to what the search setup reads)
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual bool CheckSearch(CombatNavmeshSearch* apSearch);   // 08 (reasoned name)

};

// src: PC_PDB_2019 (CombatNavmeshSearch, reduced)
class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char m_unk008[0x170 - 0x8];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    char m_unk178[0x1c8 - 0x178];
    int eState;                                                                          // 1c8 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindTargetLocation, reduced)
class CombatTargetLocationSearch;
class CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicyFindTargetLocation() : pSearch(0), pTargetMap(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00 (reasoned names)
    char m_unk08[0x28 - 0x08];
    CombatTargetLocationSearch* pTargetMap;               // 28
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, reduced)
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pFirst(0), pSecond(0), usCount(0), usStep(1), bDone(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pFirst;            // 00 (reasoned names)
    CombatPathingRequest* pSecond;           // 08
    unsigned short usCount;  // 10
    unsigned short usStep;   // 12
    bool bDone;              // 14
};

// src: PC_PDB_2019
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw();
    virtual ~CombatNavmeshSearchT();
};

template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw()
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CheckSearch(this))
        eState = 2;
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099bc0  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindTargetLocation {
// Base constructor of the object.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(ConstructedObject* object);

extern const char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindTargetLocation;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindTargetLocation(ConstructedObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindTargetLocation;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099bf0  game/ai/combat/CombatPathBuilder.h:175
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindTargetLocation[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindTargetLocation();
};
// Base class constructor.
void CombatPathBuilderStandard_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindTargetLocation()
{
    CombatPathBuilderStandard_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindTargetLocation;
    return this;
}

// @f4 0x141099c60  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


class CombatPathingGoalPolicyFindTargetLocation;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099c60
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x141099d30  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatTargetMap {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};


class CombatPathingGoalPolicyFindTargetLocation;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099d30
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x141099e00  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatTargetMap {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};


class CombatPathingGoalPolicyFindTargetLocation;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099e00
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatTargetMap

// @f4 0x141099ed0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatPath_CombatTargetMap {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; Range2_b r28; void* field30; int field38;
};



class CombatPathingGoalPolicyFindTargetLocation;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0), unk48(0x10000), unk4c(false) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
    bool unk4c;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141099ed0
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatTargetMap

// @f4 0x141099fb0  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatTargetMap {
extern "C" void CombatPathingRequest_ctor(void* self);
extern "C" void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindTargetLocation;

struct Cls {
    uint8_t unk00[0x168];
    uint64_t unk168;
    uint64_t unk170;
    uint16_t unk178;
    uint8_t unk17a[6];
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint8_t unk18c[4];
    void* unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
};

class CombatTargetLocationSearch;
struct CombatPathingGoalPolicyFindTargetLocation {
    uint64_t pSearch;
    uint64_t Goal_pNavMesh;
    uint16_t Goal_usTriangle;
    uint8_t unk12[6];
    uint32_t Goal_Location_x;
    uint32_t Goal_Location_y;
    uint32_t Goal_Location_z;
    uint8_t unk24[4];
    CombatTargetLocationSearch* spTargetLocationSearch;
};

struct CombatPathingSearchPolicyStandard {
    uint64_t pSearch;
    uint64_t pRequest;
    uint64_t unk10;
};

extern "C" Cls* CombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation(Cls* self, CombatPathingGoalPolicyFindTargetLocation* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    CombatPathingRequest_ctor(self);
    *reinterpret_cast<void**>(self) = &CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindTargetLocation;
    self->unk168 = arGoalPolicy->pSearch;
    self->unk170 = arGoalPolicy->Goal_pNavMesh;
    self->unk178 = arGoalPolicy->Goal_usTriangle;
    self->unk180 = arGoalPolicy->Goal_Location_x;
    self->unk184 = arGoalPolicy->Goal_Location_y;
    self->unk188 = arGoalPolicy->Goal_Location_z;
    self->unk190 = arGoalPolicy->spTargetLocationSearch;
    void* rax = arGoalPolicy->spTargetLocationSearch;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
    }
    self->unk190 = rax;
    self->unk198 = arSearchPolicy->pSearch;
    self->unk1a0 = arSearchPolicy->pRequest;
    self->unk1a8 = arSearchPolicy->unk10;
    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatTargetMap

// @f4 0x14109a070  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatTargetMap_2 {
// Base-class constructor of CombatPathingRequest (src: RTTI on ??_7CombatPathingRequest@@6B@).
void CombatPathingRequest_ctor();


// Storage of CombatPathingRequest; its constructor is CombatPathingRequest_ctor.
struct CombatPathingRequestBase {
    unsigned char reserved[0x160];

    CombatPathingRequestBase() { CombatPathingRequest_ctor(); }
};

template <class GoalPolicy, class SearchPolicy>
struct CombatPathingRequestGeneric : CombatPathingRequestBase {
    virtual void policyHook() {}

    void* field168;
    unsigned char reserved170[0x20];
    void* field190;
    void* field198;
    void* field1a0;
    unsigned int field1a8;
    bool field1ac;

    CombatPathingRequestGeneric();
};

// src: RTTI — constructor of CombatPathingRequestGeneric<FindTargetLocation, Standard>.
template <class GoalPolicy, class SearchPolicy>
CombatPathingRequestGeneric<GoalPolicy, SearchPolicy>::CombatPathingRequestGeneric() {
    field168 = nullptr;
    field190 = nullptr;
    field198 = nullptr;
    field1a0 = nullptr;
    field1ac = false;
    unsigned int* limit = &field1a8;
    *limit = 0x10000;
}

template struct CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatTargetMap_2

// @f4 0x14109a0f0  game/ai/combat/CombatTargetMap.h:183
namespace ns_CombatTargetArc_ctor {
void CombatTargetLocationAngle_ctor(CombatTargetArc* apThis);

CombatTargetArc* CombatTargetArc_ctor(CombatTargetArc* apThis)
{
	CombatTargetLocationAngle_ctor(apThis);
	apThis->pTargetLocation = 0;
	return apThis;
}
}   // namespace ns_CombatTargetArc_ctor

// @f4 0x14109a1f0  game/ai/combat/CombatTargetMap.h:33
namespace ns_CombatTargetLocationAngle_ctor {
// src: PC_PDB_2019 0x14109a1f0 (CombatTargetLocationAngle::CombatTargetLocationAngle, Game/AI/Combat/CombatTargetMap.cpp)

extern const float DEG_360_CombatTargetMap;   // DEG_360

// src: PC_PDB_2019 (CombatTargetLocationAngle)
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float afAngle, float afWidth);

    static float NormalizeAngle(float afAngle, float afFull)
    {
        float fResult = fmodf(afAngle, afFull);
        if (!(fResult >= 0.0f))
            fResult += afFull;
        return fResult;
    }

    float fAngle;   // 00
    float fWidth;   // 04
    float fStart;   // 08
    float fEnd;     // 0c
};

CombatTargetLocationAngle::CombatTargetLocationAngle(float afAngle, float afWidth)
{
    float fFull = DEG_360_CombatTargetMap;
    fAngle = afAngle;
    fWidth = afWidth;
    float fHalfWidth = afWidth * 0.5f;
    fStart = NormalizeAngle(afAngle - fHalfWidth, fFull);
    fEnd = NormalizeAngle(afAngle + fHalfWidth, fFull);
}
}   // namespace ns_CombatTargetLocationAngle_ctor

// @f4 0x14109a2a0  game/ai/combat/CombatTargetMap.h:88
// Angular range: centre, width and the wrapped start/end angles.
struct AngleRange
{
    float center;
    float width;
    float start;
    float end;

    AngleRange* CombatTargetLocationAngle_ctor(float centerAngle, float widthAngle);
};

struct RangeEntry
{
    uint32_t type;
    AngleRange range;
    NiPoint3 point;

    RangeEntry* CombatTargetLocationData_ctor(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position);
};

RangeEntry* RangeEntry::CombatTargetLocationData_ctor(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position)
{
    type = entryType;
    range.CombatTargetLocationAngle_ctor(centerAngle, widthAngle);
    point.x = position.x;
    point.y = position.y;
    point.z = position.z;
    return this;
}

// @f4 0x14109a2f0  game/ai/combat/CombatTargetMap.h:99
namespace ns_CombatTargetLocationSearch_ctor_CombatTargetMap {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

// src: RTTI (vtable ??_7CombatTargetLocationSearch@@6B@)
class CombatTargetLocationSearchResult;
class CombatTargetLocationSearch : public NiRefObject
{
public:
    CombatTargetLocationSearch();
    virtual ~CombatTargetLocationSearch();

    CombatTargetLocationSearchResult* pad10;                            // 0x10
    LocalBSTArray<void*> arrayA;       // 0x18
    LocalBSTArray<void*> arrayB;       // 0x30
    void* v48;                              // 0x48
    char pad50[0x70 - 0x50];
    union
    {
        struct { volatile uint32_t a; volatile uint32_t b; } p;
        volatile uint64_t w;
    } u70;                                  // 0x70
};

CombatTargetLocationSearch::CombatTargetLocationSearch()
{
    v48 = 0;
    u70.p.a = 0;
    u70.p.b = 0;
    (void)u70.w;
}
}   // namespace ns_CombatTargetLocationSearch_ctor_CombatTargetMap

// @f4 0x14109a580
namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_dtor {
struct BSTTupleFloatUint;  // BSTTuple<float,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
struct BSTTupleFloatUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatUintArrayScrap::BSScrapArray_BSTTuple_float_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_dtor

// @f4 0x14109a5b0
namespace ns_BSScrapArray_CombatTargetArc_dtor {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_CombatTargetArc_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetArcArrayScrap::BSScrapArray_CombatTargetArc_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_CombatTargetArc_dtor

// @f4 0x14109a5e0
namespace ns_BSScrapArray_CombatTargetLocationAngle_dtor {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_CombatTargetLocationAngle_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetLocationAngleArrayScrap::BSScrapArray_CombatTargetLocationAngle_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_CombatTargetLocationAngle_dtor

// @f4 0x14109a610  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x14109a640  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor {
struct CombatTargetLocationData;  // CombatTargetLocationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetLocationDataArray::BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor

// @f4 0x14109a680  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor

// @f4 0x14109a6b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor {
struct CombatTargetArc;  // CombatTargetArc
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArcArray::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor

// @f4 0x14109a6f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor

// @f4 0x14109a7f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatTargetReservation {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CombatTargetReservation(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatTargetReservation(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatTargetReservation(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatTargetReservation

// @f4 0x14109a930
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void destroy();
    long m_uiRefCount;
};

struct Owner {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* ptr;
};

void CombatNavmeshSearch_dtor(Owner* owner);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Owner* owner) {
    CombatTargetLocationSearch* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->destroy();
    CombatNavmeshSearch_dtor(owner);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109a960
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation {
struct Owner;

struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void destroy();
    long m_uiRefCount;
};

struct LocalOwner {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* ptr;
};
void CombatNavmeshSearch_dtor(Owner*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation(LocalOwner* owner) {
    CombatTargetLocationSearch* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->destroy();
    CombatNavmeshSearch_dtor((Owner*)owner);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109a990
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation {
struct Owner;
struct LocalOwner;

struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void destroy();
    long m_uiRefCount;
};

struct OwnerCopy {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* ptr;
};
void CombatNavmeshSearch_dtor(Owner*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation(OwnerCopy* owner) {
    CombatTargetLocationSearch* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->destroy();
    CombatNavmeshSearch_dtor((Owner*)(owner));
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109a9c0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation {
class Base_CombatPathBuilder_dtor
{
public:
    ~Base_CombatPathBuilder_dtor() throw();

    char storage[0x80];
};

class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();

    char storage[0x40];
};

class CombatRayCastPath
{
public:
    ~CombatRayCastPath() throw();

    char storage[0x88];
};

class Owner : public Base_CombatPathBuilder_dtor
{
public:
    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation();

    BSPathingLocation member;        // 0x80
    CombatRayCastPath elements[2];  // 0xc0
};

void Owner::CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation()
{
    CombatRayCastPath* p = elements + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->~CombatRayCastPath();
    }
    member.~BSPathingLocation();
    this->Base_CombatPathBuilder_dtor::~Base_CombatPathBuilder_dtor();
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109aa40
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of a combat path request generic over the FindTargetLocation goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x30.
struct CombatPathRequestFindTargetLocation9aa40
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject>      m_goal;     // 30

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestFindTargetLocation9aa40::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109aa90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at CombatPathT_vftable_15, the vtable this teardown installs).
extern const void* CombatPathT_vftable_15;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at CombatPathT_vftable_16.
extern const void* CombatPathT_vftable_16;

// A combat path (shared covered path, FindTargetLocation request, Actor destination): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0x110, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9aa90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	const void* m_destinationVtable;  // D0
	uint64_t unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108;  // D8-10F
	NiPointer<CombatPathingRequest> m_request;  // 110
	uint64_t unk118, unk120, unk128, unk130, unk138;  // 118-13F
	NiPointer<NiRefObject>      m_goal;     // 140

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0x140 and +0x110, then the base part's teardown.
void CombatPathFindTargetLocation9aa90::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
	m_vtable = &CombatPathT_vftable_15;
	m_destinationVtable = &CombatPathT_vftable_16;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ab10  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at CombatPathT_vftable_13, the vtable this teardown installs).
extern const void* CombatPathT_vftable_13;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at CombatPathT_vftable_14.
extern const void* CombatPathT_vftable_14;

// A combat path (shared path, FindTargetLocation request, Actor destination): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0xd8, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ab10
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	const void* m_destinationVtable;  // 98
	uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0;  // A0-D7
	NiPointer<CombatPathingRequest> m_request;  // D8
	uint64_t unkE0, unkE8, unkF0, unkF8, unk100;  // E0-107
	NiPointer<NiRefObject>      m_goal;     // 108

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0x108 and +0xd8, then the base part's teardown.
void CombatPathFindTargetLocation9ab10::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
	m_vtable = &CombatPathT_vftable_13;
	m_destinationVtable = &CombatPathT_vftable_14;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ab90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at CombatPathT_vftable_11, the vtable this teardown installs).
extern const void* CombatPathT_vftable_11;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at CombatPathT_vftable_12.
extern const void* CombatPathT_vftable_12;

// A combat path (covered path, FindTargetLocation request, Actor destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0xb8, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ab90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	const void* m_destinationVtable;  // 78
	uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;  // 80-B7
	NiPointer<CombatPathingRequest> m_request;  // B8
	uint64_t unkC0, unkC8, unkD0, unkD8, unkE0;  // C0-E7
	NiPointer<NiRefObject>      m_goal;     // E8

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe8 and +0xb8, then the base part's teardown.
void CombatPathFindTargetLocation9ab90::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
	m_vtable = &CombatPathT_vftable_11;
	m_destinationVtable = &CombatPathT_vftable_12;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ac10  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at CombatPathT_vftable_9, the vtable this teardown installs).
extern const void* CombatPathT_vftable_9;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at CombatPathT_vftable_10.
extern const void* CombatPathT_vftable_10;

// A combat path (plain path, FindTargetLocation request, Actor destination): the path base part (torn down by CombatPath_dtor)
// up to +0x80, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ac10
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	const void* m_destinationVtable;  // 40
	uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78;  // 48-7F
	NiPointer<CombatPathingRequest> m_request;  // 80
	uint64_t unk88, unk90, unk98, unkA0, unkA8;  // 88-AF
	NiPointer<NiRefObject>      m_goal;     // B0

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0xb0 and +0x80, then the base part's teardown.
void CombatPathFindTargetLocation9ac10::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor()
{
	m_vtable = &CombatPathT_vftable_9;
	m_destinationVtable = &CombatPathT_vftable_10;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ac90
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x190];
	NiRefObject* p190;
};
void CombatPathingRequest_dtor(Object* apThis);

void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation(Object* apThis)
{
	if (NiRefObject* p190 = apThis->p190)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109acc0
namespace ns_CombatTargetLocationSearch_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct CombatTargetLocationSearch
{
    char pad00[0x18];
    Array GoalTriangleKeyArray;              // 0x18
    Array GoalLocationArray;             // 0x30
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)
void CombatObjectBase_dtor(CombatTargetLocationSearch* object);           // base destructor

// Destroys the two arrays (last first), then the base part.
void CombatTargetLocationSearch_dtor(CombatTargetLocationSearch* object)
{
    Array* items = &object->GoalLocationArray;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    items = &object->GoalTriangleKeyArray;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetLocationSearch_dtor

// @f4 0x14109ad40
namespace ns_CombatTargetReservation_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct CombatTargetReservation
{
    void* unk00;
    HeapArray ArcArray;  // 0x08

    void CombatTargetReservation_dtor();
};

// Destroys the array: frees the block, empties the count, then destroys the base and the allocator.
void CombatTargetReservation::CombatTargetReservation_dtor()
{
    HeapArray& array = ArcArray;
    if (array.data)
    {
        array.Deallocate();
        array.size = 0;
    }
    BSTArrayBase_dtor(&array);
    BSTArrayHeapAllocator_dtor(&array);
}
}   // namespace ns_CombatTargetReservation_dtor

// @f4 0x14109ad80  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatTargetLocation_operator_assign_CombatTargetMap(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x14109aec0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_CombatTargetReservation {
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

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray: the shared heap block followed by the element count; frees its block on destruction.
struct GenericArray
{
    ~GenericArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10
};

// Map value: a key and the list stored under it.
struct ListEntry
{
    void* key;
    GenericArray items;  // 0x08
};

// Visitor: destroys and frees each list entry; always continues.
uint32_t BSContainer_HashMapDeleter_operator_call_CombatTargetReservation(void* context, void* key, ListEntry* apItem)
{
    if (apItem)
    {
        apItem->~ListEntry();
        GameHeapFree(apItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_CombatTargetReservation

// @f4 0x14109afb0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t flags);

// Interface for factories that create objects of one type.
template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
    }

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(uint32_t flags);
};

// Destroys the creator and frees its memory when requested.
template <>
IBSTCreator<CombatObjectBase>* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b000
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b050
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b0a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b0f0
namespace ns_AutoRegisterCombatObject_CombatTargetLocation_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocation@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocation> : public AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocation>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocation>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocation>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocation_scalar_deleting_dtor

// @f4 0x14109b140
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocationSearch@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocationSearch> : public AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocationSearch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocationSearch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocationSearch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_scalar_deleting_dtor

// @f4 0x14109b190
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocationSearchResult@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocationSearchResult> : public AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocationSearchResult>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocationSearchResult>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocationSearchResult>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b1e0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// Stand-in for the request object this constructor initializes.  It carries a
// run of virtual-table pointers, one per base interface.  src: RTTI/args.
class BSNavmeshInfo;
struct CombatPathingRequest {
    void* bspCreator;      // +0x00  creator for BSPathingRequest
    void* pathBuilder;     // +0x08  path builder factory
    void* combatCreator0;  // +0x10  creator for CombatObjectBase
    void* combatCreator1;  // +0x18  creator for CombatObjectBase
    void* combatCreator2;  // +0x20  creator for CombatObjectBase
    void* combatCreator3;  // +0x28  creator for CombatObjectBase
};

extern "C" {
extern void* IBSTCreator_CombatObjectBase_vftable;  // creator vtable for CombatObjectBase
extern void* IPathBuilderFactoryBase_vftable;  // path builder factory vtable
extern void* IBSTCreator_BSPathingRequest_vftable;  // creator vtable for BSPathingRequest
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* flag);
void MemoryManager_Deallocate(void* pool, CombatPathingRequest* request, int zero);
}

// Constructor for the generic combat-pathing request registrar (slot 0).
CombatPathingRequest* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathingRequest* self, int registerNow)
{
    self->combatCreator3 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator2 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator1 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator0 = &IBSTCreator_CombatObjectBase_vftable;
    self->pathBuilder = &IPathBuilderFactoryBase_vftable;
    self->bspCreator = &IBSTCreator_BSPathingRequest_vftable;

    if (registerNow & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b260
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b2c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b310
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b360
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b3b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b400
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109b4a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109b4f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b540
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatTargetMap

// @f4 0x14109b590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b5e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b630
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b680
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatTargetMap

// @f4 0x14109b6d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109b720
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109b770
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b7c0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b810
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b8b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b900
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b9a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b9f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109ba40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109ba90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109bae0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation

// @f4 0x14109bb30
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1f8];
	NiRefObject* p1f8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->p1f8)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109bbb0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1f8];
	NiRefObject* p1f8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->p1f8)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x14109bc30
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1f8];
	NiRefObject* p1f8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->p1f8)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bcb0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence  // src: PDB 1.10.155

extern void CombatRayCastPath_dtor(void* path);                                      // CombatRayCastPath::~CombatRayCastPath
extern void BSPathingLocation_dtor(void* location);                                  // BSPathingLocation::~BSPathingLocation
extern void CombatPathBuilder_dtor(void* builder);                                   // CombatPathBuilder::~CombatPathBuilder
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);          // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release); // MemoryManager::Deallocate


// CombatPathBuilderT layout: base at 0x00, GoalLocation at 0x80, two ray paths at 0xc0.  // src: PDB 1.10.155
struct CombatPathBuilderT {
    char base[0x80];
    char goalLocation[0x40];
    CombatRayCastPath rays[2];
};

CombatPathBuilderT* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathBuilderT* self, int flags)
{
    CombatRayCastPath* ray = &self->rays[2];
    for (int i = 1; i >= 0; --i)
        CombatRayCastPath_dtor(--ray);
    BSPathingLocation_dtor(&self->goalLocation);
    CombatPathBuilder_dtor(self);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bd60
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109bdc0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109be20
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109be80
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bee0
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x190];
	NiRefObject* p190;
};
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p190 = apThis->p190)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bf60
namespace ns_CombatTargetLocation_scalar_deleting_dtor {
struct CombatTargetLocation;

struct CombatTargetLocation
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatTargetLocation_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void* CombatObjectBase_dtor(void*);
void* CombatTargetMap_UnreserveTarget(void*, CombatTargetLocation*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatTargetLocation_scalar_deleting_dtor(CombatTargetLocation* apArg1, int apArg2)
{
    apArg1->m0 = CombatTargetLocation_vftable;
    CombatTargetMap_UnreserveTarget(BSTSingletonSDMBase_pinstanceS_CombatTargetMap, apArg1);
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatTargetLocation_scalar_deleting_dtor

// @f4 0x14109bfe0
namespace ns_CombatTargetLocationSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatTargetLocationSearch;

void CombatTargetLocationSearch_dtor(CombatTargetLocationSearch* object);  // CombatTargetLocationSearch's destructor

// src: RTTI (slot 0 of CombatTargetLocationSearch's vtable, .?AVCombatTargetLocationSearch@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatTargetLocationSearch* object, unsigned int flags)
{
    CombatTargetLocationSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatTargetLocationSearch_scalar_deleting_dtor

// @f4 0x14109c040
namespace ns_CombatTargetLocationSearchResult_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatTargetLocationSearchResult;

void CombatTargetLocationSearchResult_dtor(CombatTargetLocationSearchResult* object);  // CombatTargetLocationSearchResult's destructor

// src: RTTI (slot 0 of CombatTargetLocationSearchResult's vtable, .?AVCombatTargetLocationSearchResult@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatTargetLocationSearchResult* object, unsigned int flags)
{
    CombatTargetLocationSearchResult_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatTargetLocationSearchResult_scalar_deleting_dtor

// @f4 0x14109c0a0
namespace ns_CombatTargetReservation_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* CombatTargetReservation_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::CombatTargetReservation_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_CombatTargetReservation_scalar_deleting_dtor

// @f4 0x14109c140  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap {
struct Object;
struct CombatTargetArc;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct CombatTargetArc
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned int BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add(Object* apThis, CombatTargetArc* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x18);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	v1->u8 = amValue->u8;
	v1->u10 = amValue->u10;
	}
	return r0;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap

// @f4 0x14109c1b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2 {

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const CombatTargetArc& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatTargetArcArrayScrap::Add(const CombatTargetArc& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2

// @f4 0x14109c230  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap {

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatTargetArc&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CombatTargetArcArray::Add(CombatTargetArc&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(amValue);
    return index;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap

// @f4 0x14109c2a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2 {
// CombatTargetArc
struct CombatTargetArc {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const CombatTargetArc& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatTargetArcArray::Add(const CombatTargetArc& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2

// @f4 0x14109cd70  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109cdd0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x14109ce30  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_AddUninitialized {
struct CombatTargetLocationData;  // CombatTargetLocationData

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetLocationDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CombatTargetLocationData) */);
}
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14109ce70  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_AddUninitialized {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArcArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14109ceb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_AddUninitialized {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArcArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14109cef0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatTargetLocationAngle {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetLocationAngleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatTargetLocationAngle) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatTargetLocationAngle

// @f4 0x14109cf30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatTargetReservation {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatTargetReservation(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatTargetReservation

// @f4 0x14109d1f0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatTargetMap {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_BuildPath_CombatTargetMap(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatTargetMap

// @f4 0x14109d200  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d210  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d220  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(void* apA, void* apB);

void CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* apThis)
{
	CombatPathRequest_Build_CombatPathingGoalPolicyFindTargetLocation(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d2e0  game/ai/combat/CombatTargetMap.h:40
namespace ns_CombatTargetLocationAngle_CheckAngle_CombatTargetMap {
struct CombatTargetLocationAngle
{
    float fAngle;
    float fWidth;
    bool CheckAngle(const CombatTargetLocationAngle& second) const;
};

extern "C" float GetAngleDelta_BGSProcedureActivate(float a, float b);


bool CombatTargetLocationAngle::CheckAngle(const CombatTargetLocationAngle& arAngle) const
{
    float center = GetAngleDelta_BGSProcedureActivate(fAngle, arAngle.fAngle);
    float halfWidth = (center < 0.0f ? -center : center) * 2.0f;
    float edge = fWidth - halfWidth;
    return edge > arAngle.fWidth;
}
}   // namespace ns_CombatTargetLocationAngle_CheckAngle_CombatTargetMap

// @f4 0x14109d330  game/ai/combat/CombatTargetMap.h:42
namespace ns_CombatTargetLocationAngle_CheckAngle_float_CombatTargetMap {
// The float interpolation helper.  src: traced callee
extern "C" float GetAngleDelta_BGSProcedureActivate(float f0, float a, float b);

// The 0.5f scale.  src: literal
extern "C" float real_3f000000;

// The interpolation object.  src: reasoned name
struct CombatTargetLocationAngle {
    float fAngle;   // +0x00
    float fWidth;   // +0x04
    bool CheckAngle(float a, float b);
};

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Compares the interpolated value against a scaled tolerance.  src: reasoned name
bool CombatTargetLocationAngle::CheckAngle(float afAngle, float afAngleMult)
{
    float v = GetAngleDelta_BGSProcedureActivate(fAngle, afAngle, afAngleMult);
    float t = afAngleMult * fWidth * real_3f000000;
    return t > Abs(v);
}
}   // namespace ns_CombatTargetLocationAngle_CheckAngle_float_CombatTargetMap

// @f4 0x14109d380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x14109d3b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_Clear {
struct CombatTargetLocationData;  // CombatTargetLocationData

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetLocationDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_Clear

// @f4 0x14109d3e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear

// @f4 0x14109d410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Clear {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetArcArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Clear

// @f4 0x14109d440  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear

// @f4 0x14109d570  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatTargetMap {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CloneRequest_CombatTargetMap(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatTargetMap

// @f4 0x14109d580  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d590  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d5a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d5b0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_CombatTargetLocationData()
{
}

// @f4 0x14109d5c0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetArc_BSScrapArrayAllocator_ConstructDefaultItems()
{
}

// @f4 0x14109d5d0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x14109d5e0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_CombatTargetReservation(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}

// @f4 0x14109d600  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindTargetLocation {
struct Object;
struct Object2;
struct CombatTargetLocationSearch;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x168];
    void* m168;
    void* m170;
    unsigned short m178;
    uint8_t pad17a[0x6];
    int m180;
    int m184;
    int m188;
    uint8_t pad18c[0x4];
    CombatTargetLocationSearch* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
};

struct Object2
{
    uint8_t pad0[0x168];
    void* m168;
    void* m170;
    unsigned short m178;
    uint8_t pad17a[0x6];
    int m180;
    int m184;
    int m188;
    uint8_t pad18c[0x4];
    NiRefObject* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
};

struct CombatTargetLocationSearch
{
    uint8_t pad0[0x8];
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* CombatPathingRequest_CopyTo(void*, void*);

void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1, Object2* apRequest)
{
    CombatPathingRequest_CopyTo(apArg1, apRequest);
    apRequest->m168 = apArg1->m168;
    apRequest->m170 = apArg1->m170;
    apRequest->m178 = apArg1->m178;
    apRequest->m180 = apArg1->m180;
    apRequest->m184 = apArg1->m184;
    (&apRequest->m188)[0] = apArg1->m188;
    if ((void*)apRequest->m190 != apArg1->m190)
    {
        void* value4 = apArg1->m190;
        NiRefObject* value5 = apRequest->m190;
        if (apArg1->m190 != 0)
        {
            void* value2 = apArg1->m190;
            void* value3 = apRequest->m190;
            _InterlockedIncrement((long*)&apArg1->m190->m_uiRefCount);
            value4 = value2;
            value5 = (NiRefObject*)value3;
        }
        apRequest->m190 = (NiRefObject*)value4;
        if (value5 != 0)
        {
            long count = _InterlockedDecrement((long*)&value5->m_uiRefCount);
            if (count == 0)
            {
                value5->DeleteThis();
            }
        }
    }
    apRequest->m198 = apArg1->m198;
    apRequest->m1a0 = apArg1->m1a0;
    apRequest->m1a8 = apArg1->m1a8;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d6d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed




class CombatPathingGoalPolicyFindTargetLocation;






void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x160, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109d720  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


class CombatPathingGoalPolicyFindTargetLocation;






void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatTargetMap(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x128, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatTargetMap(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109d770  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatTargetMap {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed




class CombatPathingGoalPolicyFindTargetLocation;





void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatTargetMap(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatTargetMap(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109d7c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


class CombatPathingGoalPolicyFindTargetLocation;





void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatTargetMap(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatTargetMap(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d8a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetLocation_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatTargetLocation : public CombatObjectBase {
public:
    virtual ~CombatTargetLocation();
private:
    struct Location {
        unsigned targetHandle;
        unsigned char locationData[0x24];
        Location() : targetHandle(0) {}
    } location;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14109d8a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatTargetLocation_CombatObjectBase_Create

// @f4 0x14109d910  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetLocationSearch_CombatObjectBase_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed




void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatTargetLocationSearch_ctor(void* memory);  // CombatTargetLocationSearch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatTargetLocationSearch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatTargetLocationSearch_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatTargetLocationSearch_CombatObjectBase_Create

// @f4 0x14109d960  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatTargetLocationSearchResult {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The location a combat target search found.  src: RTTI (vtable name); layout src: reasoned
class CombatTargetLocationSearchResult : public CombatObjectBase {
public:
    CombatTargetLocationSearchResult()
    {
    }
    ~CombatTargetLocationSearchResult();

    NiPointer<void> location;
    NiPointer<void> data;
};

// Allocates and constructs a new CombatTargetLocationSearchResult.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(CombatTargetLocationSearchResult)
    return memory ? new (memory) CombatTargetLocationSearchResult : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatTargetLocationSearchResult

// @f4 0x14109d9e0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindTargetLocation {

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFindTargetLocation(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFindTargetLocation(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFindTargetLocation(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109d9f0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindTargetLocation;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x220, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindTargetLocation;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e270  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct CombatPathingRequest {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t uiRefCount;
};

extern "C" CombatPathingRequest* __fastcall CombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation(void* mem, void* a, void* b);

struct Ptr {
    CombatPathingRequest* p;
    void operator=(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->uiRefCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct Obj {
    Ptr ptr;
    uint8_t pad8[0x30];
    uint8_t end40[8];

    // src: reasoned name
    CombatPathingRequest* __fastcall InitPtr();
};

CombatPathingRequest* __fastcall Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
    CombatPathingRequest* res = mem ? CombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e300  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109e310  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatTargetMap {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatTargetMap(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109e320  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e330  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindTargetLocation(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e340  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatTargetReservation {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatTargetReservation(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatTargetReservation

// @f4 0x14109e380  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatTargetMap(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e3e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e400  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14109e420  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetLocation_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e440  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatTargetLocationSearch_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e460  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatTargetLocationSearchResult(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e480  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_CombatTargetReservation {
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_CombatTargetReservation(Self* apEntry)
{
    apEntry->value = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatTargetReservation

// @f4 0x14109e490  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14109e4a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14109e4b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetArc_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14109e4c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14109e4d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14109e4e0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109e510  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x14109e540  game/ai/combat/combatpathingrequestgeneric.inl:50
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}

// @f4 0x14109e550  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CombatTargetReservation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CombatTargetReservation(void*);

void BSTHashMapBase_GetAt_CombatTargetReservation(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CombatTargetReservation(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatTargetReservation

// @f4 0x14109e560  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatTargetMap_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_CombatTargetMap_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_CombatTargetMap_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatTargetMap_2

// @f4 0x14109e5c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatTargetReservation {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_CombatTargetReservation(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatTargetReservation

// @f4 0x14109e650  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindTargetLocation {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x14109e650

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char str_CombatPathBuilderStandard[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiFirstClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiLastClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiNoneClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e730  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e810  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatTargetMap {
extern uint32_t CombatPathT_local_static_guard_5;
extern uint32_t CombatPathT_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatTargetMap()
{
    if ((CombatPathT_local_static_guard_5 & 1) == 0) {
        CombatPathT_local_static_guard_5 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType = id;
        return id;
    }
    return CombatPathT_uiclassType;
}
}   // namespace ns_CombatPathT_GetClassType_CombatTargetMap

// @f4 0x14109e8a0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern uint32_t CombatPathT_local_static_guard_4;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
    if ((CombatPathT_local_static_guard_4 & 1) == 0) {
        CombatPathT_local_static_guard_4 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e930  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109e9e0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ea90  game/ai/combat/combatpathingrequestgeneric.h:72
extern "C" {
    extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation;
    extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
    extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
    extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
}

static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&h, s, BSCRC32::FORCE_CASE_NONE, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFindTargetLocation + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash() {
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
}

// @f4 0x14109eba0  game/ai/combat/CombatTargetMap.h:270
namespace ns_CombatPathingGoalPolicyFindTargetLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindTargetLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindTargetLocation()
{
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_GetClassType

// @f4 0x14109ebf0  game/ai/combat/CombatTargetMap.h:74
namespace ns_CombatTargetLocation_GetClassType {
extern uint32_t CombatTargetLocation_GetClassType_local_static_guard, CombatTargetLocation_GetClassType_uiclassType;
extern const char str_CombatTargetLocation[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t CombatTargetLocation_GetClassType() {
    if (!(CombatTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        return CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocation);
    }
    return CombatTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocation_GetClassType

// @f4 0x14109ec30  game/ai/combat/CombatTargetMap.h:134
namespace ns_CombatTargetLocationSearch_GetClassType {
extern uint32_t CombatTargetLocationSearch_GetClassType_local_static_guard, CombatTargetLocationSearch_GetClassType_uiclassType;
extern const char str_CombatTargetLocationSearch[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t CombatTargetLocationSearch_GetClassType() {
    if (!(CombatTargetLocationSearch_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocationSearch);
    }
    return CombatTargetLocationSearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearch_GetClassType

// @f4 0x14109ec70  game/ai/combat/CombatTargetMap.h:170
namespace ns_CombatTargetLocationSearchResult_GetClassType {
extern uint32_t CombatTargetLocationSearchResult_GetClassType_local_static_guard, CombatTargetLocationSearchResult_GetClassType_uiclassType;
extern const char str_CombatTargetLocationSearchResult[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t CombatTargetLocationSearchResult_GetClassType() {
    if (!(CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatTargetLocationSearchResult);
    }
    return CombatTargetLocationSearchResult_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearchResult_GetClassType

// @f4 0x14109ecb0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};


struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindTargetLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109ed30  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindTargetLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x14109edb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatTargetReservation {
// Slot of an open hash table; a null next pointer marks the slot as free.
struct HashSlot
{
    uint64_t key;
    uint64_t value;
    HashSlot* next;  // 0x10
};

// Bookkeeping for handing out free slots, walking down from the last one handed out.
struct FreeSlotCursor
{
    uint32_t pad00;
    uint32_t capacity;  // 0x04
    uint32_t freeCount; // 0x08
    uint32_t lastFree;  // 0x0C

    HashSlot* BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(HashSlot* slots);
};

// Returns the next free slot below the last one handed out, or null when none are left.
HashSlot* FreeSlotCursor::BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(HashSlot* apTable)
{
    HashSlot* slot = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            lastFree = (lastFree - 1) & mask;
            if (!apTable[lastFree].next)
                slot = &apTable[lastFree];
        } while (!slot);
        --freeCount;
    }
    return slot;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatTargetReservation

// @f4 0x14109f9e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void CombatPathT_GetClassType_CombatTargetMap();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void)
{
    CombatPathT_GetClassType_CombatTargetMap();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109f9f0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatTargetMap {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatTargetMap(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109fa00  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fa10  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fa20  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109fa90  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatTargetMap {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatTargetMap(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109fb00  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fb70  game/ai/combat/CombatPath.inl:45
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}

// @f4 0x14109fbe0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
struct Actor
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(object, auiType) == auiType && object != NULL)
        return &object->unknown110;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109fc20  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatTargetMap {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

uint8_t* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatTargetMap(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation() == auiType && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109fc60  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(TypedObjectb8* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(object) == auiType && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fca0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(Actor* object);

uint8_t* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation(object) == auiType && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fce0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatTargetMap {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatTargetMap(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatTargetMap

// @f4 0x14109fcf0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fd00  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fd40  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fd90  game/ai/combat/CombatPath.h:275
// CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void* self) { return *(long long*)((char*)self + 0x110); }

// @f4 0x14109fda0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatTargetMap {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatTargetMap(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109fdb0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fdc0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fdd0  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindTargetLocation(const __int64* value)
{
    return *value;
}

// @f4 0x14109fde0  game/ai/combat/CombatPath.h:274
// CombatPathT_GetRequest_CombatTargetMap: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatTargetMap(void* self) { return *(long long*)((char*)self + 0x110); }

// @f4 0x14109fdf0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fe00  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fe10  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fe20  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109fe30  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatTargetMap {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatTargetMap(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109fe40  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fe50  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109fe60  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x200];
    uint8_t unknown200;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown200;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109fee0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint64_t unk3, uint64_t unk4); // computes a type id from a name

// The function's static id and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

// The type id of CombatPathingSearchPolicyStandard.  src: STRING "CombatPathingSearchPolicyStandard"
inline uint32_t GetTypeID()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = id;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

struct Policy
{
    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(uint32_t typeID);

    uint8_t unk000[0x200];
    uint8_t standard[1]; // 0x200, the standard search policy part
};

// Returns the standard search policy part when asked for that type, otherwise NULL.
void* Policy::CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(uint32_t auiType)
{
    if (GetTypeID() == auiType && this)
    {
        return standard;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x14109ff70  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindTargetLocation {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindTargetLocation(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ff80  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_CombatTargetMap {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatTargetMap(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatTargetMap

// @f4 0x14109ffa0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_CombatTargetMap_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_CombatTargetMap_2(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatTargetMap_2

// @f4 0x14109ffc0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatTargetReservation(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14109ffd0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CombatTargetMap {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_CombatTargetMap(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_CombatTargetMap(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_CombatTargetMap

// @f4 0x1410a0030  bscore/BSTArray.inl:745
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(BSTArrayInt* array, uint32_t aiIndex, const int* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, aiIndex, sizeof(int));
    if (inserted) {
        new (&array->Items()[aiIndex]) int(*aValue);
    }
    return inserted;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert

// @f4 0x1410a00a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert {
struct Element
{
    Element(const Element& other) : a(other.a), b(other.b) {}

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Element* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, const Element* aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t capacity = array->capacity;
    Element* data = array->data;
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, aiIndex, sizeof(Element));
    if (inserted)
        new (array->data + aiIndex) Element(*aValue);
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert

// @f4 0x1410a0120  bscore/BSTArray.inl:763
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert(Item24Array* array, uint32_t aiIndex, const CombatTargetArc* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex,
                                  sizeof(CombatTargetArc));
    if (inserted) {
        CombatTargetArc* slot = &static_cast<CombatTargetArc*>(array->allocator.data)[aiIndex];
        if (slot) {
            *slot = *amValue;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert

// @f4 0x1410a01b0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1410a01f0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_CombatTargetMap {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_CombatTargetMap(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x8);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatTargetMap

// @f4 0x1410a0230  bscore/BSTArray.inl:1024
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 24);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1410a0270  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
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

uint8_t CombatTargetLocationSearch_FindGoal(TunnelGoalPolicy*, const NavmeshCandidate&, SearchContext*);
void CombatNavmeshSearch_AddWaypoint(NavmeshSearch*, const SearchVisit&);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(NavmeshSearch*);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(NavmeshSearch* search, const SearchVisit& apNode)
{
    enum CandidateResult { Rejected = 0, Accepted = 1, Deferred = 2, UpdateSearch = 5 };

    TunnelGoalPolicy* tunnel = search->tunnel;
    const NavmeshCandidate& candidate = apNode.candidate;
    uint8_t result;
    if (tunnel)
        result = CombatTargetLocationSearch_FindGoal(tunnel, candidate, search->context);
    else
        result = candidate.mesh == search->goal.mesh && candidate.triangle == search->goal.triangle
            ? Accepted : Rejected;

    const unsigned status = result;
    if (status == UpdateSearch)
    {
        CombatNavmeshSearch_AddWaypoint(search, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(search);
    }
    else if (status == Deferred)
    {
        search->deferredVisit = &apNode;
    }
    return status == Accepted;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a0310  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
// IsGoalNode: tests whether a search node is the goal. The goal policy part at +0x1d0 rates the node's key: its
// goal object (at +0x28 of the part) rates it (CombatTargetLocationSearch_FindGoal, also given the part's first value), or without one the
// key must equal the part's key (status 1, else 0). Status 5: the node is taken over (CombatNavmeshSearch_AddWaypoint) and
// AStarSearch_BuildPathStart_CombatNavmeshSearchNode runs; status 2: the node is kept at +0x1c0. The answer is whether the status is 1. The class names are from RTTI (its vtable holds this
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
    uint8_t CombatTargetLocationSearch_FindGoal(const NodeKey& key, void* value);
};

// The goal policy part of the search (at +0x1d0): rates a node's key.
struct GoalPolicyPart
{
    uint8_t Rate(const NodeKey& key)
    {
        if (unknown028)
            return unknown028->CombatTargetLocationSearch_FindGoal(key, unknown000);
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
    bool IsGoalNode(const SearchNode* node);
    void CombatNavmeshSearch_AddWaypoint(const SearchNode* node);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();

    uint8_t unknown000[0x1c0];
    const SearchNode* unknown1c0;
    uint8_t unknown1c8[0x8];
    GoalPolicyPart unknown1d0;
};

template <class GoalPolicyType, class SearchPolicyType>
bool CombatNavmeshSearchT<GoalPolicyType, SearchPolicyType>::IsGoalNode(const SearchNode* apNode)
{
    uint32_t status = unknown1d0.Rate(apNode->unknown008);
    if (status == 5)
    {
        CombatNavmeshSearch_AddWaypoint(apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    }
    else if (status == 2)
    {
        unknown1c0 = apNode;
    }
    return status == 1;
}

template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                                   CombatPathingSearchPolicyStandard>::IsGoalNode(const SearchNode* node);
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x1410a0450  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindTargetLocation {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer



// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};




class CombatPathingRequest;




// Goal policy: find a target location.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spTargetLocationSearch = static_cast<CombatTargetLocationSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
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
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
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
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a0b90  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindTargetLocation {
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



class BSPathingAvoidNodeArray;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation






// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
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
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class CombatPathingSearchArea;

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



// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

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
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a0c00  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}

// @f4 0x1410a0c30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_MoveItems {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArcArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_MoveItems

// @f4 0x1410a0c60  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatTargetReservation {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatTargetReservation()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatTargetReservation

// @f4 0x1410a0c70  game/ai/combat/CombatPathingRequest.h:122
namespace ns_CombatPathingRequest_QActor {
// CombatPathingRequest_QActor: returns the 32-bit handle at +0x140 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatPathingRequest {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t hActor;  // 140

    Handle CombatPathingRequest_QActor();
};

Handle CombatPathingRequest::CombatPathingRequest_QActor()
{
    return Handle(hActor);
}
}   // namespace ns_CombatPathingRequest_QActor

// @f4 0x1410a0c80  bscore/BSTArray.inl:367
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize

// @f4 0x1410a0c90  bscore/BSTArray.inl:367
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1410a0ca0  game/ai/combat/CombatTargetMap.h:65
namespace ns_CombatTargetLocation_QAngle {
struct CombatTargetLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    void* QAngle();
};

void* CombatTargetLocation::QAngle() {
    return &unk18;
}
}   // namespace ns_CombatTargetLocation_QAngle

// @f4 0x1410a0cb0  game/ai/combat/CombatTargetMap.h:35
namespace ns_CombatTargetLocationAngle_QAngle {
struct CombatTargetLocationAngle {
    float fAngle;
    float QAngle();
};

float CombatTargetLocationAngle::QAngle() {
    return fAngle;
}
}   // namespace ns_CombatTargetLocationAngle_QAngle

// @f4 0x1410a0cc0  game/ai/combat/CombatTargetMap.h:117
namespace ns_CombatTargetLocationSearch_QCenter {
struct CombatTargetLocationSearch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTargetLocationSearchResult;
    uint64_t GoalTriangleKeyArray_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t GoalLocationArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t uiTargetID;
    uint8_t unk54;
    void* QCenter();
};

void* CombatTargetLocationSearch::QCenter() {
    return &unk54;
}
}   // namespace ns_CombatTargetLocationSearch_QCenter

// @f4 0x1410a0cd0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a0ce0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatTargetMap {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatTargetMap(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatTargetMap

// @f4 0x1410a0cf0  game/ai/combat/CombatTargetMap.h:38
namespace ns_CombatTargetLocationAngle_QEnd {
struct CombatTargetLocationAngle {
    void* f000; int f008;
    float fEnd;
    float QEnd();
};

// src: reasoned - float accessor at offset 0xc
float CombatTargetLocationAngle::QEnd()
{
    return fEnd;
}
}   // namespace ns_CombatTargetLocationAngle_QEnd

// @f4 0x1410a0d00  game/ai/combat/CombatTargetMap.h:187
bool CombatTargetArc_QFree(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x10) == nullptr;
}

// @f4 0x1410a0d10  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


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


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a0d20  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatTargetMap {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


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


void* CombatNavmeshSearchT_QGoalPolicy_CombatTargetMap(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatTargetMap

// @f4 0x1410a0d30  game/ai/combat/combatpathingrequestgeneric.h:67
// CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindTargetLocation: returns address 0x168 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindTargetLocation(void* self) { return (char*)self + 0x168; }

// @f4 0x1410a0d40  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

void* BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
}
}   // namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1410a0d50  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatTargetMap {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

void* BSTSingletonSDMBase_QInstance_CombatTargetMap()
{
    return BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatTargetMap

// @f4 0x1410a0d60  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_CombatTargetReservation(void* value)
{
    return value;
}

// @f4 0x1410a0d70  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CombatTargetReservation(void* value)
{
    return value;
}

// @f4 0x1410a0d80  game/ai/combat/CombatTargetMap.h:63
namespace ns_CombatTargetLocation_QLocationOffset {
struct CombatTargetLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    void* QLocationOffset();
};

void* CombatTargetLocation::QLocationOffset() {
    return &unk28;
}
}   // namespace ns_CombatTargetLocation_QLocationOffset

// @f4 0x1410a0d90  game/ai/combat/CombatTargetMap.h:62
namespace ns_CombatTargetLocation_QOwner {
struct Self {
    void* f00;
    void* f08;
    int value;
};

// src: reasoned — copies the field at 0x10 through an out pointer
int* CombatTargetLocation_QOwner(Self* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace ns_CombatTargetLocation_QOwner

// @f4 0x1410a0da0  game/ai/combat/CombatTargetMap.h:124
namespace ns_CombatTargetLocationSearch_QResultLock {
struct CombatTargetLocationSearch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTargetLocationSearchResult;
    uint64_t GoalTriangleKeyArray_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t GoalLocationArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
    void* QResultLock();
};

void* CombatTargetLocationSearch::QResultLock() {
    return &unk70;
}
}   // namespace ns_CombatTargetLocationSearch_QResultLock

// @f4 0x1410a0db0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (Obj*)(self + 0x200) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a0dc0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (Obj*)(self + 0x200) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x1410a0dd0  game/ai/combat/combatpathingrequestgeneric.h:68
// CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation: returns address 0x198 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindTargetLocation(void* self) { return (char*)self + 0x198; }

// @f4 0x1410a0de0  game/ai/combat/CombatTargetMap.h:37
// The object whose float at 8 is read.
struct ShortFloatHolder
{
    uint64_t unk00;
    float value;
};

float CombatTargetLocationAngle_QStart(ShortFloatHolder* self)
{
    return self->value;
}

// @f4 0x1410a0df0  game/ai/combat/CombatTargetMap.h:61
namespace ns_CombatTargetLocation_QTargetID {
struct CombatTargetLocation
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int hOwner;
    int uiTargetID;
    int QTargetID() const;
};
int CombatTargetLocation::QTargetID() const
{
    return uiTargetID;
}
}   // namespace ns_CombatTargetLocation_QTargetID

// @f4 0x1410a0e00  game/ai/combat/CombatTargetMap.h:118
namespace ns_CombatTargetLocationSearch_QTargetID {
struct CombatTargetLocationSearch
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int GoalTriangleKeyArray_iAllocSize;
    int unk24;
    int GoalTriangleKeyArray_iSize;
    int unk2c;
    int unk30;
    int unk34;
    int GoalLocationArray_iAllocSize;
    int unk3c;
    int GoalLocationArray_iSize;
    int unk44;
    int hActor;
    int hTarget;
    int uiTargetID;
    int QTargetID() const;
};
int CombatTargetLocationSearch::QTargetID() const
{
    return uiTargetID;
}
}   // namespace ns_CombatTargetLocationSearch_QTargetID

// @f4 0x1410a0e10  game/ai/combat/CombatTargetMap.h:186
namespace ns_CombatTargetArc_QTargetLocation {
class CombatTargetLocation;
struct CombatTargetArc {
    uint64_t unk00;
    uint64_t unk08;
    CombatTargetLocation* pTargetLocation;
    CombatTargetLocation* QTargetLocation();
};

CombatTargetLocation* CombatTargetArc::QTargetLocation() {
    return pTargetLocation;
}
}   // namespace ns_CombatTargetArc_QTargetLocation

// @f4 0x1410a0e20  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatTargetReservation {
extern char BSTScatterTableKernel_deadbeef_CombatTargetReservation;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatTargetReservation() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatTargetReservation() const
{
    return &BSTScatterTableKernel_deadbeef_CombatTargetReservation;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatTargetReservation

// @f4 0x1410a0e30  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatTargetReservation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatTargetReservation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatTargetReservation

// @f4 0x1410a0e40  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatTargetReservation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatTargetReservation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatTargetReservation

// @f4 0x1410a0e50  game/ai/combat/CombatTargetMap.h:36
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float CombatTargetLocationAngle_QWidth(C* self)
{
    return self->unk04;
}

// @f4 0x1410a0e60  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindTargetLocation {
struct BSPathingRequest {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    BSPathingRequest* ptr;
    SmartPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        BSPathingRequest* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindTargetLocation(BSPathingRequest** self, void* apPath) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a0eb0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatTargetMap(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 272);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410a0f10  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 216);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410a0f70  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct CombatPathingRequest;
struct CombatPathingManager;
typedef void (*DestroyPathRequest)(CombatPathingRequest* request, uint32_t flags);

struct CombatPathingRequest
{
    const DestroyPathRequest* vtable;
    long uiRefCount;
};

struct CombatPathingContext
{
    uint8_t combatState[0xb8];
    CombatPathingRequest* request;
};

struct PathRequestReference
{
    CombatPathingRequest* request;

    void Release()
    {
        CombatPathingRequest* current = request;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
        {
            current->vtable[0](current, 1);
        }
    }
};

extern CombatPathingManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
bool CombatPathManager_QueuePath(CombatPathingManager* manager, CombatPathingContext* context,
                   PathRequestReference* request);

bool CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathingContext* context)
{
    PathRequestReference reference = {context->request};
    if (reference.request)
    {
        _InterlockedIncrement(&reference.request->uiRefCount);
    }

    const bool success = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, context, &reference);
    reference.Release();
    return success;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a0fd0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 128);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1410a1030  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatTargetReservation {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatTargetReservation_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatTargetReservation();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatTargetReservation() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_CombatTargetReservation_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatTargetReservation

// @f4 0x1410a1160  bscore/BSTArray.inl:1040
void BSTArray_CombatTargetArc_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}

// @f4 0x1410a11d0  bscore/BSTArray.inl:1040
void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}

// @f4 0x1410a1230  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CombatTargetReservation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_CombatTargetReservation(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatTargetReservation

// @f4 0x1410a1280  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CombatTargetReservation {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_CombatTargetReservation(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatTargetReservation

// @f4 0x1410a12a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CombatTargetReservation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_CombatTargetReservation(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatTargetReservation(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatTargetReservation

// @f4 0x1410a12f0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindTargetLocation {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindTargetLocation(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a1350  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name. Saves a combat pathing request member: the request goes through a PathingStreamSaveGame
// (vtable names from RTTI), then the follow-up data at +0x30 and the controller at +0x38 save themselves.

struct BGSSaveFormBuffer;

struct BSPathingRequest
{
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;
};

struct RequestPtr
{
    RequestPtr(BSPathingRequest* p) throw() : ptr(p) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
    ~RequestPtr() throw()
    {
        BSPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    BSPathingRequest* ptr;
};

struct __declspec(novtable) BSPathingStreamWrite
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void DoWriteNumericID();
    virtual void WriteRequest(const RequestPtr& request);
    void Write(const RequestPtr& request) throw() { WriteRequest(request); }
};

struct PathingStreamSaveGame;
PathingStreamSaveGame* PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer) throw();
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream) throw();

struct __declspec(novtable) PathingStreamSaveGame : BSPathingStreamWrite
{
    PathingStreamSaveGame(BGSSaveFormBuffer* buffer) throw() { PathingStreamSaveGame_ctor(this, buffer); }
    ~PathingStreamSaveGame() throw() { PathingStreamSaveGame_dtor(this); }
    BGSSaveFormBuffer* buffer;
};

struct PathFollowData;
void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* buffer, PathFollowData* data);
struct CombatPathingSearchPolicyStandard
{
    char unk00;
};
void CombatPathingSearchPolicyStandard_SaveGame(CombatPathingSearchPolicyStandard* controller, BGSSaveFormBuffer* buffer);

struct CombatPathRequestState
{
    void SaveGame(BGSSaveFormBuffer* buffer);

    BSPathingRequest* request;
    char unk08[0x30 - 0x08];
    PathFollowData* followData;
    CombatPathingSearchPolicyStandard controller;
};

void CombatPathRequestState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        stream.Write(RequestPtr(request));
    }
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, followData);
    CombatPathingSearchPolicyStandard_SaveGame(&controller, apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a13e0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatTargetMap(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(self + 272, arg);
    CombatPathDestinationActor_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1410a14c0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(self + 216, arg);
    CombatPathDestinationActor_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1410a15a0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(self + 184, arg);
    CombatPathDestinationActor_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1410a1670  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct CombatPath;
struct TargetLocationRequest;
struct PathDestination;

struct SavedPath
{
    long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSPathingSolution_dtor(SavedPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SavedPathPtr
{
    SavedPath* path;

    void Release()
    {
        SavedPath* retained = path;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }
    }

};

struct PathSaveStream
{
    typedef void (*WritePath)(PathSaveStream*, SavedPathPtr*);
    static const size_t writeSavedPathSlot = 13;
    const WritePath* dispatch;
    SaveBuffer* buffer;
};

extern PathRegistry* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

void CombatPath_SaveGame(CombatPath* path, SaveBuffer* buffer);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(TargetLocationRequest* request, SaveBuffer* buffer);
void CombatPathDestinationActor_SaveGame(PathDestination* destination, SaveBuffer* buffer);
void PathingStreamSaveGame_ctor(PathSaveStream* stream, SaveBuffer* buffer);
void PathingStreamSaveGame_dtor(PathSaveStream* stream);
void CombatPathManager_GetPath(PathRegistry* registry, CombatPath* path, SavedPathPtr* result);

struct CombatPath
{
    const void* dispatch;
    uint32_t references;
    uint32_t flags;
    uint32_t pathID;
    uint32_t status;
    std::aligned_storage<0x28, 8>::type basePathState;
    std::aligned_storage<0x40, 8>::type destinationState;
    uint64_t requestState;

    void CombatPathT_SaveGame_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(SaveBuffer* buffer);
};

void CombatPath::CombatPathT_SaveGame_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(SaveBuffer* apSaveGameBuffer)
{
    CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(reinterpret_cast<TargetLocationRequest*>(&requestState), apSaveGameBuffer);
    CombatPathDestinationActor_SaveGame(reinterpret_cast<PathDestination*>(&destinationState), apSaveGameBuffer);

    if (status == 8)
    {
        PathSaveStream stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        SavedPathPtr sppath = { 0 };
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.dispatch[PathSaveStream::writeSavedPathSlot](&stream, &sppath);
        sppath.Release();
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a1740  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation {
struct Object;

struct CombatPathingSearchPolicyStandard
{
	char data[0x8];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	CombatPathingSearchPolicyStandard k198;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->u190);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k198, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a1780  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int BSTArray_ForEach_lambda_a0ee68b5(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return BSTArray_ForEach_lambda_a0ee68b5(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool CombatPathingRequest_CheckLocationBlocked(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool AStarSearch_Search_CombatNavmeshSearchNode(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void AStarSearch_GetPathToNode_CombatNavmeshSearchNode(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1780
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyTunnel<
                         CombatPathingSearchPolicyStandard>>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (AStarSearch_Search_CombatNavmeshSearchNode(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        AStarSearch_GetPathToNode_CombatNavmeshSearchNode(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !CombatPathingRequest_CheckLocationBlocked(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a1a70  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct Triangle {
  void *mesh;
  unsigned short index;
  Triangle(const Triangle &rhs) : mesh(rhs.mesh), index(rhs.index) {}
  bool operator==(const Triangle &rhs) const {
    return mesh == rhs.mesh && index == rhs.index;
  }
};
class CombatNavmeshSearchNode {
public:
  Triangle triangle;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
};
struct BSFastNavmeshEdgeHandle {
  Triangle triangle;
  unsigned edge;
};
template <class T> struct SearchArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T &back() const { return (*this)[size - 1]; }
  void Clear() {
    if (data)
      size = 0;
  }
};
struct CombatTargetLocationData {
  char locationData[20];
  NiPoint3 position;
};
struct CombatTargetLocationSearch {
  char objectAndKeys[48];
  SearchArray<CombatTargetLocationData> GoalLocationArray;
  char targetState[36];
  unsigned uiGoalLocationIndex;
};
class CombatNavmeshSearch;
class CombatPathingRequest;
struct RequestOperations {
  void *beforeStart[9];
  bool (*StartSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
  bool (*FinishSearch)(CombatPathingRequest *, CombatNavmeshSearch *);
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct ShapeHeader {
  unsigned short id;
  unsigned char shape, flags;
  ShapeHeader() : id(0), shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0) {}
};
struct SearchSphere : ShapeHeader {
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &pos, float r) : center(pos), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct Collection;
extern int BSTArray_ForEach_lambda_a0ee68b5(const Collection *, const ShapeVisitor &);
struct Collection {
  bool Check(const SearchSphere &s) const {
    ShapeVisitor visitor = {s};
    return BSTArray_ForEach_lambda_a0ee68b5(this, visitor) == 1;
  }
};
struct CombatPathingSearchArea {
  char refData[16];
  Collection shapes;
  bool Check(const NiPoint3 &pos, float radius) const {
    return shapes.Check(SearchSphere(pos, radius));
  }
};
extern bool CombatPathingRequest_CheckLocationBlocked(const CombatPathingRequest *, const NiPoint3 &,
                          float);
class CombatPathingRequest {
public:
  RequestOperations *methods;
  char pathingData[178];
  unsigned char searchFlags;
  char searchParameters[5];
  float actorRadius;
  char combatParameters[148];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatPathBuilder {
  virtual ~CombatPathBuilder();
  virtual void Start();
  virtual void Update();
  virtual float GetGoalRadius() const;
};
class CombatNavmeshSearch {
public:
  enum STATE { Searching, Success, Failed };
  virtual STATE Search() = 0;
  char heapAndQueue[0x110];
  void *pLastSearchedNode;
  char timingAndConnections[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  void *pAlternateGoalNode;
  STATE eState;

protected:
  void SetupSearch();
  bool InProgress() const { return pLastSearchedNode != 0; }
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
  char goalPolicy[24];
  NiPoint3 position;
  CombatTargetLocationSearch *spTargetLocationSearch;
  NiPoint3 GetGoalLocation() const {
    if (spTargetLocationSearch)
      return spTargetLocationSearch
          ->GoalLocationArray[spTargetLocationSearch->uiGoalLocationIndex]
          .position;
    return position;
  }
};
class CombatPathingSearchPolicyStandard {
  char policy[24];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  STATE Search();
};
extern bool AStarSearch_Search_CombatNavmeshSearchNode(CombatNavmeshSearch *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &, bool);
extern void AStarSearch_GetPathToNode_CombatNavmeshSearchNode(CombatNavmeshSearch *, const void *,
                          SearchArray<CombatNavmeshSearchNode> &,
                          SearchArray<BSFastNavmeshEdgeHandle> &);
extern unsigned BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(SearchArray<CombatNavmeshSearchNode> *,
                              const CombatNavmeshSearchNode &);

// src: PC_PDB_2019 0x1410a1a70
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                     CombatPathingSearchPolicyStandard>::Search() {
  if (eState != Failed) {
    STATE result = Failed;
    SetupSearch();
    bool started = InProgress();
    if (!started)
      started = spRequest->methods->StartSearch(spRequest, this);
    if (started) {
      if (AStarSearch_Search_CombatNavmeshSearchNode(this, NodeArray, LinkArray,
                        (spRequest->searchFlags & 1) != 0))
        result = Success;
      else
        result = !InProgress() ? Failed : Searching;
      if (result == Failed && pAlternateGoalNode) {
        AStarSearch_GetPathToNode_CombatNavmeshSearchNode(this, pAlternateGoalNode, NodeArray, LinkArray);
        result = Success;
      }
      if (result == Success && NodeArray.size) {
        if (NodeArray.size == 2 && Triangle(NodeArray[0].triangle) ==
                                       Triangle(NodeArray.back().triangle))
          LinkArray.Clear();
        NiPoint3 goalLocation = GetGoalLocation();
        if (NodeArray.size == 1)
          BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(&NodeArray, NodeArray[0]);
        CombatPathingRequest *request = spRequest;
        float radius = pBuilder->GetGoalRadius();
        if ((!request->spSearchArea ||
             request->spSearchArea->Check(goalLocation,
                                          request->actorRadius)) &&
            !CombatPathingRequest_CheckLocationBlocked(request, goalLocation, radius))
          NodeArray[NodeArray.size - 1].position = goalLocation;
        else
          result = Failed;
      }
    }
    eState = result;
  }
  if (eState != Searching && !spRequest->methods->FinishSearch(spRequest, this))
    eState = Failed;
  return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x1410a1fb0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1410a1ff0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1410a2030  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1410a2080  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatTargetReservation_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_CombatTargetReservation_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatTargetReservation(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatTargetReservation_BSTScatterTableHeapAllocator

// @f4 0x1410a21d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatTargetReservation(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatTargetReservation_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatTargetReservation(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatTargetReservation_BSTScatterTableHeapAllocator

// @f4 0x1410a22d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_SetSize {
struct CombatTargetLocationData;  // CombatTargetLocationData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetLocationDataArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 32  /* sizeof(CombatTargetLocationData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 32  /* sizeof(CombatTargetLocationData) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_SetSize

// @f4 0x1410a2360  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetSize {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetArcArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 24  /* sizeof(CombatTargetArc) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(CombatTargetArc) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetSize

// @f4 0x1410a23f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetSize {
struct CombatTargetArc;  // CombatTargetArc
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetArcArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(CombatTargetArc) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(CombatTargetArc) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetSize

// @f4 0x1410a24c0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410a24d0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatTargetMap {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatTargetMap(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x1410a24e0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a24f0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a2500  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindTargetLocation()
{
}

// @f4 0x1410a2510  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatTargetMap()
{
}

// @f4 0x1410a2520  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
}

// @f4 0x1410a2530  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
}

// @f4 0x1410a2540  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
}

// @f4 0x1410a2550  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindTargetLocation {

struct Owner {
    uint8_t unk000[0x168];
    uint8_t unk168[0x30];
    CombatPathingSearchPolicyStandard unk198;
};

bool CombatPathingRequest_SetupSearch(Owner* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation(void* target);
void CombatPathingGoalPolicyFindTargetLocation_operator_assign(void* object, void* data);
CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindTargetLocation(Owner* owner, void* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(owner, apSearch);
    if (result)
    {
        void* object = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation(apSearch);
        if (object)
            CombatPathingGoalPolicyFindTargetLocation_operator_assign(object, owner->unk168);
        CombatPathingSearchPolicyStandard* destination = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (destination)
            *destination = owner->unk198;
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a26b0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatTargetMap {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_StartRequest_CombatTargetMap(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatTargetMap

// @f4 0x1410a26c0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a26d0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a26e0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
};

void CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation()
{
    CombatPathRequest_Start_CombatPathingGoalPolicyFindTargetLocation(&member, this);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a26f0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1410a2740  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x1410a2790  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
class CombatPath;

int CombatPathDestinationRef_Update(void* state, CombatPath* path);
void CombatPath_Restart(CombatPath* path);
void CombatPath_SetState(CombatPath* path, int mode);

class CombatPath
{
public:
    char pad[0xd0];
    char state[0x10];

    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap();
};

void CombatPath::CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap()
{
    switch (CombatPathDestinationRef_Update(state, this))
    {
    case 1:
        CombatPath_SetState(this, 6);
        break;
    case 2:
        CombatPath_Restart(this);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410a27e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatTargetMap {
// CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatTargetMap: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatTargetMap();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatTargetMap()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x1410a2830  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410a2880  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x142aba9c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap
