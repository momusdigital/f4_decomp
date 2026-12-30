// ExtraOriginalReference: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraOriginalReference : public BSExtraData
{
public:
    virtual ~ExtraOriginalReference();
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(4)) uint8_t hReference[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
};   // 0x20
