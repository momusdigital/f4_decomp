// ExtraModelSwap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESForm;
class TESModel;

class ExtraModelSwap : public BSExtraData
{
public:
    virtual ~ExtraModelSwap();

    TESModel *pModelSwap;   // 0x18
    TESForm *pModelSwapForm;   // 0x20
};   // 0x28
