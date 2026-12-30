// ExtraSavedHavokData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/BGSLoadGameSubBuffer.h"

class ExtraSavedHavokData : public BSExtraData
{
public:
    virtual ~ExtraSavedHavokData();
    void DeleteBuffer();

    BGSLoadGameSubBuffer HavokBuffer;   // 0x18
};   // 0x20
