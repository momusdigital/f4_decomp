// BGSAttractionObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;

class BGSAttractionObject
{
public:
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hObject[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    BGSLocation *pLocation;   // 0x8
    unsigned int iCommanded;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void CreateMembers();
};   // 0x18
