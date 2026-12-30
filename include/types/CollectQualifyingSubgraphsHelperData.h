// CollectQualifyingSubgraphsHelperData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/SubgraphIdentifier.h"

struct CollectQualifyingSubgraphsHelperData
{
public:
    __declspec(align(8)) uint8_t ActorKeywordA[0x20];   // BSScrapArray<BGSKeyword const *>, 0x0
    SubgraphIdentifier Identifier;   // 0x20
    unsigned int uiMatchedKeywords;   // 0x28
};   // 0x30
