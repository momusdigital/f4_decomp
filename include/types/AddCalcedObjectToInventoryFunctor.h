// AddCalcedObjectToInventoryFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESForm;

class AddCalcedObjectToInventoryFunctor
{
public:
    __declspec(align(8)) uint8_t rRef[0x8];   // TESObjectREFR &, 0x0
    TESForm *pLevItemSource;   // 0x8
    bool bSilent;   // 0x10
};   // 0x18
