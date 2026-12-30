// DECAL_DATA_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct DECAL_DATA_DATA
{
public:
    float fDecalMinWidth;   // 0x0
    float fDecalMaxWidth;   // 0x4
    float fDecalMinHeight;   // 0x8
    float fDecalMaxHeight;   // 0xc
    float fDepth;   // 0x10
    float fShininess;   // 0x14
    float fParallaxScale;   // 0x18
    unsigned char cParallaxPasses;   // 0x1c
    unsigned char cFlags;   // 0x1d
    unsigned int iColor;   // 0x20
};   // 0x24
