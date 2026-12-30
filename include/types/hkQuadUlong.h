// hkQuadUlong: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/__m128i.h"

struct hkQuadUlong
{
public:
    __m128i xy;   // 0x0
    __m128i zw;   // 0x10
};   // 0x20
