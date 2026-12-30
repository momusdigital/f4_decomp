// CombatMeleeAttackEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class Actor;

class CombatMeleeAttackEvent : public CombatEventT<CombatMeleeAttackEvent>
{
public:
    Actor *QAttacker() const;

    Actor *pAttacker;   // 0x0
    Actor *pTarget;   // 0x8
};   // 0x10
