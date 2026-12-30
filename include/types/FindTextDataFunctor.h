// FindTextDataFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ExtraTextDisplayData;

class FindTextDataFunctor
{
public:
    __declspec(align(8)) uint8_t rExtraRef[0x8];   // TESObjectREFR &, 0x0
    ExtraTextDisplayData *pExtraTextDisplayData;   // 0x8
    int eResult;   // 0x10
};   // 0x18
