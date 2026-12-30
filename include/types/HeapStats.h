// HeapStats: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct HeapStats
{
public:
    const char *pHeapName;   // 0x0
    unsigned __int64 MemHeapSize;   // 0x8
    unsigned __int64 MemHeapCommitted;   // 0x10
    unsigned __int64 iMemAllocatedToBlocks;   // 0x18
    int iNumBlocks;   // 0x20
    int iNumFreeBlocks;   // 0x24
    unsigned __int64 iMemFreeInBlocks;   // 0x28
    unsigned __int64 iMemUsedInBlocks;   // 0x30
    unsigned __int64 iSmallestFreeBlock;   // 0x38
    unsigned __int64 iLargestFreeBlock;   // 0x40
    unsigned __int64 iHeapOverhead;   // 0x48
    unsigned __int64 iFreeListOverhead;   // 0x50
    unsigned __int64 iBlockOverhead;   // 0x58
    unsigned __int64 iTotalFree;   // 0x60
};   // 0x68
