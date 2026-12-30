// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>
#include <new>
#include "shared/BSPathingSolution.h"
#include "NiPoint3.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingNode.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/IPathSmootherRayCast.h"
#include "types/MovementMessage.h"

// @f4 0x14248c440  bspathfinding/BSPathfind.cpp:3874
namespace ns_BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle {
struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    operator bool() const { return ptr != nullptr; }
    T* get() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSPathingDoor> PathingDoorPtr;

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingLockData();
    virtual unsigned int GetTypeCRC() const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost) const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost, bool& requiresUnlock) const;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array); // BSTArrayBase constructor.
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T* GetData() const { return static_cast<const T*>(this->data); }

protected:
    void DestructItems(unsigned int start, unsigned int count)
    {
        if (count) {
            T* items = static_cast<T*>(this->data) + start;
            size_t remaining = count;
            do {
                items->~T();
                ++items;
            } while (--remaining);
        }
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSNavmesh {
public:
    bool GetClosedDoorInfoForTriangle(unsigned short triangle, BSScrapArray<PathingDoorPtr>& doors);
};

namespace BSPathingLockDataUtils {
// src: PC_PDB_2019 0x14248c440
bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle,
    const BSTSmartPointer<BSPathingLockData>& lockData, float& arfOutCost)
{
    bool canOpen = static_cast<bool>(lockData);
    if (canOpen) {
        BSScrapArray<PathingDoorPtr> closedDoorsA;
        if (arNavmesh.GetClosedDoorInfoForTriangle(ausTriangle, closedDoorsA)) {
            for (unsigned int i = 0; canOpen && i < closedDoorsA.size; ++i) {
                const BSPathingLockData* actorLock = lockData.get();
                const PathingDoorPtr* doorData = closedDoorsA.GetData();
                float doorCost = 0.0f;
                canOpen = actorLock->CanTraverse(doorData[i], doorCost);
                arfOutCost += doorCost;
            }
        }
    }
    return canOpen;
}
}
}   // namespace ns_BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle

// @f4 0x14248de30  bspathfinding/BSPathfind.cpp:973
namespace ns_BSPathing_CheckLineOfSight_NiPoint3 {
// src: PC_PDB_2019 0x14248de30
// bool BSPathing::CheckLineOfSight(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
//     BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter)
// Walks the navmesh triangles along the straight line from the start location towards the goal and reports whether
// the goal is reachable; the point where the walk stopped is returned through apReturnIntersectionLocation.

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08
};


template <class T>
struct NavmeshPointer {
    T* object;

    NavmeshPointer() : object(0) {}

    ~NavmeshPointer() {
        if (object) {
            Release(object);
        }
    }

    static void Release(T* pointer) {
        if (_InterlockedDecrement(&pointer->refCount) == 0) {
            pointer->DeleteThis(1);
        }
    }
};

class BSPathingLocation {
public:
    NiPoint3 Location;     // 00
    uint8_t unknown0c[0x24];
};

BSPathingLocation* BSPathingLocation_ctor_ushort(BSPathingLocation* location, const NiPoint3& position, const BSNavmeshInfo* info, uint16_t triangle);  // BSPathingLocation::BSPathingLocation
void BSPathingLocation_dtor(BSPathingLocation* location);                                                     // BSPathingLocation::~BSPathingLocation
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* location, const BSPathingLocation* other);        // BSPathingLocation::operator=
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(BSPathingLocation* location, NavmeshPointer<BSNavmesh>& navmesh, uint16_t& triangle);  // GetNavMeshAndTriangle
bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* location);                                                     // ResolveNavMeshInfo
const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* navmesh);

// A point on one triangle of a navmesh.
struct NavmeshTriangleLocation {
    BSNavmesh* navmesh;    // 00
    uint16_t triangle;     // 08
    uint16_t padding0a;
    uint32_t padding0c;
    int32_t edge;          // 10
    uint32_t padding14;
    NiPoint3 position;     // 18
    uint32_t padding24;
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;       // 00
    void* data;            // 08
    uint32_t capacity;     // 10
};

void BSTArrayBase_ctor(BSTArrayBase* base);                                                              // BSTArrayBase::BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void BSTArrayBase_dtor(BSTArrayBase* base);                                                              // BSTArrayBase::~BSTArrayBase
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);                                                // BSScrapArrayAllocator::Deallocate

struct NavmeshKeepArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    NavmeshKeepArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, 32, sizeof(NavmeshPointer<BSNavmesh>));
    }

    ~NavmeshKeepArray() {
        NavmeshPointer<BSNavmesh>* items = static_cast<NavmeshPointer<BSNavmesh>*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->~NavmeshPointer<BSNavmesh>();
                ++items;
            }
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

namespace BSPathing {
class CheckLineOfSightFilter;
}

struct RayCast {
    NavmeshTriangleLocation* start;   // 00
    const NiPoint3* goal;             // 08
};

struct TraverseAdapter {
    NavmeshKeepArray* keepMeshes;     // 00
};

struct FindMatchingEdgeFunctor {
    BSPathing::CheckLineOfSightFilter* filter;  // 00
};

bool BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorKeepSmartPointers_CheckLineOfSightFilterAdapter(RayCast* ray, TraverseAdapter* adapter, FindMatchingEdgeFunctor* functor, NavmeshTriangleLocation* end);

class BSPathingSystem {
public:
    bool BSPathing_CheckLineOfSight_NiPoint3(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
        BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter);
};

bool BSPathingSystem::BSPathing_CheckLineOfSight_NiPoint3(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
    BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter) {
    AllocationContextScope context;
    context.Enter(0x47);
    bool clear = false;
    if (apReturnIntersectionLocation) {
        BSPathingLocation_operator_assign(apReturnIntersectionLocation, &aStartLocation);
    }
    if (BSPathingLocation_ResolveNavMeshInfo(&aStartLocation)) {
        NavmeshPointer<BSNavmesh> spmesh;
        uint16_t ustri = 0xffff;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aStartLocation, spmesh, ustri)) {
            NavmeshTriangleLocation startLoc;
            startLoc.navmesh = spmesh.object;
            startLoc.triangle = ustri;
            startLoc.edge = -1;
            startLoc.position = aStartLocation.Location;
            RayCast rayCast = { &startLoc, &aGoalLocation };
            NavmeshKeepArray keepMeshes;
            TraverseAdapter findMatchingEdgeFunctor = { &keepMeshes };
            FindMatchingEdgeFunctor traverseAdapter = { apFilter };
            NavmeshTriangleLocation hitLoc;
            clear = BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorKeepSmartPointers_CheckLineOfSightFilterAdapter(&rayCast, &findMatchingEdgeFunctor, &traverseAdapter, &hitLoc);
            if (apReturnIntersectionLocation) {
                BSPathingLocation endLoc;
                BSPathingLocation_operator_assign(apReturnIntersectionLocation, BSPathingLocation_ctor_ushort(&endLoc, hitLoc.position, BSNavmesh_QNavmeshInfo(hitLoc.navmesh), hitLoc.triangle));
                BSPathingLocation_dtor(&endLoc);
            }
        }
    }
    context.Leave();
    return clear;
}
}   // namespace ns_BSPathing_CheckLineOfSight_NiPoint3

// @f4 0x1424929c0  bspathfinding/BSPathfind.cpp:3458
namespace ns_BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2 {
class ScrapHeap;
struct IPathingNodeGenerator;
struct ISmoothingRayValidator;
struct TrianglePathSegment;
struct TrianglePathSplitData;

class BSPathingRequest {
public:
    float GetActorRadius() const { return actorRadius; }

private:
    unsigned char requestFields[0xc0];
    float actorRadius;
};

class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The shared array-base header does not declare this constructor.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray();
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct GenerateNodeForArcParameters {
    GenerateNodeForArcParameters();

    float arcSettings[4];
};

struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter() {}
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split) = 0;
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator) = 0;
};

struct TrianglePathWaterAndLedgeSplitter : ITrianglePathSplitter {
    TrianglePathWaterAndLedgeSplitter(const BSPathingRequest& request, float radius)
        : request(request), actorRadius(radius)
    {}

    virtual ~TrianglePathWaterAndLedgeSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split);
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator);

    const BSPathingRequest& request;
    float actorRadius;
    GenerateNodeForArcParameters arcParameters;
    BSScrapArray<ISmoothingRayValidator*> rayValidators;
    BSScrapArray<IPathingNodeGenerator*> nodeGenerators;
};

class BSPathing {
public:
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             ITrianglePathSplitter& splitter, const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
};

// src: PC_PDB_2019 0x1424929c0
bool BSPathing::PiecewiseSmoothPath(BSPathingRequest& arRequest, BSPathingSolution& arSolution,
                                    IPathSmootherRayCast& arPreferredRayCast, const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation,
                                    BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes,
                                    const BSScrapArray<BSFastNavmeshTriLocation>& arNodes,
                                    const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinks) const
{
    TrianglePathWaterAndLedgeSplitter splitter(arRequest, arRequest.GetActorRadius());
    return PiecewiseSmoothPath(arRequest, arSolution, arPreferredRayCast, splitter, arStartLocation, arGoalLocation, arBadNodes, arNodes, arLinks);
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2

// @f4 0x14249b1f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems {
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
public:
    BSTArray() { BSTArrayBase_ctor(this); }
};

struct TrianglePathSplitLocationAndAction {
    unsigned char triangleLocation[32];
    MovementMessage* pathData;
    TrianglePathSplitLocationAndAction() : pathData(nullptr) {}
};
struct SegmentTriangle;
struct SegmentEdge;
struct TrianglePathSegment {
    TrianglePathSplitLocationAndAction start, end;
    BSTArray<SegmentTriangle, BSScrapArrayAllocator> triangles;
    BSTArray<SegmentEdge, BSScrapArrayAllocator> edges;
};
template<>
// src: PC_PDB_2019 0x14249b1f0
void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    TrianglePathSegment* next = static_cast<TrianglePathSegment*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrianglePathSegment;
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems
