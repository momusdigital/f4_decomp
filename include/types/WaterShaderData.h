// WaterShaderData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct WaterShaderData
{
public:
    void Initialize();

    float MaxDepth;   // 0x0
    unsigned int ShallowWaterColor;   // 0x4
    unsigned int DeepWaterColor;   // 0x8
    float ShallowFogColorRange;   // 0xc
    float DeepFogColorRange;   // 0x10
    float ShallowAlpha;   // 0x14
    float DeepAlpha;   // 0x18
    float ShallowFogAlphaRange;   // 0x1c
    float DeepFogAlphaRange;   // 0x20
    unsigned int UnderwaterFogColor;   // 0x24
    float UnderwaterFogAmount;   // 0x28
    float UnderwaterFogDistNear;   // 0x2c
    float UnderwaterFogDistFar;   // 0x30
    float NormalMagnitude;   // 0x34
    float NormalFalloffShallow;   // 0x38
    float NormalFalloffDeep;   // 0x3c
    float ReflectionAmount;   // 0x40
    float FresnelAmount;   // 0x44
    float SurfaceEffectFalloff;   // 0x48
    float DisplacementForce;   // 0x4c
    float DisplacementVelocity;   // 0x50
    float DisplacementFalloff;   // 0x54
    float DisplacementDampener;   // 0x58
    float DisplacementSize;   // 0x5c
    unsigned int ReflectionWaterColor;   // 0x60
    float SunSpecularPower;   // 0x64
    float SunSpecularMagnitude;   // 0x68
    float SunSparklePower;   // 0x6c
    float SunSparkleMagnitude;   // 0x70
    float LightRadius;   // 0x74
    float LightBrightness;   // 0x78
    float Shininess;   // 0x7c
    float NoiseWindDirectionA[3];   // 0x80
    float NoiseWindSpeedA[3];   // 0x8c
    float AmplitudeA[3];   // 0x98
    float UVScaleA[3];   // 0xa4
    float NoiseFalloff[3];   // 0xb0
    float SiltAmount;   // 0xbc
    unsigned int LightSiltColor;   // 0xc0
    unsigned int DarkSiltColor;   // 0xc4
    bool SsrEnabled;   // 0xc8
};   // 0xcc
