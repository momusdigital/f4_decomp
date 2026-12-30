// AIPerkData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSPerkEntry.h"

struct AIPerkData
{
public:
    BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator> PerkEntryArrays[158];   // 0x0
};   // 0xed0
