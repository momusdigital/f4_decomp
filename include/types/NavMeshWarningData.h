// NavMeshWarningData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NavMeshWarningData
{
public:
    unsigned int NavmeshID;   // 0x0
    unsigned short iTriangle0;   // 0x4
    unsigned short iTriangle1;   // 0x6
    int eLevel;   // 0x8
    int eType;   // 0xc
};   // 0x10
