// CombatBehaviorTreeLinkNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/CombatBehaviorTreeNode.h"

class CombatBehaviorTreeNode;

class BSFixedString;
class CombatBehaviorTreeLinkNode : public CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeLinkNode();
    virtual bool Validate(const CombatBehaviorTreeNode *) const;

    BSFixedString LinkName;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &GetClassType();
};   // 0x30
