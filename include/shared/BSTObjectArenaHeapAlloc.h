#pragma once
#include "f4_common.h"

struct BSTObjectArenaHeapAlloc {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *Allocate(unsigned int) const;
    void Deallocate(void *) const;
};
