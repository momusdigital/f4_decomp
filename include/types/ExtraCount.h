// ExtraCount: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraCount : public BSExtraData
{
public:
    virtual ~ExtraCount();
    virtual bool CompareImpl(const BSExtraData &) const;

    short iCount;   // 0x18
};   // 0x20
