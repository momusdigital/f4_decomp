// OcclusionPlaneLinkedRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class OcclusionPlaneLinkedRefData
{
public:
    __declspec(align(8)) uint8_t hLinkedRefs[0x10];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >[16], 0x0
};   // 0x10
