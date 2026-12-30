// ExtraPackageStartLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/WORLD_LOCATION.h"

class BSExtraData;

class ExtraPackageStartLocation : public BSExtraData
{
public:
    virtual ~ExtraPackageStartLocation();
    virtual bool CompareImpl(const BSExtraData &) const;

    WORLD_LOCATION worldLoc;   // 0x18
};   // 0x30
