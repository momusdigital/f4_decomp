// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/MovementMessage.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshEdgeLocation.h"
#include "types/BSPathingRequest.h"
#include "types/CombatPathingRequest.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingSolution.h"
#include "enums/RAYCAST_REQUEST_TYPE.h"

// @f4 0x1411e2f40  game/ai/combat/CombatPathBuilder.cpp:115
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatRayCastPath_BuildPath_BSScrapArray_BSNavmeshEdgeLocation_BSPathingLocation {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS



struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            apObject->DeleteThis();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
        {
            RefCountPolicy::Acquire(pObject);
        }
    }

    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCountPolicy>& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew)
        {
            RefCountPolicy::Acquire(pNew);
        }
        pObject = pNew;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray()
    {
        if (this->data)
        {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                pItems[i].~T();
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    template <class U, class DestAllocator>
    bool CopyTo(BSTArray<U, DestAllocator>& arDest) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


class BSPathingNode
{
public:
    ~BSPathingNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell_pPtr;
    uint64_t unk28;
    uint64_t spActionAtNode_pPtr;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
};

class CombatPathingRequest : public BSPathingRequest
{
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0
};

struct BSRayCastPathRequest
{
    uint32_t eType;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> EdgeArray;
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPathManager;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void __cdecl atexit_BSPathManager_QInstance_instance();

class BSPathManager
{
public:
    BSPathManager();

    static BSPathManager* QInstance()
    {
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray,
        const BSPathingLocation& arEnd,
        BSScrapArray<BSPathingNode>& arNodes,
        bool abFlag);

    uint64_t pImpl;
    uint64_t UpdateTimer_iStartTime;
    uint64_t UpdateTimer_iTargetTime;
    uint64_t unk18;
};

class CombatRayCastPath
{
public:
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd);

protected:
    void BuildPath(BSRayCastPathRequest& arRequest);

public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;
};

// src: PC_PDB_2019 0x1411e2f40
bool CombatRayCastPath::BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd)
{
    StartLocation.uiFlags |= 2;
    EndLocation = arEnd;

    if (BSPathManagerUtils::QIsTaskletThread())
    {
        BSScrapArray<BSPathingNode> nodeArray;
        eResult = BSPathManager::QInstance()->GetRayCastPathToNavMesh(spRequest, arEdgeArray, EndLocation, nodeArray, false);
        nodeArray.CopyTo(PathNodeArray);
    }
    else
    {
        BSRayCastPathRequest rayCastRequest;
        rayCastRequest.EndLocation = arEnd;
        rayCastRequest.eType = RCRT_GOAL;
        rayCastRequest.spRequest = spRequest;
        arEdgeArray.CopyTo(rayCastRequest.EdgeArray);
        BuildPath(rayCastRequest);
    }

    return eResult != RAYCASTPATH_RESULT_NONE;
}
}   // namespace ns_CombatRayCastPath_BuildPath_BSScrapArray_BSNavmeshEdgeLocation_BSPathingLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411e3160  game/ai/combat/CombatPathBuilder.cpp:162
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatRayCastPath_GetResult_BSPathingLocation {
// The engine builds and destroys the array base out of line; its special members are opt-in in the shared header.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS



// An intrusive counted pointer: copying takes a reference, destruction drops it.  // src: CommonLibF4
template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pPtr;                                             // 0x00
};

// The action a path node carries.  // src: PC_PDB_2019

// One waypoint of a built path: where it is and how it leaves.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    ~BSPathingNode();                                    // drops the location's cell and the action

    BSPathingLocation kLocation;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;    // 0x30
    NiPoint3 kTangent;                                                                    // 0x38
};


// The engine's dynamic array: the allocator and the element count are its bases.  // src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems != 0)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;
};

// A BSTArray on the scrap heap.  // src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Outcome of a ray-cast path build.  // src: PC_PDB_2019
enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0,
    RAYCASTPATH_RESULT_SUCCESS = 1
};

// Owns the navigation ray cast of the path builder.  // src: PC_PDB_2019
class BSPathManager
{
public:
    BSPathManager();

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
                                               const BSScrapArray<BSNavmeshEdgeLocation>& arEdges,
                                               const BSPathingLocation& arStart,
                                               BSScrapArray<BSPathingNode>& arNodes,
                                               bool abAwayFromStart);
};

// BSPathingLocation::operator=
void BSPathingLocation_operator_assign(BSPathingLocation& arDest, const BSPathingLocation& arSource);

// The atexit destructor of the path manager singleton.
void atexit_BSPathManager_QInstance_instance();

extern unsigned char BSPathManager_QInstance_instance[];   // the path manager singleton's storage
extern unsigned int BSPathManager_QInstance_local_static_guard;      // its local static guard

inline BSPathManager& GetPathManager()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        ::new (BSPathManager_QInstance_instance) BSPathManager();
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return *reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
}

// A ray-cast path under construction by the combat path builder.  // src: PC_PDB_2019
class CombatRayCastPath
{
public:
    bool GetResult(BSPathingLocation& arLocation);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;    // 0x00
    BSPathingLocation StartLocation;                                                      // 0x08
    BSPathingLocation EndLocation;                                                        // 0x38
    RAYCASTPATH_RESULT eResult;                                                           // 0x68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;                          // 0x70
};

// src: PC_PDB_2019 0x1411e3160
bool CombatRayCastPath::GetResult(BSPathingLocation& arLocation)
{
    if (eResult == RAYCASTPATH_RESULT_NONE)
    {
        BSScrapArray<BSNavmeshEdgeLocation> edgeArray;
        BSScrapArray<BSPathingNode> nodeArray;

        const BSPathingLocation* pStart = &StartLocation;
        if ((pStart->uiFlags & 2u) > 0)
            pStart = &EndLocation;

        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest(spRequest);
            bool bAwayFromStart = (StartLocation.uiFlags & 2u) > 0;

            eResult = GetPathManager().GetRayCastPathToNavMesh(spPathRequest, edgeArray, *pStart, nodeArray, !bAwayFromStart);
        }

        nodeArray.CopyTo(PathNodeArray);

        if (eResult == RAYCASTPATH_RESULT_SUCCESS)
            BSPathingLocation_operator_assign(arLocation, PathNodeArray[PathNodeArray.size - 1].kLocation);
    }
    return eResult == RAYCASTPATH_RESULT_SUCCESS;

}
}   // namespace ns_CombatRayCastPath_GetResult_BSPathingLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411e5170  game/ai/combat/CombatPathBuilder.cpp:978
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathBuilderStandard_ctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
inline NiPoint3 CopyPosition(const NiPoint3& from) {
    NiPoint3 position;
    position.x = from.x;
    position.y = from.y;
    position.z = from.z;
    return position;
}
inline NiPoint3& AssignPosition(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}
struct FindTriangleForLocationFilter {};
struct FindTriangleForLocationWaterFilter : FindTriangleForLocationFilter {
    char filterParameters[32];
    FindTriangleForLocationWaterFilter(float, unsigned char, float, float) throw();
};
struct BSNavmeshInfo {
    char navigationData[64];
    BSNavmesh* pNavMesh;
    BSNavmesh* GetNavMesh() const { return pNavMesh; }
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    class BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation() throw();
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&) throw();
    bool HasNavMeshData() const throw();
    void ClearTriangleData() throw();
};
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    long refCount;
    char startAndGoal[0x4c];
    BSPathingLocation goalLocation;
    char pathAttributes[0x3c];
    float fHeight;
    char traversalData[0x14];
    unsigned char ucTraversalFlags;
    unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
    BSPathingLocation& GetGoalLocation() { return goalLocation; }
    char movementData[0x6b];
    float goalHeight;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pObject;
        T* old = pObject;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->refCount);
            pObject = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
        return *this;
    }
};
struct PathNodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct CombatRayCastPath {
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSPathingLocation StartLocation, EndLocation;
    unsigned eResult;
    PathNodeArray PathNodeArrayData;
    CombatRayCastPath() throw() : eResult(1) {}
};
class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void Update();
    virtual void Build();
    virtual float GetGoalRadius() const;
    float QueryGoalRadius() const { return GetGoalRadius(); }
    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    char builderState[0x68];
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest>&, const BSTSmartPointer<BSPathingSolution>&) throw();
};
class CombatPathBuilderStandard : public CombatPathBuilder {
public:
    BSPathingLocation GoalLocation;
    NiPoint3 GoalRadiusLocation;
    float fGoalRadiusOverride;
    CombatRayCastPath RayCastPathArray[2];
    CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution) throw();
};
class Pathing {
public:
    virtual void PathingSlot0();
    virtual void PathingSlot1();
    virtual void PathingSlot2();
    virtual void PathingSlot3();
    virtual void PathingSlot4();
    virtual void PathingSlot5();
    virtual void PathingSlot6();
    virtual void PathingSlot7();
    virtual void PathingSlot8();
    virtual float GetWaterHeight(const BSPathingLocation&) const;
};
struct PathingSystem {
    char state[0x38];
    Pathing water;
};
extern PathingSystem* BSTSingletonSDMBase_pinstanceS_Pathing;
extern const float real_42800000, real_41200000;
extern NiPoint3 NiPoint3_ZERO;
class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(const NiPoint3&, const NiPoint3&, float, float) throw();
};
// src: PC_PDB_2019 0x1411e5170
CombatPathBuilderStandard::CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution) throw()
    : CombatPathBuilder(arspRequest, arspSolution), GoalRadiusLocation(CopyPosition(NiPoint3_ZERO)), fGoalRadiusOverride(-1.0f) {
    RayCastPathArray[0].spRequest = spRequest;
    RayCastPathArray[1].spRequest = spRequest;
    BSPathingLocation& goal = spRequest.pObject->GetGoalLocation();
    Pathing& water = BSTSingletonSDMBase_pinstanceS_Pathing->water;
    FindTriangleForLocationWaterFilter filter(water.GetWaterHeight(goal), spRequest.pObject->GetTraversalFlags(), 0, real_42800000);
    goal.ResolveNavMeshInfo(filter);
    GoalLocation = spRequest.pObject->goalLocation;
    AssignPosition(GoalRadiusLocation, GoalLocation.Location);
    NiPoint3 goalNavmeshLocation = CopyPosition(GoalRadiusLocation);
    if (GoalLocation.HasNavMeshData() && GoalLocation.pNavMesh->GetNavMesh()->ComputeTriangleZForLocation(GoalLocation.usTriangle, goalNavmeshLocation, goalNavmeshLocation.z)) {
        float radius = QueryGoalRadius();
        float height = spSolution.pObject->bRequestGoalUnused ? real_41200000 : spRequest.pObject->goalHeight;
        if (CombatUtilities::CalculatePathingDistanceSquared(goalNavmeshLocation, GoalRadiusLocation, spRequest.pObject->fHeight, height) >= radius * radius) {
            spRequest.pObject->goalLocation.ClearTriangleData();
            GoalLocation.ClearTriangleData();
        }
    }
}
}   // namespace ns_CombatPathBuilderStandard_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411e8b80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BSNavmesh {
struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct NavmeshPtr {
    BSNavmesh* pPtr;

    ~NavmeshPtr() {
        BSNavmesh* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct Array;

extern "C" {
uint32_t SortedFind_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const Array* arr, const NavmeshPtr* val);
void BSTArray_Remove_BSNavmesh(Array* arr, uint32_t idx, uint32_t count);
}

struct Ctx {
    const Array* other;
};

struct Iter {
    NavmeshPtr* ptr;
    Iter() : ptr(0) {}
    Iter(NavmeshPtr* p) : ptr(p) {}
};

struct EndIter {
    NavmeshPtr* ptr;
    EndIter(NavmeshPtr* p) : ptr(p) {}
    ~EndIter() {}
};

struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
    NavmeshPtr* Data() const { return static_cast<NavmeshPtr*>(data); }

    Iter Begin() const {
        if (size == 0) {
            return Iter(0);
        }
        return Iter(Data());
    }

    EndIter End(uint32_t sz) const {
        return EndIter(!sz ? 0 : (Data() + sz));
    }

    Iter RemoveFastAt(Iter it, uint32_t curSize) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        uint32_t count = 1;
        uint32_t remain = curSize - idx - 1;
        if (remain < count) {
            count = remain;
        }
        Data()[idx].~NavmeshPtr();
        MoveItems(data, idx, size - count, count, sizeof(NavmeshPtr));
        if (--size == 0) {
            return Iter(0);
        }
        return Iter(Data() + idx);
    }

    Iter RemoveOrderedAt(Iter it) {
        uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
        BSTArray_Remove_BSNavmesh(this, idx, 1);
        if (size == 0) {
            return Iter(0);
        }
        return Iter(Data() + idx);
    }

    void BSTArray_ConditionalRemove_BSNavmesh(Ctx* ctx, bool fastRemove);
};

// Iterates navmesh smart pointers and removes entries absent from the sorted target array.
// src: PC_PDB_2019 0x1411e8b80
void Array::BSTArray_ConditionalRemove_BSNavmesh(Ctx* aFunctor, bool abRemoveFast) {
    Iter curr = Begin();
    int result = 1;
    uint32_t curSize;
    while (curr.ptr != End(curSize = size).ptr && result == 1) {
        Iter& ref = curr;
        if (SortedFind_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(aFunctor->other, ref.ptr) == 0xFFFFFFFFu) {
            if (abRemoveFast) {
                curr = RemoveFastAt(ref, curSize);
            } else {
                curr = RemoveOrderedAt(ref);
            }
        } else {
            ++ref.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BSNavmesh

// @f4 0x1411e9d30  game/ai/combat/CombatEvent.inl:140
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatPathTeleportEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool CombatEventSource_IsRegistered_CombatPathTeleportEvent(LockedHashTable* table, void* argument)
{
    ScopedSpinLock guard(&table->lock);
    uint32_t key = CombatEventT_CombatPathTeleportEvent_uiEventID;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, argument);
    }
    return result;
}

// @f4 0x142ac0440  game/ai/combat/CombatPathBuilder.cpp:42
namespace ns_init_bCombatPathSmoothing {
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
}   // namespace ns_init_bCombatPathSmoothing

// @f4 0x142bed8d0
// src: PC_PDB_2019 0x142ac0440: bCombatPathSmoothing. One definition, two functions: its dynamic initializer 0x142ac0440 and its atexit
// destructor 0x142bed8d0.
SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);
