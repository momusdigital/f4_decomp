// TESRegionSound: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSoundDescriptorForm;

struct TESRegionSound
{
public:
    BGSSoundDescriptorForm *pSound;   // 0x0
    unsigned int uiFlags;   // 0x8
    float fChance;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QWeatherFlags() const;
};   // 0x10
