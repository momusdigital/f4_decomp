// CombatUnreachableTargetAddedEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class Actor;

class CombatUnreachableTargetAddedEvent : public CombatEventT<CombatUnreachableTargetAddedEvent>
{
public:
    Actor *pAttacker;   // 0x0
    Actor *pUnreachableTarget;   // 0x8
};   // 0x10
