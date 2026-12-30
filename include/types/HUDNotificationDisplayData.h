// HUDNotificationDisplayData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

struct HUDNotificationDisplayData
{
public:
    BSFixedStringCS PrefixText;   // 0x0
    BSFixedStringCS MessageText;   // 0x8
};   // 0x10
