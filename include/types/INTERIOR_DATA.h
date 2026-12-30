// INTERIOR_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSDirectionalAmbientLightingColors.h"

struct INTERIOR_DATA
{
public:
    unsigned int iAmbient;   // 0x0
    unsigned int iDirectional;   // 0x4
    unsigned int iFogColorNear;   // 0x8
    float fFogNear;   // 0xc
    float fFogFar;   // 0x10
    unsigned int iDirectionalXY;   // 0x14
    unsigned int iDirectionalZ;   // 0x18
    float fDirectionalFade;   // 0x1c
    float fClipDist;   // 0x20
    float fFogPower;   // 0x24
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;   // 0x28
    unsigned int iFogColorFar;   // 0x48
    float fFogClamp;   // 0x4c
    float fLightFadeStart;   // 0x50
    float fLightFadeEnd;   // 0x54
    unsigned int uiLightingTemplateInheritanceFlags;   // 0x58
    float fFogHeightMid;   // 0x5c
    float fFogHeightRange;   // 0x60
    unsigned int iFogColorHighNear;   // 0x64
    unsigned int iFogColorHighFar;   // 0x68
    float fFogHighDensityScale;   // 0x6c
    float fFogNearColorScale;   // 0x70
    float fFogFarColorScale;   // 0x74
    float fFogHighNearColorScale;   // 0x78
    float fFogHighFarColorScale;   // 0x7c
    float fFogFarHeightMid;   // 0x80
    float fFogFarHeightRange;   // 0x84
    unsigned int iInteriorOffset;   // 0x88
};   // 0x8c
