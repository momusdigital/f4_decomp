// MovementHandlerAgentSprintActionTrigger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IMovementSetSprinting.h"
#include "types/MovementHandlerAgent.h"

class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;

class BSFixedString;
class MovementHandlerAgentSprintActionTrigger : public MovementHandlerAgent, public IMovementSetSprinting
{
public:
    // src: PC_PDB_2019
    enum SPRINT_AGENT_STATE
    {
        SEND_EVENTS,
        DONT_SEND_EVENTS,
    };

    virtual ~MovementHandlerAgentSprintActionTrigger();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    void DoSprintAction(bool);

    unsigned int MyID;   // 0x28
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x2c
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x30
    int eState;   // 0x38
    bool bWantSprinting;   // 0x3c
    bool bCrippled;   // 0x3d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
    bool GetIsSprinting() const;
    bool GetWantSprintingInternal() const;
};   // 0x40
