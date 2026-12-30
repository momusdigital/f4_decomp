// StaticAvoidNode: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct StaticAvoidNode
{
public:
    NiPoint3 Location;   // 0x0
    float fRadius;   // 0xc
    unsigned int uiFlags;   // 0x10
};   // 0x14
