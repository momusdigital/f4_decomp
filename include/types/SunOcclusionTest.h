// SunOcclusionTest: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SunOcclusionTest
{
public:
    void *pOcclusionQuery;   // BSGraphics::OcclusionQuery *, 0x0
    float fPercentOccluded;   // 0x8
    unsigned int uiPixelCount;   // 0xc
    unsigned int uiFrameCount;   // 0x10
    bool bWaiting;   // 0x14
};   // 0x18
