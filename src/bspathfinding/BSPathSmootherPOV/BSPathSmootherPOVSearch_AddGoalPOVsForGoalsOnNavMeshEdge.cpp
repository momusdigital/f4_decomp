#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include "types/BSNavmesh.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"

extern float fOnePlusEpsilonC;


template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  const T &operator[](uint32_t i) const { return static_cast<const T *>(data)[i]; }
  void Add(const T &item) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    if (index != 0xffffffff)
      new (static_cast<T *>(data) + index) T(item);
  }
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apPtr) : pPtr(apPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }

  ~BSTSmartPointer() {
    T *p = pPtr;
    if (p) {
      unsigned int count = p->DecRef();
      if (count == 0)
        delete p;
    }
  }
  operator bool() const { return pPtr != 0; }
  T *pPtr;
};

struct BSFastNavmeshTriHandle {
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
  NiPoint3 Location;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
  int iEdgeIndex;
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
  BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &arLocation);
  NiPoint3 Location;
};

struct Sphere {
  Sphere(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), fRadius(afRadius) {}
  NiPoint3 Center;
  float fRadius;
};

struct AngleSinCos {
  NiPoint3 Direction() const {
    NiPoint3 direction;
    direction.y = fSin;
    direction.x = fCos;
    direction.z = 0.0f;
    return direction;
  }
  float fCos;
  float fSin;
};

class BSPathing {
public:
  bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh> &aspMesh, const NiPoint3 &arLocation, float afMaxRadius,
                                 float afMaxHeightBelow, float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                 BSScrapArray<BSFastNavmeshEdgeLocation> &arRetEdges);
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
namespace {
bool FindBestExitAngle(const BSScrapArray<BSFastNavmeshEdgeLocation> &arClosestEdges, const Sphere &arActorSphere,
                       AngleSinCos &arOutBestExitAngle);
}

struct BSPathSmootherPOV {
  enum POV_TYPE { Invalid = -1, StartSide = 6, GoalSide = 7, StartExit = 8, GoalExit = 9 };

  BSPathSmootherPOV() : eType(Invalid), SphereData(NiPoint3::ZERO, 0.0f), fCostFactor(1.0f), pAvoidNode(0) {}
  static void *operator new(size_t aSize) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(aSize, 8);
  }
  POV_TYPE eType;
  Sphere SphereData;
  BSFastNavmeshEdgeHandle EdgeHandle;
  float fCostFactor;
  BSPathSmootherPOV *pAvoidNode;
};

struct BSPathingActorAttributes {
  unsigned char GetTraversalFlags() const { return ucTraversalFlags; }
  float fRadius;
  char beforeFlags[0x1c - 0x4];
  unsigned char ucTraversalFlags;
};

struct BSPathingRequest {
  char beforeAttributes[0xc0];
  BSPathingActorAttributes ActorAttributes;
};

class BSPathSmootherPOVSearch {
public:
  char base[0x1b0];
  BSPathingRequest &rRequest;
  BSFastNavmeshTriLocation StartTriLocation;
  BSFastNavmeshTriLocation GoalTriLocation;
  char beforeHelpers[0x288 - 0x1f8];
  BSScrapArray<BSPathSmootherPOV *> StartEdgeHelperPOVs;
  BSScrapArray<BSPathSmootherPOV *> GoalEdgeHelperPOVs;

private:
  void AddGoalPOVsForGoalsOnNavMeshEdge();
};

// Q14: The goal normal reads 1.0 from this constant before dividing by the length.
extern const float real_3f800000;

static inline NiPoint3 EdgeNormal(const NiPoint3& direction) {
  const NiPoint3& up = NiPoint3::UNIT_Z;
  NiPoint3 cross(up.y * direction.z - up.z * direction.y,
                 up.z * direction.x - up.x * direction.z,
                 up.x * direction.y - up.y * direction.x);
  float length = cross.Length();
  if (length > 1.0e-6f) {
    return cross * (real_3f800000 / length);
  }
  return NiPoint3(0.0f, 0.0f, 0.0f);
}

// src: PC_PDB_2019 0x1424ce600
void BSPathSmootherPOVSearch::AddGoalPOVsForGoalsOnNavMeshEdge() {
  const float fRadius = rRequest.ActorAttributes.fRadius;
  BSFastNavmeshTriLocation startTriLoc(StartTriLocation);
  StartTriLocation.pNavMesh->ComputeTriangleZForLocation(StartTriLocation.usTriangle, StartTriLocation.Location,
                                          startTriLoc.Location.z);
  BSTSmartPointer<BSNavmesh> spstartMesh(startTriLoc.pNavMesh);
  BSScrapArray<BSFastNavmeshEdgeLocation> edgesCloseToStart;
  if (spstartMesh && BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindIntersectingOpenEdges(spstartMesh, startTriLoc.Location, fRadius, 64.0f, 180.0f,
                                                              rRequest.ActorAttributes.GetTraversalFlags(), edgesCloseToStart)) {
    Sphere startSphere(startTriLoc.Location, fRadius);
    AngleSinCos bestEdgeExitAngle;
    if (FindBestExitAngle(edgesCloseToStart, startSphere, bestEdgeExitAngle)) {
      const float fSin = bestEdgeExitAngle.fSin;
      const float fCos = bestEdgeExitAngle.fCos;
      for (unsigned int i = 0; i < 3;) {
        BSPathSmootherPOV *pPOV = new BSPathSmootherPOV;
        pPOV->eType = BSPathSmootherPOV::StartExit;
        const float fDistance = (++i) * fRadius / 3.0f;
        pPOV->SphereData.Center = NiPoint3(startTriLoc.Location.x + fCos * fDistance,
                                          startTriLoc.Location.y + fSin * fDistance,
                                          startTriLoc.Location.z);
        pPOV->SphereData.fRadius = 1.0f;
        StartEdgeHelperPOVs.Add(pPOV);
      }
    }

    BSNavmeshEdgeLocation closestEdgeToStart(edgesCloseToStart[0]);
    NiPoint3 toStart = StartTriLocation.Location - closestEdgeToStart.Location;
    NiPoint3 offset = NiPoint3::UNIT_Z.UnitCross(toStart) * fRadius * fOnePlusEpsilonC;

    BSPathSmootherPOV *pLeftPOV = new BSPathSmootherPOV;
    pLeftPOV->eType = BSPathSmootherPOV::StartSide;
    NiPoint3 leftBias = toStart * 0.01f;
    pLeftPOV->SphereData.Center = closestEdgeToStart.Location + offset + leftBias;
    pLeftPOV->SphereData.fRadius = fRadius;
    StartEdgeHelperPOVs.Add(pLeftPOV);

    BSPathSmootherPOV *pRightPOV = new BSPathSmootherPOV;
    pRightPOV->eType = BSPathSmootherPOV::StartSide;
    NiPoint3 rightBias = toStart * 0.01f;
    pRightPOV->SphereData.Center = closestEdgeToStart.Location - offset + rightBias;
    pRightPOV->SphereData.fRadius = fRadius;
    StartEdgeHelperPOVs.Add(pRightPOV);
  }

  BSFastNavmeshTriLocation goalTriLoc(GoalTriLocation);
  GoalTriLocation.pNavMesh->ComputeTriangleZForLocation(GoalTriLocation.usTriangle, GoalTriLocation.Location,
                                          goalTriLoc.Location.z);
  BSTSmartPointer<BSNavmesh> spgoalMesh(goalTriLoc.pNavMesh);
  BSScrapArray<BSFastNavmeshEdgeLocation> edgesCloseToGoal;
  if (spgoalMesh && BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindIntersectingOpenEdges(spgoalMesh, goalTriLoc.Location, fRadius, 64.0f, 180.0f,
                                                             rRequest.ActorAttributes.GetTraversalFlags(), edgesCloseToGoal)) {
    Sphere goalSphere(goalTriLoc.Location, fRadius);
    AngleSinCos bestEdgeExitAngle;
    if (FindBestExitAngle(edgesCloseToGoal, goalSphere, bestEdgeExitAngle)) {
      const NiPoint3 direction = bestEdgeExitAngle.Direction();
      for (unsigned int i = 0; i < 3; ++i) {
        BSPathSmootherPOV *pPOV = new BSPathSmootherPOV;
        pPOV->eType = BSPathSmootherPOV::GoalExit;
        const float fDistance = (i + 1) * fRadius / 3.0f;
        pPOV->SphereData.Center = NiPoint3(goalTriLoc.Location.x + direction.x * fDistance,
                                          goalTriLoc.Location.y + direction.y * fDistance,
                                          goalTriLoc.Location.z);
        pPOV->SphereData.fRadius = 1.0f;
        GoalEdgeHelperPOVs.Add(pPOV);
      }
    }

    BSNavmeshEdgeLocation closestEdgeToStart(edgesCloseToGoal[0]);
    const NiPoint3 edgePoint = closestEdgeToStart.Location;
    NiPoint3 toGoal = GoalTriLocation.Location - edgePoint;
    NiPoint3 offset = EdgeNormal(toGoal) * fRadius * fOnePlusEpsilonC;

    BSPathSmootherPOV *pLeftPOV = new BSPathSmootherPOV;
    pLeftPOV->eType = BSPathSmootherPOV::GoalSide;
    pLeftPOV->SphereData.Center = edgePoint + offset + toGoal * 0.01f;
    pLeftPOV->SphereData.fRadius = fRadius;
    GoalEdgeHelperPOVs.Add(pLeftPOV);

    BSPathSmootherPOV *pRightPOV = new BSPathSmootherPOV;
    pRightPOV->eType = BSPathSmootherPOV::GoalSide;
    pRightPOV->SphereData.Center = edgePoint - offset + toGoal * 0.01f;
    pRightPOV->SphereData.fRadius = fRadius;
    GoalEdgeHelperPOVs.Add(pRightPOV);
  }
}
