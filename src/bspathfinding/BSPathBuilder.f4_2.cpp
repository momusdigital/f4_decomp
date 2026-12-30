// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "shared/NavmeshSearchLedgeFilter.h"
#include "BSTSingletonImplicit.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "types/BSPathingCell.h"
#include "types/ScrapHeap.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/IPathBuilderTracker.h"

// @f4 0x1425266f0  bspathfinding/BSPathBuilder.cpp:2377
namespace ns_BSPathBuilder_FindClosestOpenEdge {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& point) {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const {
        NiPoint3 difference;
        difference.x = x - point.x;
        difference.y = y - point.y;
        difference.z = z - point.z;
        return difference;
    }

    NiPoint3 operator*(float scale) const {
        NiPoint3 product;
        product.x = x * scale;
        product.y = y * scale;
        product.z = z * scale;
        return product;
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;

class BSNavmesh;
class BSNavmeshInfo;

extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&array);
    }

    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            array.size = 0;
        }
        BSTArrayBase_dtor(&array);
    }

    unsigned int GetSize() const { return array.size; }
    const T& operator[](unsigned int index) const { return static_cast<T*>(allocator.data)[index]; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase array;
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& point, const BSNavmeshInfo* meshInfo, unsigned short triangleIndex);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& location);

    bool GetNavMeshInfos(BSScrapArray<const BSNavmeshInfo*>& meshInfos) const;

    NiPoint3 position;
    const BSNavmeshInfo* navMeshInfo;
    void* navMeshInfos;
    BSPathingCell* cell;
    unsigned short triangleIndex;
    unsigned short flags;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& mesh) const;
};

struct BSNavmeshVertex : NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertexIndices[3];
    unsigned short adjacentTriangleIndices[3];
    uint32_t flags;
    uint64_t extra;
};

struct BSNavmeshEdgeVertices {
    const BSNavmeshVertex* first;
    const BSNavmeshVertex* second;
};

class BSNavmesh {
public:
    bool FindClosestOpenEdgeForLocation(const NiPoint3& point, float radius, unsigned short* triangleIndex,
                                        int* edgeIndex, bool searchBelow);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short triangleIndex, int edgeIndex);

    NiPoint3 GetTriangleCenter(unsigned short triangleIndex) const {
        const BSNavmeshTriangle& triangle = triangles[triangleIndex];
        NiPoint3 center = vertices[triangle.vertexIndices[0]];
        center += vertices[triangle.vertexIndices[1]];
        center += vertices[triangle.vertexIndices[2]];
        center *= 0.333333f;
        return center;
    }

private:
    char base[0x10];
    BSNavmeshVertex* vertices;
    char vertexArrayState[0x10];
    BSNavmeshTriangle* triangles;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3& start, const NiPoint3& end, const NiPoint3& edgeStart,
                                   const NiPoint3& edgeEnd, NiPoint3* intersection);
};

class IPathBuilderTracker {
public:
    void MessageWithPathingLocation(const BSPathingLocation& location, const char* message, ...);
};

extern void IPathBuilderTracker_Error(IPathBuilderTracker* tracker, const char* message, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};


class BSPathingRequest {
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;

    char requestState[0x8c];
    float openEdgeSearchRadius;
};

class BSPathBuilder {
private:
    bool FindClosestOpenEdge(BSPathingLocation location, BSPathingLocation& result, bool searchBelow);

    IPathBuilderTracker& GetPathBuilderTracker() const {
        return request ? request->GetPathBuilderTracker() : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    char builderState[0x38];
    BSPathingRequest* request;
};

// src: PC_PDB_2019 0x1425266f0
bool BSPathBuilder::FindClosestOpenEdge(BSPathingLocation aStartLocation, BSPathingLocation& aRetLocation, bool abStart) {
    GetPathBuilderTracker().MessageWithPathingLocation(aStartLocation, "Finding the closest open edge to Location ");

    NiPoint3 bestLoc = NiPoint3_ZERO;
    float closestDistanceSquared = FLT_MAX;
    int closestMeshIndex = -1;
    unsigned short closestTriangleIndex = 0xffff;
    BSScrapArray<const BSNavmeshInfo*> infos;
    aStartLocation.GetNavMeshInfos(infos);

    const unsigned int meshCount = infos.GetSize();
    for (unsigned int meshIndex = 0; meshIndex < meshCount; meshIndex++) {
        BSNavmesh* pmesh = nullptr;
        unsigned short usTriIndex;
        int iedge;
        if (!infos[meshIndex]->GetNavMesh(pmesh) ||
            !pmesh->FindClosestOpenEdgeForLocation(aStartLocation.position, request->openEdgeSearchRadius,
                                                  &usTriIndex, &iedge, abStart)) {
            continue;
        }

        const BSNavmeshEdgeVertices verts = pmesh->GetEdgeVertices(usTriIndex, iedge);
        const NiPoint3 center = pmesh->GetTriangleCenter(usTriIndex);
        NiPoint3 loc = center;
        if (BSNavmeshMath::Find2DIntersection(aStartLocation.position, center, *verts.first, *verts.second, &loc)) {
            loc += (center - loc) * 0.1f;
        }

        const float distanceSquared = (loc - aStartLocation.position).SqrLength();
        if (distanceSquared >= closestDistanceSquared) {
            continue;
        }
        closestTriangleIndex = usTriIndex;
        bestLoc = loc;
        closestDistanceSquared = distanceSquared;
        closestMeshIndex = static_cast<int>(meshIndex);
    }

    if (closestMeshIndex == -1) {
        IPathBuilderTracker_Error(&GetPathBuilderTracker(), "Could not find any open edges nearby");
        return false;
    }

    aRetLocation = BSPathingLocation(bestLoc, infos[static_cast<unsigned int>(closestMeshIndex)], closestTriangleIndex);
    GetPathBuilderTracker().MessageWithPathingLocation(aRetLocation, "Closest open edge is at ");
    return true;
}
}   // namespace ns_BSPathBuilder_FindClosestOpenEdge

// @f4 0x1425270f0  bspathfinding/BSPathBuilder.cpp:2186
namespace ns_BSPathBuilder_RunNavMeshSearch {
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  void Copy(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 r(x - p.x, y - p.y, z - p.z);
    return r;
  }
  NiPoint3 operator*(float f) const {
    NiPoint3 r(x * f, y * f, z * f);
    return r;
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmesh {
public:
  typedef NiPoint3 Vertex;
  struct Triangle {
    unsigned short vertices[3];
    char rest[18];
  };
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  long refCount;
  const Vertex *pVertices;
  char pad18[16];
  const Triangle *pTriangles;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  unsigned __int64 Key() const {
    return static_cast<unsigned __int64>(mesh->GetID() << 16) | triangle;
  }
};
template <class T> class BSScrapArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void *self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArray_dtor_BSNavmesh_256(void *self);

class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refCount;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char stack[64];
  };
  void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  struct NavmeshArray {
    char storage[272];
    ~NavmeshArray() { BSTArray_dtor_BSNavmesh_256(this); }
  } LockMeshes;
};
struct NavmeshSearchDistFromCenterFilter {
  const NiPoint3 *rCenter;
  float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
  BSPathingLockData *spActorLockData;
  bool bCanOpenDoors;
  bool IgnoreLocks;
  ~NavmeshSearchDoorFilter() {
    BSPathingLockData *p = spActorLockData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct NavmeshSearchBadNodeFilter {
  const BSScrapArray<BSFastNavmeshEdgeHandle> *rBadNodes;
  float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
  BSTSmallArrayHeapAllocatorCore allocator;
  BSTArrayBase base;
  unsigned uiMustHaveFlags;
  unsigned uiCantHaveFlags;
  ~NavmeshSearchTriangleFlagFilter() {
    if (allocator.local || allocator.heap) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
};
struct NavmeshSearchAvoidNodeFilter {
  BSPathingAvoidNodeArray *spAvoidNodes;
  ~NavmeshSearchAvoidNodeFilter() {
    if (spAvoidNodes)
      BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(spAvoidNodes);
  }
};
class BSPathingRequest;
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
public:
  BSNavmeshSearchFilters(
      const BSPathingRequest &arRequest,
      const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
      const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes);
  NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
  NavmeshSearchLedgeFilter LedgeFilter;
  NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
  NavmeshSearchDoorFilter DoorFilter;
  NavmeshSearchBadNodeFilter BadNodeFilter;
  NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
  NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
  NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], FindTriangleForLocationFilter_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, const void *, unsigned, unsigned);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    void *vtable;
    BSScrapArrayAllocator *array;
  };

public:
  explicit BSScrapArray(unsigned n) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &f, n, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned GetSize() const { return size; }
  void append() {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                     sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class BSPathingLocation {
public:
  NiPoint3 point;
  char locationData[36];
};
struct OptionalStart {
  BSPathingLocation location;
  float costs[2];
};
class BSPathingRequest {
public:
  char request[0xdc];
  unsigned char traversal;
  char goalData[0x120 - 0xdd];
  OptionalStart *starts;
  size_t capacity;
  unsigned count;
};
struct FindTriangleForLocationFilter {
  void *vtable;
  ~FindTriangleForLocationFilter() { vtable = FindTriangleForLocationFilter_vftable; }
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  char data[16];
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class BSNavmeshSearch {
public:
  char openAndClosedNodes[432];
  BSNavmeshSearch();
  virtual ~BSNavmeshSearch();
};
extern IPathBuilderTracker &BSPathingRequest_GetPathBuilderTracker(BSPathingRequest *);
extern IPathBuilderTracker &BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
extern void IPathBuilderTracker_Message(IPathBuilderTracker *, const char *, ...);
extern void Warning(IPathBuilderTracker *, const char *, ...);
extern void Error(IPathBuilderTracker *, const char *, ...);
extern bool BSPathingLocation_GetNavMeshAndTriangle(const BSPathingLocation *, BSNavmesh *&,
                          unsigned short &);
extern bool BSPathingLocation_HasNavMeshData(const BSPathingLocation *);
extern bool BSPathingLocation_ForceResolveNavMeshInfo(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool BSNavmeshSearch_BuildNodePath(BSNavmeshSearch *, const BSFastNavmeshTriLocation &,
                          const BSFastNavmeshTriLocation &,
                          BSScrapArray<BSFastNavmeshTriLocation> &,
                          BSScrapArray<BSFastNavmeshEdgeHandle> &,
                          INavmeshSearchFilterSet &,
                          const BSScrapArray<BSFastNavmeshTriLocation> *);
class BSPathBuilder {
  void *vtable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  IPathBuilderTracker *tracker() {
    return &(spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance());
  }
  bool RunNavMeshSearch(BSPathingLocation &, BSPathingLocation &,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        BSScrapArray<BSFastNavmeshTriLocation> &,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x1425270f0
bool BSPathBuilder::RunNavMeshSearch(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
    const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
    BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
    BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
    const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos) {
  BSFastNavmeshTriLocation startNode, goalNode;
  if (BSPathingLocation_GetNavMeshAndTriangle(&aStartLocation, startNode.mesh, startNode.triangle)) {
    startNode.position.Copy(aStartLocation.point);
    if (BSPathingLocation_GetNavMeshAndTriangle(&aGoalLocation, goalNode.mesh, goalNode.triangle)) {
      goalNode.position.Copy(aGoalLocation.point);
      tracker()->Message("Running A* search");
      IPathBuilderTracker *startTracker = tracker();
      IPathBuilderTracker_Message(startTracker, "Start triangle: 0x%08x, %u",
                    startNode.mesh->GetID(), startNode.triangle);
      IPathBuilderTracker *goalTracker = tracker();
      IPathBuilderTracker_Message(goalTracker, "Goal triangle: 0x%08x, %u",
                    goalNode.mesh->GetID(), goalNode.triangle);
      BSNavmeshSearchFilters standardFilters(*spRequest, arDetailedPathInfos,
                                             arBadNodes);
      BSNavmeshSearch navmeshSearch;
      BSScrapArray<BSFastNavmeshTriLocation> optionalStarts(spRequest->count);
      FindTriangleForLocationTraversableFilter filter(spRequest->traversal, 0,
                                                      64.0f);
      for (unsigned i = 0; i < spRequest->count; ++i) {
        if (BSPathingLocation_ForceResolveNavMeshInfo(&spRequest->starts[i].location, filter) &&
            BSPathingLocation_HasNavMeshData(&spRequest->starts[i].location)) {
          optionalStarts.append();
          BSPathingLocation_GetNavMeshAndTriangle(&spRequest->starts[i].location,
                        optionalStarts.back().mesh,
                        optionalStarts.back().triangle);
          optionalStarts.back().position.Copy(
              spRequest->starts[i].location.point);
        }
      }
      bool success = BSNavmeshSearch_BuildNodePath(&navmeshSearch, startNode, goalNode, aNodes,
                                   aLinks, standardFilters, &optionalStarts);
      if (success)
        tracker()->Message("A* search succeeded and returned %u triangles",
                           aNodes.GetSize());
      else
        tracker()->Warning("A* search failed and returned %u triangles",
                                 aNodes.GetSize());
      return success;
    }
    tracker()->Error(
        "A* search failed because the goal navmesh isn't loaded");
  } else {
    tracker()->Error(
        "A* search failed because the start navmesh isn't loaded");
  }
  return false;
}
}   // namespace ns_BSPathBuilder_RunNavMeshSearch
