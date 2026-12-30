// NV_GET_CURRENT_SLI_STATE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NV_GET_CURRENT_SLI_STATE
{
public:
    unsigned long version;   // 0x0
    unsigned long maxNumAFRGroups;   // 0x4
    unsigned long numAFRGroups;   // 0x8
    unsigned long currentAFRIndex;   // 0xc
    unsigned long nextFrameAFRIndex;   // 0x10
    unsigned long previousFrameAFRIndex;   // 0x14
    unsigned long bIsCurAFRGroupNew;   // 0x18
};   // 0x1c
