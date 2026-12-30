// ENCOUNTER_ZONE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;
class TESForm;

struct ENCOUNTER_ZONE_DATA
{
public:
    TESForm *pZoneOwner;   // 0x0
    BGSLocation *pLocation;   // 0x8
    char iOwnerRank;   // 0x10
    unsigned char cMinLevel;   // 0x11
    char cFlags;   // 0x12
    char cMaxLevel;   // 0x13
};   // 0x18
