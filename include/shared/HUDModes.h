#pragma once
#include "f4_common.h"

struct HUDModes {
    uint8_t ValidHUDModesA[0x18];           // BSTArray<HUDModeType>
    uint32_t ePowerArmorHUDVisibilityRule;  // +0x18
    bool bCanBeVisible;                     // +0x1c
};
