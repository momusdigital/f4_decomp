// MovementPlannerAgent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMovementPlannerAgent.h"
#include "types/MovementAgent.h"

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent
{
public:
    virtual ~MovementPlannerAgent();
};   // 0x20
