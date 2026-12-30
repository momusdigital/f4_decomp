// SubGraphIdleRootData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/SubgraphIdentifier.h"

struct SubGraphIdleRootData
{
public:
    SubgraphIdentifier SubGraphID;   // 0x0
    BSFixedString IdleRootName;   // 0x8
    unsigned char cCount;   // 0x10
    unsigned char cActiveCount;   // 0x11
    bool bForFirstPerson;   // 0x12
};   // 0x18
