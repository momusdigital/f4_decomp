// PlayerRadiationDamageData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PlayerRadiationDamageData
{
public:
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;
    float GetDamageAmount() const;

    __declspec(align(8)) uint8_t spEffect[0x8];   // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, 0x0
};   // 0x8
