// BGSServedTime: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;
class TESForm;

class BGSServedTime
{
public:
    static void CreateMembers();

    BGSLocation *pLocation;   // 0x0
    TESForm *pCrimeGroup;   // 0x8
    unsigned int iCrimeGold;   // 0x10
    unsigned int iDaysInJail;   // 0x14
};   // 0x18
