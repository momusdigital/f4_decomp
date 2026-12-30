// ExtraProjectedDecalData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraProjectedDecalData : public BSExtraData
{
public:
    virtual ~ExtraProjectedDecalData();
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t Data[0x8];   // ExtraProjectedDecalData::ProjectedDecalData, 0x18
};   // 0x20
