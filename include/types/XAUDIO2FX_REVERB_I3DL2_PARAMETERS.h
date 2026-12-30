// XAUDIO2FX_REVERB_I3DL2_PARAMETERS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS
{
public:
    float WetDryMix;   // 0x0
    int Room;   // 0x4
    int RoomHF;   // 0x8
    float RoomRolloffFactor;   // 0xc
    float DecayTime;   // 0x10
    float DecayHFRatio;   // 0x14
    int Reflections;   // 0x18
    float ReflectionsDelay;   // 0x1c
    int Reverb;   // 0x20
    float ReverbDelay;   // 0x24
    float Diffusion;   // 0x28
    float Density;   // 0x2c
    float HFReference;   // 0x30
};   // 0x34
