// ExtraRadius: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraRadius : public BSExtraData
{
public:
    virtual ~ExtraRadius();
    virtual bool CompareImpl(const BSExtraData &) const;

    float fRadius;   // 0x18
};   // 0x20
