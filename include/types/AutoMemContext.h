// AutoMemContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class AutoMemContext
{
public:
    void Enter(int, bool, const char *, int);
    void Leave();

    int iOldMemContext;   // 0x0
};   // 0x4
