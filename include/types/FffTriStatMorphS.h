// FffTriStatMorphS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FffTriMorphS.h"

struct FffTriStatMorphS : public FffTriMorphS
{
public:
    unsigned int firstVtxOffset;   // 0x10
    __declspec(align(8)) uint8_t vtxIdxList[0x18];   // CSArray<unsigned int>, 0x18
};   // 0x30
