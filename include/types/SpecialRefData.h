// SpecialRefData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/UnloadedRefData.h"

class BGSLocationRefType;

struct SpecialRefData
{
public:
    BGSLocationRefType *pType;   // 0x0
    UnloadedRefData RefData;   // 0x8
};   // 0x18
