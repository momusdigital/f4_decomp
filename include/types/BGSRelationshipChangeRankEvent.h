// BGSRelationshipChangeRankEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSRelationshipChangeRankEvent
{
public:
    static void CreateMembers();

    __declspec(align(4)) uint8_t hActor1[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hActor2[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    unsigned int iOld;   // 0x8
    unsigned int iNew;   // 0xc
};   // 0x10
