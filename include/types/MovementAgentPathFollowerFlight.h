// MovementAgentPathFollowerFlight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryFlight.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementQueryState.h"
#include "shared/IMovementSetState.h"
#include "types/BSBezierCurve.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementAgent.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
class NiPoint3;

class MovementAgentPathFollowerFlight : public MovementAgent, public IMovementSetState, public IMovementQueryState, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementHandlerAgent, public IMovementQueryPathFollowing, public IMovementQueryFlight
{
public:
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_STATE
    {
        PATH_FOLLOWER_STATE_IDLE,
        PATH_FOLLOWER_STATE_FOLLOWING_PATH,
        PATH_FOLLOWER_STATE_PATH_COMPLETE_FACING_GOAL_ANGLE,
        PATH_FOLLOWER_STATE_PATH_COMPLETE,
    };

    virtual ~MovementAgentPathFollowerFlight();
    static const BSFixedString &QClassAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3 &, NiPoint3 &) const;
    bool GetApproachingFaceGoal() const;
    void NextCurve(const NiPoint3 &, const NiPoint3 &);
    void ProcessUpdate(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    void ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &);

    __declspec(align(8)) uint8_t State[0x8];   // MovementAgentPathFollowerFlight::StateData, 0x50
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x58
    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x60
    float fApproximateSolutionDistance;   // 0x68
    float fSolutionDistanceTraveled;   // 0x6c
    unsigned int uiCurPathNodeIndex;   // 0x70
    unsigned int uiLastPathNodeIndex;   // 0x74
    BSBezierCurve Curve;   // 0x78
    unsigned int MyID;   // 0xa8
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0xb0
    BSReadWriteLock Lock;   // 0xb8
    BSPathingFaceTarget CurrentFaceTarget;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0xe0
