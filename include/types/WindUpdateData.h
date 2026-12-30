// WindUpdateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct WindUpdateData
{
public:
    float fWindDirectionX;   // 0x0
    float fWindDirectionY;   // 0x4
    float fWindMinSpeed;   // 0x8
    float fWindMaxSpeed;   // 0xc
    float fWindFrequency;   // 0x10
};   // 0x14
