// ExtraLeveledCreature: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESActorBase;

class ExtraLeveledCreature : public BSExtraData
{
public:
    virtual ~ExtraLeveledCreature();

    TESActorBase *pOriginalBase;   // 0x18
    TESActorBase *pTemplateA[13];   // 0x20
};   // 0x88
