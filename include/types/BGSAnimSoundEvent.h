// BGSAnimSoundEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSAnimationGraphEvent.h"

struct BGSAnimSoundEvent : public BSAnimationGraphEvent
{
public:
    BSFixedString SoundName;   // 0x18
    __declspec(align(4)) uint8_t hOwner[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x20
};   // 0x28
