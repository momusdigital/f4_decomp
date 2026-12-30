// TESTriggerLeaveEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESTriggerLeaveEvent
{
public:
    NiPointer<TESObjectREFR> hTrigger;   // 0x0
    NiPointer<TESObjectREFR> hActionRef;   // 0x8
};   // 0x10
