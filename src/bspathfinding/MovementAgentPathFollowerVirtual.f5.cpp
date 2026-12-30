// Functions of bspathfinding/MovementAgentPathFollowerVirtual in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "IMovementState.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include "types/BSPathingGoal.h"
#include "shared/BSPathingLockData.h"

// @f4 0x142543110  bspathfinding/MovementAgentPathFollowerVirtual.cpp:226
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
  static void Release(T *apPtr) {
    if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
      delete apPtr;
  }
};
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld)
      Policy<T>::Release(pOld);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) {
    T *pOld = pPtr, *pNew = arRhs.pPtr;
    if (pNew != pOld) {
      if (pNew)
        Policy<T>::Acquire(pNew);
      pPtr = pNew;
      if (pOld)
        Policy<T>::Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  T *pPtr;
};

class BSIntrusiveRefCountedVirtual {
public:
  virtual ~BSIntrusiveRefCountedVirtual();
  long uiRefCount;
};
class IMovementParameters : public BSIntrusiveRefCountedVirtual {
public:
  virtual float GetSpeed() const;
};
class MovementMessage : public BSIntrusiveRefCountedVirtual {};

// The location constructors and destructor operate on the shared location storage.
extern BSPathingLocation *BSPathingLocation_ctor(BSPathingLocation *);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern bool BSPathingLocation_IsCloseTo(const BSPathingLocation *, const BSPathingLocation &, float);

struct ScopedPathingLocation : BSPathingLocation {
  ScopedPathingLocation() { BSPathingLocation_ctor(this); }
  explicit ScopedPathingLocation(const BSPathingLocation &src) { BSPathingLocation_ctor_2(this, src); }
  ~ScopedPathingLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingActorAttributes {
public:
  float fRadius;
  float fHeight;
  float fFloatHeight;
  BSPathingLockData* spLockData;
  bool IsVirtualPathPaused() const { return (uiData >> 7) & 1; }
  unsigned int uiData;
  unsigned char ucTraversalFlags;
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
  char ActorAvoidanceParameters[0x20];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
class BSVirtualPathingNode {
public:
  bool GetActionAtNode(BSTSmartPointer<MovementMessage> &aspRetAction) const;
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};
class BSPathingSolution {
public:
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter);
  void GetPrevAndNextNodeIndex(float afParameter, int &airRetPrevIndex, int &airRetNextIndex) const;
  float ComputeVirtualDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
  float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
  bool ComputeApproxLocationForParameter(float afParameter, BSPathingLocation &arRetLocation) const;
  const BSVirtualPathingNode &GetVirtualNode(unsigned int auiIndex) const {
    return ((uiCapacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(acLocal) : pHeap)[auiIndex];
  }
  unsigned int GetVirtualNodeCount() const { return uiSize; }
  unsigned int uiRefCount;
  unsigned int uiPad;
  unsigned int uiCapacity;
  union {
    BSVirtualPathingNode *pHeap;
    char acLocal[0x70];
  };
  unsigned int uiSize;
};

// Calls through slots 2, 4 and 18 pass output references to the movement state.
struct MovementStateMethods {
  void (*reserved[2])();
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
  void (*GetLocation)(const IMovementState *, NiPoint3 &);
  void (*GetEulerAngles)(const IMovementState *, NiPoint3 &);
  void (*otherMethods[13])();
  void (*GetMovementParameters)(const IMovementState *, BSTSmartPointer<IMovementParameters> &);
};
static inline const MovementStateMethods &Methods(const IMovementState *state) {
  return **reinterpret_cast<const MovementStateMethods *const *>(state);
}
extern float IMovementState_DenormalizeSpeed(const IMovementState *, float);
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void WarpToLocation(const BSPathingLocation &arLocation, const NiPoint3 &arEulerAngles);
  virtual void PostMessage(const BSTSmartPointer<MovementMessage> &aspMessage);
};
struct MovementInterfaceName;
extern MovementInterfaceName IMovementMessageInterface_TypeString;
class IMovementControllerRegisterInterface {
public:
  template <class T> T *QueryInterface() { return GetInterface(IMovementMessageInterface_TypeString); }
  virtual ~IMovementControllerRegisterInterface();
  virtual void RegisterInterface();
  virtual void vf2();
  virtual IMovementMessageInterface *GetInterface(const MovementInterfaceName &arName);
};
class IMovementFormIDManager {
public:
  virtual ~IMovementFormIDManager();
  virtual void GetMovementState();
  virtual void ForOneMovementController();
  virtual void ForEachMovementController();
  virtual bool IsVirtualPathingPaused();
};
extern IMovementFormIDManager *BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS;
extern const float real_41200000;

struct MovementPlannerUpdateDataLargeDelta {
  float fDeltaTime;
};

class MovementAgentPathFollowerVirtual {
  enum PATH_FOLLOWER_STATE { kFollowingPath = 1, kGoalReached = 2, kFailed = 3 };
  enum PROCESS_STATE_RESULT { kContinue, kStateChanged };
  char agentBase[0x10];
  IMovementState *pMovementState;
  char interfaces[0x20];
  unsigned int Lock[2];
  PATH_FOLLOWER_STATE eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  IMovementControllerRegisterInterface *pRegisterInterface;
  PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData);
};

// src: PC_PDB_2019 0x142543110
MovementAgentPathFollowerVirtual::PROCESS_STATE_RESULT
MovementAgentPathFollowerVirtual::ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData) {
  PROCESS_STATE_RESULT eResult = kContinue;
  if (arUpdateData.fDeltaTime > 0.0f &&
      !(spRequest->ActorAttributes.IsVirtualPathPaused() && BSTSingletonExplicit_IMovementFormIDManager_QinstancePtr_pInstanceS->IsVirtualPathingPaused())) {
    ScopedPathingLocation actorLoc;
    Methods(pMovementState).GetPathingLocation(pMovementState, actorLoc);
    if (((spRequest->Goal.Location.uiFlags & 2u) > 0) ||
        BSPathingLocation_IsCloseTo(&actorLoc, spRequest->Goal.Location, spRequest->Goal.fGoalRadius)) {
      eState = kGoalReached;
      eResult = kStateChanged;
    } else {
      ScopedPathingLocation closestPointLoc;
      float fparameter = FLT_MAX;
      if (spPath->FindClosestPointOnVirtualPath(actorLoc, closestPointLoc, fparameter)) {
        int iprevNodeIndex = INT_MAX;
        int inextNodeIndex = INT_MAX;
        spPath->GetPrevAndNextNodeIndex(fparameter, iprevNodeIndex, inextNodeIndex);
        if (!spRequest->spDefaultParameters.pPtr) {
          BSTSmartPointer<IMovementParameters> spmovementParameters;
          Methods(pMovementState).GetMovementParameters(pMovementState, spmovementParameters);
          spRequest->spDefaultParameters = spmovementParameters;
        }
        IMovementState *pState = pMovementState;
        float fDistance = IMovementState_DenormalizeSpeed(pState, spRequest->spDefaultParameters->GetSpeed());
        if (fDistance > 0.0f) {
          fDistance *= arUpdateData.fDeltaTime;
          float fDistanceToGoal = spPath->ComputeVirtualDistanceBetweenParameters(
              fparameter, (float)(spPath->GetVirtualNodeCount() - 1));
          if ((spRequest->Goal.Location.uiClientData & 3) != 1)
            fDistanceToGoal -= spRequest->Goal.fGoalRadius;
          bool bReachesGoal = false;
          if (fDistanceToGoal >= 0.0f && fDistance > fDistanceToGoal) {
            fDistance = fDistanceToGoal;
            bReachesGoal = true;
          }
          unsigned int uiNodeIndex = iprevNodeIndex;
          float fNodeParameter = fparameter - (float)iprevNodeIndex;
          float fRemaining = 1.0f - fNodeParameter;
          while (fDistance > 0.0f && uiNodeIndex < spPath->GetVirtualNodeCount() - 1) {
            unsigned int uiNextIndex = uiNodeIndex + 1;
            float fLength = spPath->ComputeVirtualPathLength(uiNodeIndex, uiNextIndex);
            if (fLength * fRemaining <= fDistance) {
              uiNodeIndex = uiNextIndex;
              if (pRegisterInterface) {
                IMovementMessageInterface *pInterface = pRegisterInterface->QueryInterface<IMovementMessageInterface>();
                if (pInterface) {
                  NiPoint3 eulerAngles;
                  eulerAngles.x = 0.0f;
                  Methods(pMovementState).GetEulerAngles(pMovementState, eulerAngles);
                  if (spRequest->Goal.Location.uiClientData & 0xc) {
                    NiPoint3 currentActorOrientation;
                    Methods(pMovementState).GetEulerAngles(pMovementState, currentActorOrientation);
                    const BSPathingGoal &rGoal = spRequest->Goal;
                    eulerAngles.z = rGoal.GetZAngle(rGoal.Location.Location, currentActorOrientation.z);
                  }
                  ScopedPathingLocation pathingLoc(spPath->GetVirtualNode(uiNodeIndex).Location);
                  if (spRequest && (spRequest->ActorAttributes.ucTraversalFlags & 8))
                    pathingLoc.Location.z += spRequest->ActorAttributes.fFloatHeight;
                  pInterface->WarpToLocation(pathingLoc, eulerAngles);
                  BSTSmartPointer<MovementMessage> spactionAtNode;
                  if (spPath->GetVirtualNode(uiNodeIndex).GetActionAtNode(spactionAtNode))
                    pInterface->PostMessage(spactionAtNode);
                }
              }
              fNodeParameter = 0.0f;
              fDistance -= fLength;
            } else {
              float fInvLength = 1.0f / fLength;
              fNodeParameter += fInvLength * fDistance;
              ScopedPathingLocation warpLoc;
              float fNode = (float)uiNodeIndex;
              bool bValid = spPath->ComputeApproxLocationForParameter(fNode + fNodeParameter, warpLoc);
              if (bReachesGoal && !((spRequest->Goal.Location.uiFlags & 2u) > 0)) {
                float fStep = fInvLength * real_41200000;
                bool bAtNodeEnd = false;
                while (!bAtNodeEnd && bValid &&
                       !BSPathingLocation_IsCloseTo(&warpLoc, spRequest->Goal.Location, spRequest->Goal.fGoalRadius)) {
                  fNodeParameter += fStep;
                  if (fNodeParameter >= 1.0f) {
                    fNodeParameter = 1.0f;
                    bAtNodeEnd = true;
                  }
                  bValid = spPath->ComputeApproxLocationForParameter(fNode + fNodeParameter, warpLoc);
                }
              }
              if (bValid) {
                NiPoint3 eulerAngles;
                if (bReachesGoal && (spRequest->Goal.Location.uiClientData & 0xc) == 4) {
                  eulerAngles = NiPoint3::ZERO;
                  NiPoint3 currentActorOrientation;
                  Methods(pMovementState).GetEulerAngles(pMovementState, currentActorOrientation);
                  const BSPathingGoal &rGoal = spRequest->Goal;
                  eulerAngles.z = rGoal.GetZAngle(rGoal.Location.Location, currentActorOrientation.z);
                } else {
                  Methods(pMovementState).GetEulerAngles(pMovementState, eulerAngles);
                  eulerAngles.x = 0.0f;
                }
                if (spRequest && (spRequest->ActorAttributes.ucTraversalFlags & 8))
                  warpLoc.Location.z += spRequest->ActorAttributes.fFloatHeight;
                if (pRegisterInterface) {
                  IMovementMessageInterface *pInterface = pRegisterInterface->QueryInterface<IMovementMessageInterface>();
                  if (pInterface)
                    pInterface->WarpToLocation(warpLoc, eulerAngles);
                }
              }
              fDistance = 0.0f;
            }
            fRemaining = 1.0f - fNodeParameter;
            uiNodeIndex = uiNextIndex;
          }
        }
      } else {
        eState = kFailed;
        eResult = kContinue;
      }
    }
  }
  return eResult;
}
