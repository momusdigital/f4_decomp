// IDLE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct IDLE_DATA
{
public:
    unsigned char cLoopMin;   // 0x0
    unsigned char cLoopMax;   // 0x1
    unsigned char cFlags;   // 0x2
    unsigned short sReplayDelay;   // 0x4
};   // 0x6
