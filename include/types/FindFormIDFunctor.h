// FindFormIDFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class FindFormIDFunctor
{
public:
    unsigned int uiSearchForID;   // 0x0
    bool bSkipRefHandleCheck;   // 0x4
    bool bFound;   // 0x5
};   // 0x8
