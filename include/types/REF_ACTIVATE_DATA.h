// REF_ACTIVATE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct REF_ACTIVATE_DATA
{
public:
    __declspec(align(4)) uint8_t hActivateRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    float fActivateDelay;   // 0x4
};   // 0x8
