// ExtraEnableStateChildren: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraEnableStateChildren : public BSExtraData
{
public:
    virtual ~ExtraEnableStateChildren();

    __declspec(align(8)) uint8_t ChildList[0x10];   // BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >, 0x18
};   // 0x28
