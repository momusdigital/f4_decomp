// CombatBehaviorFallback: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class BGSLoadFormBuffer;
class CombatPath;

class BGSSaveFormBuffer;
class CombatBehaviorFallback : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatPath> spPath;   // 0x0
    AITimer CheckPathTimer;   // 0x8
    AITimer WaitTimer;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x18
