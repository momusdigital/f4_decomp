// MovementAvoidBoxOperation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementAvoidBoxQuery.h"

class MovementAvoidBoxResultSignal;

class MovementAvoidBoxOperation
{
public:
    unsigned int iSenderID;   // 0x0
    MovementAvoidBoxQuery Query;   // 0x8
    MovementAvoidBoxResultSignal *pResult;   // 0x48
};   // 0x50
