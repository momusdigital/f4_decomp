// ExpiredNavmeshesReadLock: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ExpiredNavmeshesReadLock
{
public:
    void Lock();
    void Unlock();

    bool bLocked;   // 0x0
};   // 0x1
