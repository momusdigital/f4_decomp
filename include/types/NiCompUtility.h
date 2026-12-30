// NiCompUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiCompUtility
{
public:
    static void DecompressFloatArray(const short *, unsigned int, float, float, float *, unsigned int);
    static void GetMinMax(const float *, unsigned int, float &, float &);
};   // 0x1
