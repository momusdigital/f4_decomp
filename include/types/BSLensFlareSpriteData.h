// BSLensFlareSpriteData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColor.h"

struct BSLensFlareSpriteData
{
public:
    NiColor Color;   // 0x0
    float fWidth;   // 0xc
    float fHeight;   // 0x10
    float fPosition;   // 0x14
    float fAngularFade;   // 0x18
    float fOpacity;   // 0x1c
    unsigned int uiFlags;   // 0x20
};   // 0x24
