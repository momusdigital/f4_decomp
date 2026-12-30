// MemoryStats: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MemoryStats
{
public:
    const char *pName;   // 0x0
    unsigned __int64 uiUsedSize;   // 0x8
    unsigned __int64 uiCommittedSize;   // 0x10
    unsigned __int64 uiReservedSize;   // 0x18
    unsigned int uiOverhead;   // 0x20
    unsigned __int64 uiFreeSize;   // 0x28
};   // 0x30
