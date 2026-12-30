// BSCountedSemaphore: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSemaphoreBase.h"

class BSCountedSemaphore : public BSSemaphoreBase
{
public:
    int iCount;   // 0x8
    int iMaxCount;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int Signal(int);
    int Signal();
    int Wait();
};   // 0x10
