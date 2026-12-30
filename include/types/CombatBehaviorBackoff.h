// CombatBehaviorBackoff: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatPath;

class CombatBehaviorBackoff : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatPath> spPath;   // 0x0
    AITimer CheckPathTimer;   // 0x8
};   // 0x10
