// EquippedWeapon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"
#include "types/EquippedItem.h"

class EquippedWeaponData;

class EquippedWeapon : public EquippedItem
{
public:
    const BGSObjectInstanceT<TESObjectWEAP> &QWeapon() const;
    EquippedWeaponData *QData() const;
};   // 0x28
