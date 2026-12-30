// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <new>
#include "shared/AStarNode.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/PathingRequestClosePoint.h"

// @f4 0x140780c10  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:107
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchClosePoint_BuildNodePath {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// NiPoint3::ZERO
extern NiPoint3 NiPoint3_ZERO;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    void* pHeapData;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return bLocal ? (void*)&pHeapData : pHeapData; }

    char cLocalRest[N - sizeof(void*)];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* oldPtr = pPtr;
        if (oldPtr) {
            oldPtr->DecRef();
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* newPtr = other.pPtr;
        T* oldPtr = pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                newPtr->IncRef();
            }
            pPtr = newPtr;
            if (oldPtr) {
                oldPtr->DecRef();
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

class BSPathingAvoidNodeArray {
public:
    float ComputeCenter(const NiPoint3& point, NiPoint3& center) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;                         // +0x08
    uint32_t unk0C;
    NiPoint3 Start;                        // +0x10
    uint32_t unk1C;
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    BSPathingAvoidNodeArray* pAvoidNodes;  // +0x98
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0;
    uint32_t ActorAttributes_uiData;
    uint8_t ucFlags;                       // +0xDC
    uint64_t unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170;
};

class PathingRequestClosePoint : public BSPathingRequest {
public:
    float fMinRadius;                      // +0x178
    float fMaxRadius;                      // +0x17C
};

class BSNavmeshTriangle {
public:
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint16_t usFlags;                      // +0x14
    uint16_t usCoverFlags;
};

template <class T>
class BSNavmeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* GetAt(uint32_t index) const { return &((T*)data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
    const BSNavmeshTriangle* GetTriangle(uint16_t index) const { return (const BSNavmeshTriangle*)Triangles.data + index; }

    long refCount;                         // +0x08
    BSNavmeshArray<NiPoint3> Vertices;     // +0x10
    BSNavmeshArray<BSNavmeshTriangle> Triangles;   // +0x28
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* navmesh, uint16_t triangle) : pNavMesh(navmesh), usTriangle(triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        return *this;
    }
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* navmesh, uint32_t triangle)
        : BSFastNavmeshTriHandle(navmesh, (uint16_t)triangle)
    {
    }

    NiPoint3 Location;
};

inline uint32_t MakeNodeKey(const BSFastNavmeshTriHandle& handle) { const uint16_t triangle = handle.usTriangle; return (handle.pNavMesh->GetID() << 16) | triangle; }


namespace BSRandom {
float Float(float min, float max);
}

class ExpiredNavmeshesAutoReadLock {
public:
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();
};

class BSPathing {
public:
    virtual ~BSPathing();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void Unk02();
    virtual void GetAllLoadedInfos(BSScrapArray<const BSNavmeshInfo*>& infos);
};

// BSPathing::pInstanceS
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

extern SettingT<INISettingCollection> fPreferredTriangleMultiplierSC;

template <>
BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >::~BSTArray();

class NavmeshSearchClosePointFilters {
public:
    NavmeshSearchClosePointFilters(const BSPathingRequest& request, const BSScrapArray<const BSNavmeshInfo*>& infos);

    void* HighLevelSolutionFilter_rHighLevelSolution;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > Navmeshes;   // +0x08
    BSTArray<void*, BSTSmallArrayHeapAllocator<64> > unk118;   // +0x118
    void* unk168;
    void* unk170;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // +0x178
    void* unk180;
    void* unk188;
};


template <class NODE, class LINK, int HEAPS>
class AStarSearch {
public:
    virtual ~AStarSearch();

    template <class Allocator>
    bool Search(BSTArray<NODE, Allocator>& nodes, BSTArray<LINK, Allocator>& links, bool flag);
    AStarNode<NODE, LINK>* AddNode(unsigned __int64 key, const NODE& node, float cost, float heuristic);

    uint64_t unk08, TriangleFlags, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, ActorAttributes_uiData, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t unk108, unk110, unk118;
    AStarNode<NODE, LINK>* pStartNode;     // +0x120
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
};

class NavMeshSearchClosePoint : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray);

    BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;   // +0x168
    BSFastNavmeshTriLocation StartNode;    // +0x170
    float fMinDistance;                    // +0x190
    NiPoint3 Origin;                       // +0x194
    NiPoint3 Result;                       // +0x1A0
    NiPoint3 AvoidNodeCenter;              // +0x1AC
    float fDistanceUpperBound;             // +0x1B8
    NavmeshSearchClosePointFilters* pFilters;   // +0x1C0
    bool bAllowWater;                      // +0x1C8
};

static_assert(offsetof(NavMeshSearchClosePoint, spCurrentRequest) == 0x168, "");
static_assert(offsetof(NavMeshSearchClosePoint, bAllowWater) == 0x1C8, "");
static_assert(offsetof(PathingRequestClosePoint, fMinRadius) == 0x178, "");
static_assert(offsetof(BSPathingRequest, ucFlags) == 0xDC, "");
static_assert(offsetof(BSPathingRequest, pAvoidNodes) == 0x98, "");
static_assert(offsetof(NavmeshSearchClosePointFilters, spRequest) == 0x178, "");
static_assert(offsetof(BSNavmesh, Triangles) == 0x28, "");

// src: PC_PDB_2019 0x140780c10
bool NavMeshSearchClosePoint::BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray)
{
    if ((aspRequest->ucFlags & 1) || (aspRequest->ucFlags & 2) || (aspRequest->ucFlags & 4)) {
        spCurrentRequest = aspRequest;
        StartNode = arStartNode;
        fMinDistance = BSRandom::Float(aspRequest->fMinRadius, aspRequest->fMaxRadius);
        NiPoint3 startPoint = aspRequest->Start;
        NiPoint3& avoidCenter = AvoidNodeCenter; // Q14: the avoid centre under a short name, kept for the bytes (the PDB lists no such local)
        avoidCenter = NiPoint3::ZERO;
        fDistanceUpperBound = 0.0f;
        const BSPathingAvoidNodeArray* avoidNodes = spCurrentRequest->pAvoidNodes; // Q14: the avoid array pointer, kept for the bytes (the PDB lists no such local)
        if (avoidNodes) {
            fDistanceUpperBound = avoidNodes->ComputeCenter(startPoint, avoidCenter);
        }
        BSNavmesh* __restrict navmesh = arStartNode.pNavMesh; // Q14: the start triangle's navmesh, kept for the bytes (the PDB lists no such local)
        uint32_t triangleIndex = arStartNode.usTriangle; // Q14: the start triangle index, kept for the bytes (the PDB lists no such local)
        const NiPoint3* vertices = (const NiPoint3*)navmesh->Vertices.data; // Q14: the navmesh vertex array, kept for the bytes (the PDB lists no such local)
        const BSNavmeshTriangle* corners = navmesh->Triangles.GetAt(triangleIndex); // Q14: the start triangle, kept for the bytes (the PDB lists no such local)
        const uint16_t firstIndex = corners->Vertices[0]; // Q14: the first vertex index, kept for the bytes (the PDB lists no such local)
        BSFastNavmeshTriLocation startNode(navmesh, triangleIndex);
        const BSNavmeshTriangle* triangleArray = (const BSNavmeshTriangle*)arStartNode.pNavMesh->Triangles.data; // Q14: the triangle array, kept for the bytes (the PDB lists no such local)
        NiPoint3 center = vertices[firstIndex]; // Q14: the triangle centre, kept for the bytes (the PDB lists no such local)
        center += vertices[corners->Vertices[1]];
        center += vertices[corners->Vertices[2]];
        center *= 0.333333f;
        const BSNavmeshTriangle* triangle = triangleArray + (uint16_t)triangleIndex; // Q14: the start triangle pointer, kept for the bytes (the PDB lists no such local)
        const uint8_t requestFlags = spCurrentRequest->ucFlags; // Q14: a copy of the request flags, kept for the bytes (the PDB lists no such local)
        startNode.Location.x = center.x;
        startNode.Location.y = center.y;
        startNode.Location.z = center.z;
        bAllowWater = (requestFlags & 2) || (requestFlags & 8) || (triangle && (triangle->usFlags & 4));
        float heuristic = fDistanceUpperBound - (startNode.Location - avoidCenter).Length(); // Q14: the heuristic, kept for the bytes (the PDB lists no such local)
        if (heuristic > fDistanceUpperBound) {
            heuristic = fDistanceUpperBound;
        } else if (heuristic < 0.0f) {
            heuristic = 0.0f;
        }
        heuristic *= fPreferredTriangleMultiplierSC.uValue.f;
        AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* node = AddNode(MakeNodeKey(startNode), startNode, 0.0f, heuristic); // Q14: the added start node, kept for the bytes (the PDB lists no such local)
        if (!pStartNode) {
            pStartNode = node;
        }
        ExpiredNavmeshesAutoReadLock lockNavmeshes;
        BSScrapArray<const BSNavmeshInfo*> allLoadedInfos;
        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetAllLoadedInfos(allLoadedInfos);
        NavmeshSearchClosePointFilters filters(*aspRequest, allLoadedInfos);
        pFilters = &filters;
        Search(arReturnNodeArray, arReturnLinkArray, true);
        pFilters = 0;
    }
    return arReturnNodeArray.size != 0;
}
}   // namespace ns_NavMeshSearchClosePoint_BuildNodePath
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140781120  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:208
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchClosePoint_GetNodeConnections {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  static bool GetMatchingTri(const BSFastNavmeshEdgeHandle &arThisEdge,
                             BSFastNavmeshTriHandle &arRetOtherTri);
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  BSNavmeshTriangle &Triangle(unsigned index) {
    return static_cast<BSNavmeshTriangle *>(Triangles.data)[index];
  }
  const NiPoint3 &Vertex(unsigned index) const {
    return static_cast<const BSNavmeshVertex *>(Vertices.data)[index].Location;
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short i)
      : pNavMesh(m), usTriangle(i) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &h)
      : pNavMesh(h.pNavMesh), usTriangle(h.usTriangle) {}
  bool operator==(const BSFastNavmeshTriHandle &h) const {
    return pNavMesh == h.pNavMesh && usTriangle == h.usTriangle;
  }
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
  BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &e) {
    pNavMesh = e.pNavMesh;
    usTriangle = e.usTriangle;
    iEdgeIndex = e.iEdgeIndex;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &h, const NiPoint3 &p)
      : BSFastNavmeshTriHandle(h), Location(p) {}
};
struct NavmeshSearchTraversalData {
  NiPoint3 FromNodeCenter, ToNodeCenter;
  BSFastNavmeshEdgeHandle hFromTriAndEdge;
  BSFastNavmeshTriHandle hToTri;
  BSNavmeshTriangle *pFromTriangle, *pToTriangle;
  float fCostUpToFromNode;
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
template <class T, int N> class BSTSmallArray;
typedef BSTSmallArray<Node *, 3> Connections;
namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
}
class NavmeshSearchClosePointFilters {
public:
  bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData,
                    float &arfInOutCost);
};
// The small array passes its base at the same address and takes the node
// pointer by reference.
extern unsigned BSTArray_Add_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(Connections *, Node *const &);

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
class NavMeshSearchClosePoint
    : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
  virtual bool GetNodeConnections(const Node *, Connections &);
  void SetNodeData(Node *apNode, const BSFastNavmeshTriLocation &arTriLocation,
                   const BSNavmeshTriangle *apTriangle) const;
  PathingRequestClosePoint *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  float fMinDistance;
  NiPoint3 Origin, Result, AvoidNodeCenter;
  float fDistanceUpperBound;
  NavmeshSearchClosePointFilters *pFilters;
  bool bAllowWater;
};
// src: PC_PDB_2019 0x140781120
bool NavMeshSearchClosePoint::GetNodeConnections(const Node *apNode,
                                                 Connections &arRetNodes) {
  NavmeshSearchTraversalData traversalData;
  traversalData.hFromTriAndEdge.pNavMesh = apNode->NodeData.pNavMesh;
  traversalData.hFromTriAndEdge.usTriangle = apNode->NodeData.usTriangle;
  traversalData.pFromTriangle =
      &apNode->NodeData.pNavMesh->Triangle(apNode->NodeData.usTriangle);
  traversalData.FromNodeCenter = apNode->NodeData.Location;
  traversalData.fCostUpToFromNode = apNode->fCost;
  BSFastNavmeshTriHandle parent =
      apNode->pParentAStarNode ? static_cast<const BSFastNavmeshTriHandle &>(
                                     apNode->pParentAStarNode->NodeData)
                               : BSFastNavmeshTriHandle(0, 0xffff);
  int permutation = BSRandom::UnsignedInt(~0u) % 6;
  int step = (permutation & 1) + 1;
  int edge = permutation / 2;
  for (int i = 0; i < 3; ++i, edge = (edge + step) % 3) {
    traversalData.hFromTriAndEdge.iEdgeIndex = edge;
    if (!BSNavmesh::GetMatchingTri(traversalData.hFromTriAndEdge,
                                   traversalData.hToTri) ||
        parent == traversalData.hToTri)
      continue;
    BSNavmesh *mesh = traversalData.hToTri.pNavMesh;
    unsigned tri = traversalData.hToTri.usTriangle;
    traversalData.pToTriangle = &mesh->Triangle(tri);
    const BSNavmeshTriangle &t = mesh->Triangle(tri);
    NiPoint3 sum = mesh->Vertex(t.Vertices[0]);
    sum += mesh->Vertex(t.Vertices[1]);
    sum += mesh->Vertex(t.Vertices[2]);
    traversalData.ToNodeCenter = sum * 0.333333f;
    if (!pFilters || !traversalData.pToTriangle || !traversalData.pFromTriangle)
      continue;
    float dx = traversalData.ToNodeCenter.x - traversalData.FromNodeCenter.x,
          dy = traversalData.ToNodeCenter.y - traversalData.FromNodeCenter.y;
    float fcost = sqrtf(dx * dx + dy * dy);
    if (!pFilters->CanCrossEdge(traversalData, fcost))
      continue;
    fcost += apNode->fCost;
    Node *pnode = 0;
    unsigned key = (traversalData.hToTri.pNavMesh->GetID() << 16) |
                   traversalData.hToTri.usTriangle;
    switch (GetOrCreateAStarNode(key, fcost, pnode)) {
    case Created:
      SetNodeData(pnode,
                  BSFastNavmeshTriLocation(traversalData.hToTri,
                                           traversalData.ToNodeCenter),
                  traversalData.pToTriangle);
    case Improved:
      pnode->ParentLink = traversalData.hFromTriAndEdge;
      BSTArray_Add_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(&arRetNodes, pnode);
      break;
    case Unchanged:
      break;
    }
  }
  return true;
}
}   // namespace ns_NavMeshSearchClosePoint_GetNodeConnections
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
