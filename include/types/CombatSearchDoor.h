// CombatSearchDoor: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CombatSearchDoor
{
public:
    __declspec(align(4)) uint8_t hDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hLinkedDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    unsigned char ucFailedAttempts;   // 0x8
    bool bInvestigated;   // 0x9
    bool bReserved;   // 0xa
};   // 0xc
