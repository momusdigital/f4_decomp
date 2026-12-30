// ExpressionOperand: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ExpressionOperand
{
public:
    char Type;   // 0x0
    union
    {
        int eoLong;   // 0x4
        float eoDouble;   // 0x4
    };
};   // 0x8
