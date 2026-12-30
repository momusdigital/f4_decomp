// hknpAabbQuery: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hknpCollisionQuery.h"

struct hknpAabbQuery : public hknpCollisionQuery
{
public:
    hkAabb m_aabb;   // 0x20
};   // 0x40
