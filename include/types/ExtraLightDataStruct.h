// ExtraLightDataStruct: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ExtraLightDataStruct
{
public:
    bool IsDefault() const;

    float fFOV;   // 0x0
    float fFade;   // 0x4
    float fEndDistanceCap;   // 0x8
    float fShadowDepthBias;   // 0xc
    float fSpotNearClip;   // 0x10
    float fVolumetricLightIntensity;   // 0x14
};   // 0x18
