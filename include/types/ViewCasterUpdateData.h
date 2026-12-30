// ViewCasterUpdateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ViewCasterData.h"

struct ViewCasterUpdateData
{
public:
    ViewCasterData CurrentVCData;   // 0x0
    bool PlayerShouldActivate;   // 0x28
    __declspec(align(4)) uint8_t eActorLifeState[0x8];   // BSTOptional<enum ACTOR_LIFE_STATE>, 0x2c
};   // 0x38
