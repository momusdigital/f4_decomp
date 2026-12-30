// BGSTrespassEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;

class BGSTrespassEvent
{
public:
    static void CreateMembers();

    __declspec(align(4)) uint8_t hVictim[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hTrespasser[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    BGSLocation *pLocation;   // 0x8
    bool bCrime;   // 0x10
};   // 0x18
