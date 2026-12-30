// CombatBehaviorContextFindAttackLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatBehaviorContext.h"

class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
{
public:
    void Enter();
    static bool CheckTargetVisible();
};   // 0x1
