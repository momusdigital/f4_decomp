// ExtraFromAlias: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESQuest;

class ExtraFromAlias : public BSExtraData
{
public:
    virtual ~ExtraFromAlias();

    TESQuest *pQuest;   // 0x18
    unsigned int uiAliasID;   // 0x20
};   // 0x28
