// ExtraRadioData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/RADIO_DATA.h"

class ExtraRadioData : public BSExtraData
{
public:
    virtual ~ExtraRadioData();

    RADIO_DATA Data;   // 0x18
};   // 0x28
