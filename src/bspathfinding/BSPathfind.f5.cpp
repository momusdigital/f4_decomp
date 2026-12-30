// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <math.h>
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSTArray_inst.h"
#include <new>
#include "NiPoint3A.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/MovementMessage.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingNode.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSPathingNumericIDVisitor.h"
#include "types/BSVirtualPathingNode.h"

// @f4 0x14248d0a0  bspathfinding/BSPathfind.cpp:512
namespace ns_BSPathing_ComputeApproxPathLengthFromInfoSearchResults {
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual unsigned GetType() const;
    virtual unsigned GetNumericID() const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void FixupNumericID(BSPathingNumericIDVisitor&);
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual bool GetThisSideDoorLoc(BSPathingLocation&) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation&) const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> NavmeshInfoArray;
    BSTArray<DoorPtr, BSScrapArrayAllocator> DoorArray;
};

extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
    MemoryContext() : previous(etMemContextS) { etMemContextS = 71; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};

inline float Distance(const NiPoint3& a, const NiPoint3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}
class BSPathing {
public:
    float ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation&, BSPathingLocation&, const BSScrapNavmeshInfoPath&);
};

// src: PC_PDB_2019 0x14248d0a0
float BSPathing::ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation& arStartLoc, BSPathingLocation& arGoalLoc, const BSScrapNavmeshInfoPath& arInfoPath) {
    MemoryContext context;
    NiPoint3 previous = arStartLoc.Location;
    float distance = 0;
    unsigned meshCount = arInfoPath.NavmeshInfoArray.size;
    unsigned doorCount = arInfoPath.DoorArray.size;
    if (doorCount) {
        unsigned i = arInfoPath.DoorArray[0].ptr ? 0 : 1;
        for (; i < meshCount; ++i) {
            if (i < doorCount && arInfoPath.DoorArray[i].ptr) {
                BSPathingLocation thisSideDoorLoc, otherSideDoorLoc;
                if (arInfoPath.DoorArray[i]->GetThisSideDoorLoc(thisSideDoorLoc) &&
                    arInfoPath.DoorArray[i]->GetOtherSideDoorLoc(otherSideDoorLoc)) {
                    distance += Distance(previous, thisSideDoorLoc.Location);
                    previous.x = otherSideDoorLoc.Location.x;
                    previous.y = otherSideDoorLoc.Location.y;
                    previous.z = otherSideDoorLoc.Location.z;
                }
            } else {
                const NiPoint3& next = arInfoPath.NavmeshInfoArray[i]->ApproxLocation;
                float x = next.x;
                float y = next.y;
                float z = next.z;
                float dx = previous.x - x, dy = previous.y - y, dz = previous.z - z;
                distance += sqrtf(dx * dx + dy * dy + dz * dz);
                previous.x = x;
                previous.y = y;
                previous.z = z;
            }
        }
    }
    return distance + Distance(previous, arGoalLoc.Location);
}
}   // namespace ns_BSPathing_ComputeApproxPathLengthFromInfoSearchResults

// @f4 0x14248d2e0  bspathfinding/BSPathfind.cpp:680
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_ComputeApproximatePathingDistance {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;

// Scoped memory context: sets the id and restores the previous one.
// Q14: the accessor pair below is one of several equivalent spellings; this one was kept because the symbol keys it
// produces give the game's operand order in the first distance sum (see notes.md).
inline unsigned GetMemoryContext() { return etMemContextS; }
inline void SetMemoryContext(unsigned auiContext) { etMemContextS = auiContext; }
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(GetMemoryContext()) { SetMemoryContext(auiContext); }
  ~BSMemoryContextScope() { SetMemoryContext(uiPrevious); }
  unsigned uiPrevious;
};

// bscore/bstarray.h: the kit declares the allocators and BSTArrayBase; the array template itself is written here.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(unsigned auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    if (QBuffer()) {
      Deallocate();
      size = 0;
    }
  }
  T& operator[](unsigned auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
  void Clear() {
    if (QBuffer())
      size = 0;
  }
  void Remove(unsigned aiIndex, unsigned aiHowMany) {
    if (aiHowMany == size) {
      Clear();
    } else {
      MoveItems(QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiHowMany - aiIndex, sizeof(T));
      size -= aiHowMany;
    }
  }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  explicit BSScrapArray(unsigned auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// bssystem/bstsmartpointer.h (the class key and member name are the PDB's; the count accessors are written here)
struct BSIntrusiveRefCounted {
  unsigned IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
  unsigned DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
  unsigned uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
  static void Release(T* apPtr) {
    if (apPtr->DecRefCount() == 0)
      delete apPtr;
  }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
    if (pPtr)
      RefManager<T>::Acquire(pPtr);
  }
  ~BSTSmartPointer() {
    T* pOld = pPtr;
    if (pOld && pOld->DecRefCount() == 0)
      delete pOld;
  }
  T& operator*() const { return *pPtr; }
  T* operator->() const { return pPtr; }
  operator T*() const { return pPtr; }
  T* pPtr;
};

// gamebryo/corelibs/nimain/nismartpointer.h
template <class T>
class NiPointer {
public:
  NiPointer(T* apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer& operator=(const NiPointer& arPtr) {
    T* pOld = m_pObject;
    if (pOld != arPtr.m_pObject) {
      if (arPtr.m_pObject)
        arPtr.m_pObject->IncRefCount();
      m_pObject = arPtr.m_pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T* m_pObject;
};

class NiPoint2 {
public:
  NiPoint2(float afX, float afY) : x(afX), y(afY) {}
  float x;
  float y;
};

class BSNavmeshInfo;
class BSPathingAvoidNode;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2);
};

struct BSFastNavmeshTriHandle {
  BSNavmesh* pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, const NiPoint3& arLocation)
      : Location(arLocation) {
    pNavMesh = apNavMesh;
    usTriangle = ausTriangle;
  }
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  bool GetEdgeVertices(NiPoint3* apRetVert1, NiPoint3* apRetVert2) const {
    return pNavMesh->GetEdgeVertices(usTriangle, iEdge, apRetVert1, apRetVert2);
  }
  int iEdge;
};

// bscore/bstarray.h: BSTArrayRefCounted<T, Allocator>, the array then its count
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
  void DecRefCount();
  unsigned uiRefCount;
};
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {};

// bspathfinding/bspathingrequest.h (0x140): only the member this function touches is named
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  BSPathingRequest();
  virtual ~BSPathingRequest();
  char Start_Goal[0x88];                                  // 0x10: Start, Goal
  struct BSPathingRestrictions {
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;  // 0x98
    char AreaRestrictions[0x10];
  } Restrictions;
  char rest[0x140 - 0xb0];
};

// bscore/bstsmallarray.h
class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void* QBuffer() { return bLocal ? Local : pHeap; }
  unsigned uiAllocSize : 31;
  unsigned bLocal : 1;
  union {
    void* pHeap;
    char Local[1];
  };
};
template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  char LocalRest[N - 8];
};

template <> BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >::~BSTArray();

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingLockData();
};

// The filter set BuildNodePath takes: layout from the destructor inlined in this function.
struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;
  BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > LockMeshes;
};
struct NavmeshSearchLedgeFilter {
  bool bAllowLedges;
};
struct NavmeshSearchDistFromCenterFilter {
  const NiPoint3* pCenter;
  float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
  BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
  bool bCanOpenDoors;
  bool bIgnoreLocks;
};
struct NavmeshSearchBadNodeFilter {
  const BSScrapArray<BSFastNavmeshEdgeHandle>* pBadNodes;
  float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
  BSTArray<unsigned __int64, BSTSmallArrayHeapAllocator<64> > Flags;
  unsigned uiMustHaveFlags;
  unsigned uiCantHaveFlags;
};
struct NavmeshSearchAvoidNodeFilter {
  NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;
};
struct BSNavmeshSearchFilters : INavmeshSearchFilterSet {
  BSNavmeshSearchFilters(const BSPathingRequest& arRequest, const BSScrapArray<const BSNavmeshInfo*>& arHighLevelSolution,
                         const BSScrapArray<BSFastNavmeshEdgeHandle>& arBadNodes);
  NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
  NavmeshSearchLedgeFilter LedgeFilter;
  NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
  NavmeshSearchDoorFilter DoorFilter;
  NavmeshSearchBadNodeFilter BadNodeFilter;
  NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
  NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
  NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

class BSNavmeshSearch {
public:
  BSNavmeshSearch();
  virtual ~BSNavmeshSearch();
  bool BuildNodePath(const BSFastNavmeshTriLocation& arStartNode, const BSFastNavmeshTriLocation& arGoalNode,
                     BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray,
                     BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray, INavmeshSearchFilterSet& arFilters,
                     const BSScrapArray<BSFastNavmeshTriLocation>* apOptionalStartsArray);
  char Search[0x1b0];
};

// A class with static members, as the map's decorated names say (the PDB prints them the same way).
class BSNavmeshMath {
public:
static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2, const NiPoint3& arLine1,
                                     const NiPoint3& arLine2, NiPoint3* apReturnIntersection);
static bool Find2DIntersection(const NiPoint2& aSegment1Start, const NiPoint2& aSegment1End, const NiPoint2& aSegment2Start,
                        const NiPoint2& aSegment2End);
};

// The kit's BSPathingLocation and BSReadWriteLock are data only: their members are called by address.
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(BSPathingLocation* apThis);  // BSPathingLocation::ResolveToClosestNavmeshAndTriangle
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation* apThis,
                          BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arRetNavMesh,
                          unsigned short& arRetTriangle);  // BSPathingLocation::GetNavMeshAndTriangle
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* apThis);       // BSReadWriteLock::LockForRead
// AllocateSufficient<BSFastNavmeshTriLocation,BSScrapArrayAllocator>: called by address because the shared map names
// it with a stand-in argument type (BSFastNavmeshTriLocationArrayScrap), not the PDB's template signature.
extern void AllocateSufficient_BSFastNavmeshTriLocation_BSScrapArrayAllocator(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>& arArray, unsigned auiNumToAdd);

// The game calls its kept copy of Remove for the node array and inlines the link array's.
template <> void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany);

// bspathfinding/bspathing.h (0x38)
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void GetPotentialNavMeshInfoForLocation();
  virtual void Slot2();
  // slot 3: fills the array with every loaded navmesh info (name not in the PDB facts; the call site fixes the slot)
  virtual void GetAllLoadedNavMeshInfos(BSScrapArray<const BSNavmeshInfo*>& arInfos);

  bool ComputeApproximatePathingDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation,
                                         BSPathingAvoidNodeArray* apAvoidNodeArray, float* apReturnDistance,
                                         BSScrapArray<BSFastNavmeshTriLocation>* apReturnNodes);
  void UnlockExpiredNavMeshesForRead();

  char DefaultTriangleFilter[0x10];  // 0x8
  char ExpiredNavmeshArray[0x18];    // 0x18
  BSReadWriteLock ExpiredNavmeshLock;  // 0x30
};
// BSTSingletonExplicit<BSPathing>'s instance pointer (no symbol in the map)
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Holds the expired-navmesh read lock for a scope.
struct BSPathingExpiredNavmeshReadLock {
  BSPathingExpiredNavmeshReadLock() { BSReadWriteLock_LockForRead(&BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ExpiredNavmeshLock); }
  ~BSPathingExpiredNavmeshReadLock() { BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->UnlockExpiredNavMeshesForRead(); }
};

// src: PC_PDB_2019 0x14248d2e0
bool BSPathing::ComputeApproximatePathingDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation,
                                                  BSPathingAvoidNodeArray* apAvoidNodeArray, float* apReturnDistance,
                                                  BSScrapArray<BSFastNavmeshTriLocation>* apReturnNodes) {
  BSMemoryContextScope context(0x47);
  bool bResult = false;
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&aStartLocation)) {
    if (apReturnDistance)
      *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
    bResult = !BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&aGoalLocation);
  } else if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&aGoalLocation)) {
    if (apReturnDistance)
      *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
  } else {
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spStartNavMesh;
    unsigned short sstartTri = 0xffff;
    if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aStartLocation, spStartNavMesh, sstartTri)) {
      if (apReturnDistance)
        *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
    } else {
      BSFastNavmeshTriLocation startNode(spStartNavMesh, sstartTri, aStartLocation.Location);
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spGoalNavMesh;
      unsigned short sgoalTri = 0xffff;
      if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aGoalLocation, spGoalNavMesh, sgoalTri)) {
        if (apReturnDistance)
          *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
      } else {
        BSFastNavmeshTriLocation goalNode(spGoalNavMesh, sgoalTri, aGoalLocation.Location);
        BSPathingExpiredNavmeshReadLock expiredLock;
        BSScrapArray<BSFastNavmeshTriLocation> localNodes;
        BSScrapArray<BSFastNavmeshTriLocation>* nodes = apReturnNodes ? apReturnNodes : &localNodes;
        nodes->Clear();
        AllocateSufficient_BSFastNavmeshTriLocation_BSScrapArrayAllocator(*nodes, 32);
        BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(new BSPathingRequest);
        spRequest->Restrictions.spAvoidNodeArray = apAvoidNodeArray;
        BSScrapArray<const BSNavmeshInfo*> allLoadedInfos;
        GetAllLoadedNavMeshInfos(allLoadedInfos);
        BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
        BSNavmeshSearchFilters filters(*spRequest, allLoadedInfos, ignoreBadNodes);
        BSNavmeshSearch search;
        // Q14: the named result is the second half of the operand-order tie described at BSMemoryContextScope.
        bool bFoundPath = search.BuildNodePath(startNode, goalNode, *nodes, links, filters, 0);
        if (!bFoundPath) {
          if (apReturnDistance)
            *apReturnDistance = (aGoalLocation.Location - aStartLocation.Location).Length();
        } else {
          (*nodes)[0].Location = aStartLocation.Location;
          if (nodes->size > 1)
            (*nodes)[nodes->size - 1].Location = aGoalLocation.Location;
          if (nodes->size > 2 && (apReturnDistance || apReturnNodes)) {
            for (unsigned i = 0; i < nodes->size - 2; ++i) {
              NiPoint3 startNodeCenter = (*nodes)[i].Location;
              NiPoint3 testEdge1;
              NiPoint3 testEdge2;
              links[i].GetEdgeVertices(&testEdge1, &testEdge2);
              bool bClear = true;
              unsigned j = i + 2;
              for (; j < nodes->size && bClear; ++j) {
                NiPoint3 nodeCenter = (*nodes)[j].Location;
                NiPoint3 parentEdge1;
                NiPoint3 parentEdge2;
                links[j - 1].GetEdgeVertices(&parentEdge1, &parentEdge2);
                NiPoint3 intersection;
                if (BSNavmeshMath::LineSegmentToLine2DIntersection(parentEdge1, parentEdge2, startNodeCenter,
                                                                   testEdge1, &intersection))
                  testEdge1 = intersection;
                else
                  testEdge1 = parentEdge1;
                if (BSNavmeshMath::LineSegmentToLine2DIntersection(parentEdge1, parentEdge2, startNodeCenter,
                                                                   testEdge2, &intersection))
                  testEdge2 = intersection;
                else
                  testEdge2 = parentEdge2;
                if (!BSNavmeshMath::Find2DIntersection(
                        NiPoint2(startNodeCenter.x, startNodeCenter.y), NiPoint2(nodeCenter.x, nodeCenter.y),
                        NiPoint2(testEdge1.x, testEdge1.y), NiPoint2(testEdge2.x, testEdge2.y)))
                  bClear = false;
              }
              if (j > i + 2) {
                unsigned uiRemove = j - i - 2;
                nodes->Remove(i + 1, uiRemove);
                links.Remove(i, uiRemove);
              }
            }
            for (unsigned i = 1; i < nodes->size - 1; ++i) {
              BSFastNavmeshTriLocation& node = (*nodes)[i];
              const BSFastNavmeshEdgeHandle& link = links[i - 1];
              NiPoint3 previous = (*nodes)[i - 1].Location;
              NiPoint3 edge1;
              NiPoint3 edge2;
              link.GetEdgeVertices(&edge1, &edge2);
              NiPoint3 toEdge1 = previous - edge1;
              NiPoint3 toEdge2 = previous - edge2;
              if (toEdge1.x * toEdge1.x + toEdge1.y * toEdge1.y + toEdge1.z * toEdge1.z <
                  toEdge2.x * toEdge2.x + toEdge2.y * toEdge2.y + toEdge2.z * toEdge2.z)
                node.Location = edge1;
              else
                node.Location = edge2;
            }
          }
          if (apReturnDistance) {
            *apReturnDistance = 0.0f;
            if (nodes->size > 1) {
              NiPoint3 previous = (*nodes)[0].Location;
              for (unsigned i = 1; i < nodes->size; ++i) {
                NiPoint3 current = (*nodes)[i].Location;
                *apReturnDistance += (current - previous).Length();
                previous = current;
              }
            }
          }
          bResult = true;
        }
      }
    }
  }
  return bResult;
}
}   // namespace ns_BSPathing_ComputeApproximatePathingDistance
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14248e920  bspathfinding/BSPathfind.cpp:1199
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_ComputeLineOfSightMapForLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

// The thread's memory context, set for a scope.
struct MemoryContextScope {
  unsigned uiPrevious;
  explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

extern const float real_40400000; // Vertical distance scale beyond the 256-unit allowance.
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

typedef NiPoint3 BSNavmeshVertex;

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned int uiTriangleFlags;
  unsigned char cFlags;
  bool GetTriangleFlag(unsigned int auiBit) const { return ((uiTriangleFlags >> auiBit) & 1) != 0; }

  char GetNeighborCount() const {
    char ccount = 0;
    for (unsigned short i = 0; i < 3; ++i) {
      if (Triangles[i] != 0xffff)
        ++ccount;
    }
    return ccount;
  }
};

struct BSNavmeshEdgeVertices {
  const BSNavmeshVertex *pVertex1;
  const BSNavmeshVertex *pVertex2;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArray : public BSTArray<T, Allocator> {
public:
  NavmeshArray() {}
  explicit NavmeshArray(uint32_t auiReserveSize) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~NavmeshArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() const {
    T *pFirst;
    if (!size)
      pFirst = 0;
    else
      pFirst = static_cast<T *>(data);
    return iterator(pFirst);
  }
  iterator end() const {
    T *pLast;
    if (!size)
      pLast = 0;
    else
      pLast = static_cast<T *>(data) + size;
    return iterator(pLast);
  }
  uint32_t QSize() const { return size; }
  T &operator[](uint32_t auiIndex) const { return static_cast<T *>(data)[auiIndex]; }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
    return uiIndex;
  }
};
template <class T> class BSScrapArray : public NavmeshArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(uint32_t auiReserveSize) : NavmeshArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pObject = pPtr;
    if (pObject) {
      if (pObject->DecRef() == 0)
        delete pObject;
    }
  }
  operator T *() const { return pPtr; }
  T *operator->() const { return pPtr; }
  T *pPtr;
};

enum EDGE_EXTRA_INFO_TYPE { kBlockedEdge = 1 };
class BSNavmesh;

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshEdgeHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle, int aiEdge) {
    Triangle.pNavMesh = apNavMesh;
    Triangle.usTriangle = ausTriangle;
    iEdge = aiEdge;
  }
  BSFastNavmeshTriHandle Triangle;
  int iEdge;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned int GetNavMeshID() const;
  NavmeshArray<BSNavmeshVertex> Vertices;
  NavmeshArray<BSNavmeshTriangle> Triangles;

  int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge, const NiPoint2 &aStartPoint, const NiPoint2 &aEndPoint,
                          NiPoint2 *apReturnIntersection);
  bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh *&arpReturnNavMesh,
                       unsigned short &arOtherTriangleIndex, int &arOtherEdgeIndex);
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);
  static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle &arEdge);

  const BSNavmeshTriangle *GetTriangle(unsigned short ausTriangle) const {
    if (ausTriangle < Triangles.QSize())
      return &Triangles[ausTriangle];
    return 0;
  }
  NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const {
    const BSNavmeshTriangle &triangle = Triangles[ausTriangle];
    NiPoint3 center = Vertices[triangle.Vertices[0]];
    center += Vertices[triangle.Vertices[1]];
    center += Vertices[triangle.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};

struct BSNavmeshMath {
  static void ClosestPointOnSegmentToLine(const NiPoint2 &aSegmentStart, const NiPoint2 &aSegmentEnd,
                                          const NiPoint2 &aLineStart, const NiPoint2 &aLineEnd, NiPoint2 &arRetPoint);
};

class BSPathingLOSMap {
public:
  char NavMeshToOffsetMap[48];
  signed char *pTriangleScores;
  NavmeshArray<BSTSmartPointer<BSNavmesh> > NavMeshes;
  unsigned int iTotalTriangleCount;
  unsigned int iTotalTrianglesSeen;
  unsigned int iTotalTrianglesUnseen;
  signed char cMaxScore;
  signed char cMinScore;
  NiPoint3 Center;
  float fRadius;
  long uiRefCount;

  void ClearUnseenTriangles();
  bool GetOffsetForNavMesh(unsigned int aNavMeshID, unsigned int &aRetOffset);
};

// Both calls pass the location as the receiver. Its shared declaration contains only fields.
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *self);                                            // BSPathingLocation::ResolveNavMeshInfo
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *self, BSTSmartPointer<BSNavmesh> &arRetNavMesh,
                          unsigned short &arRetTriangle);                                      // BSPathingLocation::GetNavMeshAndTriangle

// A triangle the sight line crossed: its slot in the map's scores and its neighbor count.
struct CrossedTriangle {
  CrossedTriangle(unsigned int auiIndex, signed char acScore) : uiIndex(auiIndex), cScore(acScore) {}
  unsigned int uiIndex;
  signed char cScore;
};

class BSPathing {
public:
  bool ComputeLineOfSightMapForLocation(BSPathingLocation &aLocation, BSTSmartPointer<BSPathingLOSMap> &aspRetMap,
                                        bool abClearUnseen, float afSightRadius, float afHeading);
};

// src: PC_PDB_2019 0x14248e920
bool BSPathing::ComputeLineOfSightMapForLocation(BSPathingLocation &aLocation,
                                                 BSTSmartPointer<BSPathingLOSMap> &aspRetMap, bool abClearUnseen,
                                                 float afSightRadius, float afHeading) {
  MemoryContextScope context(74);
  if (aspRetMap->NavMeshes.QSize() == 0 || !BSPathingLocation_ResolveNavMeshInfo(&aLocation))
    return false;

  unsigned short goalTriangle = 0xffff;
  BSTSmartPointer<BSNavmesh> spGoalMesh;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aLocation, spGoalMesh, goalTriangle))
    return false;

  if (abClearUnseen)
    aspRetMap->ClearUnseenTriangles();

  NiPoint2 goal(aLocation.Location.x, aLocation.Location.y);
  NiPoint3 center = aspRetMap->Center;
  float fradius = aspRetMap->fRadius;
  float fradiusSqr = fradius * fradius;
  NiPoint3 heading = NiPoint3_ZERO;
  if (afHeading >= 0.0f) {
    heading.x = sinf(afHeading);
    heading.y = cosf(afHeading);
  }

  BSPathingLOSMap *pMap = aspRetMap;
  for (unsigned int imesh = 0; imesh < pMap->NavMeshes.QSize(); ++imesh, pMap = aspRetMap) {
    BSNavmesh *pMesh = pMap->NavMeshes[imesh];
    if (pMesh)
      _InterlockedIncrement(reinterpret_cast<long*>(&pMesh->uiRefCount));
    unsigned int itriangleOffset = 0;
    if (!aspRetMap->GetOffsetForNavMesh(pMesh->GetNavMeshID(), itriangleOffset)) {
      if (pMesh->DecRef() == 0)
        delete pMesh;
      continue;
    }

    unsigned int itriangle = 0;
    while (itriangle < pMesh->Triangles.QSize()) {
      do {
        if (aspRetMap->pTriangleScores[itriangle + itriangleOffset] == 127 &&
            !pMesh->Triangles[(unsigned short)itriangle].GetTriangleFlag(5) &&
            !(pMesh->Triangles[(unsigned short)itriangle].cFlags & 0x10))
          break;
        ++itriangle;
      } while (itriangle < pMesh->Triangles.QSize());
      if (itriangle >= pMesh->Triangles.QSize())
        break;

      const BSNavmeshTriangle &triangle = pMesh->Triangles[(unsigned short)itriangle];
      NiPoint3 triangleCenter = pMesh->GetTriangleCenter((unsigned short)itriangle);
      if (fradius != 0.0f) {
        float dx = triangleCenter.x - center.x;
        float dy = triangleCenter.y - center.y;
        float dz = triangleCenter.z - center.z;
        float excessHeight = fabsf(dz) - 256.0f;
        float weightedHeight = excessHeight > 0.0f ? excessHeight : 0.0f;
        weightedHeight *= real_40400000;
        if (dx * dx + dy * dy + weightedHeight * weightedHeight > fradiusSqr) {
          ++itriangle;
          continue;
        }
      }

      if (afSightRadius > 0.0f || afHeading >= 0.0f) {
        NiPoint3 toTriangle = triangleCenter - aLocation.Location;
        if ((afSightRadius > 0.0f &&
             toTriangle.Dot(toTriangle) > afSightRadius * afSightRadius) ||
            (afHeading >= 0.0f &&
             heading.x * toTriangle.x + heading.y * toTriangle.y + heading.z * toTriangle.z < 0.0f)) {
          unsigned int iindex = itriangle + itriangleOffset;
          if (aspRetMap->pTriangleScores[iindex] == 127)
            aspRetMap->pTriangleScores[iindex] = -triangle.GetNeighborCount();
          ++itriangle;
          continue;
        }
      }

      NiPoint2 start(triangleCenter.x, triangleCenter.y);
      NiPoint2 end(goal.x, goal.y);
      NiPoint2 intersection;
      unsigned short uscurrentTri = (unsigned short)itriangle;
      BSNavmesh *pcurrentMesh = pMesh;
      unsigned int icurrentOffset = itriangleOffset;
      bool breached = false;
      BSScrapArray<CrossedTriangle> crossedTriangles(64);

      crossedTriangles.Add(CrossedTriangle((unsigned short)itriangle + icurrentOffset,
                                           pMesh->Triangles[(unsigned short)itriangle].GetNeighborCount()));

      if ((unsigned short)itriangle == goalTriangle && spGoalMesh == pMesh) {
        breached = true;
      } else {
        int iedge = pMesh->FindInterectingEdge((unsigned short)itriangle, -1, start, end, &intersection);
        while (iedge != -1) {
          BSNavmesh *potherMesh;
          int iotherEdge;
          unsigned short usotherTri;
          if (!pcurrentMesh->GetMatchingEdge(uscurrentTri, iedge, potherMesh, usotherTri, iotherEdge))
            break;
          const BSNavmeshTriangle *potherTriangle = potherMesh->GetTriangle(usotherTri);
          if (BSNavmesh::GetEdgeType(BSFastNavmeshEdgeHandle(pcurrentMesh, uscurrentTri, iedge)) == kBlockedEdge)
            break;
          if (!potherTriangle || (potherTriangle->cFlags & 0x10) || (potherTriangle->cFlags & 8))
            break;
          if (potherMesh != pcurrentMesh) {
            if (!aspRetMap->GetOffsetForNavMesh(potherMesh->GetNavMeshID(), icurrentOffset))
              break;
            BSNavmeshEdgeVertices otherEdgeVerts = potherMesh->GetEdgeVertices(usotherTri, iotherEdge);
            NiPoint2 otherEdgeVert1(otherEdgeVerts.pVertex1->x, otherEdgeVerts.pVertex1->y);
            NiPoint2 otherEdgeVert2(otherEdgeVerts.pVertex2->x, otherEdgeVerts.pVertex2->y);
            BSNavmeshMath::ClosestPointOnSegmentToLine(otherEdgeVert1, otherEdgeVert2, intersection, end, intersection);
          }
          uscurrentTri = usotherTri;
          pcurrentMesh = potherMesh;
          unsigned int iindex = icurrentOffset + usotherTri;
          bool bcrossed = false;
          for (CrossedTriangle &crossed : crossedTriangles) {
            if (crossed.uiIndex == iindex) {
              bcrossed = true;
              break;
            }
          }
          if (bcrossed)
            break;
          crossedTriangles.Add(CrossedTriangle(iindex, potherMesh->Triangles[usotherTri].GetNeighborCount()));

          NiPoint2 newIntersection;
          iedge = potherMesh->FindInterectingEdge(usotherTri, iotherEdge, intersection, end, &newIntersection);
          intersection = newIntersection;
          if (uscurrentTri == goalTriangle && spGoalMesh == pcurrentMesh) {
            breached = true;
            break;
          }
        }
      }

      if (breached) {
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i)
          aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] = crossedTriangles[i].cScore;
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->cMaxScore == 3)
            break;
          if (crossedTriangles[i].cScore > aspRetMap->cMaxScore)
            aspRetMap->cMaxScore = crossedTriangles[i].cScore;
        }
      } else {
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] == 127)
            aspRetMap->pTriangleScores[crossedTriangles[i].uiIndex] = -crossedTriangles[i].cScore;
        }
        for (unsigned int i = 0; i < crossedTriangles.QSize(); ++i) {
          if (aspRetMap->cMinScore == -3)
            break;
          if (-crossedTriangles[i].cScore < aspRetMap->cMinScore)
            aspRetMap->cMinScore = -crossedTriangles[i].cScore;
        }
      }
      ++itriangle;
    }
    if (pMesh->DecRef() == 0)
      delete pMesh;
  }
  return true;
}
}   // namespace ns_BSPathing_ComputeLineOfSightMapForLocation
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14248f990  bspathfinding/BSPathfind.cpp:1542
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_CheckArc_BSPathfind {
#define NIPOINT3_SPECIAL_MEMBERS

class BSNavmesh;
class BSPathing;

struct Sphere
{
    NiPoint3 center;
    float radius;
};
enum ANGLE_DIRECTION : int
{
    CCW = 0,
    CW = 1
};

extern float AngleSinCos_fAngleSinCosDefaultToleranceC;
extern float DEG_1_BSPathfind;

struct AngleSinCos
{
    float fCos, fSin;
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& o) : fCos(o.fCos), fSin(o.fSin) {}
    AngleSinCos& operator=(const AngleSinCos& o)
    {
        fCos = o.fCos;
        fSin = o.fSin;
        return *this;
    }
    __forceinline bool Equals(const AngleSinCos& o) const
    {
        return !(fabsf(fCos - o.fCos) > AngleSinCos_fAngleSinCosDefaultToleranceC) && !(fabsf(fSin - o.fSin) > AngleSinCos_fAngleSinCosDefaultToleranceC);
    }
    __forceinline explicit AngleSinCos(float angle) : fCos(cosf(angle)), fSin(sinf(angle)) {}
    __forceinline void operator+=(AngleSinCos delta)
    {
        const float oldCos = fCos, oldSin = fSin;
        fCos = oldCos * delta.fCos - oldSin * delta.fSin;
        fSin = oldSin * delta.fCos + oldCos * delta.fSin;
    }
    __forceinline void operator-=(AngleSinCos delta)
    {
        const float oldCos = fCos, oldSin = fSin;
        fCos = oldCos * delta.fCos + oldSin * delta.fSin;
        fSin = oldSin * delta.fCos - oldCos * delta.fSin;
    }
    __forceinline void Rotate(ANGLE_DIRECTION dir)
    {
        if (dir == CCW)
            *this += AngleSinCos(DEG_1_BSPathfind);
        else
            *this -= AngleSinCos(DEG_1_BSPathfind);
    }
};
struct AngleSinCosArc
{
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCosArc& o) : Start(o.Start), End(o.End), Dir(o.Dir) {}
};
namespace BSNavMeshInternal
{
struct FSIEResult
{
    int found;
    int edge;
    AngleSinCos angle;
};
}
using BSNavMeshInternal::FSIEResult;
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* navmesh;
    unsigned short tri;
    char padding[6];
    int edge;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : navmesh(o.navmesh), tri(o.tri), edge(o.edge)
    {
    }
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o)
    {
        navmesh = o.navmesh;
        tri = o.tri;
        edge = o.edge;
        return *this;
    }
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 point;
};
struct BSFastNavmeshTriLocation
{
    BSNavmesh* navmesh;
    unsigned short tri;
    char padding[6];
    NiPoint3 point;
};

class BSNavmesh
{
  public:
    void FindSphereIntersectingEdge(FSIEResult&, unsigned short, const AngleSinCos&, ANGLE_DIRECTION,
                                    Sphere&);
    bool ComputeTriangleZForLocation(unsigned short, const NiPoint3&, float&) const;
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle&, BSFastNavmeshEdgeHandle&);
    void FindNextSphereIntersectingEdge(FSIEResult&, unsigned short, int, const AngleSinCos&, ANGLE_DIRECTION,
                                        Sphere&);
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext
{
    unsigned previous;
    explicit MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
    ~MemoryContext() { etMemContextS = previous; }
};

static __forceinline int Quadrant(float cross, float dot)
{
    int q = 0;
    if (cross < 0.0f)
        q = 3;
    if (dot < 0.0f)
        q ^= 1;
    return q;
}

// true while angle c has not yet passed the arc end
static __forceinline bool InArc(const AngleSinCosArc& arc, const AngleSinCos& c)
{
    const AngleSinCos& a = arc.Dir == 0 ? arc.Start : arc.End;
    const AngleSinCos& b = arc.Dir == 0 ? arc.End : arc.Start;
    float dotAB = a.fCos * b.fCos + a.fSin * b.fSin;
    float crossAB = a.fCos * b.fSin - b.fCos * a.fSin;
    float dotAC = a.fCos * c.fCos + a.fSin * c.fSin;
    float crossAC = a.fCos * c.fSin - a.fSin * c.fCos;
    int qc = Quadrant(crossAC, dotAC);
    int qb = Quadrant(crossAB, dotAB);
    if (qc < qb)
        return true;
    if (qc != qb)
        return false;
    if (qc == 0 || qc == 3)
    {
        if (crossAC <= crossAB)
            return true;
    }
    if (qc == 1 || qc == 2)
    {
        if (!(crossAC < crossAB))
            return true;
    }
    return false;
}

class BSPathing
{
  public:
    struct CheckLineOfSightFilter;
    bool CheckArc(BSNavmesh*, unsigned short, int, Sphere&, const AngleSinCosArc&, BSFastNavmeshEdgeLocation*,
                  BSFastNavmeshTriLocation*, CheckLineOfSightFilter*);
};

// src: PC_PDB_2019 0x14248f990
bool BSPathing::CheckArc(BSNavmesh* apMesh, unsigned short ausTriangle, int aiEdgeIndex, Sphere& aSphere,
                         const AngleSinCosArc& aArc, BSFastNavmeshEdgeLocation* apReturnIntersection,
                         BSFastNavmeshTriLocation* apReturnLocation, CheckLineOfSightFilter*)
{
    MemoryContext context(0x47);
    if (!apMesh || ausTriangle == 0xFFFF)
        return false;
    float radius;
    AngleSinCosArc arc = aArc;
    while (arc.Start.Equals(arc.End))
        arc.End.Rotate(arc.Dir);
    FSIEResult result;
    apMesh->FindSphereIntersectingEdge(result, ausTriangle, arc.Start, arc.Dir, aSphere);
    if (!result.found)
    {
        if (apReturnLocation)
        {
            const AngleSinCos& end = arc.End;
            apReturnLocation->navmesh = apMesh;
            apReturnLocation->tri = ausTriangle;
            radius = aSphere.radius;
            float sinEnd = arc.End.fSin;
            NiPoint3 arcEnd;
            float fzheight;
            arcEnd.x = end.fCos * radius;
            arcEnd.y = sinEnd * radius;
            arcEnd.x += aSphere.center.x;
            fzheight = arcEnd.z = aSphere.center.z;
            arcEnd.y += aSphere.center.y;
            apMesh->ComputeTriangleZForLocation(ausTriangle, arcEnd, fzheight);
            apReturnLocation->point.x = arcEnd.x;
            apReturnLocation->point.y = arcEnd.y;
            apReturnLocation->point.z = fzheight;
        }
        return true;
    }
    AngleSinCos firstAngle = result.angle;
    int firstEdge = result.edge;
    bool skip = false;
    if (firstAngle.Equals(arc.Start) && aiEdgeIndex == firstEdge)
        skip = true;
    while (firstAngle.Equals(arc.End))
        arc.End.Rotate(arc.Dir);
    BSFastNavmeshEdgeHandle currentEdge;
    currentEdge.navmesh = apMesh;
    currentEdge.tri = ausTriangle;
    currentEdge.edge = firstEdge;
    AngleSinCos currentAngle = firstAngle;
    bool moved = false;
    for (;;)
    {
        if (!skip && !InArc(arc, currentAngle))
            break;
        skip = false;
        BSFastNavmeshEdgeHandle otherEdge;
        if (!BSNavmesh::GetMatchingEdge(currentEdge, otherEdge))
        {
            if (apReturnIntersection)
            {
                const AngleSinCos& end = currentAngle;
                float sinEnd = end.fSin;
                apReturnIntersection->navmesh = currentEdge.navmesh;
                apReturnIntersection->tri = currentEdge.tri;
                apReturnIntersection->edge = currentEdge.edge;
                radius = aSphere.radius;
                NiPoint3 arcEnd;
                float fzheight;
                arcEnd.x = end.fCos * radius;
                arcEnd.y = sinEnd * radius;
                arcEnd.x += aSphere.center.x;
                fzheight = arcEnd.z = aSphere.center.z;
                arcEnd.y += aSphere.center.y;
                currentEdge.navmesh->ComputeTriangleZForLocation(currentEdge.tri, arcEnd, fzheight);
                apReturnIntersection->point.x = arcEnd.x;
                apReturnIntersection->point.y = arcEnd.y;
                apReturnIntersection->point.z = fzheight;
            }
            return false;
        }
        if (otherEdge.navmesh != currentEdge.navmesh)
        {
            FSIEResult otherNavmeshResult;
            otherEdge.navmesh->FindSphereIntersectingEdge(otherNavmeshResult, otherEdge.tri, currentAngle,
                                                          arc.Dir, aSphere);
            currentAngle = otherNavmeshResult.angle;
        }
        {
            FSIEResult nextResult;
            currentEdge = otherEdge;
            otherEdge.navmesh->FindNextSphereIntersectingEdge(nextResult, otherEdge.tri, otherEdge.edge,
                                                              currentAngle, arc.Dir, aSphere);
            currentEdge.edge = nextResult.edge;
            currentAngle = nextResult.angle;
        }
        if (!currentAngle.Equals(firstAngle))
            moved = true;
        else if (moved)
            break;
        while (currentAngle.Equals(arc.End))
            arc.End.Rotate(arc.Dir);
    }
    if (apReturnLocation)
    {
        const AngleSinCos& end = arc.End;
        apReturnLocation->navmesh = currentEdge.navmesh;
        apReturnLocation->tri = currentEdge.tri;
        radius = aSphere.radius;
        float sinEnd = arc.End.fSin;
        NiPoint3 arcEnd;
        float fzheight;
        arcEnd.x = end.fCos * radius;
        arcEnd.y = sinEnd * radius;
        arcEnd.x += aSphere.center.x;
        fzheight = arcEnd.z = aSphere.center.z;
        arcEnd.y += aSphere.center.y;
        currentEdge.navmesh->ComputeTriangleZForLocation(currentEdge.tri, arcEnd, fzheight);
        apReturnLocation->point.x = arcEnd.x;
        apReturnLocation->point.y = arcEnd.y;
        apReturnLocation->point.z = fzheight;
    }
    return true;
}
}   // namespace ns_BSPathing_CheckArc_BSPathfind
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142491a00  bspathfinding/BSPathfind.cpp:2764
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_ComputePathTangents {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSPathingSolution and nested types
template <> class BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>
{
  public:
    MovementMessage *pPtr;
};
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath, bRequestGoalUnused;

    BSPathingNode &node(unsigned i) { return static_cast<BSPathingNode *>(CurrentPathingNodes.data)[i]; }
};
// Q14: private layouts of the smoothing arrays' elements (16-byte aligned NiPoint3A members).
struct __declspec(align(16)) SegmentData
{
    NiPoint3A Position, PrevNodeDir, NextNodeDir;
    float fPrevNodeDist, fNextNodeDist;
};
struct __declspec(align(16)) TangentData
{
    NiPoint3A UnitTangent;
    float fTangentLength;
};
class BSTAlignedScrapArrayAllocatorBase
{
  public:
    BSTAlignedScrapArrayAllocatorBase();
    void Deallocate();
    ScrapHeap *pScrapHeap;
    void *pBuffer;
    unsigned iAllocSize;

  protected:
    ~BSTAlignedScrapArrayAllocatorBase();
};

template <int Alignment> class BSTAlignedScrapArrayAllocator
{
  public:
    typedef BSTAlignedScrapArrayAllocatorBase Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
      public:
        explicit AllocatorFunctor(BSTAlignedScrapArrayAllocatorBase *p) : pAllocator(p) {}
        virtual bool Allocate(unsigned, unsigned) const;
        virtual bool Reallocate(unsigned, unsigned, unsigned, unsigned, unsigned) const;
        virtual void Deallocate() const;
        BSTAlignedScrapArrayAllocatorBase *pAllocator;
    };
};

template <class T> class SmoothingArray : public BSTArray<T, BSTAlignedScrapArrayAllocator<16>::Allocator>
{
  public:
    explicit SmoothingArray(unsigned count)
    {
        InitialReserve(BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor(this), count, sizeof(T));
    }

    ~SmoothingArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
    }
    T &operator[](unsigned i) { return static_cast<T *>(pBuffer)[i]; }
};
typedef SmoothingArray<SegmentData> SegmentArray;
typedef SmoothingArray<TangentData> TangentArray;

template <> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
  public:
    BSNavmesh *pPtr;
    ~BSTSmartPointer()
    {
        BSNavmesh *ptr = pPtr;
        if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->uiRefCount)))
            delete ptr;
    }
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
class MeshArray : public BSTArray<MeshPtr, BSScrapArrayAllocator>
{
  public:
    ~MeshArray()
    {
        MeshPtr *mesh = static_cast<MeshPtr *>(data);
        if (mesh)
        {
            const unsigned n = size;
            for (unsigned i = 0; i < n; ++i)
                mesh[i].~MeshPtr();
            Deallocate();
            size = 0;
        }
    }
};
class FindMatchingEdgeFunctorKeepSmartPointers
{
  public:
    explicit FindMatchingEdgeFunctorKeepSmartPointers(MeshArray &meshes) : rKeepMeshes(meshes) {}
    MeshArray &rKeepMeshes;
};

static_assert(sizeof(BSPathingSolution) == 176 && sizeof(BSPathingNode) == 72, "path");
static_assert(sizeof(SegmentArray) == 32 && sizeof(TangentArray) == 32 && sizeof(MeshArray) == 32, "arrays");
static_assert(sizeof(SegmentData) == 64 && sizeof(TangentData) == 32 && sizeof(BSFastNavmeshTriLocation) == 32, "data");

// GatherTangentSmoothingData is internal to the pathfinding translation unit.
void GatherTangentSmoothingData(BSPathingSolution &, bool, bool, SegmentArray &, TangentArray &);
// BSPathingLocation::GetFastNavMeshTriLocation
bool BSPathingLocation_GetFastNavMeshTriLocation(const BSPathingLocation *, BSFastNavmeshTriLocation &);

class BSPathing
{
  public:
    bool ComputePathTangents(BSPathingSolution &, bool, bool) const;

  private:
    template <class EdgeFunctor>
    void CheckTangents(float, EdgeFunctor &, const BSFastNavmeshTriLocation &, const NiPoint3 &, float,
                       const BSFastNavmeshTriLocation &, const NiPoint3 &, float, float &, float &) const;
};

extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMOne;
// Q14: Keep the vector arithmetic in the aligned point operations.
static inline float length3(const NiPoint3A &v)
{
    __m128 p = _mm_load_ps(&v.x);
    __m128 sq = _mm_mul_ps(p, p);
    __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    sq = _mm_add_ss(sq, zy);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    const __m128 infinity = DirectX_g_XMInfinity;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len, infinity), len));
}
static inline __m128 normalized(const NiPoint3A &v, const float &len)
{
    __m128 scale = _mm_set1_ps(len);
    return _mm_mul_ps(_mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(scale, scale, 0)), v);
}
static inline NiPoint3 xyz(__m128 v)
{
    return NiPoint3(v.m128_f32[0], v.m128_f32[1], v.m128_f32[2]);
}

// The tangent blend operates on 16-byte aligned points.
struct __declspec(align(16)) AlignedPoint : public NiPoint3A
{
    AlignedPoint() {}
    AlignedPoint(const __m128 &p) : NiPoint3A(p) {}
    AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}

    using NiPoint3A::operator=;
    AlignedPoint operator*(float s) const { return AlignedPoint(_mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(s))); }
    AlignedPoint operator+(const AlignedPoint &p) const
    {
        return AlignedPoint(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    }
};
static inline AlignedPoint normalizedResult(const NiPoint3A &v, const float &len)
{
    AlignedPoint result;
    result = normalized(v, len);
    return result;
}
static inline AlignedPoint scaled(const NiPoint3A &v, const float &s)
{
    AlignedPoint result;
    result = _mm_mul_ps(_mm_load_ps(&v.x), _mm_set1_ps(s));
    return result;
}
static inline AlignedPoint halfStep(const TangentData &t, const float &distance)
{
    float scale = distance < t.fTangentLength ? distance : t.fTangentLength;
    return scaled(scaled(t.UnitTangent, scale), 0.5f);
}

static inline AlignedPoint sum(const NiPoint3A &a, const NiPoint3A &b)
{
    AlignedPoint result;
    result = _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return result;
}
static inline AlignedPoint difference(const NiPoint3A &a, const NiPoint3A &b)
{
    AlignedPoint result;
    result = _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return result;
}
static inline AlignedPoint subtractFrom(const NiPoint3A &b, const NiPoint3A &a)
{
    return difference(a, b);
}
// src: PC_PDB_2019 0x142491a00
bool BSPathing::ComputePathTangents(BSPathingSolution &arPath, bool abLockStartTangent, bool abLockGoalTangent) const
{
    int count = arPath.CurrentPathingNodes.size;
    if (count >= 2)
    {
        SegmentArray segmentsA(count);
        TangentArray tangentsA(count);
        GatherTangentSmoothingData(arPath, abLockStartTangent, abLockGoalTangent, segmentsA, tangentsA);

        int first = abLockStartTangent ? 1 : 0;
        int end = abLockGoalTangent ? count - 1 : count;
        if (end > first)
        {
            for (int pass = 0; pass < 8; ++pass)
            {
                for (int i = first; i < end; ++i)
                {
                    SegmentData &segment = segmentsA[i];
                    TangentData &tangent = tangentsA[i];
                    if (i == 0)
                    {
                        AlignedPoint nextTestPos =
                            subtractFrom(halfStep(tangentsA[i + 1], segment.fNextNodeDist), segmentsA[i + 1].Position);
                        AlignedPoint nextTestDelta = difference(nextTestPos, segment.Position);
                        float len = length3(nextTestDelta);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(nextTestDelta, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            tangent.fTangentLength = len > 1.0f ? len : 1.0f;
                        }
                    }
                    else if (i == count - 1)
                    {
                        AlignedPoint prevTestPos(
                            sum(halfStep(tangentsA[i - 1], segment.fPrevNodeDist), segmentsA[i - 1].Position));
                        AlignedPoint prevTestDelta = difference(segment.Position, prevTestPos);
                        float len = length3(prevTestDelta);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(prevTestDelta, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            tangent.fTangentLength = len > 1.0f ? len : 1.0f;
                        }
                    }
                    else
                    {
                        AlignedPoint prevTestPos(
                            sum(halfStep(tangentsA[i - 1], segment.fPrevNodeDist), segmentsA[i - 1].Position));
                        AlignedPoint prevTestDelta = difference(segment.Position, prevTestPos);
                        float prevLen = length3(prevTestDelta);
                        AlignedPoint nextTestPos =
                            subtractFrom(halfStep(tangentsA[i + 1], segment.fNextNodeDist), segmentsA[i + 1].Position);
                        AlignedPoint nextTestDelta = difference(nextTestPos, segment.Position);
                        float nextLen = length3(nextTestDelta);
                        float total = nextLen + prevLen;
                        if (!(total >= 0.001f))
                            continue;
                        float prevWeight = prevLen >= 0.001f ? 1.0f - prevLen / total : 0.0f;
                        float nextWeight = 1.0f - prevWeight;
                        AlignedPoint prevTangent(prevLen >= 0.001f ? xyz(normalized(prevTestDelta, prevLen))
                                                                   : NiPoint3::ZERO);
                        AlignedPoint nextTangent(nextLen >= 0.001f ? xyz(normalized(nextTestDelta, nextLen))
                                                                   : NiPoint3::ZERO);
                        // Q14: the blend written with the point operators, previous term first.
                        AlignedPoint newTangent(prevTangent * prevWeight + nextTangent * nextWeight);
                        float len = length3(newTangent);
                        if (len >= 0.001f)
                        {
                            AlignedPoint unit = normalizedResult(newTangent, len);
                            tangent.UnitTangent = _mm_load_ps(&unit.x);
                            float amount = (nextWeight * nextLen + prevWeight * prevLen) * len;
                            tangent.fTangentLength = amount > segment.fNextNodeDist ? segment.fNextNodeDist
                                                                                    : (amount < 1.0f ? 1.0f : amount);
                        }
                    }
                }
            }
        }

        MeshArray keepMeshesAroundA;
        FindMatchingEdgeFunctorKeepSmartPointers keepSmartPtrMatchingEdgeFunctor(keepMeshesAroundA);
        for (int i = first; i < end; ++i)
        {
            BSPathingNode *nodes = static_cast<BSPathingNode *>(arPath.CurrentPathingNodes.data);
            TangentData &current = tangentsA[i];
            if (i < end - 1)
            {
                TangentData &next = tangentsA[i + 1];
                BSFastNavmeshTriLocation currentLoc, nextLoc;
                // Q14: Widen the first success flag across the second lookup and test its low byte.
                const unsigned currentOk = BSPathingLocation_GetFastNavMeshTriLocation(&nodes[unsigned(i)].Location, currentLoc);
                bool nextOk = BSPathingLocation_GetFastNavMeshTriLocation(&nodes[unsigned(i + 1)].Location, nextLoc);
                if (!static_cast<unsigned char>(currentOk) || !nextOk)
                    return false;
                CheckTangents(1.0f, keepSmartPtrMatchingEdgeFunctor, currentLoc, current.UnitTangent,
                              current.fTangentLength, nextLoc,
                              AlignedPoint(_mm_sub_ps(_mm_setzero_ps(), next.UnitTangent)), next.fTangentLength,
                              current.fTangentLength, next.fTangentLength);
            }
        }
        for (int i = first; i < end; ++i)
        {
            TangentData &t = tangentsA[i];
            arPath.node(i).Tangent = xyz(scaled(t.UnitTangent, t.fTangentLength));
        }
        return true;
    }
    return true;
}
}   // namespace ns_BSPathing_ComputePathTangents
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142493400  bspathfinding/BSPathfind.cpp:3577
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathing_FindBestActorLocationFromTriangleEdge {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(uint32_t auiReserveSize) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserveSize, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t QSize() const { return size; }
    T *begin() { return static_cast<T *>(this->QBuffer()); }
    T &operator[](uint32_t auiIndex) { return begin()[auiIndex]; }
    uint32_t AddUninitialized() {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                              this->QAllocSize(), sizeof(T));
    }
    uint32_t Add(T aItem) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (begin() + uiIndex) T(aItem);
        return uiIndex;
    }
    template <class P0, class P1> uint32_t Add(P0 aP0, P1 aP1) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (begin() + uiIndex) T(aP0, aP1);
        return uiIndex;
    }
};

typedef NiPoint3 BSNavmeshVertex;


class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3 *apRetVert1, NiPoint3 *apRetVert2);
    NiPoint3 GetNormal(unsigned short apTriangle) const;
    const BSNavmeshVertex &GetVertex(unsigned short index) const {
        return static_cast<const BSNavmeshVertex *>(Vertices.QBuffer())[index];
    }
    const BSNavmeshTriangle &GetTriangle(unsigned short index) const {
        return static_cast<const BSNavmeshTriangle *>(Triangles.QBuffer())[index];
    }
    NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const {
        const BSNavmeshTriangle &rTriangle = GetTriangle(ausTriangle);
        NiPoint3 center = GetVertex(rTriangle.Vertices[0]);
        center += GetVertex(rTriangle.Vertices[1]);
        center += GetVertex(rTriangle.Vertices[2]);
        center *= 0.333333f;
        return center;
    }

    unsigned int uiRefCount;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &arOther)
        : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    bool GetEdgeVertices(NiPoint3 *start, NiPoint3 *end) const {
        return pNavMesh->GetEdgeVertices(usTriangle, iEdge, start, end);
    }
    NiPoint3 GetNormal() const { return pNavMesh->GetNormal(usTriangle); }
    NiPoint3 GetTriangleCenter() const { return pNavMesh->GetTriangleCenter(usTriangle); }
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSFastNavmeshEdgeHandle aHandle, NiPoint3 aLocation)
        : BSFastNavmeshEdgeHandle(aHandle), Location(aLocation) {}
    NiPoint3 Location;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &arHandle, const NiPoint3 &arLocation)
        : BSFastNavmeshTriHandle(arHandle), Location(arLocation) {}
    NiPoint3 Location;
};

namespace {
struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation Start;
    NiPoint3 EdgeDirection;
    NiPoint3 EdgeNormal;
    float fActorRadius;
    void Set(NiPoint3 aDir, NiPoint3 aNormal, float afRadius) {
        EdgeDirection = aDir;
        EdgeNormal = aNormal;
        fActorRadius = afRadius;
    }
};
bool TripleCheckRayFromEdge(const TripleCheckRayData &arInData, BSFastNavmeshEdgeLocation &arOutLocation);
} // namespace

// The initial insertion calls the array member with the array address first.
extern uint32_t BSTArray_Add_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle(BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> *,
                              BSFastNavmeshEdgeHandle, NiPoint3);

class BSPathing {
  public:
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle &arEdge,
                                               float afPreferredEdgeParameter, float afActorRadius,
                                               BSFastNavmeshTriLocation &arOutLocation);
};

// Fraction of the distance from an edge sample toward the triangle center.
extern const float real_3a83126f;

// src: PC_PDB_2019 0x142493400
bool BSPathing::FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle &arEdge,
                                                      float afPreferredEdgeParameter, float afActorRadius,
                                                      BSFastNavmeshTriLocation &arOutLocation) {
    NiPoint3 vert2Loc;
    NiPoint3 vert1Loc;
    bool bResult = arEdge.GetEdgeVertices(&vert1Loc, &vert2Loc);
    if (bResult) {
        NiPoint3 edge = vert2Loc - vert1Loc;
        NiPoint3 edgeDirection = edge;
        float fEdgeLength = edgeDirection.UnitizeGetLength();
        bResult = fEdgeLength > 0.1f;
        if (bResult) {
            const NiPoint3 &triNormal = arEdge.GetNormal();
            NiPoint3 triCenter = arEdge.GetTriangleCenter();
            NiPoint3 edgeNormal = triNormal.Cross(edgeDirection);
            NiPoint3 preferredPoint = edge;
            preferredPoint *= afPreferredEdgeParameter;
            preferredPoint += vert1Loc;

            BSScrapArray<NiPoint3> LeftPoints(32);
            float fStep = afActorRadius / fEdgeLength;
            for (float fParameter = afPreferredEdgeParameter - fStep; fParameter >= 0.0f; fParameter -= fStep) {
                NiPoint3 point = edge;
                point *= fParameter;
                point += vert1Loc;
                LeftPoints.Add(point);
            }

            TripleCheckRayData rayData;
            BSScrapArray<NiPoint3> RightPoints(32);
            for (float fParameter = fStep + afPreferredEdgeParameter; fParameter <= 1.0f; fParameter += fStep) {
                NiPoint3 point = edge;
                point *= fParameter;
                point += vert1Loc;
                RightPoints.Add(point);
            }

            BSScrapArray<BSFastNavmeshEdgeLocation> CheckPoints(32);
            BSTArray_Add_BSFastNavmeshEdgeLocation_BSFastNavmeshEdgeHandle(&CheckPoints, arEdge, (triCenter - preferredPoint) * real_3a83126f + preferredPoint);
            unsigned int uiLeftCount = LeftPoints.QSize();
            unsigned int uiRightCount = RightPoints.QSize();
            unsigned int uiBothCount = uiLeftCount < uiRightCount ? uiLeftCount : uiRightCount;
            unsigned int i = 0;
            for (; i < uiBothCount; ++i) {
                CheckPoints.Add(arEdge, (triCenter - LeftPoints[i]) * real_3a83126f + LeftPoints[i]);
                CheckPoints.Add(arEdge, (triCenter - RightPoints[i]) * real_3a83126f + RightPoints[i]);
            }
            for (; i < uiLeftCount; ++i)
                CheckPoints.Add(arEdge, (triCenter - LeftPoints[i]) * real_3a83126f + LeftPoints[i]);
            for (; i < uiRightCount; ++i)
                CheckPoints.Add(arEdge, (triCenter - RightPoints[i]) * real_3a83126f + RightPoints[i]);

            rayData.Set(edgeDirection, edgeNormal, afActorRadius);
            bResult = false;
            for (unsigned int uiCheck = 0; uiCheck < CheckPoints.QSize() && !bResult; ++uiCheck) {
                rayData.Start = CheckPoints[uiCheck];
                BSFastNavmeshEdgeLocation outLocation;
                bResult = TripleCheckRayFromEdge(rayData, outLocation);
                if (bResult)
                    arOutLocation = BSFastNavmeshTriLocation(outLocation, outLocation.Location);
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSPathing_FindBestActorLocationFromTriangleEdge
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142497600  bspathfinding/BSPathfind.cpp:186
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FindClosestEdgesInternal_BSPathfind {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPointer(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPointer;
        if (pOld)
            pOld->DecRefCount();
    }
    T* operator->() const { return pPointer; }

    T* pPointer;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    struct iterator {
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const T* apEnd) const { return pItem != apEnd; }
        T* pItem;
    };
    iterator begin() const
    {
        if (!size)
            return 0;
        else
            return static_cast<T*>(this->data);
    }
    T* end() const
    {
        if (!size)
            return 0;
        else
            return static_cast<T*>(this->data) + size;
    }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }
    void Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
    }
    void push_back(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSNavmeshTriangle {
    bool IsTraversable(unsigned char aucActorTraversalFlags) const
    {
        const bool bWater = (ucTraversalFlags >> 4) & 1;
        const bool bLand = ucTraversalFlags & 1;
        const bool bJump = (ucTraversalFlags >> 2) & 1;
        const bool bCanWalk = !(aucActorTraversalFlags & 0x10);
        const bool bCanJump = (aucActorTraversalFlags >> 1) & 1;
        const bool bCanSwim = (aucActorTraversalFlags >> 3) & 1;
        return (!bWater || bCanSwim) && (!bLand || bCanWalk) && (!bJump || bCanJump || bCanSwim);
    }

    bool HasFlag(unsigned int auiBit) const { return ((TriangleFlags >> auiBit) & 1) != 0; }

    unsigned short Vertices[3];   // 0x0
    unsigned short Triangles[3];  // 0x6
    float fHeight;                // 0xc
    unsigned int TriangleFlags;   // 0x10
    unsigned char ucTraversalFlags;   // 0x14
};

class BSIntrusiveRefCounted {
public:
    long iRefCount;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }
    bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex);
    NiPoint3 GetTriangleCenter(unsigned short ausTriangle) const
    {
        const BSNavmeshTriangle& rTriangle = Triangles[ausTriangle];
        NiPoint3 sum = Vertices[rTriangle.Vertices[0]].Location;
        sum += Vertices[rTriangle.Vertices[1]].Location;
        sum += Vertices[rTriangle.Vertices[2]].Location;
        return sum * 0.333333f;
    }

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;   // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& aPoint, const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd, NiPoint3& arRetPoint);
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdge(aiEdge) {}
    int iEdge;
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& aLocation)
        : BSFastNavmeshEdgeHandle(apNavMesh, ausTriangle, aiEdge), Location(aLocation) {}
    NiPoint3 Location;
};
struct FoundEdge : BSFastNavmeshEdgeLocation {
    FoundEdge(BSNavmesh* apNavMesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& aLocation, float afDistanceSqr, float afHeight)
        : BSFastNavmeshEdgeLocation(apNavMesh, ausTriangle, aiEdge, aLocation), fDistanceSqr(afDistanceSqr), fHeight(afHeight) {}
    float fDistanceSqr;
    float fHeight;
};

struct BSNavmeshTriangleHandle {
    BSNavmeshTriangleHandle() {}
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& arHandle) : pNavMeshInfo(arHandle.pNavMeshInfo), usTriangle(arHandle.usTriangle) {}
    const BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriangleHandle {
    int iEdge;
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& aFastEdgeLocation);
    NiPoint3 Location;
};

extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern int EdgeSortFunction(const void* apFirst, const void* apSecond);

template <class Meshes>
bool FindClosestEdgesInternal(BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
                              const Meshes& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges);

// src: PC_PDB_2019 0x142497600
template <>
bool FindClosestEdgesInternal<BSScrapArray<BSTSmartPointer<BSNavmesh> > >(
    BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount,
    const BSScrapArray<BSTSmartPointer<BSNavmesh> >& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    const float fDistanceSqr = afDistance * afDistance;
    BSScrapArray<FoundEdge> FoundEdges;
    BSScrapArray<BSTSmartPointer<BSNavmesh> >::iterator iter = arMeshesArray.begin();
    BSTSmartPointer<BSNavmesh>* const pEnd = arMeshesArray.end();
    for (; iter != pEnd; ++iter) {
        // Q14: the mesh is held as a raw pointer with explicit reference counting; a BSTSmartPointer copy takes another register.
        BSNavmesh* const pMesh = (*iter).pPointer;
        if (pMesh)
            pMesh->IncRefCount();
        for (unsigned int i = 0; i < pMesh->Triangles.size; ++i) {
            const unsigned short usTriangle = static_cast<unsigned short>(i);
            const BSNavmeshTriangle& rTriangle = pMesh->Triangles[usTriangle];
            if (rTriangle.HasFlag(5))
                continue;
            if (!rTriangle.IsTraversable(aucActorTraversalFlags))
                continue;
            for (int iEdge = 0; iEdge < 3; ++iEdge) {
                bool bOpen = rTriangle.Triangles[iEdge] == 0xffff;
                if (!bOpen) {
                    bOpen = true;
                    BSTSmartPointer<BSNavmesh> spotherMesh;
                    unsigned short usotherTri = 0xffff;
                    if (pMesh->GetMatchingTri(usTriangle, iEdge, spotherMesh, usotherTri)) {
                        const BSNavmeshTriangle* pOther = &spotherMesh->Triangles[usotherTri];
                        if (pOther)
                            bOpen = !pOther->IsTraversable(aucActorTraversalFlags);
                    }
                }
                if (!bOpen)
                    continue;

                NiPoint3 closestPoint = NiPoint3_INFINITY_POINT3;
                BSNavmeshMath::ProjectPointOntoSegment(aLocation.Location, pMesh->Vertices[rTriangle.Vertices[iEdge]].Location,
                                                       pMesh->Vertices[rTriangle.Vertices[static_cast<unsigned int>((iEdge + 1) % 3)]].Location, closestPoint);
                const NiPoint3 delta = aLocation.Location - closestPoint;
                const float fEdgeDistanceSqr = delta.x * delta.x + delta.y * delta.y;
                if (fEdgeDistanceSqr < fDistanceSqr) {
                    FoundEdges.Add(FoundEdge(pMesh, usTriangle, iEdge,
                                             closestPoint + (pMesh->GetTriangleCenter(usTriangle) - closestPoint) * 0.1f,
                                             fEdgeDistanceSqr, delta.z));
                }
            }
        }
        pMesh->DecRefCount();
    }

    if (FoundEdges.size) {
        qsort(FoundEdges.data, FoundEdges.size, sizeof(FoundEdge), EdgeSortFunction);
        const unsigned int uiCount = aiMaxCount < FoundEdges.size ? aiMaxCount : FoundEdges.size;
        for (unsigned int i = 0; i < uiCount; ++i)
            aRetEdges.push_back(BSNavmeshEdgeLocation(FoundEdges[i]));
    }
    return aRetEdges.size != 0;
}
}   // namespace ns_FindClosestEdgesInternal_BSPathfind
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142497c80  bspathfinding/BSPathfind.cpp:186
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FindClosestEdgesInternal_BSTObjectArena {
// src: PC_PDB_2019 0x142497c80
// FindClosestEdgesInternal<BSTObjectArena<BSTSmartPointer<BSNavmesh>,BSTObjectArenaScrapAlloc,32>> (BSPathfinding/BSPathfind.cpp).
// The same template text also compiles to the matched <BSScrapArray<BSTSmartPointer<BSNavmesh>>> instantiation 0x142497600.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;

// The reference-count policy of BSTSmartPointer (names: PC_PDB_2019 symbols).
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); }
    static void Release(T* apObject) { if (apObject && apObject->DecRefCount() == 0) delete apObject; }
};

// The intrusive smart pointer (name: PC_PDB_2019 symbols; one pointer member).
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pObject(arPtr.pObject) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The navmesh's reference count: a vtable, then the count at 0x8 (layout from the bytes; reasoned name).
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted() {}
    unsigned int IncRefCount() { return (unsigned int)_InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount() { return (unsigned int)_InterlockedDecrement(&iRefCount); }

    long iRefCount;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    BSTArray() {}
    ~BSTArray() {
        T* pData = QData();
        if (pData) {
            for (unsigned int i = 0; i < QSize(); ++i)
                pData[i].~T();
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QData() const { return Allocator::data; }
    T& operator[](unsigned int auiIndex) { return QData()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QData()[auiIndex]; }

    const_iterator begin() const { return const_iterator(QSize() == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(QSize() == 0 ? 0 : QData() + QSize()); }

    unsigned int AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != (unsigned int)-1)
            new (&QData()[uiIndex]) T(arItem);
        return uiIndex;
    }
    unsigned int Add(T&& arItem) {
        const unsigned int uiIndex = AddUninitialized();
        new (&QData()[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
};

// BSScrapArray<T> (name: PC_PDB_2019 symbols).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
};

// A navmesh triangle, 0x18 bytes (layout from the bytes; reasoned field names).
struct BSNavmeshTriangle {
    unsigned short Vertices[3];        // 0x00
    unsigned short Triangles[3];       // 0x06: the neighbour across each edge, 0xFFFF on a boundary
    unsigned int uiExtraInfo;          // 0x0C
    unsigned int uiFlags;              // 0x10
    unsigned char ucTraversalFlags;    // 0x14

    bool IsDeleted() const { return (uiFlags >> 5) & 1; }
    bool IsEdgeOpen(int aiEdge) const { return Triangles[aiEdge] == 0xFFFF; }
    unsigned short GetVertex(unsigned int auiCorner) const { return Vertices[auiCorner]; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    bool GetMatchingTri(unsigned short ausTri, int aiEdge, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);

    void GetTriangleCenter(unsigned short ausTri, NiPoint3& arCenter) {
        const BSNavmeshTriangle& tri = Triangles[ausTri];
        arCenter = Vertices[tri.Vertices[0]];
        arCenter += Vertices[tri.Vertices[1]];
        arCenter += Vertices[tri.Vertices[2]];
        arCenter *= 0.333333f;
    }

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;              // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;    // 0x28
};

// src: PC_PDB_2019 symbols (BSNavmeshMath::ProjectPointOntoSegment)
class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arResult);
};

// The edge handles and locations (names: PC_PDB_2019 symbols; layouts from the bytes; reasoned field names).
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSNavmesh* pNavmesh;               // 0x00
    unsigned short usTriangle;         // 0x08
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;                         // 0x10
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                 // 0x18
};

struct BSNavmeshTriHandle {
    BSNavmeshTriHandle() {}
    BSNavmeshTriHandle(const BSNavmeshTriHandle& arHandle) : pNavmeshInfo(arHandle.pNavmeshInfo), usTriangle(arHandle.usTriangle) {}
    const BSNavmeshInfo* pNavmeshInfo; // 0x00
    unsigned short usTriangle;         // 0x08
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdge;                         // 0x10
};

struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation);
    NiPoint3 Location;                 // 0x18
};

// The element of FoundEdges, 0x30 bytes (name: PC_PDB_2019 symbols; layout from its Add, 0x14249ab90).
struct FastNavMeshEdgeLocationProxy : BSFastNavmeshEdgeLocation {
    float fDistSqr;                    // 0x28
    float fZDelta;                     // 0x2C
};

extern const NiPoint3 NiPoint3_INFINITY_POINT3;
int __cdecl EdgeSortFunction(const void* apA, const void* apB);

// The traversal test of a triangle for an actor's traversal flags.
inline bool CanActorTraverse(const BSNavmeshTriangle& arTri, unsigned char aucActorTraversalFlags)
{
    const unsigned char ucTri = arTri.ucTraversalFlags;
    const unsigned char ucTri0 = ucTri & 1;
    const unsigned char ucTri2 = (ucTri >> 2) & 1;
    const unsigned char ucB = (aucActorTraversalFlags >> 3) & 1;
    const unsigned char ucC = !((aucActorTraversalFlags >> 4) & 1);
    const unsigned char ucA = (aucActorTraversalFlags >> 1) & 1;
    return (!(ucTri & 0x10) || ucB) && (!ucTri0 || ucC) && (!ucTri2 || ucA || ucB);
}

class ScrapHeap;

// The arena's scrap allocator, the base at 0x0 (name: PC_PDB_2019).
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* pScrapHeap;
};

// BSTObjectArena: fields from PC_PDB_2019; Begin/End as their kept copies 0x140026fe0 and 0x1400ee520.
template <class T, class Allocator, unsigned int PAGE_SIZE>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char* GetStart() { return Buffer; }
        char* GetEnd() { return Buffer + sizeof(Buffer); }

        char Buffer[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        Iterator& operator++() {
            pPos += sizeof(T);
            if (pPos >= pPage->GetEnd()) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->GetStart();
            }
            return *this;
        }
        bool operator!=(const Iterator& arIter) const { return pPos != arIter.pPos; }

        char* pPos;
        Page* pPage;
    };

    Iterator Begin() const { return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead); }
    Iterator End() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->GetEnd() && pCurr->pNext)
            pPos = pCurr->pNext->GetStart();
        return Iterator(pPos, 0);
    }
    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    char* pCurrAddPos;     // 0x28
    char* pCurrHeadPos;    // 0x30
    unsigned int Size;     // 0x38
};

template <class T>
bool FindClosestEdgesInternal(BSPathingLocation& aLocation, unsigned char aucActorTraversalFlags, unsigned int aiMaxCount, const T& arMeshesArray, float afDistance, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    const float fMaxDistSqr = afDistance * afDistance;
    BSScrapArray<FastNavMeshEdgeLocationProxy> FoundEdges;

    for (const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& rspMesh : arMeshesArray) {
        BSNavmesh* pMesh = rspMesh.get();
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh(pMesh);
        for (unsigned int i = 0; i < pMesh->Triangles.QSize(); ++i) {
            const unsigned short usTri = (unsigned short)i;
            const BSNavmeshTriangle& tri = pMesh->Triangles[usTri];
            if (tri.IsDeleted() || !CanActorTraverse(tri, aucActorTraversalFlags))
                continue;

            for (int iEdge = 0; iEdge < 3; ++iEdge) {
                bool bBoundary = tri.IsEdgeOpen(iEdge);
                if (!bBoundary) {
                    bBoundary = true;
                    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
                    unsigned short usotherTri = 0xFFFF;
                    if (pMesh->GetMatchingTri(usTri, iEdge, spotherMesh, usotherTri)) {
                        const BSNavmeshTriangle* pOtherTri = &spotherMesh->Triangles[usotherTri];
                        if (pOtherTri)
                            bBoundary = !CanActorTraverse(*pOtherTri, aucActorTraversalFlags);
                    }
                }
                if (!bBoundary)
                    continue;

                NiPoint3 closestPoint = NiPoint3_INFINITY_POINT3;
                BSNavmeshMath::ProjectPointOntoSegment(aLocation.Location, pMesh->Vertices[tri.GetVertex(iEdge)], pMesh->Vertices[tri.GetVertex((iEdge + 1) % 3)], closestPoint);
                const NiPoint3 kDelta = aLocation.Location - closestPoint;
                const float fDistSqr = kDelta.x * kDelta.x + kDelta.y * kDelta.y;
                if (fDistSqr < fMaxDistSqr) {
                    NiPoint3 kCenter;
                    pMesh->GetTriangleCenter(usTri, kCenter);

                    FastNavMeshEdgeLocationProxy kProxy;
                    kProxy.pNavmesh = pMesh;
                    kProxy.usTriangle = usTri;
                    kProxy.iEdge = iEdge;
                    kProxy.Location = closestPoint + (kCenter - closestPoint) * 0.1f;
                    kProxy.fDistSqr = fDistSqr;
                    kProxy.fZDelta = kDelta.z;
                    FoundEdges.Add(kProxy);
                }
            }
        }
    }

    if (FoundEdges.QSize()) {
        qsort(FoundEdges.QData(), FoundEdges.QSize(), sizeof(FastNavMeshEdgeLocationProxy), EdgeSortFunction);
        const unsigned int uiCount = aiMaxCount < FoundEdges.QSize() ? aiMaxCount : FoundEdges.QSize();
        for (unsigned int i = 0; i < uiCount; ++i)
            aRetEdges.Add(BSNavmeshEdgeLocation(FoundEdges[i]));
    }
    return aRetEdges.QSize() != 0;
}
template bool FindClosestEdgesInternal<BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> >(BSPathingLocation&, unsigned char, unsigned int, const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>&, float, BSScrapArray<BSNavmeshEdgeLocation>&);
}   // namespace ns_FindClosestEdgesInternal_BSTObjectArena
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
