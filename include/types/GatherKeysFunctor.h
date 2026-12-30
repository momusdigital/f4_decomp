// GatherKeysFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESForm;

class GatherKeysFunctor
{
public:
    __declspec(align(8)) uint8_t AllKeysA[0x20];   // BSScrapArray<TESKey *>, 0x0
    const TESForm *pLockpick;   // 0x20
    bool bHasLockpick;   // 0x28
};   // 0x30
