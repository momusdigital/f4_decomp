// UpdateWorkStruct: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct UpdateWorkStruct
{
public:
    unsigned int m_nodeIdx;   // 0x0
    int m_bufferStartIdx;   // 0x4
    int m_numValidEntries;   // 0x8
    int m_bufferSize;   // 0xc
    int m_writeIdxBufferIdx;   // 0x10
    int m_tHelperIdx;   // 0x14
};   // 0x18
