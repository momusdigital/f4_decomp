// BarterFindFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BarterFindFunctor
{
public:
    __declspec(align(8)) uint8_t rRef[0x8];   // TESObjectREFR &, 0x0
    bool bFound;   // 0x8
    __declspec(align(4)) uint8_t hOriginalRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xc
};   // 0x10
