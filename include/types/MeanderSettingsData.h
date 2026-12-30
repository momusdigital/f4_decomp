// MeanderSettingsData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"

struct MeanderSettingsData
{
public:
    // src: PC_PDB_2019
    enum MeanderType
    {
        MT_None,
        MT_StartLeft,
        MT_StartRight,
    };

    int eType;   // 0x0
    NiPoint2 AmplitudeRange;   // 0x4
    NiPoint2 WavelengthRange;   // 0xc
};   // 0x14
