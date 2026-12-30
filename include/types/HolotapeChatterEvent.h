// HolotapeChatterEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct HolotapeChatterEvent
{
public:
    NiPointer<TESObjectREFR> spRef;   // 0x0
    BSFixedString strChatter;   // 0x8
    float fNumericData;   // 0x10
    NiPointer<TESObjectREFR> spTapeRef;   // 0x18
    unsigned int uiTapeBaseID;   // 0x20
    unsigned short usTapeUniqueID;   // 0x24
};   // 0x28
