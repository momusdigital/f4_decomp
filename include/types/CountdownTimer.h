// CountdownTimer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int);

    unsigned __int64 StartTime;   // 0x0
    unsigned __int64 EndTime;   // 0x8
    bool IsActive;   // 0x10
};   // 0x18
