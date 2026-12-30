// CombatBehaviorAccessors: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CombatBehaviorThread;
class CombatBlackboard;
class CombatController;
class CombatInventory;
class CombatState;

class CombatBehaviorTreeNode;
class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread *GetThread();
    static CombatController *GetCombatController();
    static CombatState *GetCombatState();
    static CombatInventory *GetCombatInventory();
    static CombatBlackboard *GetCombatBlackboard();
    static void SetFailed(bool);
    static void Fail();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const CombatBehaviorTreeNode *GetNode();
    static void Finish(bool);
    static void Finish();
    static bool GetFailed();
    static bool GetAborted();
};   // 0x1
