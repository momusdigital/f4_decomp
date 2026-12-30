// CalcEquippedWeightFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;

class CalcEquippedWeightFunctor
{
public:
    float QTotal() const;

    Actor *pOwner;   // 0x0
    float fTotal;   // 0x8
};   // 0x10
