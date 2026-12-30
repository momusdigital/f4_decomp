// HUDAmmoCountModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class HUDAmmoCountModel
{
public:
    void UpdateAmmoCount();

    __declspec(align(8)) uint8_t NextAmmoCount[0x20];   // BSTValueEventSource<PlayerAmmoCountEvent>, 0x0
    unsigned int ExplosiveCount;   // 0x20
    int ExplosiveType;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateHUDModel();
};   // 0x28
