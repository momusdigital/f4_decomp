// GetBestArmorFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/InventoryScoringFunctor.h"

class BGSObjectInstance;

class GetBestArmorFunctor : public InventoryScoringFunctor
{
public:
    virtual bool ItemQualifies(const BGSObjectInstance &) const;

    int eBipedObject;   // 0x28
    bool bUseCannotWear;   // 0x2c
};   // 0x30
