// SweepAttackFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSEquipIndex.h"

class Actor;
class BGSAttackData;

class SweepAttackFunctor
{
public:
    Actor *pAttacker;   // 0x0
    Actor *pPrimaryTarget;   // 0x8
    BGSAttackData *pAttackData;   // 0x10
    BGSEquipIndex EquipIndex;   // 0x18
    float fAttackReach;   // 0x1c
};   // 0x20
