// CombatStyleMeleeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CombatStyleMeleeData
{
public:
    float fAttackIncapacitatedMult;   // 0x0
    float fPowerAttackIncapacitatedMult;   // 0x4
    float fPowerAttackBlockingMult;   // 0x8
    float fBashMult;   // 0xc
    float fBashRecoiledMult;   // 0x10
    float fBashAttackMult;   // 0x14
    float fBashPowerAttackMult;   // 0x18
    float fSpecialAttackMult;   // 0x1c
    float fBlockWhenIncapacitatedMult;   // 0x20
    float fAttackWhenIncapacitatedMult;   // 0x24
};   // 0x28
