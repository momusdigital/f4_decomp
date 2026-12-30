// X3DAUDIO_CONE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct X3DAUDIO_CONE
{
public:
    float InnerAngle;   // 0x0
    float OuterAngle;   // 0x4
    float InnerVolume;   // 0x8
    float OuterVolume;   // 0xc
    float InnerLPF;   // 0x10
    float OuterLPF;   // 0x14
    float InnerReverb;   // 0x18
    float OuterReverb;   // 0x1c
};   // 0x20
