// BSSafeSleep: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSafeSleep
{
public:
    void Reset();
    void Sleep();

    unsigned int uiCounter;   // 0x0
};   // 0x4
