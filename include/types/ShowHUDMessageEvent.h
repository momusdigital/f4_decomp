// ShowHUDMessageEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct ShowHUDMessageEvent
{
public:
    BSFixedString MessageText;   // 0x0
    BSFixedString SoundName;   // 0x8
    bool CanBeThrottled;   // 0x10
    bool IsWarningMessage;   // 0x11
    bool IsRadioMessage;   // 0x12
};   // 0x18
