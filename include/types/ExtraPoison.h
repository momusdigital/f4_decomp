// ExtraPoison: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class AlchemyItem;

class ExtraPoison : public BSExtraData
{
public:
    virtual ~ExtraPoison();
    AlchemyItem *QPoison();
    void SetPoison(AlchemyItem *);

    unsigned int uiCount;   // 0x18
    AlchemyItem *pPoison;   // 0x20
};   // 0x28
