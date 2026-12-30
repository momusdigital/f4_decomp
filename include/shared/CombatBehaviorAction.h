#pragma once
#include "f4_common.h"

class CombatBehaviorTreeNode;
class CombatBehaviorAction
{

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool Validate(const CombatBehaviorTreeNode *);
};
