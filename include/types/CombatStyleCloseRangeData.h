// CombatStyleCloseRangeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CombatStyleCloseRangeData
{
public:
    float fCircleMult;   // 0x0
    float fFallbackMult;   // 0x4
    float fFlankDistanceMult;   // 0x8
    float fStalkTimeMult;   // 0xc
    float fChargeDistanceMult;   // 0x10
    float fFlipThrowProbability;   // 0x14
    float fSprintChargeProbability;   // 0x18
    float fSideswipeProbability;   // 0x1c
    float fDisengageProbability;   // 0x20
    unsigned int iThrowMaxTargets;   // 0x24
    float fFlankVarianceMult;   // 0x28
};   // 0x2c
