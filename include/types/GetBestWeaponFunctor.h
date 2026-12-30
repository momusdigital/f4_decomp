// GetBestWeaponFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/InventoryScoringFunctor.h"

class BGSObjectInstance;

class GetBestWeaponFunctor : public InventoryScoringFunctor
{
public:
    virtual bool ItemQualifies(const BGSObjectInstance &) const;

    int eCombatWeaponType;   // 0x28
    int eWeaponType;   // 0x2c
    int eBipedObject;   // 0x30
};   // 0x38
