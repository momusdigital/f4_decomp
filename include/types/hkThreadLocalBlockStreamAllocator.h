// hkThreadLocalBlockStreamAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkThreadLocalBlockStreamAllocator
{
public:
    void *blockAlloc();
    void blockFree(void *);
    void blockFreeBatch(void **, int);
    void clear();

    int m_threadId;   // 0x0
    __declspec(align(8)) uint8_t m_blockStreamAllocator[0x8];   // hkPadSpu<hkBlockStreamAllocator *>, 0x8
    __declspec(align(4)) uint8_t m_numFreeBlocks[0x4];   // hkPadSpu<int>, 0x10
    void *m_freeBlocks[8];   // hkBlockStreamBase::Block *, 0x18
};   // 0x58
