#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (CombatBehaviorNode)
class CombatBehaviorTreeNode;
class CombatBehaviorNode {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool Validate(const CombatBehaviorTreeNode *);
};
