// ExtraPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESPackage;

class ExtraPackage : public BSExtraData
{
public:
    virtual ~ExtraPackage();

    TESPackage *pPack;   // 0x18
    int iindex;   // 0x20
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x24
    bool bActionComplete;   // 0x28
    bool bActivated;   // 0x29
    bool bDoneOnce;   // 0x2a
};   // 0x30
