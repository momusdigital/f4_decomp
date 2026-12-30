// BSPrecisionTimeStamp: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPrecisionTimeStamp
{
public:
    void Reset();
    float ElapsedTime() const;

    __int64 iTimeStamp;   // 0x0
};   // 0x8
