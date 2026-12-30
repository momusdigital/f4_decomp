// BGSMod::Filter
// src: PC_PDB_2019
#pragma once

namespace BGSMod
{
namespace Filter
{
    enum OP
    {
        OP_FLOAT,
        OP_INT,
        OP_STRING,
        OP_PAIRS,
        OP_PROPERTY,
        OP_PROPERTYI,
        OP_NAME = 0x20,
        OP_LEVEL,
        OP_MOD,
        OP_AND = 0x40,
        OP_OR,
        OP_NOT,
        OP_SPAREN,
        OP_EPAREN,
        OP_EQ = 0x80,
        OP_NE,
        OP_LT,
        OP_LE,
        OP_GT,
        OP_GE,
        OP_WITHIN,
        OP_NONE = 0xff,
    };
}
}
