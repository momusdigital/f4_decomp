// ResponseListWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESResponse;

class ResponseListWrapper
{
public:
    void ClearResponseList();
    void CopyResponseList(TESResponse *);

    TESResponse *pHead;   // 0x0
};   // 0x8
