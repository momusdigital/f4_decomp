// TESDeathEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESDeathEvent
{
public:
    NiPointer<TESObjectREFR> hActorDying;   // 0x0
    NiPointer<TESObjectREFR> hActorKiller;   // 0x8
    bool bDead;   // 0x10
};   // 0x18
