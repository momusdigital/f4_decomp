// DetectionEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPoint3.h"

struct DetectionEvent
{
public:
    int iActionValue;   // 0x0
    NiPoint3 Location;   // 0x4
    AITimeStamp fTimeStamp;   // 0x10
    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
};   // 0x18
