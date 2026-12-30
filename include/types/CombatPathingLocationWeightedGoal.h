// CombatPathingLocationWeightedGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathingLocationGoal.h"

class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal
{
public:
    float fCost;   // 0x38
};   // 0x40
