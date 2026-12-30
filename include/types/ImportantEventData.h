// ImportantEventData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct ImportantEventData
{
public:
    BSFixedString EventName;   // 0x0
    __declspec(align(8)) uint8_t ClipGeneratorNameA[0x18];   // BSTSmallArray<BSFixedString,1>, 0x8
    bool bMotionDriven;   // 0x20
};   // 0x28
