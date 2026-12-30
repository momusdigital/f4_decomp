// BSTAlignedScrapArrayAllocatorBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ScrapHeap;

class BSTAlignedScrapArrayAllocatorBase
{
public:
    bool Allocate(unsigned char, unsigned int, unsigned int);
    bool Reallocate(unsigned char, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void Deallocate();

    ScrapHeap *pScrapHeap;   // 0x0
    void *pBuffer;   // 0x8
    unsigned int iAllocSize;   // 0x10
};   // 0x18
