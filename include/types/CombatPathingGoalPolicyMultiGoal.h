// CombatPathingGoalPolicyMultiGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathingGoalPolicyLocation.h"

class CombatNavmeshSearch;

class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicyLocation
{
public:
    void Setup(CombatNavmeshSearch *);
};   // 0x28
