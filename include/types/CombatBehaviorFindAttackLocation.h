// CombatBehaviorFindAttackLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatAimController;
class CombatPath;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorFindAttackLocation : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();

    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatAimController> spAimController;   // 0x8
    AITimer CheckLOSTimer;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x18
