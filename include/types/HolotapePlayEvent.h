// HolotapePlayEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct HolotapePlayEvent
{
public:
    NiPointer<TESObjectREFR> spHolotapeOriginalRef;   // 0x0
    NiPointer<TESObjectREFR> spTerminal;   // 0x8
    unsigned int uiHolotapeBaseID;   // 0x10
    unsigned short usHolotapeRefID;   // 0x14
};   // 0x18
