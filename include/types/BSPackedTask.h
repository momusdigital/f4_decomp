// BSPackedTask: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSPackedTask
{
public:
    __declspec(align(8)) uint8_t pTaskDataA[0x80];   // BSPackedTask::PackedTaskVariantData[128], 0x0
};   // 0x80
