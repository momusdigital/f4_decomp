// LoadedIdleAnimData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct LoadedIdleAnimData
{
public:
    BSFixedString AnimationFilename;   // 0x0
    __declspec(align(8)) uint8_t IdleHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS, 0x8
    __declspec(align(8)) uint8_t spBindingWithTriggers[0x8];   // hkRefPtr<hkbAnimationBindingWithTriggers>, 0x10
    unsigned __int64 uiTemplate;   // 0x18
    const unsigned __int64 uiAnimationGraph;   // 0x20
};   // 0x28
