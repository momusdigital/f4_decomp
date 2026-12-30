// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "shared/IPathBuilder.h"
#include "shared/IPathBuilderTracker.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingNode.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSNavmeshEdgeLocation.h"
#include "types/BSPathingRequest.h"
#include "types/MovementMessage.h"
#include "types/BSVirtualPathingNode.h"

// @f4 0x142524870  bspathfinding/BSPathBuilder.cpp:1061
enum RAYCASTPATH_RESULT { Pending, Success, Failure };

struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() {}
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
// Location calls pass the object first. Each constructor returns its
// destination.
extern BSPathingLocation *BSPathingLocation_ctor(BSPathingLocation *);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *,
                                        const BSPathingLocation &);
extern BSPathingLocation *BSPathingLocation_ctor_ushort(BSPathingLocation *, const NiPoint3 &,
                                        const BSNavmeshInfo *, unsigned short);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *,
                                        const BSPathingLocation &);
extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool BSPathingLocation_HasNavMeshData(const BSPathingLocation *);
class ScopedPathingLocation : public BSPathingLocation {
public:
  ScopedPathingLocation() { BSPathingLocation_ctor(this); }
  ScopedPathingLocation(const NiPoint3 &point, const BSNavmeshInfo *mesh,
                        unsigned short tri) {
    BSPathingLocation_ctor_ushort(this, point, mesh, tri);
  }
  ~ScopedPathingLocation() { BSPathingLocation_dtor(this); }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
// Add receives the copy constructor's result and takes ownership of that copy.
extern unsigned BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(BSTArray<BSPathingNode, BSScrapArrayAllocator> *,
                              BSPathingLocation *);
template <class T, int Count> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T *heap;
    char local[sizeof(T) * Count];
  };
  unsigned size;
  T &operator[](unsigned i) {
    return ((capacity & 0x80000000) ? reinterpret_cast<T *>(local) : heap)[i];
  }
};
class BSPathingSolution {
public:
  unsigned refCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
};
class NullPathBuilderTracker : public IPathBuilderTracker {};
extern const char str_Could_not_find_a_valid_goal_triangle_for[], str_Goal_location_is_not_on_the_navmesh[];
extern const float real_42800000, real_7f7fffff;
// Each diagnostic calls a distinct tracker entry with the tracker first.
extern void IPathBuilderTracker_Error(IPathBuilderTracker *, const char *, ...);
extern void IPathBuilderTracker_Warning(IPathBuilderTracker *, const char *, ...);

class BSPathing {
public:
  enum FIND_CLOSEST_EDGES_RESULT { NoEdges, OnNavmesh, EdgesFound };
  FIND_CLOSEST_EDGES_RESULT
  FindClosestEdges(BSPathingLocation &, unsigned char, unsigned,
                   BSScrapArray<BSNavmeshEdgeLocation> &);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSPathBuilder : public IPathBuilder {
  BSPathingLocation StartLocation;
  // Both handles are read as single pointers before the member calls.
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &);
  IPathBuilderTracker &tracker() {
    return spRequest
               ? spRequest->GetPathBuilderTracker()
               : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  __forceinline RAYCASTPATH_RESULT
  AppendGoalFromEdges(BSVirtualPathingNode &node,
                      BSScrapArray<BSPathingNode> &aRetPath,
                      BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
    switch (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindClosestEdges(
        node.Location, spRequest->ActorAttributes.ucTraversalFlags, 10,
        aRetEdges)) {
    case BSPathing::OnNavmesh:
      BSPathingLocation goalCopy;
      BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aRetPath, BSPathingLocation_ctor_2(&goalCopy, node.Location));
      break;
    case BSPathing::EdgesFound: {
      float closest = real_7f7fffff;
      unsigned best = ~0u;
      for (unsigned i = 0; i < aRetEdges.size; ++i) {
        const NiPoint3 &point = aRetEdges[i].Location;
        float dx = node.Location.Location.x - point.x;
        float dy = node.Location.Location.y - point.y;
        float distance = dx * dx + dy * dy;
        if (distance < closest) {
          best = i;
          closest = distance;
        }
      }
      if (best == ~0u)
        return Failure;
      BSNavmeshEdgeLocation &edge = aRetEdges[best];
      ScopedPathingLocation retPathLoc(edge.Location, edge.pNavMeshInfo,
                                       edge.usTriangle);
      BSPathingLocation copy;
      BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aRetPath, BSPathingLocation_ctor_2(&copy, retPathLoc));
      break;
    }
    default:
      return Failure;
    }
    return Success;
  }
  RAYCASTPATH_RESULT
  BuildPathFromNavMeshSearchGoal(unsigned, BSScrapArray<BSPathingNode> &,
                                 BSScrapArray<BSNavmeshEdgeLocation> &);
};

// src: PC_PDB_2019 0x142524870
RAYCASTPATH_RESULT BSPathBuilder::BuildPathFromNavMeshSearchGoal(
    unsigned aiLastVirtualNodeIndex, BSScrapArray<BSPathingNode> &aRetPath,
    BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
  BSVirtualPathingNode &node =
      spSolution->VirtualPathingNodes[aiLastVirtualNodeIndex];
  if (aiLastVirtualNodeIndex != spSolution->VirtualPathingNodes.size - 1) {
    BSVirtualPathingNode &next =
        spSolution->VirtualPathingNodes[aiLastVirtualNodeIndex + 1];
    if (static_cast<int>(aiLastVirtualNodeIndex) <
        spSolution->iLastLoadedVirtualNodeIndex) {
      if (!(next.Location.uiClientData & 2))
        // A loaded successor without the exit flag skips the exit search.
        goto resolveGoal;
    } else if (node.IsVirtualTeleportDoorNode()) {
      // A teleport door also branches directly to goal resolution.
      goto resolveGoal;
    }
    {
      ScopedPathingLocation exitLoc;
      if (FindExitPoint(&node, &next, exitLoc)) {
        BSPathingLocation_operator_assign(&node.Location, exitLoc);
        BSPathingLocation retPathLoc;
        BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aRetPath, BSPathingLocation_ctor_2(&retPathLoc, exitLoc));
        return Success;
      }
    }
  }
resolveGoal:
  if ((node.Location.uiClientData & 2) || spSolution->bIncompletePath) {
    FindTriangleForLocationTraversableFilter filter(
        spRequest->ActorAttributes.ucTraversalFlags, 0, real_42800000);
    if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&node.Location, filter))
      return Failure;
    if (BSPathingLocation_HasNavMeshData(&node.Location)) {
      BSPathingLocation retPathLoc;
      BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aRetPath, BSPathingLocation_ctor_2(&retPathLoc, node.Location));
    } else {
      IPathBuilderTracker_Warning(&tracker(), str_Goal_location_is_not_on_the_navmesh);
      return AppendGoalFromEdges(node, aRetPath, aRetEdges);
    }
  } else {
    IPathBuilderTracker_Error(&tracker(), str_Could_not_find_a_valid_goal_triangle_for);
    return Failure;
  }
  return Success;
}
