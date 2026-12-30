// src/f4staging/f4blk_142540000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142540250
namespace f4m_142540250 {
// src: PC_PDB_2019 0x142540250
// MovementAgentPathFollowerFlight::SetNewPath (BSPathfinding/MovementAgentPathFollowerFlight.cpp): takes a new
// pathing request and solution under the agent's write lock, restarts the path following, and measures the
// solution up to the node at the request's goal.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 result;
        result.x = x - pt.x;
        result.y = y - pt.y;
        result.z = z - pt.z;
        return result;
    }
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;     // 00
    volatile long iLockCount;        // 04
};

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
class IMovementControllerAgentInterface
{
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
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void GetPathingSpace(BSTSmartPointer<BSPathingSpace>& arSpace);
};

// src: PC_PDB_2019 (MovementAgent, reduced)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    IMovementControllerAgentInterface* pController;     // 10
};

// src: PC_PDB_2019 (movement interfaces, reduced)
class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); };
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
    virtual void Unk01();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                            const BSTSmartPointer<BSPathingSolution>& aspSolution) = 0;
};
class IMovementHandlerAgent { public: virtual ~IMovementHandlerAgent(); };
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing(); };
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight(); };

// src: PC_PDB_2019 (BSBezierCurve: four control points)
class BSBezierCurve
{
public:
    NiPoint3 kPoints[4];
};

class IMovementControllerRegisterInterface;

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
        BSTSmartPointer<BSPathingSpace> spSpace;
        pController->GetPathingSpace(spSpace);
        spRequest->spSpace = spSpace;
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
}   // namespace f4m_142540250

// @f4 0x142540550
namespace f4m_142540550 {
namespace MovementUtils {
float CalcTimeDeltaAdjustedGain(float, float);
float InterpolateValue(float, float, float);
void InterpolateVector(const NiPoint3 &, const NiPoint3 &, float, NiPoint3 &);
} // namespace MovementUtils
struct MovementHandlerUpdateDataSmallDelta {
  char obstaclesAndMovement[0xc4];
  float fTimeDelta;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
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
class BSIntrusiveRefCounted {
public:
  unsigned uiRefCount;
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
class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  virtual float GetMaxSpeed() const;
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
class IMovementSetState {
public:
  virtual ~IMovementSetState();
};
class IMovementQueryState {
public:
  virtual ~IMovementQueryState();
};
class IMovementPlannerAgent {
public:
  virtual ~IMovementPlannerAgent();
};
class IMovementPathManagerAgent {
public:
  virtual ~IMovementPathManagerAgent();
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
class IMovementQueryFlight {
public:
  virtual ~IMovementQueryFlight();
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
extern float DAT_1438a9d68, DAT_1438a9d50, DAT_1438a9d80, DAT_1438a9d98,
    DAT_1438a9db0;
inline float Distance(const NiPoint3 &a, const NiPoint3 &b) {
  float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
  return sqrtf(x * x + y * y + z * z);
}
// src: PC_PDB_2019 0x142540550
void MovementAgentPathFollowerFlight::UpdateSmallDelta(
    MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  if (spRequest) {
    bool stopAtGoal = ShouldStopAtGoal();
    if ((State.ePathFollowerState == 2 || State.ePathFollowerState == 3) &&
        stopAtGoal) {
      NiPoint3 currentLocation, loc;
      pMovementState->DoGetLocation(currentLocation);
      const NiPoint3 &goal = spRequest->Goal.Location.Location;
      float fdistToGoal = Distance(goal, currentLocation);
      if (fdistToGoal > 1.0f) {
        float gain = MovementUtils::CalcTimeDeltaAdjustedGain(
            DAT_1438a9d68, arUpdateData.rUpdateData.fTimeDelta);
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
      float gain = DAT_1438a9d50;
      if (stopAtGoal) {
        float fdistToGoal = 0;
        if (GetDistanceToCurrentGoal(fdistToGoal) &&
            fdistToGoal < DAT_1438a9d80) {
          target = minSpeed * DAT_1438a9d98;
          gain = DAT_1438a9db0;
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
}   // namespace f4m_142540550

// @f4 0x142540c70
namespace f4m_142540c70 {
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
void FUN_141cf7c40(const FlightCurve*, float, NiPoint3&);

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
        NiPoint3 sample;
        FUN_141cf7c40(&curve, parameter, sample);
        const float startDistance = path->nodes[result].position.HorizontalDistance(sample);
        for (uint32_t i = currentNode + 1; i <= endNode && i < path->nodes.size; ++i) {
            if (path->nodes[i].position.HorizontalDistance(sample) < startDistance)
                result = i;
        }
    }
    return result;
}
}   // namespace f4m_142540c70
