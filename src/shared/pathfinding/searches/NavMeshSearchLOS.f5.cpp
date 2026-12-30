// Functions of shared/pathfinding/searches/NavMeshSearchLOS in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BSPathingLockData.h"
#include "shared/AStarSearchBase.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSPathingLOSMap.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x14078aed0  shared/pathfinding/searches/NavMeshSearchLOS.cpp:170
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum EDGE_EXTRA_INFO_TYPE : int;
struct BSFastNavmeshEdgeHandle;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex,
                       BSNavmesh *&arpReturnNavMesh,
                       unsigned short &arOtherTriangleIndex,
                       int &arOtherEdgeIndex);
  static EDGE_EXTRA_INFO_TYPE
  GetEdgeType(const BSFastNavmeshEdgeHandle &arEdge);
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  const BSNavmeshTriangle &Triangle(unsigned short index) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[index];
  }
  void GetCenter(unsigned short index, NiPoint3 &point) const {
    const BSNavmeshTriangle &tri = Triangle(index);
    point = static_cast<const BSNavmeshVertex *>(Vertices.data)[tri.Vertices[0]]
                .Location;
    point +=
        static_cast<const BSNavmeshVertex *>(Vertices.data)[tri.Vertices[1]]
            .Location;
    point +=
        static_cast<const BSNavmeshVertex *>(Vertices.data)[tri.Vertices[2]]
            .Location;
    point *= 0.333333f;
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  void unlink() {
    if (ppPrevNode)
      *ppPrevNode = pNextNode;
    if (pNextNode)
      pNextNode->ppPrevNode = ppPrevNode;
    ppPrevNode = 0;
    pNextNode = 0;
  }
  AStarNode()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;
template <class T, int N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
  typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> AllocatorType;
  // The high capacity bit selects inline elements in ExtendedBuffer.
  struct Storage {
    unsigned flagsAndCapacity;
    union {
      T local[N];
      T *heap;
    };
  };

public:
  void Add(const T &value) {
    Storage &storage = *reinterpret_cast<Storage *>(this->ExtendedBuffer);
    unsigned index = this->AddUninitialized(
        BSTArrayAllocatorFunctor<AllocatorType>(this),
        storage.flagsAndCapacity & 0x7fffffff, sizeof(T));
    if (index != ~0u)
      new ((storage.flagsAndCapacity & 0x80000000 ? storage.local
                                                  : storage.heap) +
           index) T(value);
  }
};
typedef BSTSmallArray<Node *, 3> Connections;

template <class T, class Allocator, unsigned N> class BSTObjectArena {
  void *Reserve();
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

public:
  T *Create() { return new (Reserve()) T; }
};
template <class Data, class Link, int N> class AStarNodeHeap {
public:
  BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, N> Arena;
  AStarNode<Data, Link> *AllocateNode() { return Arena.Create(); }
};
template <class Data, class Link> struct DefaultConstructNodeHelper {
  typedef AStarNodeHeap<Data, Link, 512> Heap;
  Heap &rHeap;
  explicit DefaultConstructNodeHelper(Heap &arHeap) : rHeap(arHeap) {}
  AStarNode<Data, Link> *Create() const { return rHeap.AllocateNode(); }
};
struct NodeIndex;
// The insertion passes the map policy and the addresses of both stack slots.
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(NodeIndex *self, const unsigned __int64 &arKey,
                          Node *const &arValue);
struct NodeIndex {
  struct Entry {
    unsigned __int64 key;
    Node *value;
  };
  struct Page {
    Entry entries[84];
    Page *children[85];
    unsigned count;
  };
  unsigned uiActiveEntry, uiAllocatedSize;
  Page *root, *pAvailNodes;
  bool Find(unsigned __int64 k, Node *&out) const {
    for (Page *page = root; page;) {
      const unsigned count = page->count;
      unsigned low = 0, high = count;
      while (low < high) {
        unsigned mid = (low + high) / 2;
        if (k <= page->entries[mid].key)
          high = mid;
        else
          low = mid + 1;
      }
      if (high < count && page->entries[high].key == k) {
        out = page->entries[high].value;
        return true;
      }
      page = page->children[high];
    }
    return false;
  }
};

class BSPathingAvoidNodeArray {
public:
  float GetCostForPoint(const NiPoint3 &arPoint) const;
};
struct BSPathingRestrictions {
  BSPathingAvoidNodeArray *spAvoidNodeArray;
  char AreaRestrictions[16];
};
struct BSPathingActorAttributes {
  float fRadius, fHeight, fFloatHeight;
  BSPathingLockData *spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};
class BSPathingRequest {
public:
  bool GetLargeCreature() const;
  char requestState[0x98];
  BSPathingRestrictions Restrictions;
  char SearchParameters[16];
  BSPathingActorAttributes ActorAttributes;
  char avoidance[0x140 - 0xe0];
};
class PathingRequestLOS : public BSPathingRequest {
public:
  char losSettings[0x24];
  NiPoint3 SearchCenter;
  float fSearchCenterRadius;
};
// The door check takes the address of the lock pointer inside the actor
// attributes.
extern bool BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh &arNavmesh, unsigned short ausTriangle,
                          BSPathingLockData *const &aspLockData,
                          float &arfOutCost);
static inline unsigned __int64 nodeKey(BSNavmesh *mesh,
                                       unsigned short triangle) {
  return (mesh->GetID() << 16) | static_cast<unsigned __int64>(triangle);
}
template <class Data, class Link, int N>
class AStarSearch : public AStarSearchBase {
protected:
  virtual ~AStarSearch();
  AStarNodeHeap<Data, Link, 512> NodeHeap;
  struct NodeMap {
    char traits[8];
    NodeIndex policy;
  } AStarNodeMap;
  char searchData[0x168 - 0x68];
  enum NodeResult { Created, Improved, Unchanged };
  template <class Helper>
  __forceinline NodeResult
  GetOrCreateAStarNode(unsigned __int64 key, float cost, const Helper &arHelper,
                       Node *&pnode) {
    NodeIndex &index = AStarNodeMap.policy;
    if (index.Find(key, pnode)) {
      if (cost >= pnode->fCost)
        return Unchanged;
      pnode->unlink();
      pnode->fCost = cost;
      return Improved;
    }
    pnode = arHelper.Create();
    pnode->iKey = key;
    pnode->fCost = cost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(&index, key, pnode);
    return Created;
  }
  __forceinline NodeResult GetOrCreateAStarNode(unsigned __int64 aiKey,
                                                float afCost,
                                                Node *&arpRetNode) {
    DefaultConstructNodeHelper<Data, Link> constructNodeHelper(NodeHeap);
    return GetOrCreateAStarNode(aiKey, afCost, constructNodeHelper, arpRetNode);
  }
};
class NavMeshSearchLOS
    : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
  virtual bool GetNodeConnections(const Node *, Connections &);
  void SetNodeData(Node *apNode, BSNavmesh *apNavMesh,
                   unsigned short aiTriangle) const;
  PathingRequestLOS *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  BSPathingLOSMap *spLOSMap;
  bool bHasGoalNode;
  BSFastNavmeshTriLocation GoalNode;
};

// src: PC_PDB_2019 0x14078aed0
bool NavMeshSearchLOS::GetNodeConnections(const Node *apNode,
                                          Connections &aRetNodes) {
  const NiPoint3 from = apNode->NodeData.Location;
  for (int i = 0; i < 3; ++i) {
    BSNavmesh *potherMesh;
    unsigned short usotherTri;
    int iotherEdge;
    if (!apNode->NodeData.pNavMesh->GetMatchingEdge(
            apNode->NodeData.usTriangle, i, potherMesh, usotherTri, iotherEdge))
      continue;
    unsigned __int64 key = nodeKey(potherMesh, usotherTri);
    if (apNode->pParentAStarNode && apNode->pParentAStarNode->iKey == key)
      continue;
    BSFastNavmeshEdgeHandle edge;
    edge.pNavMesh = apNode->NodeData.pNavMesh;
    edge.usTriangle = apNode->NodeData.usTriangle;
    edge.iEdgeIndex = i;
    if (BSNavmesh::GetEdgeType(edge) == 1)
      continue;
    if (potherMesh != apNode->NodeData.pNavMesh) {
      BSPathingLOSMap *map = spLOSMap;
      if (!map->IsNavMeshInMap(potherMesh->GetID()))
        continue;
    }
    if (potherMesh->Triangle(usotherTri).ucTraversalFlags & 8) {
      if ((spCurrentRequest->ActorAttributes.uiData & 12) == 8)
        continue;
      float fignore = 0.0f;
      if (!BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle(*potherMesh, usotherTri,
                         spCurrentRequest->ActorAttributes.spLockData, fignore))
        continue;
    }
    if (spCurrentRequest->fSearchCenterRadius != 0.0f) {
      NiPoint3 point;
      potherMesh->GetCenter(usotherTri, point);
      const NiPoint3 center(spCurrentRequest->SearchCenter.x,
                            spCurrentRequest->SearchCenter.y,
                            spCurrentRequest->SearchCenter.z);
      NiPoint3 offset = point - center;
      if (offset.Dot(offset) > spCurrentRequest->fSearchCenterRadius *
                                   spCurrentRequest->fSearchCenterRadius)
        continue;
    }
    if (spCurrentRequest->GetLargeCreature() &&
        (potherMesh->Triangle(usotherTri).ucTraversalFlags & 1))
      continue;
    NiPoint3 nodeCenter;
    potherMesh->GetCenter(usotherTri, nodeCenter);
    float cost = (from - nodeCenter).XYLength();
    float avoidance = 0.0f;
    if (spCurrentRequest->Restrictions.spAvoidNodeArray)
      avoidance =
          spCurrentRequest->Restrictions.spAvoidNodeArray->GetCostForPoint(
              nodeCenter);
    if (bHasGoalNode) {
      NiPoint3 goal = from - GoalNode.Location;
      NiPoint3 path = from - nodeCenter;
      goal.Unitize();
      path.Unitize();
      cost *= 1.0f - path.Dot(goal);
      cost = cost > 0.0f ? cost : 0.0f;
    }
    cost = (apNode->fCost + cost) * (1.0f + avoidance);
    Node *pnode;
    switch (GetOrCreateAStarNode(key, cost, pnode)) {
    case Created:
      SetNodeData(pnode, potherMesh, usotherTri);
    case Improved:
      pnode->ParentLink.pNavMesh = apNode->NodeData.pNavMesh;
      pnode->ParentLink.usTriangle = apNode->NodeData.usTriangle;
      pnode->ParentLink.iEdgeIndex = i;
      aRetNodes.Add(pnode);
      break;
    case Unchanged:
      break;
    }
  }
  return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
