// INSTANCE_FILTER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;

struct INSTANCE_FILTER
{
public:
    void AddKeywordChance(BGSKeyword *, unsigned int);
    unsigned int GetKeywordChance(BGSKeyword *) const;

    unsigned int uiLevelOverride;   // 0x0
    unsigned char cTierStartLevel;   // 0x4
    unsigned char cAltLevelsPerTier;   // 0x5
    bool bEpic;   // 0x6
    __declspec(align(8)) uint8_t KeywordChanceA[0x20];   // BSScrapArray<BSTTuple<BGSKeyword *,unsigned int> >, 0x8
};   // 0x28
