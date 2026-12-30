// BGSBehaviorRootData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/SubgraphIdentifier.h"

struct BGSBehaviorRootData
{
public:
    BSFixedString IdleManagerRootToUse;   // 0x0
    BSFixedString BehaviorRootFilename;   // 0x8
    SubgraphIdentifier Identifier;   // 0x10
    bool bFirstPerson;   // 0x18
};   // 0x20
