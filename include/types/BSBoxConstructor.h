// BSBoxConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSShapeConstructor.h"

class BSBoxConstructor : public BSShapeConstructor
{
public:
    virtual ~BSBoxConstructor();

    NiPoint3 Extents;   // 0x8
};   // 0x18
