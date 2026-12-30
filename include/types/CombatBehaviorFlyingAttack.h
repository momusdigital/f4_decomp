// CombatBehaviorFlyingAttack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatDisableActionController;
class CombatPath;
class CombatTargetSelectorFixed;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorFlyingAttack : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();

    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatTargetSelectorFixed> spTargetSelector;   // 0x8
    NiPointer<CombatDisableActionController> spDisableActionController;   // 0x10
    NiPoint3 TargetLocation;   // 0x18
    AITimer CheckTargetTimer;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x30
