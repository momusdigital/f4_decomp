// BSOrientedBoxConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSShapeConstructor.h"

class BSOrientedBoxConstructor : public BSShapeConstructor
{
public:
    virtual ~BSOrientedBoxConstructor();

    NiPoint3 LeftVertex;   // 0x8
    NiPoint3 RightVertex;   // 0x14
    float fDepth;   // 0x20
    float fHeight;   // 0x24
};   // 0x28
