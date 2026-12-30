// GetCurrentWeaponHealthPctFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSEquipSlot;
class TESBoundObject;

class GetCurrentWeaponHealthPctFunctor
{
public:
    TESBoundObject *pCurrentObject;   // 0x0
    const BGSEquipSlot *pEquipSlot;   // 0x8
    float fHealth;   // 0x10
    int eResult;   // 0x14
};   // 0x18
