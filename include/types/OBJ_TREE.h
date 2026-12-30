// OBJ_TREE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct OBJ_TREE
{
public:
    float fTrunkFlexibility;   // 0x0
    float fBranchFlexibility;   // 0x4
    float fTrunkAmplitude;   // 0x8
    float fFrontAmplitude;   // 0xc
    float fBackAmplitude;   // 0x10
    float fSideAmplitude;   // 0x14
    float fFrontFrequency;   // 0x18
    float fBackFrequency;   // 0x1c
    float fSideFrequency;   // 0x20
    float fLeafFlexibility;   // 0x24
    float fLeafAmplitude;   // 0x28
    float fLeafFrequency;   // 0x2c
};   // 0x30
