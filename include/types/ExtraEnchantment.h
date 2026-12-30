// ExtraEnchantment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class EnchantmentItem;

class ExtraEnchantment : public BSExtraData
{
public:
    virtual ~ExtraEnchantment();

    unsigned short usCharge;   // 0x18
    bool bRemoveOnUnequip;   // 0x1a
    EnchantmentItem *pEnchantment;   // 0x20
};   // 0x28
