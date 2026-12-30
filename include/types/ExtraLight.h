// ExtraLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/REFR_LIGHT.h"

class ExtraLight : public BSExtraData
{
public:
    virtual ~ExtraLight();

    REFR_LIGHT LightData;   // 0x18
};   // 0x30
