// ExtraPlayerCrimeList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"

class Crime;

class ExtraPlayerCrimeList : public BSExtraData
{
public:
    virtual ~ExtraPlayerCrimeList();

    BSSimpleList<Crime *> *pCrime;   // 0x18
};   // 0x20
