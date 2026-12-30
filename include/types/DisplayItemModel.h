// DisplayItemModel: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BaseLoadedInventoryModel.h"

struct DisplayItemModel : public BaseLoadedInventoryModel
{
public:
    float fItemRotation;   // 0x40
    unsigned int uiUniqueIndex;   // 0x44
    unsigned short uiColumn;   // 0x48
    unsigned short uiIndex;   // 0x4a
    unsigned short uiRow;   // 0x4c
};   // 0x50
