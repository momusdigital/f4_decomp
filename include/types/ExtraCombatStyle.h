// ExtraCombatStyle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESCombatStyle;

class ExtraCombatStyle : public BSExtraData
{
public:
    virtual ~ExtraCombatStyle();

    TESCombatStyle *pCombatStyle;   // 0x18
};   // 0x20
