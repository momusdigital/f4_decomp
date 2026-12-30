// __m128i: union
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

union __m128i
{
public:
    union
    {
        char m128i_i8[16];   // 0x0
        short m128i_i16[8];   // 0x0
        int m128i_i32[4];   // 0x0
        __int64 m128i_i64[2];   // 0x0
        unsigned char m128i_u8[16];   // 0x0
        unsigned short m128i_u16[8];   // 0x0
        unsigned int m128i_u32[4];   // 0x0
        unsigned __int64 m128i_u64[2];   // 0x0
    };
};   // 0x10
