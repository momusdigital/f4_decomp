// Functions of bspathfinding/MovementPathManagerAgentLoadedAreaMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include "BSTArray.h"
#include "shared/MovementMessage.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSNavmeshInfo.h"
#include "types/MovementPathManagerUpdateData.h"
#include "types/MovementPathManagerAgentReturnData.h"

// @f4 0x14253f360  bspathfinding/MovementPathManagerAgentLoadedAreaMonitor.cpp:118
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_PathManagerUpdate {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
  template <class T> static void Release(T *apObject) {
    if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
      delete apObject;
  }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld)
      Policy::Release(pOld);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pObject(other.pObject) {
    T *pNew = other.pObject;
    if (pNew)
      Policy::Acquire(pNew);
  }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSIntrusiveRefCountedVirtual {
public:
  virtual ~BSIntrusiveRefCountedVirtual();
  long uiRefCount;
};

class BSPathingCell : public BSIntrusiveRefCountedVirtual {
public:
  virtual void GetType(); virtual void Write(); virtual void Read(); virtual void FixupNumericID();
  virtual bool IsEqual(const BSTSmartPointer<BSPathingCell> &) const;
  virtual void GetSpace(); virtual void GetBhkWorld(); virtual void QValid();
  virtual bool QLoaded() const; virtual void Slot10();
  virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell> &) const;
};
class BSPathingLocation {
public:
  BSPathingLocation();
  const BSTSmartPointer<BSPathingCell> &GetCell() const;
  ~BSPathingLocation();
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char Start[0x38];
  BSPathingGoal Goal;
  char Restrictions[0x18];
  char SearchParameters[0x10];
  BSPathingActorAttributes ActorAttributes;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};
class BSPathingSolution {
public:
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter);
  void GetPrevAndNextNodeIndex(float afParameter, int &airRetPrevIndex, int &airRetNextIndex) const;
  const BSVirtualPathingNode &GetVirtualNode(unsigned int auiIndex) const {
    return ((VirtualPathingNodes.uiCapacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(VirtualPathingNodes.acLocal) : VirtualPathingNodes.pHeap)[auiIndex];
  }
  unsigned int GetVirtualNodeCount() const { return VirtualPathingNodes.uiSize; }
  unsigned int uiRefCount;
  unsigned int uiPad;
  struct VirtualNodeArray {
  unsigned int uiCapacity;
  union {
    BSVirtualPathingNode *pHeap;
    char acLocal[0x70];
  };
  unsigned int uiSize;
  } VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
};

struct IMovementState {
  virtual ~IMovementState();
  virtual void DoGetNumericID();
  virtual void GetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual void DoGetCurrentSpeed();
  virtual void DoGetRotationSpeed();
  virtual void DoGetMovementRotation();
  virtual void DoGetCurrentMaxSpeeds();
  virtual void DoGetMovementRadius();
  virtual void DoGetMovementWidth();
  virtual void DoGetMovementLength();
  virtual float GetMovementHeight() const;
  virtual void DoGetMovementPitch();
  virtual void DoGetLookingHeight();
  virtual float GetPathingRadius() const;
  virtual void DoMakeDefaultMovementParameters();
  virtual void DoGetDefaultMovementParameters();
  virtual void DoGetFlightAngleGain();
  virtual int GetCharacterState() const;
};
class IMovementPathManagerAgent {
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &) = 0;
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pController;
  IMovementState *pMovementState;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class MovementPathManagerAgentLoadedAreaMonitor : public MovementPathManagerAgent {
  unsigned MyID;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
};

// src: PC_PDB_2019 0x14253f360
void MovementPathManagerAgentLoadedAreaMonitor::PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &arReturnData) {
  arReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;
  if (!spRequest || !spPath || pMovementState->GetCharacterState() == 4)
    return;
  BSPathingLocation actorLoc;
  pMovementState->GetPathingLocation(actorLoc);
  const BSTSmartPointer<BSPathingCell> &actorCell = actorLoc.GetCell();
  BSPathingLocation closestPointLoc;
  float fparameter = FLT_MAX;
  if (spPath->FindClosestPointOnVirtualPath(actorLoc, closestPointLoc, fparameter)) {
    int iprevNodeIndex = INT_MAX, inextNodeIndex = INT_MAX;
    spPath->GetPrevAndNextNodeIndex(fparameter, iprevNodeIndex, inextNodeIndex);
    enum LoadState { kInside, kBoundary, kOutside };
    LoadState state = kOutside;
    int first = spPath->iFirstLoadedVirtualNodeIndex, last = spPath->iLastLoadedVirtualNodeIndex;
    if (first != -1 && last != -1 && iprevNodeIndex >= first) {
      if (inextNodeIndex < last)
        state = kInside;
      else if (inextNodeIndex <= last + 1)
        state = kBoundary;
    }
    const BSTSmartPointer<BSPathingCell> &prev = spPath->GetVirtualNode(iprevNodeIndex).Location.GetCell();
    const BSTSmartPointer<BSPathingCell> &next = spPath->GetVirtualNode(inextNodeIndex).Location.GetCell();
    if (!actorCell.pObject || !prev.pObject || !next.pObject ||
        !actorCell->IsInSameSpace(prev) || !actorCell->IsInSameSpace(next)) {
      arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_REPATH;
    } else {
      switch (state) {
        case kBoundary: {
          BSTSmartPointer<BSPathingCell> cell = spPath->GetVirtualNodeCount() > unsigned(inextNodeIndex + 1) ?
              spPath->GetVirtualNode(inextNodeIndex + 1).Location.GetCell() : BSTSmartPointer<BSPathingCell>();
          if (cell.pObject && !actorCell->IsEqual(cell) && cell->QLoaded())
            arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_REPATH;
          break;
        }
        case kOutside:
          if (actorCell.pObject && actorCell->QLoaded()) {
            spRequest->ActorAttributes.fRadius = pMovementState->GetPathingRadius();
            spRequest->ActorAttributes.fHeight = pMovementState->GetMovementHeight();
            arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_REPATH;
          }
          break;
      }
    }
  }
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_PathManagerUpdate
