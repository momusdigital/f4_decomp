// TESQuestStageItemDoneEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct TESQuestStageItemDoneEvent
{
public:
    unsigned int uiQuestFormID;   // 0x0
    unsigned short usStageID;   // 0x4
    unsigned char ucItemID;   // 0x6
};   // 0x8
