// FindEquippedExtraDataFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSExtraData;

class FindEquippedExtraDataFunctor
{
public:
    const BSExtraData *pExtraData;   // 0x0
    unsigned int uiStackIndex;   // 0x8
    unsigned char cExtraType;   // 0xc
};   // 0x10
