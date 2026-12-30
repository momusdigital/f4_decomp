// OBJ_LIGH: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct OBJ_LIGH
{
public:
    int time;   // 0x0
    unsigned int radius;   // 0x4
    unsigned int color;   // 0x8
    unsigned int flags;   // 0xc
    float fFallOffExponent;   // 0x10
    float fFOV;   // 0x14
    float fNearDistance;   // 0x18
    float fFlickerPeriodRecip;   // 0x1c
    float fFlickerIntensityAmplitude;   // 0x20
    float fFlickerMovementAmplitude;   // 0x24
    float fAttenConstant;   // 0x28
    float fAttenScalar;   // 0x2c
    float fAttenExponent;   // 0x30
    float GodrayNearClipDistance;   // 0x34
};   // 0x38
