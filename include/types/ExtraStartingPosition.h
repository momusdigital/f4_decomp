// ExtraStartingPosition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/FILE_POS_ROT.h"

class BGSLocation;

class ExtraStartingPosition : public BSExtraData
{
public:
    virtual ~ExtraStartingPosition();

    FILE_POS_ROT startPosition;   // 0x18
    BGSLocation *pLocation;   // 0x30
};   // 0x38
