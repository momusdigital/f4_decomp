// Functions of shared/pathfinding/builders/PathBuilderLOS in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingLOSMap.h"

// @f4 0x1407a4f60  shared/pathfinding/builders/PathBuilderLOS.cpp:43
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathBuilderLOS_BuildLOSPath {
class BSNavmesh;
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const class BSNavmesh *);

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  void DeleteThis() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const { return BSNavmesh_QNavmeshInfo(this); }
  BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  const NiPoint3 &Vertex(unsigned short index) const {
    return static_cast<const NiPoint3 *>(Vertices.data)[index];
  }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      p->DeleteThis();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs) : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t) : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t) : BSFastNavmeshTriHandle(p, t) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o) : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
template <class T> struct NodeArray : BSTArray<T, BSTArrayHeapAllocator> {
  NodeArray(unsigned count) {

    size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, count, sizeof(T));
  }
  ~NodeArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
struct FindTriangleForLocationFilter {
  virtual bool Accept();
  ~FindTriangleForLocationFilter() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a, float b);
  unsigned char flags;
};

extern void ExpiredNavmeshesAutoReadLock_ctor(struct ExpiredNavmeshesAutoReadLock *);
extern void ExpiredNavmeshesAutoReadLock_dtor(struct ExpiredNavmeshesAutoReadLock *);

struct ExpiredNavmeshesAutoReadLock {
  ExpiredNavmeshesAutoReadLock() { ExpiredNavmeshesAutoReadLock_ctor(this); }
  ~ExpiredNavmeshesAutoReadLock() { ExpiredNavmeshesAutoReadLock_dtor(this); }
  char data;
};

extern void BSPathingLocation_ctor_ushort(BSPathingLocation *, const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct ScopedLocation : BSPathingLocation {
  ScopedLocation(const NiPoint3 &point, const BSNavmeshInfo *info, unsigned short triangle) {
    BSPathingLocation_ctor_ushort(this, point, info, triangle);
  }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *, BSTSmartPointer<BSNavmesh> &, unsigned short &);
struct BSPathingGoal {
  void SetLocation(const BSPathingLocation &endLocation) {
    unsigned char client = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, endLocation);
    Location.uiClientData = client;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  char Restrictions[24], SearchParameters[16];
  BSPathingActorAttributes ActorAttributes;
  char avoidanceAndIdleSettings[96];
  void DeleteThis() { delete this; }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest(const PathingRequest &);
  // Allocation failure skips construction.
  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
};
static_assert(sizeof(PathingRequest) == 0x140, "request size");
class PathingRequestLOS : public PathingRequest {};
class BSVirtualPathingNode {
public:
  char nodeData[56];
  void SetLocation(BSPathingLocation &);
};
struct VirtualNodes {
  unsigned capacity;
  union {
    BSVirtualPathingNode local[2];
    BSVirtualPathingNode *heap;
  };
  unsigned size;
  BSVirtualPathingNode *data() { return capacity & 0x80000000 ? local : heap; }
};
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  VirtualNodes VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
  void Clear();
  void SetLoadedVirtualNodeIndices(int, int);
};
static_assert(offsetof(BSPathingSolution, iLastLoadedVirtualNodeIndex) == 0x8c, "node index");
extern unsigned BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(VirtualNodes *, NiPoint3, const BSNavmeshInfo *);
extern bool BSPathingLOSMap_GetUnseenNavMeshAndTriangle(const BSPathingLOSMap *, BSTSmartPointer<BSNavmesh> &, unsigned short &);
class NavMeshSearchLOS {
public:
  char searchState[0x190];
  BSPathingLOSMap *spLOSMap;
  char searchGoal[0x30];
  void *pFirstIgnoredGoal;
  void *pLastValidNode;
  void *pClosestNode;
  float fClosestNodeDistanceSquared;
  NavMeshSearchLOS();
  ~NavMeshSearchLOS() { NavMeshSearchLOS_dtor(this); }
  static void NavMeshSearchLOS_dtor(NavMeshSearchLOS *);
};
extern bool NavMeshSearchLOS_BuildNodePath(NavMeshSearchLOS *, const BSTSmartPointer<PathingRequestLOS> &,
                          const BSFastNavmeshTriLocation &, NodeArray<BSFastNavmeshTriLocation> &,
                          NodeArray<BSFastNavmeshEdgeHandle> &);
extern void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(NavMeshSearchLOS *, void *, NodeArray<BSFastNavmeshTriLocation> &,
                          NodeArray<BSFastNavmeshEdgeHandle> &);
class BSPathing;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern bool BSPathing_BuildPath(BSPathing *, const BSTSmartPointer<BSPathingRequest> &,
                          const BSTSmartPointer<BSPathingSolution> &);
static __forceinline void TriangleCenter(const BSNavmesh &mesh, unsigned short index, NiPoint3 &point) {
  const BSNavmeshTriangle &t = static_cast<const BSNavmeshTriangle *>(mesh.Triangles.data)[index];
  point = mesh.Vertex(t.Vertices[0]);
  point += mesh.Vertex(t.Vertices[1]);
  point += mesh.Vertex(t.Vertices[2]);
  point *= 0.333333f;
}
namespace PathBuilderLOS {
// src: PC_PDB_2019 0x1407a4f60
bool BuildLOSPath(const BSTSmartPointer<PathingRequestLOS> &aspRequest,
                  const BSTSmartPointer<BSPathingSolution> &aspSolution) {
  FindTriangleForLocationTraversableFilter filter(aspRequest->ActorAttributes.ucTraversalFlags, 0.f, 64.f);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest->Start.Location, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest->Start.Location, spNavMesh, stri))
    return false;
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri);
  NiPoint3 startLocation = aspRequest->Start.Location.Location;
  bool ignored = false, lastValid = false;
  NavMeshSearchLOS losSearch;
  NodeArray<BSFastNavmeshTriLocation> nodes(32);
  NodeArray<BSFastNavmeshEdgeHandle> links(32);
  bool result;
  if (!NavMeshSearchLOS_BuildNodePath(&losSearch, aspRequest, startNode, nodes, links)) {
    if (losSearch.pFirstIgnoredGoal) {
      AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(&losSearch, losSearch.pFirstIgnoredGoal, nodes, links);
      ignored = true;
    } else if (losSearch.pLastValidNode) {
      AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(&losSearch, losSearch.pLastValidNode, nodes, links);
      lastValid = true;
    } else if (losSearch.pClosestNode) {
      AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(&losSearch, losSearch.pClosestNode, nodes, links);
    } else {
      result = false;
      // With no path node, try the unseen triangle directly.
      goto unseen;
    }
  }
  {
    BSFastNavmeshTriLocation endNode = nodes.back();
    NiPoint3 endLocation;
    TriangleCenter(*endNode.navmesh, endNode.triangle, endLocation);
    aspSolution->Clear();
    BSTSmartPointer<PathingRequest> request(new PathingRequest(*aspRequest));
    ScopedLocation destination(endLocation, endNode.navmesh->QNavmeshInfo(), endNode.triangle);
    request->Goal.SetLocation(destination);
    result = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, BSTSmartPointer<BSPathingRequest>(request.ptr), aspSolution);
  }
  if (!result && (ignored || lastValid)) {
  unseen:
    BSTSmartPointer<BSNavmesh> spnavMesh;
    unsigned short sunseenTriangle = 0;
    if (losSearch.spLOSMap && BSPathingLOSMap_GetUnseenNavMeshAndTriangle(losSearch.spLOSMap, spnavMesh, sunseenTriangle)) {
      BSPathingSolution *solution = aspSolution.ptr;
      int index = solution->iLastLoadedVirtualNodeIndex;
      if (index == -1 || !solution->VirtualPathingNodes.size) {
        BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(&solution->VirtualPathingNodes, startLocation, startNode.navmesh->QNavmeshInfo());
        aspSolution->SetLoadedVirtualNodeIndices(0, 0);
        index = 0;
      }
      BSVirtualPathingNode *node = aspSolution->VirtualPathingNodes.data() + static_cast<unsigned>(index);
      if (node) {
        NiPoint3 unseenTriangleCenter;
        TriangleCenter(*spnavMesh, sunseenTriangle, unseenTriangleCenter);
        ScopedLocation unseenTriangleLocation(unseenTriangleCenter, spnavMesh->QNavmeshInfo(),
                                              sunseenTriangle);
        node->SetLocation(unseenTriangleLocation);
      }
    }
  }
  return result;
}
} // namespace PathBuilderLOS
}   // namespace ns_PathBuilderLOS_BuildLOSPath
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
