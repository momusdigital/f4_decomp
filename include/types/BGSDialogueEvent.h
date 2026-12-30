// BGSDialogueEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;

class BGSDialogueEvent
{
public:
    BGSLocation *pLocation;   // 0x0
    __declspec(align(4)) uint8_t hActor1[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(4)) uint8_t hActor2[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int QIndex();
    static void CreateMembers();
};   // 0x10
