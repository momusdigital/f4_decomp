// FindObjRefIDFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESBoundObject;

class FindObjRefIDFunctor
{
public:
    TESBoundObject *pObject;   // 0x0
    unsigned int iID;   // 0x8
    bool bFound;   // 0xc
};   // 0x10
