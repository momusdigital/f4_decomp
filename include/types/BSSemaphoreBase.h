// BSSemaphoreBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSemaphoreBase
{
public:
    int Signal(int);
    int Signal();
    int Wait(int);

    void *hSemaphore;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Test();
};   // 0x8
