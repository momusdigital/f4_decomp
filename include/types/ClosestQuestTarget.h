// ClosestQuestTarget: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESQuest;
class TESQuestTarget;

struct ClosestQuestTarget
{
public:
    TESQuest *pQuest;   // 0x0
    TESQuestTarget *pTarget;   // 0x8
    __declspec(align(4)) uint8_t hTrackingRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x10
};   // 0x18
