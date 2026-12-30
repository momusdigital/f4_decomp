// PlayerCoverData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct PlayerCoverData
{
public:
    NiPoint3 CoverLocation;   // 0x0
    NiPoint3 PeekLocation;   // 0xc
    float fPeekTimer;   // 0x18
    float fUpdateTimer;   // 0x1c
    float fBlockedTimer;   // 0x20
    int ePeekState;   // 0x24
    bool bGunBlocked;   // 0x28
};   // 0x2c
