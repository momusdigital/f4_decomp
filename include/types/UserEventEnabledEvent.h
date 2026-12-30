// UserEventEnabledEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class UserEventEnabledEvent
{
public:
    int iNewUserEventFlag;   // 0x0
    int iOldUserEventFlag;   // 0x4
    int eSenderID;   // 0x8
};   // 0xc
