// TESOpenCloseEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESOpenCloseEvent
{
public:
    NiPointer<TESObjectREFR> pRef;   // 0x0
    NiPointer<TESObjectREFR> pActiveRef;   // 0x8
    bool bOpened;   // 0x10
};   // 0x18
