// OtherEventEnabledEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class OtherEventEnabledEvent
{
public:
    int iNewOtherEventFlag;   // 0x0
    int iOldOtherEventFlag;   // 0x4
    int eSenderID;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QOtherEventFlag() const;
    int QOldOtherEventFlag() const;
};   // 0xc
