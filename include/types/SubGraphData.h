// SubGraphData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/SubgraphIdentifier.h"

struct SubGraphData
{
public:
    SubgraphIdentifier Identifier;   // 0x0
    __declspec(align(8)) uint8_t ActorKeywordA[0x18];   // BSTSmallArray<BGSKeyword const *,1>, 0x8
    __declspec(align(8)) uint8_t TargetKeywordA[0x18];   // BSTSmallArray<BGSKeyword const *,1>, 0x20
    __declspec(align(8)) uint8_t AnimationPathA[0x18];   // BSTSmallArray<BSFixedString,1>, 0x38
    int eRole;   // 0x50
    BSFixedString GraphName;   // 0x58
    unsigned int uiRank;   // 0x60
    unsigned int uiOrder;   // 0x64
    unsigned short OwnedRaceIndex;   // 0x68
    bool bFirst;   // 0x6a
};   // 0x70
