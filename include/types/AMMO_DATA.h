// AMMO_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSProjectile;

struct AMMO_DATA
{
public:
    BGSProjectile *pProjectile;   // 0x0
    unsigned int uiHealth;   // 0x8
    unsigned char cFlags;   // 0xc
    float fDamage;   // 0x10
};   // 0x18
