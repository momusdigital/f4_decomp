// CombatBehaviorContextBlock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorContextMelee.h"

class CombatBehaviorContextBlock : public CombatBehaviorContextMelee
{
public:
    void Enter();
    bool CheckStopBlocking() const;
    bool CheckShouldParry() const;
    bool CheckForThreat() const;
};   // 0x70
