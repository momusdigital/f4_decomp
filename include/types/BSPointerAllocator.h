// BSPointerAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPointerAllocator
{
public:
    void *Allocate();
    void Deallocate(void *);
};   // 0x1
