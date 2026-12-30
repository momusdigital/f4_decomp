// HUDData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDDataBase.h"

class HUDData : public HUDDataBase
{
public:
    virtual ~HUDData();

    BSFixedStringCS String;   // 0x28
    BSFixedString FixedStringData;   // 0x30
    __declspec(align(4)) uint8_t hPickRefFar[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x38
    bool bFlag;   // 0x3c
    unsigned int uiValue;   // 0x40
    unsigned int uiValue2;   // 0x44
    float fValue;   // 0x48
};   // 0x50
