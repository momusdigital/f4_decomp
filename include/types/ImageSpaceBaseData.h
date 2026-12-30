// ImageSpaceBaseData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ImageSpaceBaseData
{
public:
    static void WeightedAdd(ImageSpaceBaseData &, const ImageSpaceBaseData &, float);
    static void Blend(ImageSpaceBaseData &, const ImageSpaceBaseData &, const ImageSpaceBaseData &, float);

    float fHDRDataA[9];   // 0x0
    float fCinematicDataA[3];   // 0x24
    float fTintDataA[4];   // 0x30
    float fDOFDataA[6];   // 0x40
};   // 0x58
