// MovementHandlerAgentStairsHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class Actor;
class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentStairsHelper : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentStairsHelper();
    static const BSFixedString &QClassAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);

    Actor *pActor;   // 0x20
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0x30
