// BGSAddToPlayerInventoryEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;
class TESForm;

class BGSAddToPlayerInventoryEvent
{
public:
    static void CreateMembers();

    __declspec(align(4)) uint8_t hOwnerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hContainerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    BGSLocation *pLocation;   // 0x8
    TESForm *pItemBase;   // 0x10
    int eAquiretype;   // 0x18
    unsigned int uiItemValue;   // 0x1c
};   // 0x20
