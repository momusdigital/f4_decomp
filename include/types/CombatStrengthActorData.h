// CombatStrengthActorData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class CombatActor;

struct CombatStrengthActorData
{
public:
    CombatActor *pCombatActor;   // 0x0
    Actor *pActor;   // 0x8
    float fHealth;   // 0x10
};   // 0x18
