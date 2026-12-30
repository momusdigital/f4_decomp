// MovementAgentActorState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/IMovementQueryState.h"
#include "shared/IMovementSetState.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementPlannerAgent.h"

struct BSPathingFaceTarget;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementPlannerUpdateDataSmallDelta;
class NiPoint3A;

class BSFixedString;
class MovementAgentActorState : public MovementPlannerAgent, public IMovementSetState, public IMovementQueryState
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        STATE_MATCHING_FACE_TARGET,
        STATE_FACE_TARGET_MATCHED,
        STATE_FACE_TARGET_INACTIVE,
    };

    // src: PC_PDB_2019
    enum FACE_TARGET_PRIORITY
    {
        PRIORITY_NORMAL,
        PRIORITY_ALLOW_ROTATION,
    };

    virtual ~MovementAgentActorState();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void SetFaceTarget(const BSPathingFaceTarget &, const float, const float);
    virtual void SetFaceTarget(const BSPathingFaceTarget &);
    virtual bool CanIgnoreFaceTarget() const;
    void ComputeOutputAngle(const NiPoint3A &, NiPoint3A &);

    BSPathingFaceTarget CurrentFaceTarget;   // 0x30
    unsigned int MyID;   // 0x4c
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x50
    int eState;   // 0x58
    __declspec(align(8)) uint8_t spParameters[0x8];   // BSTSmartPointer<MovementParameters,BSTSmartPointerIntrusiveRefCount>, 0x60
    BSReadWriteLock Lock;   // 0x68
    int ePriority;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x78
