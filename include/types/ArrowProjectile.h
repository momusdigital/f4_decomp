// ArrowProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MissileProjectile.h"

class AlchemyItem;

class ArrowProjectile : public MissileProjectile
{
public:
    virtual ~ArrowProjectile();
    virtual void Handle3DLoaded();

    AlchemyItem *pPoison;   // 0x2c0
};   // 0x2d0
