// TESFormUIData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUIMessageData.h"

class TESForm;

class TESFormUIData : public IUIMessageData
{
public:
    virtual ~TESFormUIData();

    TESForm *pForm;   // 0x18
};   // 0x20
