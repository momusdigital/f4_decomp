// SaveLoadMessageStringData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSFixedStringCS.h"

struct SaveLoadMessageStringData
{
public:
    BSFixedStringCS MessageString;   // 0x0
    BSFixedString SoundIDString;   // 0x8
};   // 0x10
