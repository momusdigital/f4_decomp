// MovementHandlerAgentUpdateDataSmallDelta: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MovementHandlerAgentUpdateDataSmallDelta
{
public:
    __declspec(align(8)) uint8_t rUpdateData[0x8];   // MovementHandlerUpdateDataSmallDelta &, 0x0
    __declspec(align(8)) uint8_t rOutputDataSoFar[0x8];   // MovementHandlerOutputDataSmallDelta &, 0x8
};   // 0x10
