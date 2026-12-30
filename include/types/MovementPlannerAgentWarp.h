// MovementPlannerAgentWarp: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "types/IMovementSetWarp.h"
#include "types/MovementPlannerAgent.h"

class Actor;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementPlannerUpdateDataSmallDelta;

class BSFixedString;
class MovementPlannerAgentWarp : public MovementPlannerAgent, public IMovementSetWarp
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        IDLE,
        COUNTING_FAILURES,
        WAITING_FOR_PATHS,
        WAITING_TO_WARP,
        PAUSED_WAITING_TO_WARP,
    };

    virtual ~MovementPlannerAgentWarp();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void ResetStateToIdle();

    BSPathingLocation LastFailureLocation;   // 0x28
    BSPathingLocation WarpLocation;   // 0x58
    float fWarpTimer;   // 0x88
    Actor *pActor;   // 0x90
    __declspec(align(8)) uint8_t spBackwardPathQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x98
    __declspec(align(8)) uint8_t spForwardPathQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0xa0
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0xa8
    int eState;   // 0xb0
    unsigned int uiPathFailureCount;   // 0xb4
    BSSpinLock Lock;   // 0xb8
    bool ForceWarpBehavior;   // 0xc0
    bool DisableWarping;   // 0xc1

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0xc8
