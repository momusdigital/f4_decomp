// FindUnloadedDataForSpecialRefVisitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct UnloadedRefData;

class FindUnloadedDataForSpecialRefVisitor
{
public:
    UnloadedRefData *pFoundData;   // 0x0
    unsigned int uiSearchID;   // 0x8
};   // 0x10
