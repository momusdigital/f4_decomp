// BGSScriptEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;
class BGSLocation;

class BGSScriptEvent
{
public:
    static void CreateMembers();

    BGSKeyword *pKeyword;   // 0x0
    BGSLocation *pLocation;   // 0x8
    __declspec(align(4)) uint8_t hRef1[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x10
    __declspec(align(4)) uint8_t hRef2[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
    unsigned int uiValue1;   // 0x18
    unsigned int uiValue2;   // 0x1c
};   // 0x20
