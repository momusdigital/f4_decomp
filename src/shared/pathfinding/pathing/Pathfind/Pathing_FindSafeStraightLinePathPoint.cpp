#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "BSPathingLocation.h"
#include "Actor.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/BSPathingActorAttributes.h"
#include "TESObjectREFR.h"

class BSNavmeshInfo;
class BSPathingCell {
public:
  virtual ~BSPathingCell();
  long refCount;
};

template <class T, template <class> class Policy> class BSTSmartPointer {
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

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class BSNavmesh;
// The constructor returns the location used as the assignment source.
extern BSPathingLocation &BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingCellPtr &);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation *,
                          BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &,
                          unsigned short &);

struct ScopedCell : BSPathingCellPtr {
  ScopedCell() { pPtr = 0; }
  ~ScopedCell() {
    BSPathingCell *cell = pPtr;
    if (cell && !_InterlockedDecrement(&cell->refCount))
      delete cell;
  }
};

struct ScopedLocation : BSPathingLocation {
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
  void SetLocation(const BSPathingLocation &arDestination) {
    unsigned char data = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, arDestination);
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
    BSPathingLocation_operator_assign(&Location, arLoc);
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
  BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount> spValidGoalFunc;
  ScopedLocation MinDistLoc;
  float fMinDistance;
  float fMaxDistance;
  bool bPreferredTrisOnly;
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};

class __declspec(novtable) PathingRequestSafeStraightLine : public PathingRequestClosePoint {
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
struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class ExpiredNavmeshesAutoReadLock {
public:
  ExpiredNavmeshesAutoReadLock();
  ~ExpiredNavmeshesAutoReadLock();
};
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
static inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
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
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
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
  bool FindStraightLinePath(BSFastNavmeshTriLocation &, BSFastNavmeshTriLocation &);
};

class BSPathingSolution;
// The solution destructor passes its object address to the cleanup routine.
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
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
  bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const;
};

class BSPathing {
public:
  virtual ~BSPathing();
  virtual void GetPotentialNavMeshInfoForLocation();
  virtual void slot2();
  virtual void GetLoadedMeshes(BSScrapArray<const BSNavmeshInfo *> &);
  bool Pathfind(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &,
                const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
};
class Pathing : public BSPathing {
public:
  bool FindClosePointViaNavMesh(
      const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> &,
      NiPoint3 *);
  bool GetPathingCell(const TESObjectREFR *, BSPathingCellPtr &);
  bool FindSafeStraightLinePathPoint(TESObjectREFR *, TESObjectREFR *, float, NiPoint3 &);
};

// The request overload receives the pathing service first and reads the request by reference.
// @f4-second-body 0x1407692b0
bool Pathing_FindSafeStraightLinePathPoint_BSTSmartPointer(Pathing *self,
                   const BSTSmartPointer<PathingRequestSafeStraightLine,
                                         BSTSmartPointerIntrusiveRefCount> &aspRequest,
                   NiPoint3 *apRetPt,
                   BSTArray<NiPoint3, BSTArrayHeapAllocator> *pDebugPointsArray) {
  FindTriangleForLocationTraversableFilter filter(aspRequest.ptr->ActorAttributes.ucTraversalFlags,
                                                  0.0f, 64.0f);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest.ptr->Start.Location, filter))
    return false;
  BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spstartNavMesh;
  unsigned short istartTri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest.ptr->Start.Location, spstartNavMesh, istartTri))
    return false;
  BSFastNavmeshTriLocation startNode(spstartNavMesh.ptr, istartTri,
                                     aspRequest.ptr->Start.Location.Location);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest.ptr->Goal.Location, filter))
    return false;
  BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spgoalNavMesh;
  unsigned short sgoalTri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&aspRequest.ptr->Goal.Location, spgoalNavMesh, sgoalTri))
    return false;
  BSFastNavmeshTriLocation goalNode(spgoalNavMesh.ptr, sgoalTri,
                                    aspRequest.ptr->Goal.Location.Location);
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSScrapArray<const BSNavmeshInfo *> loadedMeshes;
  self->GetLoadedMeshes(loadedMeshes);
  BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
  NavMeshSearchSLPoint straightLinePointSearch(*aspRequest.ptr, loadedMeshes, ignoreBadNodes);
  if (!straightLinePointSearch.FindStraightLinePath(startNode, goalNode)) {
    BSPathfindingTemporary<PathingRequest> request;
    aspRequest.ptr->BSPathingRequest::CopyTo(&request);
    BSPathfindingTemporary<BSPathingSolution> solution;
    bool found;
    {
      BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> requestPtr(&request);
      BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> solutionPtr(
          static_cast<BSPathingSolution *>(&solution));
      found = self->Pathfind(requestPtr, solutionPtr);
    }
    if (found) {
      __declspec(align(16)) NiPoint3A retPoint;
      float fparam;
      float distance = aspRequest.ptr->fMinDistance;
      if (solution.FindPointOnPath(float(solution.CurrentPathingNodes.size - 1), distance, false,
                                   fparam, retPoint, 1.0f)) {
        if (apRetPt)
          CopyPoint(*apRetPt, retPoint);
        return true;
      }
      BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
      aspRequest.ptr->BSPathingRequest::CopyTo(&closePointRequest);
      closePointRequest.Start.SetLocation(aspRequest.ptr->Goal.Location);
      closePointRequest.fMinDistance = aspRequest.ptr->fMinDistance;
      closePointRequest.fMaxDistance = aspRequest.ptr->fMaxDistance;
      if (self->FindClosePointViaNavMesh(
              static_cast<PathingRequestClosePoint *>(&closePointRequest), apRetPt))
        return true;
    }
    return false;
  }
  CopyPoint(*apRetPt, straightLinePointSearch.GoalLocation);
  return true;
}

extern float TESObjectREFR_GetScale(const TESObjectREFR *);
extern unsigned char Actor_GetTraversalFlags(const Actor *);

// The two virtual getters write into the caller's point and return its address.
struct ReferenceBoundsTable {
  void *previousSlots[147];
  NiPoint3 *(*GetBoundMin)(const TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(const TESObjectREFR *, NiPoint3 *);
};
static inline const ReferenceBoundsTable &Bounds(const TESObjectREFR *ref) {
  return **reinterpret_cast<const ReferenceBoundsTable *const *>(ref);
}

static inline float Max(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x140769830
bool Pathing::FindSafeStraightLinePathPoint(TESObjectREFR *apStart, TESObjectREFR *apTarget,
                                            float afDistance, NiPoint3 &apRetPt) {
  bool result = false;
  BSPathfindingTemporary<PathingRequestSafeStraightLine> straightLineRequest;
  ScopedCell spstartCell;
  ScopedCell sptargetCell;
  if (GetPathingCell(apStart, spstartCell) && GetPathingCell(apTarget, sptargetCell)) {
    struct {
      BSPathingLocation start, goal;
    } locations;
    straightLineRequest.Start.SetLocation(
        BSPathingLocation_ctor_BSTSmartPointer(&locations.start, apStart->data.Location, spstartCell));
    BSPathingLocation_dtor(&locations.start);
    straightLineRequest.Goal.SetLocation(
        BSPathingLocation_ctor_BSTSmartPointer(&locations.goal, apTarget->data.Location, sptargetCell));
    BSPathingLocation_dtor(&locations.goal);
    NiPoint3 boundMax;
    Bounds(apStart).GetBoundMax(apStart, &boundMax);
    NiPoint3 boundMin;
    Bounds(apStart).GetBoundMin(apStart, &boundMin);
    float dx = boundMax.x - boundMin.x;
    float dy = boundMax.y - boundMin.y;
    float startRadius = Max(dx, dy);
    startRadius *= TESObjectREFR_GetScale(apStart);
    startRadius = Max(startRadius, 32.0f) * 0.5f;
    Actor *pActor = apStart->cFormType == 0x41 ? static_cast<Actor *>(apStart) : 0;
    straightLineRequest.ActorAttributes.fRadius = startRadius;
    if (pActor)
      straightLineRequest.ActorAttributes.ucTraversalFlags =
          Actor_GetTraversalFlags(static_cast<Actor *>(apStart));
    struct {
      NiPoint3 max, min;
    } targetBounds;
    CopyPoint(boundMax, *Bounds(apTarget).GetBoundMax(apTarget, &targetBounds.max));

    CopyPoint(boundMin, *Bounds(apTarget).GetBoundMin(apTarget, &targetBounds.min));
    float tdx = boundMax.x - boundMin.x;
    float tdy = boundMax.y - boundMin.y;
    float targetRadius = Max(tdx, tdy);
    targetRadius *= TESObjectREFR_GetScale(apTarget);
    targetRadius = Max(targetRadius, 32.0f) * 0.5f;
    if (!(targetRadius > 0.0f))
      targetRadius = FLT_MAX;
    straightLineRequest.Goal.fGoalRadius = targetRadius;
    straightLineRequest.fMinDistance = afDistance * 0.9f + startRadius;
    straightLineRequest.fMaxDistance = startRadius + afDistance;
    const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>
        spRequest(static_cast<PathingRequestSafeStraightLine *>(&straightLineRequest));
    result = Pathing_FindSafeStraightLinePathPoint_BSTSmartPointer(this, spRequest, &apRetPt, 0);
  }
  return result;
}
