// hkaNURBS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;

class hkaNURBS
{
public:
    static void ApproximateCurve(int, const float *, const hkVector4f *, int, float, int *, float *, int *, hkVector4f *);
    static int Bin(int, int);
    static int Factorial(int);
};   // 0x1
