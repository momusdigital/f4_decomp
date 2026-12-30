// BGSSaveLoadFormHeader: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSNumericIDIndex.h"
#include "types/BGSSaveLoadFormInfo.h"

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
public:
    BGSNumericIDIndex FormIDIndex;   // 0x0
    BGSChangeFlags iChangeFlags;   // 0x3
    BGSSaveLoadFormInfo FormInfo;   // 0x7
    unsigned char cVersion;   // 0x8
};   // 0x9
#pragma pack(pop)
