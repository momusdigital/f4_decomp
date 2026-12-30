// PickRefUpdateEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PickRefUpdateEvent
{
public:
    __declspec(align(4)) uint8_t Handle[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    bool HasChanged;   // 0x4
    bool ActivateDistChange;   // 0x5
    bool ConnectionTypeChange;   // 0x6
};   // 0x8
