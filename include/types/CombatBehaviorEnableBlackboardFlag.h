// CombatBehaviorEnableBlackboardFlag: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorBranch.h"

class BGSSaveFormBuffer;
class CombatBlackboardFlag;

class BGSLoadFormBuffer;
class CombatBehaviorEnableBlackboardFlag : public CombatBehaviorBranch
{
public:
    void Enter();
    void SaveGame(BGSSaveFormBuffer *) const;

    const CombatBlackboardFlag *pFlag;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Exit();
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x8
