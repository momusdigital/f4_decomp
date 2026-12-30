// ExtraAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class TESObjectREFR;

class ExtraAction : public BSExtraData
{
public:
    virtual ~ExtraAction();
    virtual bool CompareImpl(const BSExtraData &) const;

    unsigned char eAction;   // 0x18
    TESObjectREFR *pActionRef;   // 0x20
};   // 0x28
