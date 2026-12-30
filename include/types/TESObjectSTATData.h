// TESObjectSTATData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSMaterialObject;

struct TESObjectSTATData
{
public:
    BGSMaterialObject *pMaterialObj;   // 0x0
    float fMaterialThresholdAngle;   // 0x8
    float fLeafAmplitude;   // 0xc
    float fLeafFrequency;   // 0x10
};   // 0x18
