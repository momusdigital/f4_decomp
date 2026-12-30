// CombatBehaviorBranch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehavior.h"

class CombatBehaviorTreeNode;
class CombatBehaviorBranch : public CombatBehavior
{
public:

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool Validate(const CombatBehaviorTreeNode *);
};   // 0x1
