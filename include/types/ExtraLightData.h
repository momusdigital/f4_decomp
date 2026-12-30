// ExtraLightData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/ExtraLightDataStruct.h"

class BSExtraData;

class ExtraLightData : public BSExtraData
{
public:
    virtual ~ExtraLightData();
    bool IsDefault() const;
    virtual bool CompareImpl(const BSExtraData &) const;

    ExtraLightDataStruct Data;   // 0x18
};   // 0x30
