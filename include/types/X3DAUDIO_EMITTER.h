// X3DAUDIO_EMITTER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_D3DVECTOR.h"

struct X3DAUDIO_CONE;
struct X3DAUDIO_DISTANCE_CURVE;

struct X3DAUDIO_EMITTER
{
public:
    X3DAUDIO_CONE *pCone;   // 0x0
    _D3DVECTOR OrientFront;   // 0x8
    _D3DVECTOR OrientTop;   // 0x14
    _D3DVECTOR Position;   // 0x20
    _D3DVECTOR Velocity;   // 0x2c
    float InnerRadius;   // 0x38
    float InnerRadiusAngle;   // 0x3c
    unsigned int ChannelCount;   // 0x40
    float ChannelRadius;   // 0x44
    float *pChannelAzimuths;   // 0x48
    X3DAUDIO_DISTANCE_CURVE *pVolumeCurve;   // 0x50
    X3DAUDIO_DISTANCE_CURVE *pLFECurve;   // 0x58
    X3DAUDIO_DISTANCE_CURVE *pLPFDirectCurve;   // 0x60
    X3DAUDIO_DISTANCE_CURVE *pLPFReverbCurve;   // 0x68
    X3DAUDIO_DISTANCE_CURVE *pReverbCurve;   // 0x70
    float CurveDistanceScaler;   // 0x78
    float DopplerScaler;   // 0x7c
};   // 0x80
