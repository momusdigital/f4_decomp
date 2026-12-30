// PlayerActiveEffectData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PlayerActiveEffectData
{
public:
    bool ShouldDisplayOnPipboy() const;
    bool ShouldDisplayOnHUD() const;
    bool IsDetrimental() const;

    __declspec(align(8)) uint8_t spEffect[0x8];   // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, 0x0
    int eEffectID;   // 0x8
    int eColor;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetFullDuration() const;
};   // 0x10
