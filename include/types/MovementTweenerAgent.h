// MovementTweenerAgent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMovementTweenerAgent.h"
#include "types/MovementAgent.h"

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();
};   // 0x20
