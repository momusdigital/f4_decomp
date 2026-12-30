// TeleportLink: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESObjectREFR;

struct TeleportLink
{
public:
    TESObjectREFR *pDoor;   // 0x0
    NiPoint3 DoorTeleportLocation;   // 0x8
};   // 0x18
