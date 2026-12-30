// AimModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"

class NiPoint2;

class AimModel
{
public:
    void Update(float);
    void ApplyShotRecoil();
    void GetFireConeRadiusExtents(float &, float &) const;
    float GetFireConeRadius() const;
    void ApplyAimAdjust(NiPoint2 &);

    __declspec(align(8)) uint8_t AimModelData[0x40];   // BGSAimModel::Data, 0x0
    __declspec(align(8)) uint8_t RecoilSpring[0x14];   // BSSpring::SpringState<NiPoint2>, 0x40
    __declspec(align(4)) uint8_t RecoilDiminishSpring[0x14];   // BSSpring::SpringState<NiPoint2>, 0x54
    NiPoint2 TargetRecoilRad;   // 0x68
    NiPoint2 CurrentRecoilRad;   // 0x70
    NiPoint2 PrevRecoilRad;   // 0x78
    NiPoint2 PreShotAimRad;   // 0x80
    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x88
    float fFireConeSize;   // 0x90
    float fLastShotDeltaMs;   // 0x94
    unsigned int uiContinuousShots;   // 0x98
};   // 0xa0
