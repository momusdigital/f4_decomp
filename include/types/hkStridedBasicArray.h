// hkStridedBasicArray: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkStridedBasicArray
{
public:
    int m_type;   // 0x0
    int m_tupleSize;   // 0x4
    void *m_data;   // 0x8
    int m_size;   // 0x10
    int m_stride;   // 0x14
};   // 0x18
