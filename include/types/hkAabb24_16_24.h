// hkAabb24_16_24: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkAabb24_16_24
{
public:
    static unsigned __int64 yzDisjoint(const hkAabb24_16_24 &, const hkAabb24_16_24 &);

    __declspec(align(8)) uint8_t m_min[0x8];   // hkAabb24_16_24::Coords, 0x0
    __declspec(align(8)) uint8_t m_max[0x8];   // hkAabb24_16_24::Coords, 0x8
};   // 0x10
