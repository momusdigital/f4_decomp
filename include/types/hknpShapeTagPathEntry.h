// hknpShapeTagPathEntry: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpShape;

struct hknpShapeTagPathEntry
{
public:
    unsigned short m_shapeTag;   // 0x0
    const hknpShape *m_parentShape;   // 0x8
    unsigned int m_shapeKey;   // 0x10
    const hknpShape *m_shape;   // 0x18
};   // 0x20
