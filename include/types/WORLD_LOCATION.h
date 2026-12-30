// WORLD_LOCATION: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESForm;

struct WORLD_LOCATION
{
public:
    TESForm *pLocationForm;   // 0x0
    NiPoint3 locPt;   // 0x8
    float fZRot;   // 0x14
};   // 0x18
