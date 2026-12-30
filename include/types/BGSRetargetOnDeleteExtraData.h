// BGSRetargetOnDeleteExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BGSRetargetOnDeleteExtraData : public NiExtraData
{
public:
    virtual ~BGSRetargetOnDeleteExtraData();
    void SkipRetarget();

    __declspec(align(4)) uint8_t hObjectToRetarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    bool bShouldRetarget;   // 0x1c
};   // 0x20
