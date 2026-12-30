// BGSPackageDataValidationContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectREFR;
class TESQuest;

class BGSPackageDataValidationContext
{
public:
    TESObjectREFR &QUser();

    __declspec(align(8)) uint8_t rUser[0x8];   // TESObjectREFR &, 0x0
    const TESQuest *pQuest;   // 0x8
};   // 0x10
