// BSMemStorageHeapAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSMemStorageHeapAllocator
{
public:

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char *Allocate(unsigned __int64);
    static void Destroy(unsigned char *);
};   // 0x1
