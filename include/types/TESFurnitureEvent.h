// TESFurnitureEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESFurnitureEvent
{
public:
    // src: PC_PDB_2019
    enum FurnitureEventType
    {
        FURNITURE_EVENT_ENTER,
        FURNITURE_EVENT_EXIT,
        FURNITURE_EVENT_COUNT,
    };

    NiPointer<TESObjectREFR> hActor;   // 0x0
    NiPointer<TESObjectREFR> hTargetFurniture;   // 0x8
    int eType;   // 0x10
};   // 0x18
