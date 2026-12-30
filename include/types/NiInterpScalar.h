// NiInterpScalar: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiInterpScalar
{
public:
    static void AdjustBezier(float, float, float &, float, float, float &, float, float, float &, float &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float Linear(float, float, float);
    static float Bezier(float, float, float, float, float);
    static float TCB(float, float, float, float, float);
};   // 0x1
