// BSBitFieldHeapAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSBitFieldHeapAllocator
{
public:
    void Allocate(unsigned int);

    unsigned int *pBuffer;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Deallocate();
};   // 0x8
