// ThrottleMessageData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/ManualCountdownTimer.h"

struct ThrottleMessageData
{
public:
    BSFixedString MessageText;   // 0x0
    ManualCountdownTimer ThrottleTimer;   // 0x8
};   // 0x18
