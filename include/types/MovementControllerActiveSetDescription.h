// MovementControllerActiveSetDescription: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MovementControllerActiveSetDescription
{
public:
    __declspec(align(8)) uint8_t Arbiters[0x110];   // BSTSmallArray<MovementControllerActiveSetDescription::Description,8>, 0x0
    __declspec(align(8)) uint8_t Agents[0x410];   // BSTSmallArray<MovementControllerActiveSetDescription::Description,32>, 0x110
};   // 0x520
