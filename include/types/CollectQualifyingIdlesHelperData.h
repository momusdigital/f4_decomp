// CollectQualifyingIdlesHelperData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/SubgraphIdentifier.h"

struct CollectQualifyingIdlesHelperData
{
public:
    const SubgraphIdentifier IdentifierC;   // 0x0
    const BSFixedString GraphForIdentifierC;   // 0x8
    const BSFixedString DynamicAnimationFilenameC;   // 0x10
    __declspec(align(8)) uint8_t rIdleFormC[0x8];   // const TESIdleForm &, 0x18
};   // 0x20
