// OpenContainerMenuEventData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct OpenContainerMenuEventData
{
public:
    __declspec(align(4)) uint8_t hContainerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    int eMode;   // 0x4
    bool ContainerAnimatingOpen;   // 0x8
};   // 0xc
