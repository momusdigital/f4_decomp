// HUDSubtitleDisplayData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

struct HUDSubtitleDisplayData
{
public:
    BSFixedStringCS SpeakerName;   // 0x0
    BSFixedStringCS SubtitleText;   // 0x8
};   // 0x10
