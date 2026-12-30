// CombatBehaviorDynamicConditionalNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "types/CombatBehaviorBranch.h"

class CombatBehaviorThread;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorDynamicConditionalNode : public CombatBehaviorBranch
{
public:
    void Update();
    void Abort();

    CombatBehaviorThread *pChildThread;   // 0x0
    AITimer UpdateTimer;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Enter();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x10
