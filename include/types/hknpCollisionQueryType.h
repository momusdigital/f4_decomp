// hknpCollisionQueryType: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpCollisionQueryType
{
public:
    // src: PC_PDB_2019
    enum Enum
    {
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        POINT_QUERY,
        GET_CLOSEST_POINTS,
        QUERY_AABB,
    };

};   // 0x1
