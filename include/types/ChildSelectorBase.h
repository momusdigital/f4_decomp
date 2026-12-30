// ChildSelectorBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;
class CombatBehaviorTreeNode;
class ChildSelectorBase
{
public:

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool Validate(const CombatBehaviorTreeNode *);
    static bool ValidateChildren(const CombatBehaviorTreeNode *, const BSFixedString &);
};   // 0x1
