// CombatBehaviorTreeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"

class BSFixedString;
class CombatBehaviorTree;
class CombatBehaviorTreeNode;

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager>
{
public:
    const CombatBehaviorTree *FindTree(const BSFixedString &) const;
    const CombatBehaviorTree *FindRoot(const BSFixedString &) const;
    CombatBehaviorTreeNode *FindRootNode(const BSFixedString &) const;
    void Init();
    void InitializeTrees();
    void ValidateTrees();

    __declspec(align(8)) uint8_t BehaviorTreeMap[0x30];   // BSTHashMap<BSFixedString,CombatBehaviorTree *,BSTDefaultScatterTable>, 0x0
};   // 0x30
