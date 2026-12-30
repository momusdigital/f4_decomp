// ExtraHavok: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"

class CellHfCollision;
class bhkWorld;

class ExtraHavok : public BSExtraData
{
public:
    virtual ~ExtraHavok();

    NiPointer<bhkWorld> spWorld;   // 0x18
    NiPointer<CellHfCollision> spCellHfCollision;   // 0x20
};   // 0x28
