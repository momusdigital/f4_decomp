// BSAnimationGraphEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct BSAnimationGraphEvent
{
public:
    const __int64 uiHolderIDC;   // 0x0
    const BSFixedString TagC;   // 0x8
    const BSFixedString PayloadC;   // 0x10
};   // 0x18
