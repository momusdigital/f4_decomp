// ConditionalChildSelector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ChildSelectorBase.h"

class CombatBehaviorTreeNode;

class ConditionalChildSelector : public ChildSelectorBase
{
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *, unsigned int) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool Validate(const CombatBehaviorTreeNode *);
};   // 0x1
