// FlexExtSmoothTimeStepper: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FlexExtSmoothTimeStepper
{
public:
    void Push(float);
    float Pull() const;

    float mData[128];   // 0x0
    int mCount;   // 0x200
    float mMaxDt;   // 0x204
};   // 0x208
