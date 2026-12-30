// ExtraOcclusionShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "types/BSOcclusionShape.h"

class ExtraOcclusionShape : public BSExtraData
{
public:
    virtual ~ExtraOcclusionShape();

    NiPointer<BSOcclusionShape> spShape;   // 0x18
};   // 0x20
