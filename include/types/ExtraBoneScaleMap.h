// ExtraBoneScaleMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraBoneScaleMap : public BSExtraData
{
public:
    virtual ~ExtraBoneScaleMap();

    void *pMap;   // BSTHashMap<BSFixedString,NiPoint3,BSTDefaultScatterTable> *, 0x18
};   // 0x20
