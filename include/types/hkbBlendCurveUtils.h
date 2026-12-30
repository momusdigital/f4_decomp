// hkbBlendCurveUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int, float);
    static float computeFractionOfRemaining(int, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x1
