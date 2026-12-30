#pragma once
#include "f4_common.h"

class hkMemoryAllocator;
struct hkDefaultMemoryTrackerAllocator {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkMemoryAllocator &get(void *);
};
