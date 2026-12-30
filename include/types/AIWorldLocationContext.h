// AIWorldLocationContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESQuest;

class BGSPackageDataList;
class TESObjectREFR;
class AIWorldLocationContext
{
public:
    __declspec(align(8)) uint8_t rUser[0x8];   // TESObjectREFR &, 0x0
    __declspec(align(8)) uint8_t rPackageData[0x8];   // const BGSPackageDataList &, 0x8
    const TESQuest *pQuest;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESObjectREFR &QUser();
    const BGSPackageDataList &QPackageData() const;
};   // 0x18
