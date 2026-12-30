// CombatAttackData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPoint3.h"

class BGSAttackData;

class CombatAttackData
{
public:
    BGSAttackData *pAttackData;   // 0x0
    NiPoint3 AttackVector;   // 0x8
    NiPoint3 AttackTranslation;   // 0x14
    float fAttackDistance;   // 0x20
    float fAttackTime;   // 0x24
    AITimer RecoveryTimer;   // 0x28
};   // 0x30
