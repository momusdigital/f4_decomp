// hkMallocAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkMallocAllocator : public hkMemoryAllocator
{
public:
    virtual ~hkMallocAllocator();
    virtual void blockFree(void *, int);
    virtual int getAllocatedSize(const void *, int) const;

    int m_align;   // 0x8
    unsigned int m_currentUsed;   // 0xc
    unsigned int m_peakUse;   // 0x10
};   // 0x18
