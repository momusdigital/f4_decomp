// NiSmallObjectAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFixedAllocator.h"

class NiSmallObjectAllocator
{
public:
    void *Allocate(unsigned __int64);
    void Deallocate(void *, unsigned __int64);

    NiFixedAllocator m_kPool[256];   // 0x0
};   // 0x6800
