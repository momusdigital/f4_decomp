// BSArrowConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSShapeConstructor.h"

class BSArrowConstructor : public BSShapeConstructor
{
public:
    virtual ~BSArrowConstructor();

    float fSize;   // 0x8
    NiPoint3 Vector;   // 0xc
};   // 0x18
