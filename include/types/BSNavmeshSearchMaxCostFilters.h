// BSNavmeshSearchMaxCostFilters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshSearchFilters.h"
#include "types/NavmeshSearchMaxCostFilter.h"

struct BSNavmeshSearchMaxCostFilters : public BSNavmeshSearchFilters
{
public:
    virtual ~BSNavmeshSearchMaxCostFilters();

    NavmeshSearchMaxCostFilter MaxCostFilter;   // 0x1c0
};   // 0x1c8
