// HUDModeInitParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class HUDModeType;

struct HUDModeInitParams
{
public:
    const HUDModeType *pValidHUDModes;   // 0x0
    unsigned int NumHUDModes;   // 0x8
    int ePowerArmorHUDVisibilityRule;   // 0xc
};   // 0x10
