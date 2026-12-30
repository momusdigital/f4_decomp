// GrassParam: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class GrassParam
{
public:
    const char *pcGeomFilename;   // 0x0
    unsigned int iGrassID;   // 0x8
    float fPositionRange;   // 0xc
    float fHeightRange;   // 0x10
    float fColorRange;   // 0x14
    float fWaveOffsetRange;   // 0x18
    float fWavePeriod;   // 0x1c
    bool bVertexLighting;   // 0x20
    bool bUniformScaing;   // 0x21
    bool bFitToSlope;   // 0x22
    bool bWind;   // 0x23
};   // 0x28
