// MovementCorrectionData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct MovementCorrectionData
{
public:
    NiPoint3 TargetLocation;   // 0x0
    NiPoint3 TargetRotation;   // 0xc
    NiPoint3 TranslationCorrection;   // 0x18
    NiPoint3 RotationCorrection;   // 0x24
    NiPoint3 StartVelocity;   // 0x30
    NiPoint3 EndVelocity;   // 0x3c
    NiPoint3 StartRotSpeed;   // 0x48
    NiPoint3 EndRotSpeed;   // 0x54
    float fCorrectionStartTime;   // 0x60
    float fCorrectionEndTime;   // 0x64
    float fCorrectionStartRotateTime;   // 0x68
    float fCorrectionEndRotateTime;   // 0x6c
    float fTotalTime;   // 0x70
};   // 0x74
