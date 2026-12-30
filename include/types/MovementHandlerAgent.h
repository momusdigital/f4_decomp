// MovementHandlerAgent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMovementHandlerAgent.h"
#include "types/MovementAgent.h"

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgent();
};   // 0x20
