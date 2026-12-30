// ExtraCachedScale: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraCachedScale : public BSExtraData
{
public:
    virtual ~ExtraCachedScale();

    float f3DScale;   // 0x18
    float fRefScale;   // 0x1c
};   // 0x20
