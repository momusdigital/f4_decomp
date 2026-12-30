// FindOutfitFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESBoundObject;

class FindOutfitFunctor
{
public:
    bool QFound() const;

    __declspec(align(8)) uint8_t rOutfit[0x8];   // const BGSOutfit &, 0x0
    TESBoundObject *pTargetObj;   // 0x8
    bool bFound;   // 0x10
};   // 0x18
