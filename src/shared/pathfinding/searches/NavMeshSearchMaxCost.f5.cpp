// Functions of shared/pathfinding/searches/NavMeshSearchMaxCost in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "shared/NavmeshSearchLedgeFilter.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14078c250  shared/pathfinding/searches/NavMeshSearchMaxCost.cpp:126
namespace ns_NavMeshSearchMaxCost_BuildNodePath {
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
extern void *AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(void *self, unsigned __int64 aiKey,
                           const BSFastNavmeshTriLocation &aNodeData,
                           float afCost, float afHeuristic);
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

class BSNavmeshSearchMaxCostFilters : public BSNavmeshSearchFilters {
public:
  BSNavmeshSearchMaxCostFilters(
      const BSPathingRequest &request,
      const BSScrapArray<const BSNavmeshInfo *> &solution,
      const BSScrapArray<BSFastNavmeshEdgeHandle> &bad, float maxCost)
      : BSNavmeshSearchFilters(request, solution, bad), MaxCostFilter(maxCost) {
  }
  float MaxCostFilter;
};
struct PathNode {
  char links[0x18];
  NiPoint3 position;
};
class NavMeshSearchMaxCost {
  char searchQueue[0x110];
  PathNode *pBestNodeSoFar, *pLastSearchedNode;
  void *pStartAStarNode;
  __int64 startTime, timeLimit;
  char connectedNodes[0x28];
  bool bIsRunningInTasklet;
  BSFastNavmeshTriLocation StartNode, GoalNode;
  INavmeshSearchFilterSet *pFilters;
  float fPreferredTriangleMultiplier;
  BSPathingRequest &rCurrentRequest;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  float fMaxDist;
  bool bHasGoalNode;

public:
  bool BuildNodePath(const BSFastNavmeshTriLocation &,
                     class BSPathingLocation &,
                     BSScrapArray<BSFastNavmeshTriLocation> &,
                     BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
template <class T> class BSScrapArray {
  void *allocator;
  T *data;
  unsigned capacity;
  unsigned allocatorPadding;
  unsigned size;

public:
  void clear() {
    if (data)
      size = 0;
  }
};
struct FindTriangleForLocationTraversableFilter {
  char filterData[24];
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation *,
                          FindTriangleForLocationTraversableFilter &);
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *, BSNavmesh **,
                          unsigned short &);
extern bool AStarSearch_Search_BSFastNavmeshTriLocation_BSScrapArrayAllocator(void *, void *, void *, bool);
extern void AStarSearch_ClearSearchData_BSFastNavmeshTriLocation(void *);

class BSPathingRequest {
public:
  char request[0xdc];
  unsigned char traversalFlags;
};
// src: PC_PDB_2019 0x14078c250
bool NavMeshSearchMaxCost::BuildNodePath(
    const BSFastNavmeshTriLocation &arStartNode,
    BSPathingLocation &arOptimalLocation,
    BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
    BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray) {
  StartNode.mesh = arStartNode.mesh;
  StartNode.triangle = arStartNode.triangle;
  StartNode.position.Copy(arStartNode.position);
  arReturnNodeArray.clear();
  arReturnLinkArray.clear();
  AStarSearch_ClearSearchData_BSFastNavmeshTriLocation(this);
  if ((arOptimalLocation.uiFlags & 2) <= 0u) {
    FindTriangleForLocationTraversableFilter filter(
        rCurrentRequest.traversalFlags, 0, 64.f);
    if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&arOptimalLocation, filter)) {
      BSNavmesh *spgoalMesh = 0;
      unsigned short usgoalTri;
      if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&arOptimalLocation, &spgoalMesh, usgoalTri)) {
        GoalNode.mesh = spgoalMesh;
        GoalNode.triangle = usgoalTri;
        const BSNavmesh::Vertex *vertices = spgoalMesh->pVertices;
        const BSNavmesh::Triangle &tri = spgoalMesh->pTriangles[usgoalTri];
        NiPoint3 sum = vertices[tri.vertices[0]];
        sum += vertices[tri.vertices[1]];
        sum += vertices[tri.vertices[2]];
        GoalNode.position.Copy(sum * 0.333333f);
        bHasGoalNode = true;
      }
      BSNavmesh *mesh = spgoalMesh;
      if (mesh && !_InterlockedDecrement(&mesh->refCount))
        delete mesh;
    }
  }
  float cost = (StartNode.position - GoalNode.position).Length();
  void *first = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(this, arStartNode.Key(), arStartNode, 0, cost);
  if (!pStartAStarNode)
    pStartAStarNode = first;
  BSNavmeshSearchMaxCostFilters filters(rCurrentRequest, rHighLevelSolution,
                                        rBadNodes, fMaxDist);
  pFilters = &filters;
  bool result = AStarSearch_Search_BSFastNavmeshTriLocation_BSScrapArrayAllocator(this, &arReturnNodeArray, &arReturnLinkArray, false);
  pFilters = 0;
  return result;
}
}   // namespace ns_NavMeshSearchMaxCost_BuildNodePath
