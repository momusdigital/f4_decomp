#pragma once
#include "f4_common.h"

class BSDataBufferHeapAllocator
{

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static char *Allocate(unsigned int);
};
