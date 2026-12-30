// BSTObjectArenaScrapAlloc: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void *Allocate(unsigned int) const;
    void Deallocate(void *) const;
};   // 0x8
