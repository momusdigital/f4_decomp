// hkQuadDouble64: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/__m128d.h"

struct hkQuadDouble64
{
public:
    __m128d xy;   // 0x0
    __m128d zw;   // 0x10
};   // 0x20
