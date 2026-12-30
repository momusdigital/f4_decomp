// OWNERSHIP_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESForm;

struct OWNERSHIP_DATA
{
public:
    TESForm *pOwner;   // 0x0
    unsigned int uiRefOwnerID;   // 0x8
    bool bNoCrime;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(OWNERSHIP_DATA &);
};   // 0x10
