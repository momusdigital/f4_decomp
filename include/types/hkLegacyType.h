// hkLegacyType: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkLegacyType
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        TYPE_VOID,
        TYPE_BYTE,
        TYPE_INT,
        TYPE_REAL,
        TYPE_VEC_4,
        TYPE_VEC_8,
        TYPE_VEC_12,
        TYPE_VEC_16,
        TYPE_OBJECT,
        TYPE_STRUCT,
        TYPE_CSTRING,
        TYPE_NUM_BASIC_TYPES,
        TYPE_MASK_BASIC_TYPES = 0xf,
        TYPE_ARRAY,
        TYPE_ARRAY_BYTE,
        TYPE_ARRAY_INT,
        TYPE_ARRAY_REAL,
        TYPE_ARRAY_VEC_4,
        TYPE_ARRAY_VEC_8,
        TYPE_ARRAY_VEC_12,
        TYPE_ARRAY_VEC_16,
        TYPE_ARRAY_OBJECT,
        TYPE_ARRAY_STRUCT,
        TYPE_ARRAY_CSTRING,
        TYPE_TUPLE = 0x20,
        TYPE_TUPLE_BYTE,
        TYPE_TUPLE_INT,
        TYPE_TUPLE_REAL,
        TYPE_TUPLE_VEC_4,
        TYPE_TUPLE_VEC_8,
        TYPE_TUPLE_VEC_12,
        TYPE_TUPLE_VEC_16,
        TYPE_TUPLE_OBJECT,
        TYPE_TUPLE_STRUCT,
        TYPE_TUPLE_CSTRING,
    };

};   // 0x1
