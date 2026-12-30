// TESSleepStartEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESSleepStartEvent
{
public:
    float fStartTime;   // 0x0
    float fDesiredEndTime;   // 0x4
    NiPointer<TESObjectREFR> hBed;   // 0x8
};   // 0x10
