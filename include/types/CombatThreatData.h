// CombatThreatData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectREFR;

class CombatThreatData
{
public:
    unsigned int uiThreatType;   // 0x0
    TESObjectREFR *pThreat;   // 0x8
    float fDamage;   // 0x10
    float fRadius;   // 0x14
    float fStartTime;   // 0x18
    float fEndTime;   // 0x1c
    float fLength;   // 0x20
    float fHeight;   // 0x24
    float fAngle;   // 0x28
    float fGravity;   // 0x2c
    unsigned int uiFlags;   // 0x30
};   // 0x38
