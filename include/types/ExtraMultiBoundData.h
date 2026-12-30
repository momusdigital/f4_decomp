// ExtraMultiBoundData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;
class MultiBoundMarkerData;

class ExtraMultiBoundData : public BSExtraData
{
public:
    virtual ~ExtraMultiBoundData();
    virtual bool CompareImpl(const BSExtraData &) const;

    MultiBoundMarkerData *pBound;   // 0x18
};   // 0x20
