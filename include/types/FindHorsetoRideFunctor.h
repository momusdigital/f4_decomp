// FindHorsetoRideFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;

class FindHorsetoRideFunctor
{
public:
    Actor *pActor;   // 0x0
    Actor *pHorse;   // 0x8
    bool bSteal;   // 0x10
};   // 0x18
