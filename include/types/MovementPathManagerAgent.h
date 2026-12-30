// MovementPathManagerAgent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMovementPathManagerAgent.h"
#include "types/MovementAgent.h"

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
public:
    virtual ~MovementPathManagerAgent();
};   // 0x20
