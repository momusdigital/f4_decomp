// PortalLinkedRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class PortalLinkedRefData
{
public:
    __declspec(align(8)) uint8_t hLinkedRefs[0x8];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >[8], 0x0
};   // 0x8
