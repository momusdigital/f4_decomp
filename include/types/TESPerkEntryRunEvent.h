// TESPerkEntryRunEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESPerkEntryRunEvent
{
public:
    NiPointer<TESObjectREFR> pTargetRef;   // 0x0
    NiPointer<TESObjectREFR> pPerkOwner;   // 0x8
    unsigned int uiPerkFormID;   // 0x10
    unsigned short usPerkEntryID;   // 0x14
};   // 0x18
