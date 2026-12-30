// X3DAUDIO_DISTANCE_CURVE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct X3DAUDIO_DISTANCE_CURVE_POINT;

#pragma pack(push, 4)
struct X3DAUDIO_DISTANCE_CURVE
{
public:
    X3DAUDIO_DISTANCE_CURVE_POINT *pPoints;   // 0x0
    unsigned int PointCount;   // 0x8
};   // 0xc
#pragma pack(pop)
