// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "IMovementState.h"
#include "NiPoint3A.h"
#include <float.h>
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryFlight.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementQueryState.h"
#include "shared/IMovementSetState.h"
#include "shared/MovementPlannerUpdateDataSmallDelta.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/BSBezierCurve.h"
#include "types/MovementHandlerUpdateDataSmallDelta.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingRequest.h"
#include "types/BSPathingNode.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingSolution.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementAgentPathFollowerFlight.h"

// @f4 0x142540250  bspathfinding/MovementAgentPathFollowerFlight.cpp:277
namespace ns_MovementAgentPathFollowerFlight_SetNewPath {
// src: PC_PDB_2019 0x142540250
// MovementAgentPathFollowerFlight::SetNewPath (BSPathfinding/MovementAgentPathFollowerFlight.cpp): takes a new
// pathing request and solution under the agent's write lock, restarts the path following, and measures the
// solution up to the node at the request's goal.



// src: PC_PDB_2019 (BSAutoWriteLock: write-locks a non-null lock for its scope)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted with a virtual destructor)
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long uiRefCount;   // 08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        T* pNew = arPtr.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: reasoned (the pathing space a request is searched in)
class BSPathingSpace : public BSIntrusiveRefCounted
{
};

// src: PC_PDB_2019 (BSPathingRequest, reduced)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    char m_unk10[0x48];
    NiPoint3 kGoalLocation;                       // 58
    char m_unk64[0x9c];
    BSTSmartPointer<BSPathingSpace> spSpace;       // 100
};

// src: PC_PDB_2019 (BSPathingSolution node, 0x48 bytes, reduced)
struct BSPathingNode
{
    NiPoint3 kLocation;          // 00
    char m_unk0c[0x3c];
};

// src: PC_PDB_2019 (BSPathingSolution, reduced)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    char m_unk10[0x80];
    // BSTArray<BSPathingNode> of the path nodes
    BSTArrayHeapAllocator kNodeStorage;     // 90
    BSTArrayBase kNodeArray;                // a0

    BSPathingNode* GetNodes() const { return static_cast<BSPathingNode*>(kNodeStorage.data); }
    unsigned int GetNodeCount() const { return kNodeArray.size; }
};

template <>
const BSTSmartPointer<BSPathingSolution>& BSTSmartPointer<BSPathingSolution>::operator=(const BSTSmartPointer<BSPathingSolution>& arPtr);

// src: reasoned (the controller a movement agent belongs to, reduced)
class IMovementState
{
public:
    virtual void Unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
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
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void GetPathingSpace(BSTSmartPointer<BSPathingSpace>& arSpace);
};

// src: PC_PDB_2019 (MovementAgent, reduced)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    IMovementState* pController;     // 10
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution>& aspSolution) = 0;
};



// src: PC_PDB_2019 (MovementAgentPathFollowerFlight, reduced)
class MovementAgentPathFollowerFlight : public MovementAgent, public IMovementSetState, public IMovementQueryState,
                                        public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                        public IMovementHandlerAgent, public IMovementQueryPathFollowing,
                                        public IMovementQueryFlight
{
public:
    // src: PC_PDB_2019 (MovementAgentPathFollowerFlight::StateData)
    struct StateData
    {
        unsigned int eState;      // 00
        unsigned int uiFlags;     // 04
    };

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution>& aspSolution) throw();

    StateData State;                                     // 50
    BSTSmartPointer<BSPathingRequest> spRequest;         // 58
    BSTSmartPointer<BSPathingSolution> spPath;           // 60
    float fApproximateSolutionDistance;                  // 68
    float fSolutionDistanceTraveled;                     // 6c
    unsigned int uiCurPathNodeIndex;                     // 70
    unsigned int uiLastPathNodeIndex;                    // 74
    BSBezierCurve Curve;                                 // 78
    unsigned int MyID;                                   // a8
    IMovementControllerRegisterInterface* pRegisterInterface;   // b0
    BSReadWriteLock Lock;                                // b8
};

void MovementAgentPathFollowerFlight::SetNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                                 const BSTSmartPointer<BSPathingSolution>& aspSolution) throw()
{
    BSAutoWriteLock lock(&Lock);

    spRequest = aspRequest;
    spPath = aspSolution;

    if (!spRequest->spSpace)
    {
        BSTSmartPointer<BSPathingSpace> spmovementParameters;
        pController->GetPathingSpace(spmovementParameters);
        spRequest->spSpace = spmovementParameters;
    }

    fSolutionDistanceTraveled = 0.0f;
    uiCurPathNodeIndex = 0;
    State.eState = 1;
    State.uiFlags = 0;
    fApproximateSolutionDistance = 0.0f;

    if (spRequest && spPath)
    {
        bool bMeasuring = spPath->GetNodeCount() > 1;
        for (unsigned int i = 0; i < spPath->GetNodeCount() - 1 && bMeasuring; ++i)
        {
            NiPoint3 kFrom = spPath->GetNodes()[i].kLocation;
            NiPoint3 kTo = spPath->GetNodes()[i + 1].kLocation;
            fApproximateSolutionDistance += (kFrom - kTo).Length();
            if (kTo == spRequest->kGoalLocation)
                bMeasuring = false;
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerFlight_SetNewPath

// @f4 0x142540550  bspathfinding/MovementAgentPathFollowerFlight.cpp:793
namespace ns_MovementAgentPathFollowerFlight_UpdateSmallDelta_MovementHandlerAgentUpdateDataSmallDelta {
namespace MovementUtils {
float CalcTimeDeltaAdjustedGain(float, float);
float InterpolateValue(float, float, float);
void InterpolateVector(const NiPoint3 &, const NiPoint3 &, float, NiPoint3 &);
} // namespace MovementUtils
struct MovementData {
  NiPoint3A MovementRotation, RotationSpeed;
  float fMovementSpeed;
};
struct MovementHandlerOutputDataSmallDelta : public MovementData {
  float fTimeDelta;
};
struct MovementHandlerAgentUpdateDataSmallDelta {
  MovementHandlerUpdateDataSmallDelta &rUpdateData;
  MovementHandlerOutputDataSmallDelta &rOutputDataSoFar;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  float QNormalizedSpeedAtGoal() const { return fNormalizedSpeedAtGoal; }
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetEulerAngles(NiPoint3 &) const;
  virtual float DoGetMovementSpeed() const;
  float GetMinSpeed() const;
  float GetMaxSpeed() const;
  float DenormalizeSpeed(float) const;
};
class BSPathingRequest {
public:
  char requestStart[0x48];
  BSPathingGoal Goal;
  char restrictionsAndAttributes[0x68];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  float QNormalizedSpeedAtGoal() const { return Goal.QNormalizedSpeedAtGoal(); }
};
class MovementAgent : public BSIntrusiveRefCounted {
public:
  virtual ~MovementAgent();
  const IMovementState *pMovementState;
};
class IMovementHandlerAgent {
public:
  virtual ~IMovementHandlerAgent();
  virtual const class BSFixedString &GetHandlerAgentType() const;
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &) = 0;
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual bool QLastGoalReached() const;
  virtual bool QLastPathInterrupted() const;
  virtual float QCurrentPathParameter() const;
  virtual bool IsPathing() const;
  virtual bool IsMoving() const;
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<class BSPathingSolution> &) const;
  virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const;
  virtual bool GetDistanceToCurrentGoal(float &) const;
};
class MovementAgentPathFollowerFlight : public MovementAgent,
                                        public IMovementSetState,
                                        public IMovementQueryState,
                                        public IMovementPlannerAgent,
                                        public IMovementPathManagerAgent,
                                        public IMovementHandlerAgent,
                                        public IMovementQueryPathFollowing,
                                        public IMovementQueryFlight {
public:
  struct StateData {
    int ePathFollowerState;
    float fCurveDistanceTraveled;
  } State;
  BSTSmartPointer<BSPathingRequest> spRequest;
  bool ShouldStopAtGoal() const {
    if (!spRequest || spRequest->QNormalizedSpeedAtGoal() != 0.0f)
      return false;
    return true;
  }

private:
  bool GetApproachingFaceGoal() const;

public:
  void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
};
extern float fFlightTweenGainC_uValue_str, fFlightSpeedGainC_uValue_str, fFlightDistToStopGoalForEaseInC_uValue_str, fFlightStopGoalEaseInScaleC_uValue_str,
    fFlightStopGoalEaseInGainC_uValue_str;
inline float Distance(const NiPoint3 &a, const NiPoint3 &b) {
  float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
  return sqrtf(x * x + y * y + z * z);
}
// src: PC_PDB_2019 0x142540550
void MovementAgentPathFollowerFlight::UpdateSmallDelta(
    MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  if (spRequest) {
    bool stopAtGoal = ShouldStopAtGoal();
    if ((State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE || State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE) &&
        stopAtGoal) {
      NiPoint3 currentLocation, loc;
      pMovementState->DoGetLocation(currentLocation);
      const NiPoint3 &goal = spRequest->Goal.Location.Location;
      float fdistToGoal = Distance(goal, currentLocation);
      if (fdistToGoal > 1.0f) {
        float gain = MovementUtils::CalcTimeDeltaAdjustedGain(
            fFlightTweenGainC_uValue_str, arUpdateData.rUpdateData.fTimeDelta);
        MovementUtils::InterpolateVector(currentLocation, goal, gain, loc);
        fdistToGoal = Distance(loc, currentLocation);
      }
      arUpdateData.rOutputDataSoFar.fMovementSpeed =
          fdistToGoal / arUpdateData.rUpdateData.fTimeDelta;
    } else {
      float speed = pMovementState->DoGetMovementSpeed();
      float minSpeed = pMovementState->GetMinSpeed();
      float target;
      if (spRequest->spDefaultParameters) {
        const IMovementState *state = pMovementState;
        target = state->DenormalizeSpeed(
            spRequest->spDefaultParameters->GetMaxSpeed());
      } else {
        target = pMovementState->GetMaxSpeed();
      }
      if (GetApproachingFaceGoal())
        target = minSpeed;
      float gain = fFlightSpeedGainC_uValue_str;
      if (stopAtGoal) {
        float fdistToGoal = 0;
        if (GetDistanceToCurrentGoal(fdistToGoal) &&
            fdistToGoal < fFlightDistToStopGoalForEaseInC_uValue_str) {
          target = minSpeed * fFlightStopGoalEaseInScaleC_uValue_str;
          gain = fFlightStopGoalEaseInGainC_uValue_str;
        }
      }
      gain = MovementUtils::CalcTimeDeltaAdjustedGain(
          gain, arUpdateData.rUpdateData.fTimeDelta);
      arUpdateData.rOutputDataSoFar.fMovementSpeed =
          MovementUtils::InterpolateValue(speed, target, gain);
    }
  } else {
    arUpdateData.rOutputDataSoFar.fMovementSpeed =
        pMovementState->DoGetMovementSpeed();
  }
}
}   // namespace ns_MovementAgentPathFollowerFlight_UpdateSmallDelta_MovementHandlerAgentUpdateDataSmallDelta

// @f4 0x142540c70  bspathfinding/MovementAgentPathFollowerFlight.cpp:562
namespace ns_MovementAgentPathFollowerFlight_GetLastNodeIndex {
struct NiPoint3 {
    float x, y, z;
    float HorizontalDistance(const NiPoint3& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        return sqrtf(dx * dx + dy * dy);
    }
};

struct FlightPathNode {
    NiPoint3 position;
    uint8_t nodeState[0x3c];
};

template <class T>
struct FlightArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

struct FlightPath {
    uint8_t pathState[0x90];
    FlightArray<FlightPathNode> nodes;
};
struct CurveSample { NiPoint3 point; float parameter; };
struct FlightCurve {
    FlightArray<NiPoint3> controlPoints;
    FlightArray<CurveSample> samples;
};
void BSBezierCurve_GetPositionAtDistance(const FlightCurve*, float, NiPoint3&);

struct MovementAgentPathFollowerFlight {
    uint8_t agentState[0x14];
    float parameter;
    uint64_t unknown18;
    FlightPath* path;
    uint64_t unknown28;
    uint32_t endNode, currentNode;
    FlightCurve curve;
    uint32_t FindLastCloserNode() const;
};

// src: MovementAgentPathFollowerFlight RTTI, slot 24 compares horizontal
// distances from the current curve sample against the starting node's distance.
uint32_t MovementAgentPathFollowerFlight::FindLastCloserNode() const
{
    uint32_t result = currentNode;
    if (path && path->nodes.size > 0 && curve.samples.size > 0) {
        NiPoint3 curvePos;
        BSBezierCurve_GetPositionAtDistance(&curve, parameter, curvePos);
        const float startDistance = path->nodes[result].position.HorizontalDistance(curvePos);
        for (uint32_t i = currentNode + 1; i <= endNode && i < path->nodes.size; ++i) {
            if (path->nodes[i].position.HorizontalDistance(curvePos) < startDistance)
                result = i;
        }
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerFlight_GetLastNodeIndex

// @f4 0x142541070  bspathfinding/MovementAgentPathFollowerFlight.cpp:892
class Timer {
public:
    virtual void Unk00();
    virtual float GetTime();
};

struct Target {
    uint8_t unk00[0x83];
    uint8_t stateFlags;
    uint8_t unk84[0xc];
    float weight;
    uint8_t unk94[0x6c];
    Timer* timer;
};

class Gauge {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool GetValue(float* value);
};

struct Controller {
    uint64_t unk00;
    uint64_t unk08;
    void* clock;
    uint8_t unk18[0x28];
    Gauge gauge;
    uint64_t unk48;
    uint32_t state;
    uint8_t unk54[4];
    Target* target;
    uint8_t unk60[0x60];
    uint8_t queue[8];
};

bool BSPathingFaceTarget_HasFaceTarget(void* queue);
float IMovementState_GetMaxSpeed(void* clock);
float IMovementState_DenormalizeSpeed(void* clock, float time);
extern const float fFlightPathFaceTargetDistScaleC_uValue_str;

// True when the target is locked or idle and either the controller is in state 2 or 3,
// or its gauge reads below the scaled elapsed time.
bool MovementAgentPathFollowerFlight_GetApproachingFaceGoal(Controller* controller) {
    bool locked = controller->target && (controller->target->stateFlags & 0xc) == 4;
    bool idle = controller->target && controller->target->weight == 0.0f && BSPathingFaceTarget_HasFaceTarget(controller->queue);
    if (!locked && !idle) {
        return false;
    }
    float elapsed;
    if (controller->target && controller->target->timer) {
        void* clock = controller->clock;
        elapsed = IMovementState_DenormalizeSpeed(clock, controller->target->timer->GetTime());
    } else {
        elapsed = IMovementState_GetMaxSpeed(controller->clock);
    }
    float limit = fFlightPathFaceTargetDistScaleC_uValue_str * elapsed;
    float value = 0.0f;
    if (controller->state - 2 <= 1 || (controller->gauge.GetValue(&value) && value < limit)) {
        return true;
    }
    return false;
}

// @f4 0x142541490  bspathfinding/MovementAgentPathFollowerFlight.cpp:998
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerFlight_ProcessUpdate {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// The movement queries take output vectors in slots 3, 4, 8 and 29.
// Slot 5 returns the speed as a float.
struct StateMethods {
  void *base[3];
  void (*GetPosition)(const IMovementState *, NiPoint3 &);
  void (*GetAngles)(const IMovementState *, NiPoint3 &);
  float (*GetSpeed)(const IMovementState *);
  void *otherSpeed[2];
  void (*GetLastRotationSpeed)(const IMovementState *, NiPoint3 &);
  void *speedQueries[20];
  void (*GetMaxAngles)(const IMovementState *, NiPoint3 &);
};
static inline const StateMethods *Queries(const IMovementState *state) {
  return *reinterpret_cast<const StateMethods *const *>(state);
}

class BSBezierCurve {
public:
  BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
  BSTArray<float, BSTArrayHeapAllocator> SamplesA;
  float QApproximateLength() const;
  void GetTangentAtDistance(float afDistance, NiPoint3 &arTangent) const;
  bool EndsAt(const NiPoint3 &point) const {
    unsigned count = PointsA.size;
    return count &&
           static_cast<const NiPoint3 *>(PointsA.data)[count - 1] == point;
  }
};






class __declspec(align(16)) MovementVector {
public:
  NiPoint3A EulerAngles;
  float fSpeed;
  MovementVector() {}
  MovementVector(const NiPoint3 &direction, float speed) : fSpeed(speed) {
    EulerAngles.x = -atan2f(direction.z, direction.XYLength());
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(direction.x, direction.y);
  }
  MovementVector &operator=(const MovementVector &v) {
    _mm_store_ps(&EulerAngles.x, _mm_load_ps(&v.EulerAngles.x));
    fSpeed = v.fSpeed;
    return *this;
  }
};

template <class T> struct WeightedModifier {
  float fWeight;
  T Value;
  WeightedModifier(const T &value, float weight) { Set(value, weight); }
  void Set(const T &v, float weight = 1.0f) {
    fWeight = weight;
    Value = v;
  }
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
};

class MovementAgentPathFollowerFlight {
public:
  void *base[2];
  const IMovementState *pMovementState;
  void *interfaces[7];
  struct StateData {
    unsigned ePathFollowerState;
    float fCurveDistanceTraveled;
  } State;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  float fApproximateSolutionDistance, fSolutionDistanceTraveled;
  unsigned uiCurPathNodeIndex, uiLastPathNodeIndex;
  BSBezierCurve Curve;
  unsigned MyID;
  class IMovementControllerRegisterInterface *pRegisterInterface;
  BSReadWriteLock Lock;
  BSPathingFaceTarget CurrentFaceTarget;

private:
  void NextCurve(const NiPoint3 &arMovementLocation, const NiPoint3 &);
  bool GetApproachingFaceGoal() const;
  void ProcessUpdate(const MovementPlannerUpdateDataSmallDelta &,
                     MovementPlannerAgentReturnDataSmallDelta &);
};

extern float fFlightBankScaleC_uValue_str;
// Direct state calls take the movement state first, outside the query table.
// GetDirectionVector writes the direction through its second argument.
extern void IMovementState_GetDirectionVector(const IMovementState *self, NiPoint3 &arRetVector,
                          bool abHeadingOnly);
// NormalizeSpeed returns a scalar for the translation vector.
extern float IMovementState_NormalizeSpeed(const IMovementState *self, float afSpeed);
// CanStrafe controls whether to check the face target.
extern bool IMovementState_CanStrafe(const IMovementState *self);
// IsAtGoalAngle compares the current heading with the requested heading.
extern bool IsAtGoalAngle(float aAngle, float aGoal);

namespace MovementUtils {
float ComputePitchFromVector(const NiPoint3 &aVector);
float ComputeHeadingFromVector(const NiPoint3 &aVector);
} // namespace MovementUtils

static inline float Clamp(float value, float minimum, float maximum) {
  if (value > maximum)
    value = maximum;
  else if (value < minimum)
    value = minimum;
  return value;
}
// src: PC_PDB_2019 0x142541490
void MovementAgentPathFollowerFlight::ProcessUpdate(
    const MovementPlannerUpdateDataSmallDelta &arUpdateData,
    MovementPlannerAgentReturnDataSmallDelta &arRetData) {
  const float speed = Queries(pMovementState)->GetSpeed(pMovementState);
  NiPoint3 movementDirection;
  IMovementState_GetDirectionVector(pMovementState, movementDirection, false);
  const bool lastCurve =
      (State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE || State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE) ||
      (spRequest && Curve.EndsAt(spRequest->Goal.Location.Location));
  NiPoint3 targetAngles;
  Queries(pMovementState)->GetAngles(pMovementState, targetAngles);
  float goalAngle;
  bool faceGoal;
  if (!CurrentFaceTarget.HasFaceTarget() && spRequest &&
      (spRequest->Goal.Location.uiClientData & 12) == 4) {
    faceGoal = true;
    const BSPathingGoal &goal = spRequest->Goal;
    goalAngle = goal.GetZAngle(goal.Location.Location, FLT_MAX);
  } else {
    faceGoal = false;
    goalAngle = 0.0f;
  }
  if (spPath) {
    NiPoint3 currentLocation;
    Queries(pMovementState)->GetPosition(pMovementState, currentLocation);
    if (spPath->CurrentPathingNodes.size == 2 &&
        spRequest->Start.Location.Location ==
            spRequest->Goal.Location.Location) {
      State.ePathFollowerState = ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE;
      return;
    }
    if ((State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE || State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE) &&
        spRequest && spRequest->Goal.fNormalizedSpeedAtGoal == 0.0f) {
      movementDirection = spRequest->Goal.Location.Location - currentLocation;
      movementDirection.Unitize();
      if (State.ePathFollowerState == ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE &&
          IsAtGoalAngle(targetAngles.z, goalAngle))
        State.ePathFollowerState = ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE;
    } else if (speed != 0.0f) {
      float delta = speed * arUpdateData.fTimeDelta;
      float distance = State.fCurveDistanceTraveled + delta;
      State.fCurveDistanceTraveled = distance;
      if (distance >= Curve.QApproximateLength() || !uiCurPathNodeIndex) {
        if (lastCurve && uiCurPathNodeIndex > 0) {
          if (faceGoal && !IsAtGoalAngle(targetAngles.z, goalAngle))
            State.ePathFollowerState = ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE;
          else
            State.ePathFollowerState = ::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE;
        }
        State.fCurveDistanceTraveled = distance - delta;
        NextCurve(currentLocation, movementDirection);
        State.fCurveDistanceTraveled += delta;
      }
      Curve.GetTangentAtDistance(State.fCurveDistanceTraveled,
                                 movementDirection);
      movementDirection.Unitize();
      targetAngles.x =
          -MovementUtils::ComputePitchFromVector(movementDirection);
      targetAngles.z =
          MovementUtils::ComputeHeadingFromVector(movementDirection);
    }
  }
  arRetData.Translation = WeightedModifier<MovementVector>(
      MovementVector(movementDirection, IMovementState_NormalizeSpeed(pMovementState, speed)),
      1.0f);
  bool useBank = true;
  if (IMovementState_CanStrafe(pMovementState) || GetApproachingFaceGoal()) {
    if (CurrentFaceTarget.HasFaceTarget()) {
      targetAngles.x = targetAngles.y = 0;
      CurrentFaceTarget.ComputeTargetAngle(*pMovementState, targetAngles);
      useBank = false;
    } else if (faceGoal) {
      targetAngles = NiPoint3(0, 0, goalAngle);
      useBank = false;
    }
  }
  {
    NiPoint3 lastRotationSpeed;
    if (useBank) {
      Queries(pMovementState)
          ->GetLastRotationSpeed(pMovementState, lastRotationSpeed);
      targetAngles.y = -(lastRotationSpeed.z * fFlightBankScaleC_uValue_str);
    }
    NiPoint3 maxAngles;
    Queries(pMovementState)->GetMaxAngles(pMovementState, maxAngles);
    targetAngles.x = Clamp(targetAngles.x, -maxAngles.x, maxAngles.x);
    targetAngles.y = Clamp(targetAngles.y, -maxAngles.y, maxAngles.y);
    arRetData.Angle.Set(targetAngles);
  }
}
}   // namespace ns_MovementAgentPathFollowerFlight_ProcessUpdate
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142541e70  bspathfinding/MovementAgentPathFollowerFlight.cpp:62
extern float DEG_360_MovementAgentPathFollowerFlight;
extern float AtGoalAngleDeltaC;
float fmodf_2(float, float);

bool IsAtGoalAngle(float aAngle,float aGoal)
{
    float _Y;

    _Y = DEG_360_MovementAgentPathFollowerFlight;
    if (DEG_360_MovementAgentPathFollowerFlight >= 0.0f) {
        if (!(aAngle <= DEG_360_MovementAgentPathFollowerFlight)) {
            aAngle = fmodf_2(aAngle,DEG_360_MovementAgentPathFollowerFlight);
        }
        else {
            if (aAngle < 0.0f) {
                aAngle = fmodf_2(aAngle,DEG_360_MovementAgentPathFollowerFlight);
                aAngle = aAngle + _Y;
            }
        }
        if (0.0f <= _Y) {
            if (!(aGoal <= _Y)) {
                aGoal = fmodf_2(aGoal,_Y);
            }
            else {
                if (aGoal < 0.0f) {
                    aGoal = fmodf_2(aGoal,_Y);
                    aGoal = aGoal + _Y;
                }
            }
        }
    }
    return fabs(aGoal - aAngle) < AtGoalAngleDeltaC;
}
