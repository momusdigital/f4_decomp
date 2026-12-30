// MovementUpdateDataLargeDelta: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerOutputDataLargeDelta.h"
#include "types/MovementHandlerUpdateDataLargeDelta.h"
#include "types/MovementPathManagerUpdateData.h"
#include "types/MovementPlannerUpdateDataLargeDelta.h"

struct MovementUpdateDataLargeDelta
{
public:
    MovementPathManagerUpdateData PathManagerUpdateData;   // 0x0
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;   // 0x8
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;   // 0xc
    MovementHandlerOutputDataLargeDelta HandlerOutputData;   // 0x20
};   // 0x38
