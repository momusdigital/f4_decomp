// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include <stddef.h>
#include <string.h>
#include "BSPathingLocation.h"
#include "shared/TESChildCell.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingLockData.h"
#include "BaseFormComponent.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiAVObject.h"
#include "shared/IMovementPlayIdleResult.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSNavmesh.h"
#include "types/ScrapHeap.h"
#include "types/BSPathingDoor.h"
#include "types/BSPathingCell.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/TeleportLink.h"
#include "types/TESObjectCELL.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESFullName.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectLAND.h"
#include "types/NavMeshArray.h"
#include "types/INTERIOR_DATA.h"
#include "types/BSNavmeshInfo.h"
#include "types/PathingCell.h"
#include "types/MovementMessageBlocked.h"
#include "enums/BSContainer.h"

// @f4 0x140768510  shared/pathfinding/pathing/Pathfind.cpp:2284
namespace ns_Pathing_GetSelectedDebugRef {





template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};



template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Main_hDebugTextReference;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class Pathing
{
public:
    virtual unsigned int GetSelectedDebugRef() const;
};

// src: PC_PDB_2019 0x140768510
unsigned int Pathing::GetSelectedDebugRef() const
{
    unsigned int result = 0;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Main_hDebugTextReference, spRef);
    if (spRef && spRef != TESObjectREFR_pPlayerRefr)
        result = spRef->GetFormID();
    return result;
}
}   // namespace ns_Pathing_GetSelectedDebugRef

// @f4 0x140768b50  shared/pathfinding/pathing/Pathfind.cpp:954
namespace ns_Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter {
struct NiPoint3 {
    __forceinline NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    __forceinline void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

struct BSPathingLocation {
    NiPoint3 Location;
    uint8_t unk0c[0x24];
};

void BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation* query, void* start, void* end);
bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation* query, void* filter);
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(BSPathingLocation* query, NiRefObject** result, uint32_t* extra);
void BSPathingLocation_dtor(BSPathingLocation* query);

struct Pathing {
    bool Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter(void* end, void* start, void* filter, NiPoint3* point);
};

// Finds a point on the path between start and end.
bool Pathing::Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter(void* aspCell, void* arLocation, void* arFilter, NiPoint3* arRetPt) {
    bool found = false;
    BSPathingLocation loc;
    BSPathingLocation_ctor_BSTSmartPointer(&loc, arLocation, aspCell);
    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&loc, arFilter)) {
        uint32_t ustriangle;
        NiPointer<NiRefObject> testMesh;
        testMesh.object = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&loc, &testMesh.object, &ustriangle)) {
            *arRetPt = loc.Location;
            found = true;
        }
    }
    BSPathingLocation_dtor(&loc);
    return found;
}
}   // namespace ns_Pathing_FindClosestPointOnNavmesh_FindTriangleForLocationFilter

// @f4 0x1407692b0  shared/pathfinding/pathing/Pathfind.cpp:268
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Pathing_FindSafeStraightLinePathPoint_BSTSmartPointer {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};


template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U> BSTSmartPointer(U *p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  T *ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
    BSPathingCellPtr;

struct FindTriangleForLocationFilter;
class BSNavmesh;
class BSPathingLocation {
public:
  bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &);
  bool GetNavMeshAndTriangle(
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &,
      unsigned short &) const;
  BSPathingLocation();
  BSPathingLocation(const NiPoint3 &arPoint, const BSPathingCellPtr &aspCell);
  BSPathingLocation &operator=(const BSPathingLocation &arLoc);
  ~BSPathingLocation();

  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *pNavMeshes;
  BSPathingCellPtr spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
  void SetLocation(const BSPathingLocation &arDestination) {
    unsigned char data = Location.uiClientData;
    Location = arDestination;
    Location.uiClientData = data;
  }
};

struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
  void SetLocation(const BSPathingLocation &arLoc) {
    unsigned char data = Location.uiClientData;
    Location = arLoc;
    Location.uiClientData = data;
  }
};


class IMovementParameters;
class __declspec(novtable) BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual void CopyTo(BSPathingRequest *) const;
  long refCount;
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned __int64 Restrictions[3];
  unsigned __int64 SearchParameters[2];
  BSPathingActorAttributes ActorAttributes;
  unsigned __int64 ActorAvoidanceParameters[4];
  IMovementParameters* spDefaultParameters;
  unsigned __int64 MeanderSettings[3];
  unsigned __int64 OptionalStartArray[3];
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  ~PathingRequest();
};

class IValidateGoalFunctor {
public:
  virtual ~IValidateGoalFunctor();
  long refCount;
};
class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
public:
  PathingRequestClosePoint();
  BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount>
      spValidGoalFunc;
  BSPathingLocation MinDistLoc;
  float fMinDistance;
  float fMaxDistance;
  bool bPreferredTrisOnly;
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};

class TESObjectREFR;
class __declspec(novtable) PathingRequestSafeStraightLine
    : public PathingRequestClosePoint {
public:
  PathingRequestSafeStraightLine();
  TESObjectREFR *pTarget;
};

template <class T> class BSPathfindingTemporary : public T {
public:
  BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
  virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
};
struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() {}
  char conditions[8];
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class ExpiredNavmeshesAutoReadLock {
public:
  ExpiredNavmeshesAutoReadLock();
  ~ExpiredNavmeshesAutoReadLock();
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
  dest.x = src.x;
  dest.y = src.y;
  dest.z = src.z;
}
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *m, unsigned short t, const NiPoint3 &p) {
    mesh = m;
    triangle = t;
    CopyPoint(position, p);
  }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class NavMeshSearchSLPoint {
public:
  virtual ~NavMeshSearchSLPoint();
  char searchState[0x1b8 - 8];
  NiPoint3 GoalLocation;
  char searchParameters[0x200 - 0x1c4];
  NavMeshSearchSLPoint(const PathingRequestSafeStraightLine &,
                       const BSScrapArray<const BSNavmeshInfo *> &,
                       const BSScrapArray<BSFastNavmeshEdgeHandle> &);
  bool FindStraightLinePath(BSFastNavmeshTriLocation &,
                            BSFastNavmeshTriLocation &);
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char pathNodes[0x90 - 4];
  struct CurrentNodes {
    void *buffer;
    unsigned capacity;
    unsigned reserved;
    unsigned size;
  } CurrentPathingNodes;
  float fGoalRadius;
  unsigned pathState;
  BSPathingSolution();
  ~BSPathingSolution() { BSPathingSolution_dtor(this); }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const;
};
typedef BSTSmartPointerIntrusiveRefCount Policy;
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void GetPotentialNavMeshInfoForLocation();
  virtual void slot2();
  virtual void GetLoadedMeshes(BSScrapArray<const BSNavmeshInfo *> &);
  bool Pathfind(const BSTSmartPointer<BSPathingRequest, Policy> &,
                const BSTSmartPointer<BSPathingSolution, Policy> &);
};
class Pathing : public BSPathing {
public:
  bool FindClosePointViaNavMesh(
      const BSTSmartPointer<PathingRequestClosePoint, Policy> &, NiPoint3 *);
  bool FindSafeStraightLinePathPoint(
      const BSTSmartPointer<PathingRequestSafeStraightLine, Policy> &,
      NiPoint3 *, BSTArray<NiPoint3, BSTArrayHeapAllocator> *);
};

// src: PC_PDB_2019 0x1407692b0
bool Pathing::FindSafeStraightLinePathPoint(
    const BSTSmartPointer<PathingRequestSafeStraightLine, Policy> &aspRequest,
    NiPoint3 *apRetPt,
    BSTArray<NiPoint3, BSTArrayHeapAllocator> *pDebugPointsArray) {
  FindTriangleForLocationTraversableFilter filter(
      aspRequest.ptr->ActorAttributes.ucTraversalFlags, 0.0f, 64.0f);
  if (!aspRequest.ptr->Start.Location.ResolveToClosestNavmeshAndTriangle(
          filter))
    return false;
  BSTSmartPointer<BSNavmesh, Policy> spstartNavMesh;
  unsigned short istartTri = 0xffff;
  if (!aspRequest.ptr->Start.Location.GetNavMeshAndTriangle(spstartNavMesh,
                                                            istartTri))
    return false;
  BSFastNavmeshTriLocation startNode(spstartNavMesh.ptr, istartTri,
                                     aspRequest.ptr->Start.Location.Location);
  if (!aspRequest.ptr->Goal.Location.ResolveToClosestNavmeshAndTriangle(filter))
    return false;
  BSTSmartPointer<BSNavmesh, Policy> spgoalNavMesh;
  unsigned short sgoalTri = 0xffff;
  if (!aspRequest.ptr->Goal.Location.GetNavMeshAndTriangle(spgoalNavMesh,
                                                           sgoalTri))
    return false;
  BSFastNavmeshTriLocation goalNode(spgoalNavMesh.ptr, sgoalTri,
                                    aspRequest.ptr->Goal.Location.Location);
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSScrapArray<const BSNavmeshInfo *> loadedMeshes;
  GetLoadedMeshes(loadedMeshes);
  BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
  NavMeshSearchSLPoint straightLinePointSearch(*aspRequest.ptr, loadedMeshes,
                                               ignoreBadNodes);
  if (!straightLinePointSearch.FindStraightLinePath(startNode, goalNode)) {
    BSPathfindingTemporary<PathingRequest> request;
    aspRequest.ptr->BSPathingRequest::CopyTo(&request);
    BSPathfindingTemporary<BSPathingSolution> solution;
    bool found;
    {
      BSTSmartPointer<BSPathingRequest, Policy> requestPtr(&request);
      BSTSmartPointer<BSPathingSolution, Policy> solutionPtr(
          static_cast<BSPathingSolution *>(&solution));
      found = Pathfind(requestPtr, solutionPtr);
    }
    if (found) {
      NiPoint3A retPoint;
      float fparam;
      float distance = aspRequest.ptr->fMinDistance;
      if (solution.FindPointOnPath(float(solution.CurrentPathingNodes.size - 1),
                                   distance, false, fparam, retPoint, 1.0f)) {
        if (apRetPt)
          CopyPoint(*apRetPt, retPoint);
        return true;
      }
      BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
      aspRequest.ptr->BSPathingRequest::CopyTo(&closePointRequest);
      closePointRequest.Start.SetLocation(aspRequest.ptr->Goal.Location);
      closePointRequest.fMinDistance = aspRequest.ptr->fMinDistance;
      closePointRequest.fMaxDistance = aspRequest.ptr->fMaxDistance;
      if (FindClosePointViaNavMesh(
              static_cast<PathingRequestClosePoint *>(&closePointRequest),
              apRetPt))
        return true;
    }
    return false;
  }
  CopyPoint(*apRetPt, straightLinePointSearch.GoalLocation);
  return true;
}
}   // namespace ns_Pathing_FindSafeStraightLinePathPoint_BSTSmartPointer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14076ab60  shared/pathfinding/pathing/Pathfind.cpp:382
namespace ns_Pathing_BuildTeleportDoorPath {
class BSPathingLocation {
public:
    NiPoint3 position;
};

namespace BSPathing {
enum TELEPORT_DOOR_PATH_RESTRICTION : int;
enum DOOR_LOCK_DISPOSITION : int;
}

enum MEM_CONTEXT { kPathingContext = 0x4a };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }
private:
    MEM_CONTEXT previous;
};

// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);

template <class T> class BSTArray {
public:
    bool SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        return BSTArrayBase_SetAllocSize(array, functor, allocator.capacity, count, sizeof(T));
    }

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};


class TeleportPath {
public:
    void Clear();
    BSTArray<TeleportLink> departures;
    BSTArray<TeleportLink> arrivals;
    NiPoint3 start;
    NiPoint3 goal;
};

class TeleportDoorSearch {
public:
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
    bool BuildNodePath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                       BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
private:
    unsigned char searchState[0x1c8];
};

class Pathing {
public:
    bool BuildTeleportDoorPath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
};

// src: PC_PDB_2019 0x14076ab60
bool Pathing::BuildTeleportDoorPath(const BSPathingLocation& aOrigin, const BSPathingLocation& aDestination, TeleportPath* apRetPath,
                                    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
                                    BSPathingLockData* apActorLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp) {
    AutoMemContext context(kPathingContext);
    TeleportDoorSearch search;
    apRetPath->Clear();
    apRetPath->departures.SetAllocSize(10);
    apRetPath->arrivals.SetAllocSize(10);
    if (search.BuildNodePath(aOrigin, aDestination, apRetPath, aRestrictions, afMaxDist, apActorLockData, aeDoorLockDisp)) {
        apRetPath->start = aOrigin.position;
        apRetPath->goal = aDestination.position;
        return true;
    }
    return false;
}
}   // namespace ns_Pathing_BuildTeleportDoorPath

// @f4 0x14076b7e0  shared/pathfinding/pathing/Pathfind.cpp:639
namespace ns_Pathing_ComputeLowPathDistance {

namespace BSPathing {
	enum DOOR_LOCK_DISPOSITION { DOOR_LOCK_DISPOSITION_0, DOOR_LOCK_DISPOSITION_1 };
}

class TeleportPath {
public:
	TeleportPath() throw();
	~TeleportPath() throw();
	float ComputeLength() throw();
	char data[0x50];
};

class Pathing {
public:
	bool BuildLowPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, TeleportPath* apPath, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);
	bool ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance);
};

// src: PC_PDB_2019 0x14076b7e0
bool Pathing::ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance)
{
	TeleportPath tp;
	bool result;
	if (BuildLowPath(aStartLocation, aGoalLocation, &tp, 0, BSPathing::DOOR_LOCK_DISPOSITION_1, true)) {
		*apReturnDistance = tp.ComputeLength();
		result = true;
	} else {
		*apReturnDistance = 0.0f;
		result = false;
	}
	return result;
}
}   // namespace ns_Pathing_ComputeLowPathDistance

// @f4 0x14076bfd0  shared/pathfinding/pathing/Pathfind.cpp:1884
namespace ns_Pathing_GetPathingCell_NiPoint3 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    unsigned char unknown0[0x10];
    unsigned int uiWorldSpaceID;   // 0x10: 0 for an interior
    int iCellKey;                  // 0x14
};

// Which pathing cell: the worldspace and the cell's key in it.
struct PathingCellInfo {
    unsigned int uiWorldSpaceID;
    int iCellKey;
};

class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& aCoord);
};

class BSPathing {
public:
    virtual ~BSPathing();

    unsigned char unknown8[0x30];
};

class BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) = 0;
};

class Pathing : public BSPathing, public BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& aCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

// src: PC_PDB_2019 0x14076bfd0
// The pathing cell at aLocation, in the hint cell's worldspace (or the hint cell itself for an interior), under memory
// context 71.
bool Pathing::GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                             BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kContext(71);
    BSPathingCell* pHintCell = aspHintCell.pPtr;
    if (pHintCell)
    {
        PathingCellInfo newCellInfo = {};
        newCellInfo.uiWorldSpaceID = aspHintCell.pPtr->uiWorldSpaceID;
        newCellInfo.iCellKey = aspHintCell.pPtr->uiWorldSpaceID ? TESWorldSpace::GetKeyForWorldCoord(aLocation) : aspHintCell.pPtr->iCellKey;
        return GetPathingCell(newCellInfo, aspRetCell);
    }
    return false;
}
}   // namespace ns_Pathing_GetPathingCell_NiPoint3

// @f4 0x14076c3b0  shared/pathfinding/pathing/Pathfind.cpp:2095
namespace ns_Pathing_GetPathingCell_BGSWorldLocation {
// src: PC_PDB_2019 0x14076c3b0

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


class TESWorldSpace : public TESForm {
public:
    static int GetKeyForWorldCoord(const NiPoint3& arCoord);
};

class BGSWorldLocation {
public:
    bool GetCellOrWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorldSpace) const;

    NiPoint3 Point;  // 0x00
    TESForm* pSpace; // 0x10
};

// Key of a pathing cell: an exterior is its worldspace's form ID and the cell key of the coordinate, an interior
// cell is its own form ID (field names are descriptive).
struct PathingCellInfo {
    PathingCellInfo() : uiWorldSpaceID(0), uiCellID(0) {}

    uint32_t uiWorldSpaceID;  // 0x00
    uint32_t uiCellID;        // 0x04
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

class Pathing {
public:
    bool GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(const BGSWorldLocation& arWorldLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) {
    ScopedMemoryContext kContext(0x47);
    PathingCellInfo newCellInfo;
    TESWorldSpace* pworldSpace = nullptr;
    TESObjectCELL* pcell = nullptr;
    arWorldLocation.GetCellOrWorld(pcell, pworldSpace);
    if (pworldSpace) {
        newCellInfo.uiWorldSpaceID = pworldSpace->iFormID;
        newCellInfo.uiCellID = TESWorldSpace::GetKeyForWorldCoord(arWorldLocation.Point);
    } else {
        newCellInfo.uiCellID = pcell->iFormID;
    }
    return GetPathingCell(newCellInfo, aspRetCell);
}
}   // namespace ns_Pathing_GetPathingCell_BGSWorldLocation

// @f4 0x14076c470  shared/pathfinding/pathing/Pathfind.cpp:2155
namespace ns_Pathing_GetPathingCell_PathingCellInfo {
// Memory contexts.  src: PDB 1.10.155
enum MEM_CONTEXT
{
    MC_NM_SYSTEM = 0x47,
};

// The thread's current memory context.  src: PDB 1.10.155
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

// The last timer tick, stamped on cache entries.  src: reasoned
extern unsigned __int64 appTimer_uiLastTime;

// Switches the thread's memory context for its scope.  src: PDB 1.10.155
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// A cell's identity: its worldspace and cell.  src: PDB 1.10.155
struct PathingCellInfo
{
    unsigned int WorldSpaceID; // 0x0
    int iCellKey;              // 0x4
};

// The form in which a cell info reaches the cell constructor.  src: PC_PDB_2019
struct Position : PathingCellInfo
{
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell(); // slot 0

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount; // 0x8
};

class PathingCell : public BSPathingCell
{
public:
    PathingCell(const Position* apPosition); // src: PC_PDB_2019

    PathingCellInfo Info; // 0x10
};

// Refcount release through BSIntrusiveRefCounted.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            pObject->DecRefCount();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next == old) return *this;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& aOther)
    {
        T* old = pPtr;
        T* next = aOther.pPtr;
        if (next)
            RefManager<T>::Acquire(next);
        pPtr = next;
        if (old)
            RefManager<T>::Release(old);
        return *this;
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* old = pPtr;
            if (apPtr)
                RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* pPtr; // 0x0
};

// A key/value pair.  src: PDB 1.10.155
template <class T0, class T1>
struct BSTTuple
{
    T0 first;  // 0x0
    T1 second; // 0x8
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T0, class T1>
    unsigned int Add(T0 aaFirst, T1 aaSecond); // src: PC_PDB_2019
};

// One loaded-cell table entry.  src: PDB 1.10.155
struct LoadedCellEntry
{
    PathingCellInfo Key;                                                  // 0x0
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> Value; // 0x8
    LoadedCellEntry* pNext;                                               // 0x10
};

// The loaded-cells hash table.  src: PDB 1.10.155
struct LoadedCellsTable
{
    char pad0[0xC];
    unsigned int uiSize;               // 0xC
    unsigned int uiFree;               // 0x10
    unsigned int uiLastFree;           // 0x14
    LoadedCellEntry* pTerminator;      // 0x18
    char pad20[8];
    LoadedCellEntry* pTable;           // 0x28
};

class Pathing
{
public:
    // src: PC_PDB_2019 0x14076c470
    bool GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);

    char pad0[0x88];
    BSSpinLock CellCacheLock; // 0x88
    LoadedCellsTable LoadedCells; // 0x90
    BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >, BSTArrayHeapAllocator> RecentCells; // 0xC0
};

// Finds the pathing cell for a cell info, creating and caching it on a miss.  src: PC_PDB_2019 0x14076c470
static_assert(sizeof(PathingCellInfo)==8,"cell key");
static_assert(offsetof(PathingCell,Info)==0x10,"cell info");
static_assert(sizeof(PathingCell)==0x18,"cell allocation");
static_assert(sizeof(LoadedCellEntry)==0x18,"bucket stride");
static_assert(offsetof(LoadedCellEntry,Value)==8,"cell");
static_assert(offsetof(LoadedCellEntry,pNext)==0x10,"chain");
static_assert(offsetof(Pathing,CellCacheLock)==0x88,"lock");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,uiSize)==0x9c,"size");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTerminator)==0xa8,"end");
static_assert(offsetof(Pathing,LoadedCells)+offsetof(LoadedCellsTable,pTable)==0xb8,"buckets");
static_assert(offsetof(Pathing,RecentCells)==0xc0,"recent");
bool Pathing::GetPathingCell(const PathingCellInfo& arCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    AutoMemContext memContext(MC_NM_SYSTEM);
    BSAutoLock<BSSpinLock> cellCacheLock(CellCacheLock);
    BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> spCell;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arCellInfo), 0);

    LoadedCellEntry* pFoundEntry = nullptr;
    LoadedCellEntry* pTable = LoadedCells.pTable;
    if (pTable != nullptr)
    {
        LoadedCellEntry* pEntry = &pTable[uiCRC & (LoadedCells.uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
            do
            {
                if (pEntry->Key.WorldSpaceID == arCellInfo.WorldSpaceID && pEntry->Key.iCellKey == arCellInfo.iCellKey)
                {
                    pFoundEntry = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != LoadedCells.pTerminator);
        }
    }

    bool found = pFoundEntry != nullptr;

    if (found)
    {
        if (pFoundEntry->Value.pPtr)
            spCell = pFoundEntry->Value;
    }
    if (!found)
    {
        typedef BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > RecentEntry;

        unsigned __int64 uiOldestTime = -1;
        auto& recent = RecentCells;
        unsigned int uiOldestIndex = -1;
        unsigned int uiFoundIndex = -1;

        unsigned int uiSize = recent.size;
        for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        {
            if (uiFoundIndex != -1)
                break;
            RecentEntry& arEntry = static_cast<RecentEntry*>(recent.data)[uiIndex];
            PathingCell* pCell = arEntry.second.pPtr;
            if (pCell->Info.WorldSpaceID == arCellInfo.WorldSpaceID && pCell->Info.iCellKey == arCellInfo.iCellKey)
            {
                uiFoundIndex = uiIndex;
                uiOldestIndex = -1;
            }
            else if (arEntry.first < uiOldestTime)
            {
                uiOldestTime = arEntry.first;
                uiOldestIndex = uiIndex;
            }
        }

        unsigned __int64 uiLastTime = appTimer_uiLastTime;
        if (uiFoundIndex != -1)
        {
            static_cast<RecentEntry*>(recent.data)[uiFoundIndex].first = uiLastTime;
            if (static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second.pPtr)
                spCell = static_cast<RecentEntry*>(recent.data)[uiFoundIndex].second;
        }
        else
        {
            void* pMemory = MemoryManager::Instance().Allocate(0x18, 0, false);
            if (pMemory != nullptr)
            {
                PathingCell* pNewCell = new (pMemory) PathingCell(static_cast<const Position*>(&arCellInfo));
                if (pNewCell != nullptr)
                    spCell = pNewCell;
            }

            if (RecentCells.size >= 0x20)
            {
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].first = uiLastTime;
                static_cast<RecentEntry*>(recent.data)[uiOldestIndex].second = spCell;
            }
            else
            {
                recent.Add(uiLastTime, spCell);
            }
        }
    }

    aspRetCell = spCell;
    return aspRetCell.pPtr != nullptr;
}
}   // namespace ns_Pathing_GetPathingCell_PathingCellInfo

// @f4 0x14076c9e0  shared/pathfinding/pathing/Pathfind.cpp:2320
namespace ns_Pathing_GetPathingDoorRefrAngle {

class TESFileArray;






struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
};

template <class T> class NiPointer {
    T* pPtr;
public:
    NiPointer() : pPtr(0) {}
    ~NiPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    NiPointer(const NiPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
private:
    NiPointer& operator=(const NiPointer&);
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t bits;
public:
    BSUntypedPointerHandle() : bits(0) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
public:
    NiPointer<T> get() const;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class Pathing {
public:
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& door, NiPoint3A& angle);
};

// src: PC_PDB_2019 0x14076c9e0
bool Pathing::GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& aspDoor, NiPoint3A& aAngle)
{
    bool found = false;
    NiPointer<TESObjectREFR> spRef = static_cast<PathingDoor*>(aspDoor.get())->QDoor().get();
    if (spRef.get()) {
        aAngle = spRef->data.angle;
        found = true;
    }
    return found;
}
}   // namespace ns_Pathing_GetPathingDoorRefrAngle

// @f4 0x14076cc70  shared/pathfinding/pathing/Pathfind.cpp:2372
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_Pathing_ProcessEvent {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiVal, unsigned int auiSize);
}

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
    static void Release(T* apPtr) { apPtr->DecRefCount(); }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount<T>::Release(pPtr);
        }
    }
    BSTSmartPointer& operator=(T* apPtr) {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr) {
                RefCount<T>::Acquire(apPtr);
            }
            pPtr = apPtr;
            if (pOld) {
                RefCount<T>::Release(pOld);
            }
        }
        return *this;
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr) {
        if (pPtr) {
            RefCount<T>::Acquire(pPtr);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer) {
        if (pPtr != arPointer.pPtr) {
            BSTSmartPointer kCopy(arPointer);
            T* pOld = pPtr;
            pPtr = kCopy.pPtr;
            kCopy.pPtr = pOld;
        }
        return *this;
    }

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct PathingCellInfo {
    PathingCellInfo() : WorldSpaceID(0), iCellKey(0) {}

    unsigned int WorldSpaceID;
    int iCellKey;

    bool operator==(const PathingCellInfo& arOther) const {
        return WorldSpaceID == arOther.WorldSpaceID && iCellKey == arOther.iCellKey;
    }
};

// src: PC_PDB_2019 0x1400030d0
void* AllocateDefaultAlignedBytes(size_t size);

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() {
        if (DecRef() == 0) {
            delete this;
        }
    }
};

class PathingCell : public BSPathingCell {
public:
    // Q14: the allocator returns null on failure and the constructor is skipped.
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    PathingCell(const PathingCellInfo& arInfo);

    PathingCellInfo Info;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, *reinterpret_cast<const uint64_t*>(&arKey), 0);
        return crc;
    }
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
    BSTScatterTableEntry(const Key& arKey, const Value& arValue, BSTScatterTableEntry* apNext) : pNext(apNext) {
        this->key = arKey;
        this->value = arValue;
    }
    BSTScatterTableEntry* pNext;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(mapped_type&) const {}
    };
    struct AlwaysMatchFunctor {};

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arVal, Functor& arFunctor)
    {
        if (!apEntries) {
            return false;
        }
        entry_type* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pEntry->pNext) {
            new (pEntry) entry_type(arKey, arVal, pSentinel);
            --uiFree;
            return true;
        }
        for (entry_type* pIter = pEntry; pIter != pSentinel; pIter = pIter->pNext) {
            if (pIter->key == arKey) {
                arFunctor(pIter->value);
                pIter->value = arVal;
                return true;
            }
        }
        entry_type* pFree = GetNewEntry(apEntries);
        if (!pFree) {
            return false;
        }
        entry_type* pHome = &apEntries[Traits::hash_policy::Hash(pEntry->key) & (uiCapacity - 1)];
        if (pHome == pEntry) {
            new (pFree) entry_type(arKey, arVal, pEntry->pNext);
            pEntry->pNext = pFree;
        } else {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pEntry) {
                pPrev = pPrev->pNext;
            }
            memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
            pPrev->pNext = pFree;
            new (pEntry) entry_type(arKey, arVal, pSentinel);
        }
        return true;
    }

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, Functor& arFunctor);

    uint32_t uiReserved;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiFreeIndex;
    entry_type* pSentinel;
    uint64_t uiAllocatorReserved;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::key_type key_type;
    typedef typename Kernel::mapped_type mapped_type;

    // Q14: the map wrapper hashes the key and passes the hash in.
    __forceinline void SetAt(unsigned int auiHash, const key_type& arKey, const mapped_type& arVal) {
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pEntries, auiHash, arKey, arVal, functor)) {
            Rehash();
        }
    }
    bool RemoveAt(const key_type& arKey) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->pEntries, uiHash, arKey, functor);
    }
private:
    void Rehash();
};

struct BSTScatterTableHeader {
    uint64_t uiReserved;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableHeader, public BSTScatterTableBase<
    BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
public:
    __forceinline void SetAt(const Key& arKey, const Value& arVal) {
        Table<Key, Value>::SetAt(BSTScatterTableDefaultHashPolicy<Key>::Hash(arKey), arKey, arVal);
    }
};

class TESWorldSpace : public TESForm {};


class BGSWaterAutoWater;

class TESObjectCELL : public TESForm, public TESFullName {
public:
    void GetDataXandY(int& arX, int& arY) const;

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterAutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTHashMap<uint64_t, BSTSmartPointer<BGSWaterAutoWater, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

struct CellAttachDetachEvent {
    enum EVENT_TYPE {
        kAttach = 1,
        kDetach = 2
    };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

class MovementArbitrationVectorAdd;
class MovementArbitrationAverageFloat;
class MovementArbitrationMaxWeightPoint;
class MovementArbitrationMaxWeightParameters;

struct FindTriangleForLocationFilterCheckDeltaZ {
    virtual ~FindTriangleForLocationFilterCheckDeltaZ();
    float fMaxDeltaZ;
};

class BSPathing {
public:
    virtual ~BSPathing();

    FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ExpiredNavmeshArray;
    BSReadWriteLock ExpiredNavmeshLock;
};

class BSPathingCellManager {
public:
    virtual ~BSPathingCellManager();
};

class MovementManager {
public:
    BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount> spVectorAdd;
    BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount> spFloatAverage;
    BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount> spVectorMaxWeight;
    BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount> spParametersMaxWeight;
    BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount> spMovementBlockedMessage;
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spNullPlayIdleResult;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spEmptySolution;
};

void BSTArray_RemoveFast_PathingCell(void* apArray, unsigned int auiIndex, unsigned int auiCount);

namespace {
    struct FindCellByInfoFunctor {
        bool operator()(const BSTTuple<uint64_t, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> >& arItem, const PathingCellInfo& arInfo) const {
            return arItem.second.pPtr->Info == arInfo;
        }
    };
}

// The game keeps an out-of-line copy of this template (0x14076e210) and inlines it here.
template <class T, class Functor, class Allocator, class Key>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, unsigned int auiStart, const Functor& arFunctor)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    for (unsigned int i = auiStart; i < arArray.size && uiIndex == static_cast<unsigned int>(-1); ++i) {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[i], arKey)) {
            uiIndex = i;
        }
    }
    return uiIndex;
}


// Q14: the shared sink declares only its destructor; the event slot is declared here.
struct CellEventSink : BSTEventSink<CellAttachDetachEvent> {
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*) = 0;
};

typedef BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPtr;
typedef BSTTuple<uint64_t, PathingCellPtr> RecentCell;

class Pathing :
    public BSPathing,
    public BSPathingCellManager,
    public CellEventSink,
    public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>,
    public MovementManager
{
public:
    BSSpinLock CellCacheLock;
    BSTHashMap<PathingCellInfo, PathingCellPtr, BSTDefaultScatterTable> LoadedCells;
    BSTArray<RecentCell, BSTArrayHeapAllocator> RecentCells;

private:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*) override;
};

static_assert(sizeof(Pathing) == 216, "Pathing");
static_assert(offsetof(Pathing, CellCacheLock) == 136, "CellCacheLock");
static_assert(offsetof(Pathing, LoadedCells) == 144, "LoadedCells");
static_assert(offsetof(Pathing, RecentCells) == 192, "RecentCells");
static_assert(sizeof(TESObjectCELL) >= 208 && offsetof(TESObjectCELL, pWorldSpace) == 200, "pWorldSpace");
static_assert(offsetof(TESObjectCELL, sCellFlags) == 64, "sCellFlags");
static_assert(offsetof(PathingCell, Info) == 16 && sizeof(PathingCell) == 24, "PathingCell");
// src: PC_PDB_2019 0x14076cc70
BSEventNotifyControl Pathing::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    BSAutoLock<BSSpinLock> lock(CellCacheLock);
    if ((static_cast<uint8_t>(arEvent.rCell.iFormFlags >> 13) & 1) || (arEvent.eType != CellAttachDetachEvent::kAttach && arEvent.eType != CellAttachDetachEvent::kDetach)) {
        return kContinue;
    }

    PathingCellInfo cellInfo;
    if (!(arEvent.rCell.sCellFlags & 1) && arEvent.rCell.pWorldSpace) {
        cellInfo.WorldSpaceID = arEvent.rCell.pWorldSpace->iFormID;
        int icellx, icelly;
        arEvent.rCell.GetDataXandY(icellx, icelly);
        cellInfo.iCellKey = (static_cast<int16_t>(icellx) << 16) | static_cast<uint16_t>(icelly);
    } else {
        cellInfo.WorldSpaceID = 0;
        cellInfo.iCellKey = static_cast<int32_t>(arEvent.rCell.iFormID);
    }

    if (arEvent.eType == CellAttachDetachEvent::kAttach) {
        PathingCellPtr spcell;
        unsigned int uiIndex = Find(RecentCells, cellInfo, 0, FindCellByInfoFunctor());
        if (uiIndex != static_cast<unsigned int>(-1)) {
            spcell = static_cast<RecentCell*>(RecentCells.QBuffer())[uiIndex].second;
            BSTArray_RemoveFast_PathingCell(&RecentCells, uiIndex, 1);
        } else {
            spcell = new PathingCell(cellInfo);
        }

        LoadedCells.SetAt(cellInfo, spcell);
    } else {
        LoadedCells.RemoveAt(cellInfo);
    }

    return kContinue;
}
}   // namespace ns_Pathing_ProcessEvent
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14076d890  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSNavmesh_NavMesh {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    BSIntrusiveRefCounted refCount;     // 0x08
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->refCount.uiRefCount); }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->refCount.uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }

    T* pPtr;
};


template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    void* Reserve();

public:
    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

// src: PC_PDB_2019 0x14076d890
template <>
template <>
unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>::Add<BSTSmartPointer<NavMesh> >(BSTSmartPointer<NavMesh> aP0)
{
    void* memory = Reserve();
    if (memory)
        new (memory) BSTSmartPointer<BSNavmesh>(aP0);
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSNavmesh_NavMesh

// @f4 0x14076df00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_PathingCoverLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template <class T, class A> class BSTArray;

class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation&);
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual ~PathingCoverLocation();
    NiPoint3 LeftVertex, RightVertex, EdgeDirection;
    unsigned char cCoverHeight;
    bool bStandCover, bHigherThanCrouch, bLeftEdgeOpen, bRightEdgeOpen;
    unsigned char cEdge, cState;
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x14076df00
void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<const PathingCoverLocation&>(unsigned aiStartIndex, unsigned aiCount, const PathingCoverLocation& aP0)
{
    PathingCoverLocation* next = static_cast<PathingCoverLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathingCoverLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_PathingCoverLocation

// @f4 0x14076f4b0  shared/pathfinding/pathing/Pathfind.cpp:1196
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FindNavmeshesForLocation_BSTObjectArena {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BSPathing;
class TESWorldSpace;
class NavMeshArray;
class TESObjectCELL : public TESForm {
public:
    void *fullNameTable;
    const char *fullName;
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    class TESObjectLAND *pCellLand;
    float fWaterHeight;
    NavMeshArray *pNavMeshes;
    BSTArray<class TESObjectREFR *, BSTArrayHeapAllocator> ReferencesA;
    void *spAutoWater;
    unsigned char WaterSet[48];
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    long *refs() { return reinterpret_cast<long *>(&uiRefCount); }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    bool deleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    explicit BSTSmartPointer(T *ptr) : pPtr(ptr) { Acquire(ptr); }
    BSTSmartPointer() : pPtr(0) {}
    static void Acquire(T *ptr) {
        if (ptr) _InterlockedIncrement(ptr->refs());
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
        Acquire(other.pPtr);
    }
    template<class U> explicit BSTSmartPointer(const BSTSmartPointer<U> &other) : pPtr(other.pPtr) {
        if (other.pPtr) _InterlockedIncrement(other.pPtr->refs());
    }
    ~BSTSmartPointer() {
        T *ptr = pPtr;
        if (ptr && ptr->DecRef() == 0) delete ptr;
    }
    T *operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer &other) const { return pPtr == other.pPtr; }
};
typedef BSTSmartPointer<BSNavmesh> MeshPtr;
typedef BSTSmartPointer<BSPathingCell> CellPtr;

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
extern const float CELL_WIDTH_FLOAT;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
struct NavMeshReadLock {
    NavMeshReadLock() { NavMeshArray_ArrayAccessLock.LockForRead(); }
    ~NavMeshReadLock() { NavMeshArray_ArrayAccessLock.UnlockRead(); }
};
class NavMeshArray {
public:
    BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshes;
    __forceinline BSTSmartPointer<NavMesh> operator[](unsigned i) const {
        NavMeshReadLock lock;
        if (i >= NavMeshes.size) return BSTSmartPointer<NavMesh>();
        return static_cast<BSTSmartPointer<NavMesh> *>(NavMeshes.data)[i];
    }
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    void *pConnectedDoorsA;
    unsigned *pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;

    unsigned short Count() const {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }
    unsigned GetAdjacentMesh(unsigned short index) const {
        unsigned id = 0;
        if (index < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) id = pAdjacentMeshesA[index];
        } else {
            index -= usAdjacentMeshCount;
            if (index < AdjacentDynamicMeshesA.size)
                id = static_cast<unsigned *>(AdjacentDynamicMeshesA.data)[index];
        }
        return id;
    }
};
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void UnknownSlot1();
    virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

extern const CellPtr &BSPathingLocation_GetCell(const BSPathingLocation *self);
extern TESObjectCELL *PathingCell_GetCell(const PathingCell *self);
extern void TESObjectCELL_GetDataXandY(const TESObjectCELL *self, int &arX, int &arY);
extern bool BSPathing_DoAABBsOverlap(const BSPathing *self, const NiPoint3 &bound1Min, const NiPoint3 &bound1Max,
                          const NiPoint3 &bound2Min, const NiPoint3 &bound2Max);
extern TESWorldSpace *TESObjectCELL_GetWorldSpace(const TESObjectCELL *self);
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(const TESWorldSpace *self, unsigned auiKey);
extern NavMeshArray *TESObjectCELL_GetNavMeshArray(TESObjectCELL *self);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *self);
extern bool BSPathingLocation_GetNavMesh_BSTSmartPointer(const BSPathingLocation *self, MeshPtr &arRetNavMesh);
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *self);
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo *self, MeshPtr &aReturnNavMeshPtr);
// Returns the address of spParentCell, which the caller dereferences before GetCell.
extern const CellPtr &BSNavmesh_QParentCell(const BSNavmesh *self);
extern bool BSNavmesh_GetBounds(const BSNavmesh *self, NiPoint3 &aRetMin, NiPoint3 &aRetMax);

class CellList : public BSTArray<TESObjectCELL *, BSScrapArrayAllocator> {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    CellList() { InitialReserve(Functor(this), 25, sizeof(TESObjectCELL *)); }
    ~CellList() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    TESObjectCELL *operator[](unsigned i) const {
        return static_cast<TESObjectCELL **>(data)[i];
    }
    void Add(TESObjectCELL *cell) {
        unsigned index = AddUninitialized(Functor(this), capacity, sizeof(cell));
        new (static_cast<TESObjectCELL **>(data) + index) TESObjectCELL *(cell);
    }
};

template<class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
    struct Page { T entries[N]; Page *next; };
    Page *pHead, **ppTail, *pCurr, *pAvail;
    T *pCurrAddPos, *pCurrHeadPos;
    void *Reserve();
public:
    unsigned Size;
    struct iterator {
        T *pos;
        Page *page;
        iterator(T *p, Page *b) : pos(p), page(b) {}
        iterator(const iterator &it) : pos(it.pos), page(it.page) {}
        T &operator*() const { return *pos; }
        bool operator!=(const iterator &it) const { return pos != it.pos; }
        iterator &operator++() {
            if (++pos >= page->entries + N) {
                page = page->next;
                if (page) pos = page->entries;
            }
            return *this;
        }
    };
    iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    iterator end() const {
        T *p = pCurrAddPos;
        if (pCurr && p >= pCurr->entries + N && pCurr->next)
            p = pCurr->next->entries;
        return iterator(p, 0);
    }
    template<class U> unsigned Add(const U &item) {
        new (Reserve()) T(item);
        return Size - 1;
    }
    unsigned Find(const T &item) const {
        unsigned index = 0;
        for (const T &entry : *this) {
            if (entry == item) return index;
            ++index;
        }
        return ~0u;
    }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;

static inline TESObjectCELL *GetCell(const CellPtr &cell) {
    return PathingCell_GetCell(static_cast<PathingCell *>(cell.pPtr));
}

// The external specialization retains the call signature of the local template.
template<class Container>
bool FindNavmeshesForLocation(BSPathingLocation &, float, Container &, bool);
template<>
// src: PC_PDB_2019 0x14076f4b0
bool FindNavmeshesForLocation<MeshArena>(BSPathingLocation &aLocation, float afRadius,
                                         MeshArena &arRetNavMeshes, bool abConnected) {
    const NiPoint3 &center = aLocation.Location;
    TESObjectCELL *cell = GetCell(BSPathingLocation_GetCell(&aLocation));
    bool found = cell != 0;
    if (found) {
        NiPoint3 searchAABBMin(center.x - afRadius, center.y - afRadius, -FLT_MAX);
        NiPoint3 searchAABBMax(center.x + afRadius, center.y + afRadius, FLT_MAX);
        if (!abConnected) {
            CellList cells;
            if (!cell->IsInterior()) {
                int icellx, icelly;
                TESObjectCELL_GetDataXandY(cell, icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin(float(int(unsigned(x) << 12)), float(int(unsigned(y) << 12)), -FLT_MAX);
                        NiPoint3 cellmax(cellmin.x + CELL_WIDTH_FLOAT, cellmin.y + CELL_WIDTH_FLOAT, FLT_MAX);
                        if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, cellmin, cellmax, searchAABBMin, searchAABBMax)) {
                            TESWorldSpace *world = TESObjectCELL_GetWorldSpace(cell);
                            unsigned key = (unsigned(short(x)) << 16) | static_cast<unsigned short>(y);
                            cells.Add(TESWorldSpace_GetCellFromKey(world, key));
                        }
                    }
                }
            } else {
                cells.Add(GetCell(BSPathingLocation_GetCell(&aLocation)));
            }
            found = cells.size != 0;
            if (found) {
                for (unsigned i = 0; i < cells.size; ++i) {
                    TESObjectCELL *current = cells[i];
                    if (current && TESObjectCELL_GetNavMeshArray(current)) {
                        for (unsigned j = 0; j < TESObjectCELL_GetNavMeshArray(current)->NavMeshes.size; ++j) {
                            if (!(*TESObjectCELL_GetNavMeshArray(current))[j]->deleted())
                                arRetNavMeshes.Add((*TESObjectCELL_GetNavMeshArray(current))[j]);
                        }
                    }
                }
            }
        } else {
            MeshPtr spmesh;
            found = BSPathingLocation_ResolveNavMeshInfo(&aLocation) && BSPathingLocation_GetNavMesh_BSTSmartPointer(&aLocation, spmesh) &&
                    BSNavmesh_QNavmeshInfo(spmesh.pPtr) && arRetNavMeshes.Add(spmesh) != ~0u;
        }
        found = found && arRetNavMeshes.Size != 0;
        if (found) {
            for (const MeshPtr &entry : arRetNavMeshes) {
                BSNavmesh *mesh = entry.pPtr;
                MeshPtr spmesh(mesh);
                unsigned count = BSNavmesh_QNavmeshInfo(mesh)->Count();
                for (unsigned short i = 0; i < count; ++i) {
                    BSNavmeshInfoMap *map = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
                    BSNavmeshInfo *info = map->GetNavMeshInfo(BSNavmesh_QNavmeshInfo(mesh)->GetAdjacentMesh(i));
                    if (!info) continue;
                    MeshPtr spotherMesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(info, spotherMesh) && arRetNavMeshes.Find(spotherMesh) == ~0u) {
                        TESObjectCELL *other = GetCell(BSNavmesh_QParentCell(spotherMesh.pPtr));
                        if (other && ((cell->IsInterior() && other == cell) ||
                            (!cell->IsInterior() && TESObjectCELL_GetWorldSpace(cell) == (other->IsInterior() ? 0 : other->pWorldSpace)))) {
                            NiPoint3 boundsMin, boundsMax;
                            if (BSNavmesh_GetBounds(spotherMesh.pPtr, boundsMin, boundsMax) &&
                                BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                arRetNavMeshes.Add(spotherMesh);
                        }
                    }
                }
            }
        }
    }
    return found;
}
}   // namespace ns_FindNavmeshesForLocation_BSTObjectArena
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140770770  shared/pathfinding/pathing/Pathfind.cpp:1116
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t pTriangles;
    uint64_t pVertices;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770770
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSTArray

// @f4 0x1407709c0  shared/pathfinding/pathing/Pathfind.cpp:1116
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t pTriangles;
    uint64_t pVertices;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x1407709c0
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSTObjectArena

// @f4 0x140770c10  shared/pathfinding/pathing/Pathfind.cpp:1116
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t pTriangles;
    uint64_t pVertices;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770c10
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_BSScrapArrayAllocator

// @f4 0x140770e60  shared/pathfinding/pathing/Pathfind.cpp:1116
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t pTriangles;
    uint64_t pVertices;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770e60
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_FetchConnectedNavmeshinfoFunctor

// @f4 0x140771420  shared/pathfinding/navmesh/NavMeshArray.h:149
namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator {

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown_Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown_Ptr {
public:
    template <class U>
    Unknown_Ptr(const Unknown_Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown_Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSNavmeshInfo*>.
class Unknown_InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown_Fetch {
    void operator()(const Unknown_Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown_InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Ptr<NavMesh> Item;

    Unknown_Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown_Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771420
class NavMeshArray {
public:
    void ForEachNonDeleted(Unknown_Fetch& arFunctor);

    Unknown_Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771420
void NavMeshArray::ForEachNonDeleted(Unknown_Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140771570  shared/pathfinding/navmesh/NavMeshArray.h:149
namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator {

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown_Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown_Ptr {
public:
    template <class U>
    Unknown_Ptr(const Unknown_Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown_Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSNavmeshInfo*>.
class Unknown_InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown_Fetch {
    void operator()(const Unknown_Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown_InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Ptr<NavMesh> Item;

    Unknown_Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown_Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771570
class NavMeshArray {
public:
    void ForEachNonDeleted(Unknown_Fetch& arFunctor);

    Unknown_Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771570
void NavMeshArray::ForEachNonDeleted(Unknown_Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x1407716c0  shared/pathfinding/navmesh/NavMeshArray.h:149
namespace ns_NavMeshArray_ForEachNonDeleted_BSTArray {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// The lock that guards the loaded navmeshes.
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<U>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PC_PDB_2019 (NavMesh: TESForm, TESChildCell at 0x20, BSNavmesh at 0x28)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

typedef BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshPtrArray;
typedef BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator> BSNavmeshPtrArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Add for an array of smart pointers.
template <class T>
inline uint32_t AddItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(T));
    kFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}



template <class T>
inline BSTArrayIterator<T> BeginOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T>
inline BSTArrayIterator<T> EndOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// BSTArray::ForEach.
template <class T, class F>
inline BSContainer::ForEachResult ForEachItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (BSTArrayIterator<T> kIter = BeginOf(arArray), kEnd = EndOf(arArray); kIter != kEnd; ++kIter)
    {
        eResult = arFunctor(*kIter);
        if (eResult != BSContainer::CONTINUE)
            break;
    }
    return eResult;
}

// Collects the navmeshes into an array of smart pointers.
template <class Array>
struct FetchNavmeshPtr
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        AddItem(rArray, aspNavmesh);
        return BSContainer::CONTINUE;
    }

    Array& rArray;
};

class NavMeshArray
{
public:
    // Passes each navmesh that is not deleted on to the functor.
    template <class F>
    struct NonDeletedWrapper
    {
        NonDeletedWrapper(F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavMesh)
        {
            if (!aspNavMesh->IsDeleted())
                return rFunctor(aspNavMesh);
            return BSContainer::CONTINUE;
        }

        F& rFunctor;
    };

    void ForEachNonDeleted(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor);

    NavMeshPtrArray NavMeshes;   // 0x00
};

// NavMeshArray::ForEachNonDeleted<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh>>>>  // src: PC_PDB_2019 0x1407716c0
void NavMeshArray::ForEachNonDeleted(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    NonDeletedWrapper<FetchNavmeshPtr<BSNavmeshPtrArray> > kWrapper(arFunctor);
    ForEachItem(NavMeshes, kWrapper);
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_BSTArray

// @f4 0x140773350  shared/pathfinding/pathing/Pathfind.cpp:1068
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSScrapArray {
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator> {};
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > NavmeshArray;
 // src: PC_PDB_2019 0x140773350
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSScrapArray

// @f4 0x140773450  shared/pathfinding/pathing/Pathfind.cpp:1068
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray {
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> NavmeshArray;
 // src: PC_PDB_2019 0x140773450
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSTArray

// @f4 0x140773540  shared/pathfinding/pathing/Pathfind.cpp:1068
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};



class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA[3];
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};


template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& arLeft, const U& arRight) const { return arLeft.pPtr == arRight.pPtr; }
};

template <class T, class Functor, class Alloc, class U, int N>
unsigned int Find(const BSTObjectArena<T, Alloc, N>& arArena, const U& arItem, const Functor& arFunctor)
{
    unsigned int index = 0;
    for (typename BSTObjectArena<T, Alloc, N>::const_iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++it) {
        if (arFunctor(*it, arItem))
            return index;
        ++index;
    }
    return 0xffffffff;
}

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

namespace {
template <class Collection>
struct FetchConnectedNavmeshPtrFunctor {
    BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);

    Collection& rCollection;
};
}

// src: PC_PDB_2019 0x140773540
template <>
BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArena>::operator()(const BSNavmeshInfo& arInfo)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (arInfo.GetNavMesh(spmesh) && Find(rCollection, spmesh, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>()) == 0xffffffff) {
        rCollection.Add(spmesh);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_BSTObjectArena

// @f4 0x140773b20  shared/pathfinding/navmesh/NavMeshArray.h:127
namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSTArray {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// The base of every game form.  src: PC_PDB_2019 TESForm (layout)
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    bool GetDeleted() const { return (iFormFlags >> 5) & 1; }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// TESChildCell.  src: PC_PDB_2019 NavMesh (bases)
class Unknown_ChildCell {
public:
    virtual ~Unknown_ChildCell();
};

// BSNavmesh, reference-counted with its count at 0x08.  src: PC_PDB_2019 NavMesh (bases)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t uiRefCount;
};

// NavMesh.  src: PC_PDB_2019 NavMesh (layout)
class Unknown_NavMesh : public Unknown_Form, public Unknown_ChildCell, public BSNavmesh {
};

class Unknown_NavMeshPtr;

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown_NavmeshPtr {
public:
    explicit Unknown_NavmeshPtr(const Unknown_NavMeshPtr& other);
    Unknown_NavmeshPtr(const Unknown_NavmeshPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~Unknown_NavmeshPtr()
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0) {
            delete object;
        }
    }

    BSNavmesh* object;
};

// BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown_NavMeshPtr {
public:
    Unknown_NavMesh* get() const { return object; }

    Unknown_NavMesh* object;
};

inline Unknown_NavmeshPtr::Unknown_NavmeshPtr(const Unknown_NavMeshPtr& other) : object(other.get())
{
    if (other.get()) {
        _InterlockedIncrement(reinterpret_cast<long*>(&other.get()->uiRefCount));
    }
}

// A BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_NavmeshPtr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_NavmeshPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_NavmeshPtr*>(data) + index) Unknown_NavmeshPtr(item);
        }
    }
};

// `anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh> > >: the array the navmeshes go to.
struct Unknown_Fetch {

    Unknown_Array* array;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<...> >.  src: PC_PDB_2019 0x140773b20
struct Unknown_Wrapper {
    // NonDeletedWrapper::operator()  src: PC_PDB_2019 0x140773b20
    Unknown_Result NavMeshArray_NonDeletedWrapper_operator_call_BSTArray(Unknown_NavMeshPtr& aspNavmesh);

    const Unknown_Fetch& functor;
};

// Adds the navmesh to the fetch functor's array unless it is deleted.
Unknown_Result Unknown_Wrapper::NavMeshArray_NonDeletedWrapper_operator_call_BSTArray(Unknown_NavMeshPtr& aspNavmesh)
{
    if (!aspNavmesh.get()->GetDeleted()) {
        Unknown_NavmeshPtr item(aspNavmesh);
        functor.array->Add(item);
    }
    return kContinue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSTArray

// @f4 0x140773bf0  shared/pathfinding/navmesh/NavMeshArray.h:127
namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSTObjectArena {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class Y>
    BSTSmartPointer(Y* const& apObject) : pObject(apObject)
    {
        if (apObject) {
            RefManager<Y>::Acquire(apObject);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    T* pObject;
};


template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena
{
public:
    void Add(const T& aItem) { new (Reserve()) T(aItem); }

private:
    void* Reserve();
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
    char pad18[0x8];
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

struct NavmeshCollector
{
    NavmeshArena*& arena;
};

int NavMeshArray_NonDeletedWrapper_operator_call_BSTObjectArena(NavmeshCollector& collector, NavMesh* const& aspNavmesh)
{
    if (!aspNavmesh->IsDeleted()) {
        collector.arena->Add(BSTSmartPointer<BSNavmesh>(aspNavmesh));
    }
    return BSContainer::Continue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_BSTObjectArena

// @f4 0x140773c70  shared/pathfinding/navmesh/NavMeshArray.h:127
namespace ns_NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRefCount() == 0)
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            RefCountPolicy::Acquire(pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCountPolicy>& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            RefCountPolicy::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                RefCountPolicy::Acquire(object);
            pPtr = object;
            if (previous)
                RefCountPolicy::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140771a60
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        rMap.SetAt(aspNavmesh->GetID(), aspNavmesh);
        return BSContainer::kContinue;
    }

    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rMap;
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);

        Functor& rFunctor;
    };
};

// src: PC_PDB_2019 0x140773c70
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh->IsDeleted())
        rFunctor(aspNavmesh);
    return BSContainer::kContinue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call
