// PeriodicUpdateTimer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSPrecisionTimer.h"

class PeriodicUpdateTimer : public BSPrecisionTimer
{
public:
    unsigned int uiUpdateCount;   // 0x10
    bool bStopped;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckStop(unsigned int);
};   // 0x18
