// WeaponFiredEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class WeaponFiredEvent
{
public:
    __declspec(align(8)) uint8_t rWeapon[0x8];   // const BGSObjectInstanceT<TESObjectWEAP> &, 0x0
    const NiPointer<TESObjectREFR> spShooter;   // 0x8
    __declspec(align(8)) uint8_t rLaunchedProjectileA[0x8];   // const BSScrapArray<NiPointer<Projectile> > &, 0x10
};   // 0x18
