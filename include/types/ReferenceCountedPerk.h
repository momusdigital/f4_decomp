// ReferenceCountedPerk: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSPerk;

struct ReferenceCountedPerk
{
public:
    BGSPerk *pPerk;   // 0x0
    unsigned int uiCount;   // 0x8
};   // 0x10
