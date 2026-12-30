// BGSHazardData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSImpactDataSet;
class BGSSoundDescriptorForm;
class MagicItem;
class TESObjectLIGH;

struct BGSHazardData
{
public:
    unsigned int uiLimit;   // 0x0
    float fRadius;   // 0x4
    float fLifetime;   // 0x8
    float fImageSpaceRadius;   // 0xc
    float fTargetInterval;   // 0x10
    unsigned int uiFlags;   // 0x14
    MagicItem *pSpell;   // 0x18
    TESObjectLIGH *pLight;   // 0x20
    BGSImpactDataSet *pImpactDataSet;   // 0x28
    BGSSoundDescriptorForm *pSound;   // 0x30
    float fFullEffectRadius;   // 0x38
    float fTaperWeight;   // 0x3c
    float fTaperCurve;   // 0x40
};   // 0x48
