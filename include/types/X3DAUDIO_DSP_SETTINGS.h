// X3DAUDIO_DSP_SETTINGS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct X3DAUDIO_DSP_SETTINGS
{
public:
    float *pMatrixCoefficients;   // 0x0
    float *pDelayTimes;   // 0x8
    unsigned int SrcChannelCount;   // 0x10
    unsigned int DstChannelCount;   // 0x14
    float LPFDirectCoefficient;   // 0x18
    float LPFReverbCoefficient;   // 0x1c
    float ReverbLevel;   // 0x20
    float DopplerFactor;   // 0x24
    float EmitterToListenerAngle;   // 0x28
    float EmitterToListenerDistance;   // 0x2c
    float EmitterVelocityComponent;   // 0x30
    float ListenerVelocityComponent;   // 0x34
};   // 0x38
