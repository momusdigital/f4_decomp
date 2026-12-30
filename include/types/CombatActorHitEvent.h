// CombatActorHitEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class Actor;

class CombatActorHitEvent : public CombatEventT<CombatActorHitEvent>
{
public:
    Actor *pAttacker;   // 0x0
    Actor *pTarget;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    Actor *QAttacker() const;
};   // 0x10
