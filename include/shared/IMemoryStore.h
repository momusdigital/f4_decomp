#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (base of ScrapHeap)
class IMemoryTracker;
class IMemoryStore {
public:
    virtual ~IMemoryStore();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeallocateAlign(IMemoryTracker *, bool, void *&);
};
