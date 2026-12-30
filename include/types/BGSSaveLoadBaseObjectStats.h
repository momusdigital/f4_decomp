// BGSSaveLoadBaseObjectStats: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSChangeFlags.h"

class TESForm;

struct BGSSaveLoadBaseObjectStats
{
public:
    TESForm *pBaseObject;   // 0x0
    unsigned int uiCount;   // 0x8
    unsigned int uiSize;   // 0xc
    BGSChangeFlags iChangeFlags;   // 0x10
};   // 0x18
