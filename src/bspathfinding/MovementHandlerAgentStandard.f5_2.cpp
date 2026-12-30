// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <DirectXMath.h>
#include "types/MovementMessage.h"
#include "enums/MovementLargeDelta.h"

// @f4 0x142551650  bspathfinding/MovementHandlerAgentStandard.cpp:305
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// MovementHandlerAgentStandard::UpdateSmallDelta: one small time step of the standard movement handler.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142551650 (function, parameter and local names, class layouts)

extern float fMaxAngleToCrossBlendS_uValue_str;     // forward snap angle in degrees
extern float DEG_TO_RAD_MovementHandlerAgentStandard;     // DEG_TO_RAD
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard;     // fMaxAngleToConsiderForwardC
extern bool bAttemptTurnToRunAnimationsS_uValue_str;
extern bool bAttemptMovementTransitionAnimationsS_uValue_str;
extern const unsigned int IMovementQueryPathingState_TypeString;
extern const unsigned int IMovementQueryDeltas_TypeString;
extern const unsigned int IMovementMotionDrivenControl_TypeString;
extern const unsigned int IMovementQueryPathFollowing_TypeString;
extern const unsigned int IMovementMessageInterface_TypeString;
class MovementVector;

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
    void DampenMovementVector(const MovementVector& arCurrent, const MovementVector& arDesired, float afMaxAcceleration, float afMaxDeceleration, const NiPoint3& arMaxRotationalVelocity, float afTimeDelta, MovementVector& arResult);
    bool ComputeSpeedForDistanceAndTargetSpeed(float afMaxAcceleration, float afMaxDeceleration, float afCurrentSpeed, float afTargetSpeed, float afDistance, float& arfTime, float& arfSpeed, bool abClamp);
    bool EstimateTransitionDistance(float afCurrentSpeed, float afDesiredSpeed, float afMaxAcceleration, float afMaxDeceleration, float& arfTransitionDistance, float& arfTransitionTime);
}


extern float fMaxAngleToConsiderFacingAndDirectionAlignedS_uValue_str;     // angle epsilon in degrees
// Q14: the right angle is a zero-initialized global (DEG_90_MovementHandlerAgentStandard) set by a dynamic initializer; here a unit-local copy
static const float DEG_90_MovementHandlerAgentStandard = 90.0f * DEG_TO_RAD_MovementHandlerAgentStandard;
extern float DEG_180_MovementHandlerAgentStandard;     // DEG_180
extern unsigned int IMovementQueryState_TypeString;

// gamebryo/corelibs/nimain/nimath.h
static const float NI_PI = 3.1415927f;
static const float NI_INFINITY = FLT_MAX;

// the speed below which an actor counts as standing still
static const float fMinMovingSpeed = 5.0f;

// wraps a value into the range from afMin to afMax
inline void BSWrapValue(float& arfValue, float afMin, float afMax)
{
    if (arfValue > afMax)
        arfValue = fmodf(arfValue - afMin, afMax - afMin) + afMin;
    else if (arfValue < afMin)
        arfValue = fmodf(arfValue - afMin, afMax - afMin) + afMax;
}

// @f4-second-body 0x140f4d0b0
inline void MovementUtils::WrapEulerAngleVector(NiPoint3A& arAngles)
{
    BSWrapValue(arAngles.x, -NI_PI, NI_PI);
    BSWrapValue(arAngles.y, -NI_PI, NI_PI);
    BSWrapValue(arAngles.z, -NI_PI, NI_PI);
}

// Q14: the engine's inline wrap of an angle into minus pi to pi, then its magnitude
inline float BSAngleWrapAndAbs(float afAngle)
{
    if (afAngle > NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) - NI_PI;
    else if (afAngle < -NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) + NI_PI;
    return fabsf(afAngle);
}

// src: PC_PDB_2019 `anonymous namespace'::DampenFacingVelocity
void DampenFacingVelocity_float(float afCurrentVelocity, float afAngleToTarget, float afTimeDelta, float afMinVelocity, float afMaxVelocity, float afAcceleration, float& arfResult);

// src: PC_PDB_2019 (MovementVector: euler angles and speed, 0x20 bytes; the aligned angle makes it 16-byte aligned)
class __declspec(align(16)) MovementVector
{
public:
    MovementVector() {}
    MovementVector(const NiPoint3& arEulerAngles, float afSpeed) { fSpeed = afSpeed; EulerAngles = arEulerAngles; }
    // Q14: the angles are copied with the aligned load and store intrinsics
    MovementVector& operator=(const MovementVector& arOther)
    {
        _mm_store_ps(&EulerAngles.x, _mm_load_ps(&arOther.EulerAngles.x));
        fSpeed = arOther.fSpeed;
        return *this;
    }

    // Q14: the direction scaled by the speed, zero when not moving
    void GetVector(NiPoint3& arVector) const
    {
        if (fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(EulerAngles, arVector);
            arVector *= fSpeed;
        }
        else
        {
            arVector = NiPoint3::ZERO;
        }
    }

    float GetSpeed() const { return fSpeed; }

    NiPoint3A EulerAngles;
    float fSpeed;
};

namespace
{
    // @f4-second-body 0x1425539c0
    bool ShouldReduceSpeedForRemainingDistanceToGoal(float afSpeedAtGoal, float afDistanceToGoal, float afTimeDelta, bool abSoftGoalRadius, const MovementVector& arDesiredMovement, float afAcceleration)
    {
        if (afDistanceToGoal <= 0.0f && afSpeedAtGoal < fMinMovingSpeed)
            return true;
        if (!abSoftGoalRadius && afSpeedAtGoal < fMinMovingSpeed)
            afSpeedAtGoal = fMinMovingSpeed;
        float fTime = 0.0f;
        float fSpeed = arDesiredMovement.fSpeed;
        float fRemainingDistance = afDistanceToGoal - fSpeed * afTimeDelta;
        if (!(fRemainingDistance > 0.0f))
            fRemainingDistance = 0.0f;
        MovementUtils::ComputeSpeedForDistanceAndTargetSpeed(afAcceleration, afAcceleration, fSpeed, afSpeedAtGoal, fRemainingDistance, fTime, fSpeed, true);
        if ((arDesiredMovement.fSpeed > afSpeedAtGoal && arDesiredMovement.fSpeed > fSpeed)
            || (arDesiredMovement.fSpeed < afSpeedAtGoal && arDesiredMovement.fSpeed < fSpeed))
            return true;
        return false;
    }
}

// the reference-counted base of objects with a virtual destructor (the count follows the vtable)
class BSRefCountedObject : public BSIntrusiveRefCounted
{
public:
    virtual ~BSRefCountedObject() {}
    // Q14: the last release runs the virtual deleting destructor
    void DeleteThis() { delete this; }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Release(T* apObject) { if (apObject && apObject->DecRef() == 0) apObject->DeleteThis(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager::Release(pPtr); }

    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;   // 0x0
};

class IMovementParameters : public BSRefCountedObject
{
public:
    virtual float GetSpeed() const;   // +0x8
};

class BSPathingRequest : public BSRefCountedObject
{
public:
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t Start_Location_pNavMesh;   // 0x20
    uint64_t Start_Location_pNavMeshes;   // 0x28
    uint64_t Start_Location_spCell_pPtr;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t Goal_Location_pNavMesh;   // 0x68
    uint64_t Goal_Location_pNavMeshes;   // 0x70
    uint64_t Goal_Location_spCell_pPtr;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    float fSpeed;   // 0x90
    uint32_t unk94;   // 0x94
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;   // 0x98
    uint64_t unka0;   // 0xa0
    uint64_t unka8;   // 0xa8
    uint64_t unkb0;   // 0xb0
    uint64_t unkb8;   // 0xb8
    uint64_t unkc0;   // 0xc0
    uint64_t unkc8;   // 0xc8
    uint64_t ActorAttributes_spLockData_pPtr;   // 0xd0
    uint64_t unkd8;   // 0xd8
    uint64_t unke0;   // 0xe0
    uint64_t unke8;   // 0xe8
    uint64_t unkf0;   // 0xf0
    uint64_t unkf8;   // 0xf8
    BSTSmartPointer<IMovementParameters> spDefaultParameters;   // 0x100
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    bool FindPointOnPath(float afStartParameter, float afDistance, bool abForward, float& arfParameter, NiPoint3A& arPoint, float afStep) const;
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    // Q14: the last release destroys the solution and frees it without a second null test
    void DeleteThis() { this->~BSPathingSolution(); operator delete(this); }
};

// bspathfinding/imovementstate.h (the shared header's slots carry no signatures yet)
struct IMovementState
{
    virtual ~IMovementState();                                           // +0x0
    virtual unsigned int DoGetNumericID() const = 0;                     // +0x8
    virtual void DoGetPathingLocation(void* apLocation) const = 0;       // +0x10
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;          // +0x18
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const = 0;         // +0x20
    virtual float DoGetMovementSpeed() const = 0;                        // +0x28
    virtual float DoGetAnimationSpeed() const = 0;                       // +0x30
    virtual float DoGetCurrentSpeed() const = 0;                         // +0x38
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const = 0;        // +0x40
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const = 0;  // +0x48
    virtual void DoSlot50() const = 0;
    virtual void DoSlot58() const = 0;
    virtual void DoSlot60() const = 0;
    virtual void DoSlot68() const = 0;
    virtual void DoSlot70() const = 0;
    virtual void DoSlot78() const = 0;
    virtual void DoSlot80() const = 0;
    virtual void DoSlot88() const = 0;
    virtual void DoSlot90() const = 0;
    virtual void DoSlot98() const = 0;
    virtual void DoSlotA0() const = 0;
    virtual void DoSlotA8() const = 0;
    virtual void DoSlotB0() const = 0;
    virtual void DoSlotB8() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual void DoSlotC8() const = 0;
    virtual void DoSlotD0() const = 0;
    virtual void DoSlotD8() const = 0;
    virtual bool DoShouldDecelerateToStop(float afSpeed, float& arfDistance) const = 0;   // +0xe0

    void GetLocation(NiPoint3& arLocation) const { DoGetLocation(arLocation); }
    void GetEulerAngles(NiPoint3& arAngles) const { DoGetEulerAngles(arAngles); }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    float GetAnimationSpeed() const { return DoGetAnimationSpeed(); }
    void GetRotationSpeed(NiPoint3& arSpeed) const { DoGetRotationSpeed(arSpeed); }
    void GetMovementRotation(NiPoint3& arRotation) const { DoGetMovementRotation(arRotation); }
    bool ShouldDecelerateToStop(float afSpeed, float& arfDistance) const { return DoShouldDecelerateToStop(afSpeed, arfDistance); }

    bool CanStrafe() const;
    bool CanMoveBackwards() const;
    bool CanMoveVertical() const;
    float DenormalizeSpeed(float afSpeed) const;
};


class MovementMessageFreezeDirection : public MovementMessage
{
public:
    MovementMessageFreezeDirection(unsigned int auiType, float afAngle);
    virtual ~MovementMessageFreezeDirection();

    unsigned int uiType;   // 0x10
    float fAngle;   // 0x14
};

// the movement controller's interfaces, looked up by their type descriptors
class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetPathingRequest(BSTSmartPointer<BSPathingRequest>& arspRequest) const;   // +0x8
    virtual bool GetPathingSolution(BSTSmartPointer<BSPathingSolution>& arspPath) const;    // +0x10
};

class IMovementQueryDeltas
{
public:
    virtual ~IMovementQueryDeltas();
    virtual float GetLastFrameSpeed() const;                       // +0x8
    virtual const NiPoint3& GetLastFrameMovement() const;          // +0x10
    virtual const NiPoint3& GetLastFrameAngularVelocity() const;   // +0x18
};

class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool GetAllowIdleTransitions() const;   // +0x20
    virtual void GetAnimationDriven();
    virtual bool GetRotateInPlace() const;          // +0x30
};

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached();  virtual void QLastPathInterrupted();  virtual void QCurrentPathParameter();  virtual void IsPathing();
    virtual void IsMoving();  virtual void GetCurrentRequest();  virtual void GetCurrentPath();  virtual void GetCurrentGoalAndRadius();
    virtual void GetDistanceToCurrentGoal();  virtual void HasCurrentGoalAngle();  virtual void CalculateAnticipatedLocation();  virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();  virtual void Slot70();  virtual void Slot78();
    virtual bool FindClosestPointOnPath(const NiPoint3A& arPosition, float& arfParameter, NiPoint3A& arClosestPoint, NiPoint3A& arClosestPointAhead);   // +0x80
    virtual void GetDistanceToParameter();  virtual void GetDistanceToStoppingPoint();  virtual void GetStoppingPoint();  virtual void GetNextAction();
    virtual void GetNumNodesRemaining();  virtual void GetNextNode();  virtual void GetLastNode();  virtual void GetLastNodeIndex();
    virtual void IterateOverNextNodes();  virtual void GetCurrentPathDirection();
    virtual unsigned int GetPathingMode() const;   // +0xd8
};

class IMovementMessageInterface
{
public:
    virtual ~IMovementMessageInterface();
    virtual void PostWarpToMessage();
    virtual void PostMessageA();
    virtual void PostMessage(const MovementMessage& arMessage);   // +0x18
};

class RegisteredInterfaceStandIn
{
public:
    virtual ~RegisteredInterfaceStandIn();
    virtual void Slot08();
    virtual bool Slot10();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Slot10();
    // Q14: the registered interface for a type descriptor; it returns the stand-in interface type,
    // so the other look-ups view the result as their interface with a reinterpret_cast
    virtual RegisteredInterfaceStandIn* Slot18(const unsigned int& arType);   // +0x18
};

namespace MovementLargeDelta
{
    struct CurrentState
    {
        CurrentState() : eFromSpeed(0), eFromDirection(0) {}
        CurrentState& operator=(const CurrentState& arOther) { eFromSpeed = arOther.eFromSpeed; eFromDirection = arOther.eFromDirection; return *this; }

        int eFromSpeed;       // 0x0
        int eFromDirection;   // 0x4
    };

    struct DesiredState
    {
        DesiredState() : eToSpeed(0), eToDirection(0) {}
        DesiredState& operator=(const DesiredState& arOther) { eToSpeed = arOther.eToSpeed; eToDirection = arOther.eToDirection; return *this; }
        void Clear();

        int eToSpeed;       // 0x0
        int eToDirection;   // 0x4
    };

    struct IdleSelectionData
    {

        CurrentState FromState;   // 0x0
        DesiredState ToState;     // 0x8
    };
}

// src: PC_PDB_2019 (0xe0 bytes; the obstacle data before the translation is not touched here)
struct MovementHandlerUpdateDataSmallDelta
{
    uint64_t MovingSphereObstacles_pScrapHeap;
    uint64_t MovingSphereObstacles_pHead;
    uint64_t MovingSphereObstacles_ppTail;
    uint64_t MovingSphereObstacles_pCurr;
    uint64_t MovingSphereObstacles_pAvail;
    uint64_t MovingSphereObstacles_pCurrAddPos;
    uint64_t MovingSphereObstacles_pCurrHeadPos;
    uint64_t unk38;
    uint64_t PolygonObstacles_pScrapHeap;
    uint64_t PolygonObstacles_pHead;
    uint64_t PolygonObstacles_ppTail;
    uint64_t PolygonObstacles_pCurr;
    uint64_t PolygonObstacles_pAvail;
    uint64_t PolygonObstacles_pCurrAddPos;
    uint64_t PolygonObstacles_pCurrHeadPos;
    uint64_t unk78;
    MovementVector Translation;            // 0x80
    NiPoint3 Angle;                        // 0xa0
    bool bValidGoalData;                   // 0xac
    float fPredictedGoalPathingDistance;   // 0xb0
    float fPredictedGoalSpeedAtGoal;       // 0xb4
    bool bPredictedGoalSoftGoalRadius;     // 0xb8
    bool bValidActionData;                 // 0xb9
    float fDistanceUntilAction;            // 0xbc
    float fRequestedSpeedAtAction;         // 0xc0
    float fTimeDelta;                      // 0xc4
    float fMaxAcceleration;                // 0xc8
    float fMaxDeceleration;                // 0xcc
    NiPoint3 MaxRotationSpeed;             // 0xd0
    float fAngleAcceleration;              // 0xdc
};

struct MovementHandlerOutputDataSmallDelta
{
    NiPoint3A Movement;          // 0x0
    NiPoint3A AngularVelocity;   // 0x10
    float fSpeed;                // 0x20
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;          // 0x0
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;     // 0x8
};

struct PathFollowerStateUpdateData
{
    PathFollowerStateUpdateData(const BSTSmartPointer<BSPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspPath, const IMovementState& arMovementState, IMovementControllerRegisterInterface* apRegisterInterface, const NiPoint3A& arCurrentPosition, float afCurrentParameter, float afDistanceToGoal, float afTimeDelta);
    ~PathFollowerStateUpdateData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t spRequest_pPtr;
    uint64_t spPath_pPtr;
    uint64_t rMovementState;
    uint64_t pRegisterInterface;
    uint64_t rCurrentPointOnPath;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class PathFollowerStateFollowPathToParameter
{
public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData& arData, NiPoint3A& arRetDirection);
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    IMovementState* pController;   // 0x10
};

class IMovementHandlerAgent
{
public:
    virtual ~IMovementHandlerAgent();
    virtual void GetHandlerAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) = 0;
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    uint64_t unk08;
};

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    struct StateData
    {
        MovementLargeDelta::IdleSelectionData Idle;      // 0x0
        NiPoint3A unk10;                                  // 0x10
        NiPoint3A unk20;                                  // 0x20
        NiPoint3A MomentumVectorRotationVelocity;         // 0x30
        int eState;                                       // 0x40
        bool bLastFrameNonAnimatedNoSpeedRotateTowardsDesired; // 0x44
        uint64_t unk48;
    };

    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

private:
    void UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta& arUpdateData, float afLastFrameSpeed, float afAnimationSpeed, float afSpeedToRequest, bool abAllowIdles, bool abRotateInPlace, const BSTSmartPointer<BSPathingRequest>& arspRequest);
    bool SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3& arLastFrameMovement_BS, const NiPoint3& arLastFrameAngularVelocity, const NiPoint3& arDesiredOrientation_BS, const NiPoint3& arDesiredMovementAngle_BS, const float& arfSpeed, bool abIgnoreDirection, MovementLargeDelta::IdleSelectionData& arIdleEnums);
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arfLastFrameSpeed, NiPoint3A& arLastFrameMovement_BS, NiPoint3A& arLastFrameAngularVelocity) const;
    void PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS);

    StateData State;                                          // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface; // 0x80
    uint64_t unk88;
};

// Q14: a 16-byte aligned point for the point locals; it stands in for the 16-byte alignment the shared NiPoint3A
// header does not declare (the game moves these values with aligned 16-byte loads and stores)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const NiPoint3A& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
    AlignedPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    AlignedPoint3A operator+(const NiPoint3& pt) const { return AlignedPoint3A(x + pt.x, y + pt.y, z + pt.z); }
    const AlignedPoint3A& operator=(const NiPoint3& pt) { NiPoint3A::operator=(pt); return *this; }
    const AlignedPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    const AlignedPoint3A& operator=(const __m128& kV) { NiPoint3A::operator=(kV); return *this; }
};


// Q14: the engine's DirectXMath division of an aligned point by a scalar (reciprocal times the point), assigned into a named result
inline AlignedPoint3A DividePoint(const NiPoint3A& arPoint, float afScalar)
{
    AlignedPoint3A result;
    result = DirectX::XMVectorMultiply(DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(afScalar)), arPoint);
    return result;
}

// Q14: the difference of two aligned points, assigned into a named result
inline AlignedPoint3A SubtractPoints(const NiPoint3A& arA, const NiPoint3A& arB)
{
    AlignedPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x)));
    return result;
}

// Q14: the same division in place
inline void DividePointInPlace(NiPoint3A& arPoint, float afScalar)
{
    arPoint = DirectX::XMVectorMultiply(DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(afScalar)), arPoint);
}


// Q14: the horizontal speed, zero when the movement points straight up or down
inline float GetXYSpeed(bool abCanMoveVertical, const NiPoint3& arEulerAngles, const NiPoint3& arVector, float afAngleEpsilon)
{
    if (abCanMoveVertical && DEG_90_MovementHandlerAgentStandard - fabsf(arEulerAngles.x) < afAngleEpsilon)
        return 0.0f;
    return arVector.XYLength();
}

// Q14: limit a change to plus or minus a maximum
inline float LimitChange(float afChange, float afMaxChange)
{
    if (afChange >= 0.0f)
    {
        if (afChange < afMaxChange)
            return afChange;
        return afMaxChange;
    }
    if (afChange > -afMaxChange)
        return afChange;
    return -afMaxChange;
}

// Q14: clamp into a range
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMax)
        return afMax;
    if (afValue < afMin)
        return afMin;
    return afValue;
}

// src: PC_PDB_2019 0x142552fc0
// @f4-second-body 0x142552fc0
void MovementHandlerAgentStandard::PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS)
{
    // Q14: the factors written in this order load the epsilon degrees first
    const float fAngleEpsilon = DEG_TO_RAD_MovementHandlerAgentStandard * fMaxAngleToConsiderFacingAndDirectionAlignedS_uValue_str;

    MovementVector lastFrameMovementVector_WS(arLastFrameMovement_WSC, arLastFrameSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A lastframeVector_WS(NiPoint3::ZERO);
    lastFrameMovementVector_WS.GetVector(lastframeVector_WS);
    const float fLastFrameXYSpeed = GetXYSpeed(abCanMoveVerticalC, arLastFrameMovement_WSC, lastframeVector_WS, fAngleEpsilon);
    const bool bLastFrameMoving = fLastFrameXYSpeed >= fMinMovingSpeed;

    const bool bLastFrameRotateTowardsDesired = State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired;
    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = false;

    MovementVector desiredMovementVector_WS(arDesiredMovement_WSC, arDesiredSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A desiredVector_WS(NiPoint3::ZERO);
    desiredMovementVector_WS.GetVector(desiredVector_WS);
    const float fDesiredXYSpeed = GetXYSpeed(abCanMoveVerticalC, arDesiredMovement_WSC, desiredVector_WS, fAngleEpsilon);
    const bool bDesiredMoving = fDesiredXYSpeed >= fMinMovingSpeed;

    MovementVector lastFrameXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arLastFrameMovement_WSC.z), fLastFrameXYSpeed);
    MovementVector desiredXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arDesiredMovement_WSC.z), fDesiredXYSpeed);

    bool bDampenOrientation = true;
    bool bUpdateOrientation = true;
    bool bDampenMovement = true;
    RegisteredInterfaceStandIn* pInterface = pRegisterInterface ? pRegisterInterface->Slot18(IMovementQueryState_TypeString) : 0;
    const bool bInterfaceControlled = pInterface && (!pInterface->Slot10() || !pController->DoCanRotate());

    // Q14: the branch without the interface is written first
    if (!bInterfaceControlled)
    {
        bDampenOrientation = false;
        if (bLastFrameMoving && BSAngleWrapAndAbs(arLastFrameMovement_WSC.z - arLastFrameOrientation_WSC.z) > fAngleEpsilon)
        {
            desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameMovementVector_WS.EulerAngles);
            desiredXYMovementVector_WS.fSpeed = 0.0f;
            bUpdateOrientation = false;
            arOutOrientation_WS.z = arLastFrameOrientation_WSC.z;
        }
        else
        {
            const bool bMovingVertically = !bLastFrameMoving && abCanMoveVerticalC && arLastFrameSpeedC >= fMinMovingSpeed
                && DEG_90_MovementHandlerAgentStandard - fabsf(arLastFrameMovement_WSC.x) < fAngleEpsilon;
            const float fFromYaw = bLastFrameMoving ? arLastFrameMovement_WSC.z : arLastFrameOrientation_WSC.z;
            // Q14: the angle wrap is written out here; the game inlines it at this spot, unlike the called BSAngleWrapAndAbs
            float fYawDifference = arDesiredMovement_WSC.z - fFromYaw;
            if (fYawDifference > NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (fYawDifference < -NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            fYawDifference = fabsf(fYawDifference);
            if (!bLastFrameMoving)
            {
                if (fYawDifference > ((bDesiredMoving && !bLastFrameRotateTowardsDesired) ? fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard : fAngleEpsilon))
                {
                    bDampenOrientation = true;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                    bDampenMovement = false;
                    if (bMovingVertically)
                        lastFrameXYMovementVector_WS.EulerAngles = NiPoint3(0.0f, 0.0f, arLastFrameOrientation_WSC.z);
                }
                else if (fYawDifference > fAngleEpsilon)
                {
                    // Q14: the larger speed is chosen into a local, then stored once
                    const float fAcceleratedSpeed = arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta;
                    const float fSpeed = fAcceleratedSpeed > fMinMovingSpeed ? fAcceleratedSpeed : fMinMovingSpeed;
                    lastFrameXYMovementVector_WS.fSpeed = fSpeed;
                }
            }
            // Q14: the two tests written as nested ifs
            else if (!bDesiredMoving)
            {
                if (fYawDifference > fAngleEpsilon)
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
            }
        }
    }
    else
    {
        if (!abCanStrafeSidewaysC)
        {
            const float fLastFrameYaw = arLastFrameOrientation_WSC.z;
            if (BSAngleWrapAndAbs(arDesiredOrientation_WSC.z - fLastFrameYaw) > fAngleEpsilon
                && BSAngleWrapAndAbs(DEG_180_MovementHandlerAgentStandard + arDesiredMovement_WSC.z - fLastFrameYaw) > fAngleEpsilon)
            {
                bDampenOrientation = !bLastFrameMoving;
                if (bLastFrameMoving)
                {
                    arOutOrientation_WS.z = fLastFrameYaw;
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
                    desiredXYMovementVector_WS.fSpeed = 0.0f;
                    bUpdateOrientation = false;
                }
                else
                {
                    bDampenMovement = false;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                }
            }
        }
        else if (!bLastFrameMoving)
        {
            lastFrameXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
        }
    }

    arOutMovementVector_WS = lastFrameXYMovementVector_WS;

    if (bDampenMovement)
    {
        const float fMinRotationalAcceleration = fAngleEpsilon / arUpdateData.fTimeDelta;
        float fRotationalAcceleration = arUpdateData.fTimeDelta * arUpdateData.fAngleAcceleration;
        if (!(fRotationalAcceleration > fMinRotationalAcceleration))
            fRotationalAcceleration = fMinRotationalAcceleration;
        NiPoint3A maxRotationalVelocityThisFrame;
        maxRotationalVelocityThisFrame.x = fabsf(arLastFrameMomentumVectorRotationVelocityC.x) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.y = fabsf(arLastFrameMomentumVectorRotationVelocityC.y) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.z = fabsf(arLastFrameMomentumVectorRotationVelocityC.z) + fRotationalAcceleration;
        const NiPoint3& kMaxRotationSpeed = arUpdateData.MaxRotationSpeed;
        maxRotationalVelocityThisFrame.x = Clamp(maxRotationalVelocityThisFrame.x, -kMaxRotationSpeed.x, kMaxRotationSpeed.x);
        maxRotationalVelocityThisFrame.y = Clamp(maxRotationalVelocityThisFrame.y, -kMaxRotationSpeed.y, kMaxRotationSpeed.y);
        maxRotationalVelocityThisFrame.z = Clamp(maxRotationalVelocityThisFrame.z, -kMaxRotationSpeed.z, kMaxRotationSpeed.z);
        MovementUtils::DampenMovementVector(lastFrameXYMovementVector_WS, desiredXYMovementVector_WS, arUpdateData.fMaxAcceleration, arUpdateData.fMaxDeceleration, maxRotationalVelocityThisFrame, arUpdateData.fTimeDelta, arOutMovementVector_WS);

        if (bInterfaceControlled && bLastFrameMoving && bDesiredMoving)
        {
            const float fDesiredYaw = desiredXYMovementVector_WS.EulerAngles.z;
            if (BSAngleWrapAndAbs(fDesiredYaw - lastFrameXYMovementVector_WS.EulerAngles.z) >= fMaxAngleToCrossBlendS_uValue_str * DEG_TO_RAD_MovementHandlerAgentStandard
                && arOutMovementVector_WS.fSpeed < fMinMovingSpeed)
            {
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
                arOutMovementVector_WS.fSpeed = fMinMovingSpeed;
            }
        }
    }

    if (bUpdateOrientation)
    {
        if (!bDampenOrientation)
        {
            arOutOrientation_WS = arOutMovementVector_WS.fSpeed >= fMinMovingSpeed ? arOutMovementVector_WS.EulerAngles : arLastFrameOrientation_WSC;
        }
        else
        {
            const float fTargetYaw = bInterfaceControlled ? arDesiredOrientation_WSC.z : desiredXYMovementVector_WS.EulerAngles.z;
            // Q14: the angle wrap is written out here as well
            float fYawDifference = fTargetYaw - arLastFrameOrientation_WSC.z;
            if (fYawDifference > NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (fYawDifference < -NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            float dampedYawVelocity = arLastFrameAngularVelocity.z;
            DampenFacingVelocity_float(dampedYawVelocity, fYawDifference, arUpdateData.fTimeDelta, -arUpdateData.MaxRotationSpeed.z, arUpdateData.MaxRotationSpeed.z, arUpdateData.fAngleAcceleration, dampedYawVelocity);
            // Q14: aligned stand-in type for the temporary (see AlignedPoint3A)
            arOutOrientation_WS = AlignedPoint3A(NiPoint3(0.0f, 0.0f, dampedYawVelocity * arUpdateData.fTimeDelta + arLastFrameOrientation_WSC.z));
            if (!bInterfaceControlled)
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(arOutOrientation_WS);
        }
    }

    if (abCanMoveVerticalC)
    {
        // Q14: the last frame's vertical component read once into a local
        const float fLastZ = lastframeVector_WS.z;
        const float fVertical = LimitChange(desiredVector_WS.z - fLastZ, arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta) + fLastZ;
        const float fVerticalSpeed = fabsf(fVertical);
        if (fVerticalSpeed >= fMinMovingSpeed)
        {
            const float fSpeed = sqrtf(fVerticalSpeed * fVerticalSpeed + arOutMovementVector_WS.fSpeed * arOutMovementVector_WS.fSpeed);
            const float fSine = fVerticalSpeed / fSpeed;
            arOutMovementVector_WS.fSpeed = fSpeed;
            // Q14: the sine clamped through the helper, then the sign chosen
            const float fClampedSine = Clamp(fSine, 0.0f, 1.0f);
            float fSign = 1.0f;
            if (fVertical > 0.0f)
                fSign = -1.0f;
            arOutMovementVector_WS.EulerAngles.x = asinf(fClampedSine) * fSign;
        }
    }
}

// the speed of a movement parameter set for one actor
inline float GetDefaultSpeed(const IMovementParameters& arParameters, const IMovementState& arMovementState)
{
    return arMovementState.DenormalizeSpeed(arParameters.GetSpeed());
}

// the normalized speeds of the idle speed states
static const float fNormalizedWalkSpeed = 1.0f;
static const float fNormalizedRunSpeed = 2.0f;

// src: PC_PDB_2019 MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation
// @f4-second-body 0x142552ee0
inline void MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arfLastFrameSpeed, NiPoint3A& arLastFrameMovement_BS, NiPoint3A& arLastFrameAngularVelocity) const
{
    if (State.Idle.ToState.eToSpeed == 0)
        arfLastFrameSpeed = 0.0f;
    else if (arfLastFrameSpeed < fMinMovingSpeed)
        arfLastFrameSpeed = pController->DenormalizeSpeed(State.Idle.ToState.eToSpeed == 2 ? fNormalizedRunSpeed : fNormalizedWalkSpeed);

    if (State.Idle.ToState.eToDirection == 0 || State.Idle.ToState.eToDirection == 4 || State.Idle.ToState.eToDirection == 5)
        arLastFrameMovement_BS = NiPoint3::ZERO;
    arLastFrameAngularVelocity = NiPoint3::ZERO;
}

// src: PC_PDB_2019 0x142551650
void MovementHandlerAgentStandard::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    State.unk20 = NiPoint3::ZERO;
    State.unk10 = NiPoint3::ZERO;
    AlignedPoint3A lastFrameMomentumVectorRotationVelocity;
    lastFrameMomentumVectorRotationVelocity = State.MomentumVectorRotationVelocity;
    State.MomentumVectorRotationVelocity = NiPoint3::ZERO;

    AlignedPoint3A lastFrameOrientation_WS;
    pController->GetEulerAngles(lastFrameOrientation_WS);
    // Q14: the desired yaw set member by member (the zero pair is stored before the yaw is read)
    AlignedPoint3A desiredOrientation_WS;
    desiredOrientation_WS.x = 0.0f;
    desiredOrientation_WS.y = 0.0f;
    desiredOrientation_WS.z = arUpdateData.rUpdateData.Angle.z;
    MovementUtils::WrapEulerAngleVector(desiredOrientation_WS);

    IMovementQueryPathingState* pPathRequest = pRegisterInterface ? reinterpret_cast<IMovementQueryPathingState*>(pRegisterInterface->Slot18(IMovementQueryPathingState_TypeString)) : 0;
    BSTSmartPointer<BSPathingRequest> sprequest;
    if (pPathRequest)
        pPathRequest->GetPathingRequest(sprequest);

    AlignedPoint3A lastFrameMovementAngle_BS(NiPoint3::ZERO);
    AlignedPoint3A lastFrameAngularVelocity(NiPoint3::ZERO);
    float flastFrameMovementSpeed;
    IMovementQueryDeltas* pLastFrame = pRegisterInterface ? reinterpret_cast<IMovementQueryDeltas*>(pRegisterInterface->Slot18(IMovementQueryDeltas_TypeString)) : 0;
    if (pLastFrame && State.eState != 2 && State.eState != 8)
    {
        lastFrameMovementAngle_BS = pLastFrame->GetLastFrameMovement();
        flastFrameMovementSpeed = pLastFrame->GetLastFrameSpeed();
        lastFrameAngularVelocity = pLastFrame->GetLastFrameAngularVelocity();
    }
    else
    {
        pController->GetMovementRotation(lastFrameMovementAngle_BS);
        flastFrameMovementSpeed = pController->GetMovementSpeed();
        pController->GetRotationSpeed(lastFrameAngularVelocity);
    }

    bool bRotateInPlace = false;
    bool bAllowIdles = true;
    IMovementMotionDrivenControl* pIdleControl = pRegisterInterface ? reinterpret_cast<IMovementMotionDrivenControl*>(pRegisterInterface->Slot18(IMovementMotionDrivenControl_TypeString)) : 0;
    if (pIdleControl)
    {
        bAllowIdles = pIdleControl->GetAllowIdleTransitions();
        bRotateInPlace = pIdleControl->GetRotateInPlace();
    }

    const bool bCanStrafe = pController->CanStrafe();
    float fRequestedSpeed = arUpdateData.rUpdateData.Translation.fSpeed;
    if (sprequest && sprequest->spDefaultParameters)
        fRequestedSpeed = GetDefaultSpeed(*sprequest->spDefaultParameters, *pController);

    UpdateCurrentState(arUpdateData, flastFrameMovementSpeed, pController->GetAnimationSpeed(), fRequestedSpeed, bAllowIdles, bRotateInPlace, sprequest);

    if (State.eState == 6)
    {
        UpdateLastFrameMovementDataBasedOnRequestedAnimation(flastFrameMovementSpeed, lastFrameMovementAngle_BS, lastFrameAngularVelocity);
        State.eState = 0;
        State.Idle.ToState.Clear();
    }

    AlignedPoint3A desiredOrientation_lastFrameOrientationBS = desiredOrientation_WS - lastFrameOrientation_WS;
    MovementUtils::WrapEulerAngleVector(desiredOrientation_lastFrameOrientationBS);

    switch (State.eState)
    {
    case 0:
    case 4:
    {
        bool bidleSelected = false;
        MovementLargeDelta::IdleSelectionData idleEnums;
        if (bAttemptMovementTransitionAnimationsS_uValue_str)
        {
            NiPoint3 lastFrameMovement_BS(NiPoint3::ZERO);
            MovementVector lastFrameMovementVector(lastFrameMovementAngle_BS, flastFrameMovementSpeed);
            lastFrameMovementVector.GetVector(lastFrameMovement_BS);

            AlignedPoint3A desiredMovementAngle_BS = arUpdateData.rUpdateData.Translation.EulerAngles - desiredOrientation_WS;
            MovementUtils::WrapEulerAngleVector(desiredMovementAngle_BS);

            IMovementQueryPathFollowing* pPathFollowing = pRegisterInterface ? reinterpret_cast<IMovementQueryPathFollowing*>(pRegisterInterface->Slot18(IMovementQueryPathFollowing_TypeString)) : 0;
            const unsigned int uiPathingMode = pPathFollowing ? pPathFollowing->GetPathingMode() : 0;

            bool bpathIdleTried = false;
            if (bAttemptTurnToRunAnimationsS_uValue_str && uiPathingMode)
            {
                float fspeedToRequest = arUpdateData.rUpdateData.Translation.fSpeed;
                if (uiPathingMode == 1 || uiPathingMode == 2)
                    fspeedToRequest = fRequestedSpeed;
                else if (uiPathingMode == 3 && sprequest)
                    fspeedToRequest = pController->DenormalizeSpeed(sprequest->fSpeed);

                BSTSmartPointer<BSPathingSolution> sppath;
                float fcurrentParameter = 0.0f;
                float fdistanceAhead = 0.0f;
                float fparameterAhead = 0.0f;
                float funused = 0.0f;
                AlignedPoint3A currentPosition_WS(NiPoint3::ZERO);
                AlignedPoint3A positionAhead_WS(NiPoint3::ZERO);
                AlignedPoint3A unused1(NiPoint3::ZERO);
                AlignedPoint3A unused2(NiPoint3::ZERO);
                pController->GetLocation(currentPosition_WS);

                if (fabsf(fspeedToRequest - arUpdateData.rUpdateData.Translation.fSpeed) >= fMinMovingSpeed
                    && pPathFollowing->FindClosestPointOnPath(currentPosition_WS, fcurrentParameter, unused1, unused2)
                    && arUpdateData.rUpdateData.fMaxAcceleration > 0.0f && arUpdateData.rUpdateData.fMaxDeceleration > 0.0f
                    && MovementUtils::EstimateTransitionDistance(flastFrameMovementSpeed, fspeedToRequest, arUpdateData.rUpdateData.fMaxAcceleration, arUpdateData.rUpdateData.fMaxDeceleration, fdistanceAhead, funused)
                    && pPathRequest && pPathRequest->GetPathingSolution(sppath)
                    && sppath->FindPointOnPath(fcurrentParameter, fdistanceAhead, true, fparameterAhead, positionAhead_WS, 1.0f))
                {
                    AlignedPoint3A eulerToNewPos_BS;
                    eulerToNewPos_BS = desiredOrientation_lastFrameOrientationBS;
                    PathFollowerStateUpdateData stateUpdateData(sprequest, sppath, *pController, pRegisterInterface, positionAhead_WS, fparameterAhead, arUpdateData.rUpdateData.bValidGoalData ? arUpdateData.rUpdateData.fPredictedGoalPathingDistance : 0.0f, 0.0f);
                    AlignedPoint3A directionVectorToRequest_WS(NiPoint3::ZERO);
                    if (PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(stateUpdateData, directionVectorToRequest_WS)
                        && (directionVectorToRequest_WS.x != 0.0f || directionVectorToRequest_WS.y != 0.0f))
                    {
                        eulerToNewPos_BS = SubtractPoints(AlignedPoint3A(0.0f, 0.0f, directionVectorToRequest_WS.GetZAngleFromVector()), lastFrameOrientation_WS);
                        MovementUtils::WrapEulerAngleVector(eulerToNewPos_BS);
                    }
                    bidleSelected = SelectIdleForMovementParameters(arUpdateData.rUpdateData, lastFrameMovement_BS, lastFrameAngularVelocity, eulerToNewPos_BS, desiredMovementAngle_BS, fspeedToRequest, false, idleEnums);
                    bpathIdleTried = true;
                }
            }

            if (!bidleSelected)
            {
                const float fspeed = arUpdateData.rUpdateData.Translation.fSpeed;
                bidleSelected = SelectIdleForMovementParameters(arUpdateData.rUpdateData, lastFrameMovement_BS, lastFrameAngularVelocity, desiredOrientation_lastFrameOrientationBS, desiredMovementAngle_BS, fspeed, bpathIdleTried, idleEnums);
                if (!bidleSelected
                    && !(idleEnums.FromState.eFromSpeed == State.Idle.FromState.eFromSpeed && idleEnums.FromState.eFromDirection == State.Idle.FromState.eFromDirection
                         && idleEnums.ToState.eToSpeed == State.Idle.ToState.eToSpeed && idleEnums.ToState.eToDirection == State.Idle.ToState.eToDirection)
                    && idleEnums.FromState.eFromSpeed == MovementLargeDelta::STANDING && idleEnums.ToState.eToSpeed != MovementLargeDelta::STANDING
                    && fabsf(desiredOrientation_lastFrameOrientationBS.z) > fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard)
                {
                    MovementLargeDelta::IdleSelectionData tempEnums;
                    const float fnoSpeed = 0.0f;
                    if (SelectIdleForMovementParameters(arUpdateData.rUpdateData, lastFrameMovement_BS, lastFrameAngularVelocity, desiredOrientation_lastFrameOrientationBS, desiredMovementAngle_BS, fnoSpeed, true, tempEnums))
                    {
                        bidleSelected = true;
                        idleEnums = tempEnums;
                    }
                }
            }

            if (bidleSelected)
            {
                State.eState = 3;
                arUpdateData.rOutputDataSoFar.AngularVelocity = lastFrameAngularVelocity;
                arUpdateData.rOutputDataSoFar.Movement = lastFrameMovementAngle_BS;
                arUpdateData.rOutputDataSoFar.fSpeed = flastFrameMovementSpeed;
            }
        }
        State.Idle = idleEnums;

        if (bidleSelected || arUpdateData.rUpdateData.fTimeDelta == 0.0f)
            break;

        AlignedPoint3A lastFrameMovementAngle_WS(lastFrameOrientation_WS + ((flastFrameMovementSpeed >= fMinMovingSpeed || arUpdateData.rUpdateData.Translation.fSpeed < fMinMovingSpeed) ? lastFrameMovementAngle_BS : NiPoint3::ZERO));
        MovementUtils::WrapEulerAngleVector(lastFrameMovementAngle_WS);

        float fspeedAtGoal = NI_INFINITY;
        float fdistanceToGoal = NI_INFINITY;
        bool bhasGoal = true;
        MovementVector desiredMovementVector_WS;
        desiredMovementVector_WS = arUpdateData.rUpdateData.Translation;
        if (arUpdateData.rUpdateData.bValidActionData)
        {
            fspeedAtGoal = arUpdateData.rUpdateData.fRequestedSpeedAtAction;
            fdistanceToGoal = arUpdateData.rUpdateData.fDistanceUntilAction;
        }
        else if (arUpdateData.rUpdateData.bValidGoalData)
        {
            fspeedAtGoal = arUpdateData.rUpdateData.fPredictedGoalSpeedAtGoal;
            fdistanceToGoal = arUpdateData.rUpdateData.fPredictedGoalPathingDistance;
        }
        else
        {
            bhasGoal = false;
        }

        float adjustSpeedDistance = 0.0f;
        const bool bshouldDecelerate = bhasGoal && (fspeedAtGoal >= fMinMovingSpeed || pController->ShouldDecelerateToStop(flastFrameMovementSpeed, adjustSpeedDistance));
        if (State.eState == 4 && bshouldDecelerate)
        {
            const float facceleration = fspeedAtGoal > flastFrameMovementSpeed ? arUpdateData.rUpdateData.fMaxAcceleration : arUpdateData.rUpdateData.fMaxDeceleration;
            if (ShouldReduceSpeedForRemainingDistanceToGoal(fspeedAtGoal, fdistanceToGoal, arUpdateData.rUpdateData.fTimeDelta, arUpdateData.rUpdateData.bValidActionData || arUpdateData.rUpdateData.bPredictedGoalSoftGoalRadius, desiredMovementVector_WS, facceleration))
                desiredMovementVector_WS.fSpeed = fspeedAtGoal;
        }

        MovementVector outMovementVector_WS(NiPoint3::ZERO, 0.0f);
        AlignedPoint3A outOrientation_WS(NiPoint3::ZERO);
        const bool bcanMoveVertical = pController->CanMoveVertical();
        PerformVectorDampening(bCanStrafe, pController->CanMoveBackwards(), bcanMoveVertical, arUpdateData.rUpdateData, lastFrameMovementAngle_WS, lastFrameOrientation_WS, flastFrameMovementSpeed, lastFrameMomentumVectorRotationVelocity, lastFrameAngularVelocity, desiredMovementVector_WS.EulerAngles, desiredOrientation_WS, desiredMovementVector_WS.GetSpeed(), outMovementVector_WS, outOrientation_WS);

        if (State.eState == 4 && !bshouldDecelerate && bhasGoal)
        {
            fdistanceToGoal -= outMovementVector_WS.fSpeed * arUpdateData.rUpdateData.fTimeDelta * 0.5f;
            if (fdistanceToGoal <= adjustSpeedDistance + 0.1f)
            {
                State.eState = 5;
                outMovementVector_WS.fSpeed = 0.0f;
            }
        }

        State.MomentumVectorRotationVelocity = SubtractPoints(outMovementVector_WS.EulerAngles, lastFrameMovementAngle_WS);
        MovementUtils::WrapEulerAngleVector(State.MomentumVectorRotationVelocity);
        // Q14: the momentum divided before the orientation difference is taken
        DividePointInPlace(State.MomentumVectorRotationVelocity, arUpdateData.rUpdateData.fTimeDelta);
        AlignedPoint3A outVectorDiffFromLast = outOrientation_WS - lastFrameOrientation_WS;
        MovementUtils::WrapEulerAngleVector(outVectorDiffFromLast);
        arUpdateData.rOutputDataSoFar.AngularVelocity = DividePoint(outVectorDiffFromLast, arUpdateData.rUpdateData.fTimeDelta);
        arUpdateData.rOutputDataSoFar.Movement = SubtractPoints(outMovementVector_WS.EulerAngles, outOrientation_WS);
        MovementUtils::WrapEulerAngleVector(arUpdateData.rOutputDataSoFar.Movement);
        arUpdateData.rOutputDataSoFar.fSpeed = outMovementVector_WS.fSpeed;

        if (bCanStrafe && pRegisterInterface)
        {
            IMovementMessageInterface* pMessageTarget = reinterpret_cast<IMovementMessageInterface*>(pRegisterInterface->Slot18(IMovementMessageInterface_TypeString));
            if (pMessageTarget)
            {
                const float flastFrameYaw = lastFrameMovementAngle_BS.z;
                if (BSAngleWrapAndAbs(flastFrameYaw - arUpdateData.rOutputDataSoFar.Movement.z) > DEG_TO_RAD_MovementHandlerAgentStandard * fMaxAngleToCrossBlendS_uValue_str)
                {
                    pMessageTarget->PostMessage(MovementMessageFreezeDirection(0, flastFrameYaw));
                    pMessageTarget->PostMessage(MovementMessageFreezeDirection(1, arUpdateData.rOutputDataSoFar.Movement.z));
                }
            }
        }
        break;
    }
    case 2:
    case 8:
        if (bRotateInPlace)
        {
            AlignedPoint3A desiredAngularVelocity = DividePoint(desiredOrientation_lastFrameOrientationBS, arUpdateData.rUpdateData.fTimeDelta);
            AlignedPoint3A clampedDesiredAngularVelocity;
            clampedDesiredAngularVelocity = desiredAngularVelocity;
            const NiPoint3& kMaxRotationSpeed = arUpdateData.rUpdateData.MaxRotationSpeed;
            const float fClampedx = Clamp(desiredAngularVelocity.x, -kMaxRotationSpeed.x, kMaxRotationSpeed.x);
            clampedDesiredAngularVelocity.x = fClampedx;
            const float fClampedy = Clamp(desiredAngularVelocity.y, -kMaxRotationSpeed.y, kMaxRotationSpeed.y);
            clampedDesiredAngularVelocity.y = fClampedy;
            const float fClampedz = Clamp(desiredAngularVelocity.z, -kMaxRotationSpeed.z, kMaxRotationSpeed.z);
            clampedDesiredAngularVelocity.z = fClampedz;
            arUpdateData.rOutputDataSoFar.AngularVelocity = clampedDesiredAngularVelocity;
        }
        else
        {
            arUpdateData.rOutputDataSoFar.AngularVelocity = NiPoint3::ZERO;
            arUpdateData.rOutputDataSoFar.Movement = NiPoint3::ZERO;
            arUpdateData.rOutputDataSoFar.fSpeed = 0.0f;
        }
        break;
    case 3:
    case 5:
        arUpdateData.rOutputDataSoFar.AngularVelocity = lastFrameAngularVelocity;
        arUpdateData.rOutputDataSoFar.Movement = lastFrameMovementAngle_BS;
        arUpdateData.rOutputDataSoFar.fSpeed = State.eState == 5 ? 0.0f : flastFrameMovementSpeed;
        break;
    }
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
