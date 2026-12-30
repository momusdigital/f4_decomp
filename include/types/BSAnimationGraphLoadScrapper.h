// BSAnimationGraphLoadScrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IAnimationStreamRead;

class BSAnimationGraphLoadScrapper
{
public:
    virtual ~BSAnimationGraphLoadScrapper();
    virtual void ScrapLoadDataImpl(IAnimationStreamRead &) const;
};   // 0x8
