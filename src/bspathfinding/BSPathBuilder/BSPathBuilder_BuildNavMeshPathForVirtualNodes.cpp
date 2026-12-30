#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "shared/MovementMessage.h"
#include "shared/IPathBuilder.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSNavmeshEdgeLocation.h"
#include "types/BSPathingRequest.h"
#include "types/ScrapHeap.h"
#include "types/IPathBuilderTracker.h"
#include "types/NullPathBuilderTracker.h"

class BSPathingCell;


template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
  T *pPtr;
};

class BSPathingCell {
public:
  virtual ~BSPathingCell();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual bool unresolved_vfunc_11(const BSTSmartPointer<BSPathingCell> &aspCell);
};

// The location layout omits its lifetime operations. Both local copies need destruction on every exit.
extern BSPathingLocation *BSPathingLocation_ctor_ushort(BSPathingLocation *, const NiPoint3 &, const BSNavmeshInfo *,
                                        unsigned short);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern const BSTSmartPointer<BSPathingCell> &BSPathingLocation_GetCell(const BSPathingLocation *);

// Own the location while the path builder uses it. The shared layout leaves lifetime management to the caller.
class ScopedPathingLocation : public BSPathingLocation {
public:
  ScopedPathingLocation(const NiPoint3 &point, const BSNavmeshInfo *mesh, unsigned short triangle) {
    BSPathingLocation_ctor_ushort(this, point, mesh, triangle);
  }
  ScopedPathingLocation(const BSPathingLocation &location) { BSPathingLocation_ctor_2(this, location); }
  ~ScopedPathingLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingNode {
public:
  ~BSPathingNode();
  void SetActionAtNode(const BSTSmartPointer<MovementMessage> &aspActionAtNode);

  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
  NiPoint3 Tangent;
};

class BSVirtualPathingNode {
public:
  bool IsVirtualTeleportDoorNode() const;

  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};


template <class T> class ScopedScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~ScopedScrapArray() {
    T *pItem = static_cast<T *>(QBuffer());
    if (pItem) {
      if (size) {
        size_t uiCount = size;
        do {
          pItem->~T();
          ++pItem;
        } while (--uiCount);
      }
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(QBuffer())[auiIndex]; }
};

template <class T> class BSScrapArray : public ScopedScrapArray<T> {
public:
  ~BSScrapArray() {}
};
// Only the second raycast calls the node array destructor. The earlier arrays release their elements inline.
template <> BSScrapArray<BSPathingNode>::~BSScrapArray();
typedef ScopedScrapArray<BSPathingNode> PathNodes;
typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPath;
static inline BSPathingNode *GetLast(CurrentPath &nodes) {
  return !nodes.size ? 0 : &static_cast<BSPathingNode *>(nodes.QBuffer())[nodes.size - 1];
}

// BSTArray::Add receives the current path as its object and the node by reference.
extern unsigned int BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(CurrentPath *, const BSPathingNode &aValue);

template <class T, int N> class BSTSmallArray {
public:
  T *QBuffer() { return (uiCapacity & 0x80000000) ? reinterpret_cast<T *>(LocalBuffer) : pHeapBuffer; }
  T &operator[](unsigned int auiIndex) {
    T *buffer = QBuffer();
    return buffer[auiIndex];
  }

  unsigned int uiCapacity;
  union {
    T *pHeapBuffer;
    char LocalBuffer[sizeof(T) * N];
  };
  unsigned int uiSize;
};

class BSPathingSolution {
public:
  BSVirtualPathingNode *GetVirtualNode(unsigned int aiIndex) { return &VirtualPathingNodes[aiIndex]; }

  unsigned int uiRefCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  CurrentPath CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
  bool bRequestGoalUnused;
};

// The call to BSPathingSolution::AddPathingNode shares its address with another symbol.
extern unsigned int BSPathingSolution_AddPathingNode(BSPathingSolution *apSolution, const BSPathingLocation &arLocation,
                                  const NiPoint3 &arTangent);

template <class K, class V> struct BSTScatterTableEntry {
  K Key;
  V Value;
  BSTScatterTableEntry *pNext;
};
extern const char BSTScatterTableKernel_deadbeef_BSNavmesh;

// The hash map destroys the scatter table through its base.
template <class K, class V> class BSTScrapScatterTable {
public:
  typedef BSTScatterTableEntry<K, V> entry_type;
  __forceinline BSTScrapScatterTable() {
    unsigned int uiNewSize = 1;
    unsigned int uiBits = 31;
    while (uiNewSize < 32 && uiBits--)
      uiNewSize <<= 1;
    uiSize = uiNewSize;
    uiFree = uiNewSize;
    uiLastFree = uiNewSize;
    pEOL = reinterpret_cast<const entry_type *>(&BSTScatterTableKernel_deadbeef_BSNavmesh);
    pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    entry_type *pEntries = static_cast<entry_type *>(pThreadScrapHeap->Allocate(sizeof(entry_type) * uiSize, 16));
    pTable = pEntries;
    if (pEntries) {
      for (unsigned int i = uiSize; i; --i) {
        pEntries->pNext = 0;
        ++pEntries;
      }
    }
  }
  ~BSTScrapScatterTable();

  unsigned int tableHeader;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  const entry_type *pEOL;
  ScrapHeap *pThreadScrapHeap;
  entry_type *pTable;
};
extern void BSTScatterTableBase_dtor_BSNavmesh(void *apTable);
template <class K, class V> inline BSTScrapScatterTable<K, V>::~BSTScrapScatterTable() {
  BSTScatterTableBase_dtor_BSNavmesh(this);
}

template <class K, class V> class BSTScrapHashMap {
public:
  __forceinline BSTScrapHashMap() {}
  unsigned char mapHeader[8];
  BSTScrapScatterTable<K, V> Table;
};

struct ExpiredNavmeshesAutoReadLock {
  ExpiredNavmeshesAutoReadLock();
  ~ExpiredNavmeshesAutoReadLock();
};

class BSPathing {
public:
  struct CheckLineOfSightFilter;
  virtual ~BSPathing();
  virtual void unresolved_vfunc_1();
  virtual void GetAllLoadedMeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &arMap);
  bool CheckLineOfSight(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                        BSPathingLocation *apReturnIntersectionLocation, CheckLineOfSightFilter *apFilter);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;


enum RAYCASTPATH_RESULT { RAYCAST_PENDING, RAYCAST_SUCCESS, RAYCAST_FAILURE };


class BSPathBuilder : public IPathBuilder {
  enum ADD_NODES_FROM_NAVMESH_RESULT { ADD_NODES_SUCCESS, ADD_NODES_INCOMPLETE, ADD_NODES_FAILED };

  bool BuildNavMeshPathForVirtualNodes(unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex);

  ADD_NODES_FROM_NAVMESH_RESULT
  AddNodesFromNavMesh(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                      unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex,
                      const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
  IPathBuilderTracker &GetTracker() {
    return spRequest ? spRequest->GetPathBuilderTracker()
                     : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  BSPathingLocation StartLocation;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spSolution;
  ScrapHeap *pScrapHeap;
  bool bPathUpdate;
};

// Each path output binds to the base of BSScrapArray<BSPathingNode>. The calls pass the same address for
// both cleanup forms. The start search shares an address with another symbol.
// BuildPathToNavMeshSearchStart takes the array with inline cleanup.
extern RAYCASTPATH_RESULT BSPathBuilder_BuildPathToNavMeshSearchStart(BSPathBuilder *apBuilder, unsigned int aiFirstVirtualNodeIndex,
                                        PathNodes &aRetPath, BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges);

// BuildStraightPathUsingRayCasts accepts the node buffer from either raycast.
extern RAYCASTPATH_RESULT BSPathBuilder_BuildStraightPathUsingRayCasts(BSPathBuilder *, BSPathingLocation &aStartLocation,
                                        BSPathingLocation &aGoalLocation, PathNodes &aRetPath);
// BuildPathFromNavMeshSearchGoal writes the end nodes into the array with inline cleanup.
extern RAYCASTPATH_RESULT BSPathBuilder_BuildPathFromNavMeshSearchGoal(BSPathBuilder *, unsigned int aiLastVirtualNodeIndex, PathNodes &aRetPath,
                                        BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges);
// CheckClosestEdgeToGoal takes the same end array by reference.
extern bool BSPathBuilder_CheckClosestEdgeToGoal(BSPathBuilder *, unsigned int aiLastVirtualNodeIndex,
                          const BSScrapArray<BSNavmeshEdgeLocation> &aEndEdges, PathNodes &aEndNodes);
// Add takes a location by value. The caller passes the address returned by the copy constructor. The callee
// destroys it.
extern unsigned int BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(PathNodes *, BSPathingLocation *);
// These two lookups follow the call to add the navmesh nodes and remain out of line.
extern BSVirtualPathingNode *BSPathingSolution_GetVirtualNode(BSPathingSolution *, unsigned int);

// src: PC_PDB_2019 0x142522d10
bool BSPathBuilder::BuildNavMeshPathForVirtualNodes(unsigned int aiFirstVirtualNodeIndex,
                                                    unsigned int aiLastVirtualNodeIndex) {
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > allLoadedMeshesMap;
  BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetAllLoadedMeshes(allLoadedMeshesMap);
  BSScrapArray<BSNavmeshEdgeLocation> startEdges;
  PathNodes startNodes;
  RAYCASTPATH_RESULT eStartResult = BSPathBuilder_BuildPathToNavMeshSearchStart(this, aiFirstVirtualNodeIndex, startNodes, startEdges);
  BSScrapArray<BSNavmeshEdgeLocation> endEdges;
  PathNodes endNodes;
  RAYCASTPATH_RESULT eEndResult = BSPathBuilder_BuildPathFromNavMeshSearchGoal(this, aiLastVirtualNodeIndex, endNodes, endEdges);
  if (eStartResult == RAYCAST_PENDING || eEndResult == RAYCAST_PENDING) {
    spSolution->bIncompletePath = false;
    return false;
  }
  const unsigned int first = aiFirstVirtualNodeIndex, last = aiLastVirtualNodeIndex;
  NiPoint3 delta =
      spSolution->GetVirtualNode(first)->Location.Location - spSolution->GetVirtualNode(last)->Location.Location;
  float fDistance = delta.XYLength();

  if ((eStartResult == RAYCAST_FAILURE || eEndResult == RAYCAST_FAILURE) && fDistance < 512.0f) {
    GetTracker().Message("Trying Raycast search to build path");
    PathNodes rayCastPath;
    switch (BSPathBuilder_BuildStraightPathUsingRayCasts(this, spSolution->GetVirtualNode(first)->Location,
                          spSolution->GetVirtualNode(last)->Location, rayCastPath)) {
    case RAYCAST_PENDING:
      spSolution->bIncompletePath = false;
      return false;
    case RAYCAST_SUCCESS: {
      GetTracker().Message("Raycast search succeeded");
      for (unsigned int i = 0; i < rayCastPath.size; ++i)
        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(&spSolution->CurrentPathingNodes, rayCastPath[i]);
      BSVirtualPathingNode *pEndNode = spSolution->GetVirtualNode(last);
      if (pEndNode->IsVirtualTeleportDoorNode()) {
        GetLast(spSolution->CurrentPathingNodes)->SetActionAtNode(pEndNode->spActionAtNode);
      } else if (aiLastVirtualNodeIndex < spSolution->VirtualPathingNodes.uiSize - 1) {
        BSPathingCell *pCell = BSPathingLocation_GetCell(&pEndNode->Location).pPtr;
        if (pCell->unresolved_vfunc_11(BSPathingLocation_GetCell(&spSolution->GetVirtualNode(last + 1)->Location))) {
          BSPathingSolution_AddPathingNode(spSolution.pPtr, spSolution->GetVirtualNode(last + 1)->Location, NiPoint3::ZERO);
          GetLast(spSolution->CurrentPathingNodes)->Location.uiClientData |= 4;
        }
      }
      return true;
    }
    default:
      GetTracker().Message("Raycast search failed");
      break;
    }
  }
  if (eStartResult == RAYCAST_FAILURE) {
    spSolution->bIncompletePath = false;
    return false;
  }
  bool bIncompletePath = spSolution->bIncompletePath;
  if (eEndResult == RAYCAST_FAILURE) {
    if (endEdges.size == 0) {
      spSolution->bIncompletePath = false;
      return false;
    }
    if (!BSPathBuilder_CheckClosestEdgeToGoal(this, aiLastVirtualNodeIndex, endEdges, endNodes))
      bIncompletePath = true;
    ScopedPathingLocation endLoc(endEdges[0].Location, endEdges[0].pNavMeshInfo, endEdges[0].usTriangle);
    BSPathingLocation copy;
    BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&endNodes, BSPathingLocation_ctor_2(&copy, endLoc));
  }
  for (unsigned int i = 0; i < startNodes.size - 1; ++i)
    BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(&spSolution->CurrentPathingNodes, startNodes[i]);
  ScopedPathingLocation startLocation(startNodes[startNodes.size - 1].Location);
  ScopedPathingLocation endLocation(endNodes[endNodes.size - 1].Location);
  switch (AddNodesFromNavMesh(startLocation, endLocation, aiFirstVirtualNodeIndex, aiLastVirtualNodeIndex,
                              allLoadedMeshesMap)) {
  case ADD_NODES_SUCCESS: {
    if (endNodes.size) {
      for (int i = endNodes.size - 2; i >= 0; --i)
        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(&spSolution->CurrentPathingNodes, endNodes[i]);
    }
    BSVirtualPathingNode *pEndNode = &spSolution->VirtualPathingNodes.QBuffer()[aiLastVirtualNodeIndex];
    if (pEndNode->IsVirtualTeleportDoorNode()) {
      GetLast(spSolution->CurrentPathingNodes)->SetActionAtNode(pEndNode->spActionAtNode);
    } else if (aiLastVirtualNodeIndex < spSolution->VirtualPathingNodes.uiSize - 1) {
      BSPathingCell *pCell = BSPathingLocation_GetCell(&pEndNode->Location).pPtr;
      BSVirtualPathingNode *pNextNode = BSPathingSolution_GetVirtualNode(spSolution.pPtr, last + 1);
      if (pCell->unresolved_vfunc_11(BSPathingLocation_GetCell(&pNextNode->Location))) {
        BSPathingSolution_AddPathingNode(spSolution.pPtr, BSPathingSolution_GetVirtualNode(spSolution.pPtr, last + 1)->Location, NiPoint3::ZERO);
        GetLast(spSolution->CurrentPathingNodes)->Location.uiClientData |= 4;
      }
    }
    bool incomplete = bIncompletePath && spSolution->CurrentPathingNodes.size > 1;
    spSolution->bIncompletePath = incomplete;
    return !bIncompletePath && spSolution->CurrentPathingNodes.size > 1;
  }
  case ADD_NODES_INCOMPLETE:
    spSolution->bIncompletePath = spSolution->CurrentPathingNodes.size > 1;
    break;
  case ADD_NODES_FAILED:
    if (fDistance >= 512.0f || !spRequest->GetLargeCreature()) {
      spSolution->bIncompletePath = false;
      return false;
    }
    if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(spSolution->VirtualPathingNodes.QBuffer()[first].Location,
                                        spSolution->VirtualPathingNodes.QBuffer()[last].Location, 0, 0)) {
      spSolution->bIncompletePath = false;
      return false;
    } else {
      GetTracker().Message("Trying raycast search");
      BSScrapArray<BSPathingNode> rayCastPath;
      if (BSPathBuilder_BuildStraightPathUsingRayCasts(this, spSolution->VirtualPathingNodes.QBuffer()[first].Location,
                        spSolution->VirtualPathingNodes.QBuffer()[last].Location,
                        rayCastPath) != RAYCAST_SUCCESS) {
        GetTracker().Message("Raycast search failed");
        spSolution->bIncompletePath = false;
        return false;
      }
      GetTracker().Message("Raycast search succeeded");
      for (unsigned int i = 0; i < rayCastPath.size; ++i)
        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add(&spSolution->CurrentPathingNodes, rayCastPath[i]);
      bool incomplete = bIncompletePath && spSolution->CurrentPathingNodes.size > 1;
      spSolution->bIncompletePath = incomplete;
      return !bIncompletePath;
    }
  }
  return false;
}
