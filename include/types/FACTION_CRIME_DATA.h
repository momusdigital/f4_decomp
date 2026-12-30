// FACTION_CRIME_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FACTION_CRIME_DATA_VALUES.h"

class BGSListForm;
class BGSOutfit;
class TESObjectREFR;

struct FACTION_CRIME_DATA
{
public:
    TESObjectREFR *pFactionJailMarker;   // 0x0
    TESObjectREFR *pFactionWaitMarker;   // 0x8
    TESObjectREFR *pFactionStolenContainer;   // 0x10
    TESObjectREFR *pFactionPlayerInventoryContainer;   // 0x18
    BGSListForm *pCrimeGroup;   // 0x20
    BGSOutfit *pJailOutfit;   // 0x28
    FACTION_CRIME_DATA_VALUES Crimevalues;   // 0x30
};   // 0x48
