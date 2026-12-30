// ViewCasterData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;

struct ViewCasterData
{
public:
    __declspec(align(4)) uint8_t hActivatePickRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hMagnetismRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4
    __declspec(align(4)) uint8_t hTelekinesisPickRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(4)) uint8_t hDialoguePickRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xc
    NiAVObject *pAVObject;   // 0x10
    NiAVObject *pShapeCastAVObject;   // 0x18
    unsigned int uiCollisionGroup;   // 0x20
};   // 0x28
