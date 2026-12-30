// hkcdIntAabb: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkIntVector.h"

class hkIntVector;

struct hkcdIntAabb
{
public:
    unsigned int containsPoint(const hkIntVector &) const;

    hkIntVector m_min;   // 0x0
    hkIntVector m_max;   // 0x10
};   // 0x20
