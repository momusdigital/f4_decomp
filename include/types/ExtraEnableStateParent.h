// ExtraEnableStateParent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraEnableStateParent : public BSExtraData
{
public:
    virtual ~ExtraEnableStateParent();

    unsigned char cFlags;   // 0x18
    __declspec(align(4)) uint8_t hParent[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsInverse();
};   // 0x20
