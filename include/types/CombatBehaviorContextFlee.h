// CombatBehaviorContextFlee: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatPath;

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee>
{
public:
    void Enter();
    void Exit();
    bool CheckShouldFlee() const;
    bool StartFlee() const;
    void LoadGame(BGSLoadFormBuffer *);
    static void AddFleeAvoidNodes(CombatPath *, float);
};   // 0x1
