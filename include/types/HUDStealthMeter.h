// HUDStealthMeter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FlashStealth.h"

class HUDDataBase;

class HUDStealthMeter : public FlashStealth
{
public:
    virtual ~HUDStealthMeter();
    virtual bool ProcessHUDMessage(const HUDDataBase &);

    unsigned int LastTextCRC;   // 0xf8
};   // 0x100
