// EntryPointPerkEntryData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct EntryPointPerkEntryData
{
public:
    unsigned char cEntryPoint;   // 0x0
    unsigned char cFunction;   // 0x1
    unsigned char cNumConditions;   // 0x2
};   // 0x3
