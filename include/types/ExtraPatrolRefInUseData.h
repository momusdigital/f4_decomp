// ExtraPatrolRefInUseData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESObjectREFR;

class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    virtual ~ExtraPatrolRefInUseData();
    bool GetCanBeUsedBy(const TESObjectREFR *);

    unsigned int User;   // 0x18
};   // 0x20
