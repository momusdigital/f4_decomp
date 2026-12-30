// SubtitleInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

class TESTopicInfo;

struct SubtitleInfo
{
public:
    __declspec(align(4)) uint8_t hSpeaker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    BSFixedStringCS strSubtitleText;   // 0x8
    TESTopicInfo *pTopicInfo;   // 0x10
    int ePriority;   // 0x18
    float fDistFromPlayer;   // 0x1c
};   // 0x20
