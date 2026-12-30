// HUDEnemyHealthDisplayData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct HUDEnemyHealthDisplayData
{
public:
    BSFixedString TargetName;   // 0x0
    float EnemyHealth;   // 0x8
    float BackgroundHealth;   // 0xc
    bool UseHUDWarningColor;   // 0x10
    bool ShowLegendaryIcon;   // 0x11
    bool ShowSkullIcon;   // 0x12
};   // 0x18
