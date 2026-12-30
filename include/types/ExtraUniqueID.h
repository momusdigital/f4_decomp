// ExtraUniqueID: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraUniqueID : public BSExtraData
{
public:
    virtual ~ExtraUniqueID();

    unsigned short usUniqueID;   // 0x18
    unsigned int uiBaseID;   // 0x1c
};   // 0x20
