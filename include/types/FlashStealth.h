// FlashStealth: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDComponentBase.h"

class FlashStealth : public HUDComponentBase
{
public:
    virtual ~FlashStealth();
    void SetStealthMeterValues(const char *, float, bool, bool);
};   // 0xf8
