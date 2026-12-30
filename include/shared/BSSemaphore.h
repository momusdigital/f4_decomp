#pragma once
#include "f4_common.h"

class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int Signal(int);
    int Signal();
    int Wait(int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Test();
};
