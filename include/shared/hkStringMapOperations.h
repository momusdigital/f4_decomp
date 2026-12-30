#pragma once
#include "f4_common.h"

struct hkStringMapOperations
{

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int equal(unsigned __int64, unsigned __int64) const;
    unsigned __int64 hash(unsigned __int64) const;
};
