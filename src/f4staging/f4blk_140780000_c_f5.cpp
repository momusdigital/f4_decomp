// src/f4staging/f4blk_140780000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14078c250
namespace f4m_14078c250 {
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;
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
extern void *FUN_140783ea0(void *self, unsigned __int64 aiKey,
                           const BSFastNavmeshTriLocation &aNodeData,
                           float afCost, float afHeuristic);
extern void FUN_1406d84d0(void *self);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_140783350(void *self);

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
  void Deallocate() { FUN_141b11be0(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  struct NavmeshArray {
    char storage[272];
    ~NavmeshArray() { FUN_140783350(this); }
  } LockMeshes;
};
struct NavmeshSearchLedgeFilter {
  char pad;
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
    FUN_141b10fc0(&base);
  }
};
struct NavmeshSearchAvoidNodeFilter {
  BSPathingAvoidNodeArray *spAvoidNodes;
  ~NavmeshSearchAvoidNodeFilter() {
    if (spAvoidNodes)
      FUN_1406d84d0(spAvoidNodes);
  }
};
struct NavmeshSearchEdgeLengthFilter {
  float fMaxEdgeLength;
};
class BSPathingRequest;
class INavmeshSearchFilterSet {
public:
  virtual ~INavmeshSearchFilterSet();
};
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
extern bool FUN_142489ab0(BSPathingLocation *,
                          FindTriangleForLocationTraversableFilter &);
extern bool FUN_1424898f0(const BSPathingLocation *, BSNavmesh **,
                          unsigned short &);
extern bool FUN_1407829c0(void *, void *, void *, bool);
extern void FUN_14078cca0(void *);

class BSPathingRequest {
public:
  char request[0xdc];
  unsigned char traversalFlags;
};
// src: PC_PDB_2019 0x14078c250
bool NavMeshSearchMaxCost::BuildNodePath(
    const BSFastNavmeshTriLocation &aStartNode,
    BSPathingLocation &arGoalLocation,
    BSScrapArray<BSFastNavmeshTriLocation> &arPath,
    BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks) {
  StartNode.mesh = aStartNode.mesh;
  StartNode.triangle = aStartNode.triangle;
  StartNode.position.Copy(aStartNode.position);
  arPath.clear();
  arLinks.clear();
  FUN_14078cca0(this);
  if ((arGoalLocation.uiFlags & 2) <= 0u) {
    FindTriangleForLocationTraversableFilter filter(
        rCurrentRequest.traversalFlags, 0, 64.f);
    if (FUN_142489ab0(&arGoalLocation, filter)) {
      BSNavmesh *spgoalMesh = 0;
      unsigned short usgoalTri;
      if (FUN_1424898f0(&arGoalLocation, &spgoalMesh, usgoalTri)) {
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
  void *first = FUN_140783ea0(this, aStartNode.Key(), aStartNode, 0, cost);
  if (!pStartAStarNode)
    pStartAStarNode = first;
  BSNavmeshSearchMaxCostFilters filters(rCurrentRequest, rHighLevelSolution,
                                        rBadNodes, fMaxDist);
  pFilters = &filters;
  bool result = FUN_1407829c0(this, &arPath, &arLinks, false);
  pFilters = 0;
  return result;
}
}   // namespace f4m_14078c250
