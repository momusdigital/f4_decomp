// BGSTriggerMineExplosionEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSTriggerMineExplosionEvent
{
public:
    static void CreateMembers();

    __declspec(align(4)) uint8_t hVictim[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hMine[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
};   // 0x8
