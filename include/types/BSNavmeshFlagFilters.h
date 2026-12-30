// BSNavmeshFlagFilters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSNavmeshFlagFilters
{
public:
    void AddFlag(unsigned int, bool, bool, float, float, float);
    void AddFlag(unsigned int, float, float, float);
    bool CanTraverse(unsigned int, unsigned int, float &) const;

    __declspec(align(8)) uint8_t FlagCostsA[0x50];   // BSTSmallArray<BSNavmeshFlagFilters::FlagCosts,4>, 0x0
    unsigned int uiMustHaveFlags;   // 0x50
    unsigned int uiCantHaveFlags;   // 0x54
};   // 0x58
