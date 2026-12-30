// HUDDirectionalHitIndicatorData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct HUDDirectionalHitIndicatorData
{
public:
    unsigned __int64 TimeHitOccurred;   // 0x0
    float AngleToPlayer;   // 0x8
    float CalculatedAlpha;   // 0xc
    __declspec(align(4)) uint8_t hWhoHitMe[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x10
    bool IsNew;   // 0x14
};   // 0x18
