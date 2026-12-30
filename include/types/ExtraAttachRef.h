// ExtraAttachRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraAttachRef : public BSExtraData
{
public:
    virtual ~ExtraAttachRef();

    __declspec(align(4)) uint8_t hAttachRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
};   // 0x20
