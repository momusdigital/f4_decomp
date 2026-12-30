// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <float.h>
#include "NiPoint3.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryActorAvoidance.h"
#include "types/MovementAvoidancePriority.h"
#include "types/AvoidActorInfo.h"

// @f4 0x1425451f0  bspathfinding/MovementAgentActorAvoider.cpp:751
extern NiPoint3 NiPoint3_ZERO;

struct __declspec(align(16)) NiPoint3A {
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3A operator-(const NiPoint3A& p) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
        return r;
    }
};


class IMovementQueryPathFollowing {
public:
    virtual void v0();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
    virtual void GetDistanceToCurrentGoal();
    virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();
    virtual void v14();
    virtual void v15();
    virtual bool GetClosestPointOnPathImpl(const NiPoint3A& arPosition, const float& afDistanceAhead, NiPoint3A& arClosestPoint, NiPoint3A& arTangent) const;
    bool GetClosestPointOnPath(const NiPoint3A& arPosition, float afDistanceAhead, NiPoint3A& arClosestPoint, NiPoint3A& arTangent) const { return GetClosestPointOnPathImpl(arPosition, afDistanceAhead, arClosestPoint, arTangent); }
};
class IMovementControllerRegisterInterface {
public:
    virtual void v0();
    virtual void RegisterInterface();
    virtual void v2();
    virtual IMovementQueryPathFollowing* QueryInterface(const void* apID) const;
};
extern char IMovementQueryPathFollowing_TypeString[];

class IMovementState {
public:
    virtual void v0();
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
    virtual float GetWidth() const;
    virtual void DoGetMovementLength();
    virtual float GetHeight() const;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    void* pAgentName;
    IMovementState* pMovementState;
};

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
    unsigned MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
private:
    bool IsActorOverlappingPath(const AvoidActorInfo& arInfo) const;
};

// src: PC_PDB_2019 0x1425451f0
bool MovementAgentActorAvoider::IsActorOverlappingPath(const AvoidActorInfo& arInfo) const
{
    bool bOverlapping = false;
    float fDistanceSquared = FLT_MAX;
    NiPoint3A closestPointOnPath(arInfo.CurrentLocation);
    NiPoint3A ignoreTangent(NiPoint3_ZERO);
    if (pRegisterInterface) {
        IMovementQueryPathFollowing* pPathManager = pRegisterInterface->QueryInterface(IMovementQueryPathFollowing_TypeString);
        if (pPathManager && pPathManager->GetClosestPointOnPath(arInfo.CurrentLocation, 0.0f, closestPointOnPath, ignoreTangent)) {
            NiPoint3A position(arInfo.CurrentLocation);
            NiPoint3A offset = closestPointOnPath - position;
            fDistanceSquared = offset.y * offset.y + offset.x * offset.x;
            bOverlapping = fabsf(closestPointOnPath.z - position.z) < pMovementState->GetHeight() * 1.1f;
        }
    }
    float fRadius = pMovementState->GetWidth() * 0.5f + arInfo.fActorRadius;
    return bOverlapping && fDistanceSquared < fRadius * fRadius;
}
