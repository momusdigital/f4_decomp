// CombatBehaviorPerchAttack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class Actor;
class BGSLoadFormBuffer;
class CombatDisableActionController;
class CombatPath;
class TESObjectREFR;

class BGSSaveFormBuffer;
class CombatBehaviorPerchAttack : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void Exit();
    void LoadGame(BGSLoadFormBuffer *);
    bool CheckTargetAngle(TESObjectREFR *, Actor *) const;

    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatDisableActionController> spDisableActionController;   // 0x8
    AITimer WaitTimer;   // 0x10
    AITimer CheckTargetTimer;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x20
