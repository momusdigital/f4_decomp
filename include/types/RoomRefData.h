// RoomRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLightingTemplate;
class TESImageSpace;

class RoomRefData
{
public:
    __declspec(align(8)) uint8_t PortalList[0x10];   // BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >, 0x0
    __declspec(align(8)) uint8_t RoomList[0x10];   // BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >, 0x10
    unsigned char cMaster;   // 0x20
    BGSLightingTemplate *pLightingTemplate;   // 0x28
    TESImageSpace *pImageSpace;   // 0x30
};   // 0x38
