// BGSFormChanges: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSUnloadedFormBuffer.h"

class BGSFormChanges
{
public:
    BGSChangeFlags iChangeFlags;   // 0x0
    BGSUnloadedFormBuffer UnloadedFormBuffer;   // 0x8
};   // 0x10
