// RADIO_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct RADIO_DATA
{
public:
    void Copy(RADIO_DATA *);

    float fRadioStation;   // 0x0
    float fMinWeakSignalRange;   // 0x4
    float fMaxWeakSignalRange;   // 0x8
    bool bIgnoreDistanceCheck;   // 0xc
};   // 0x10
