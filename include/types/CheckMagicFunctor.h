// CheckMagicFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CheckMagicFunctor
{
public:
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x0
};   // 0x4
