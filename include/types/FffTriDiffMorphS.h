// FffTriDiffMorphS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FffTriMorphS.h"

struct FffTriDiffMorphS : public FffTriMorphS
{
public:
    __declspec(align(8)) uint8_t vtxDelta[0x18];   // CSArray<short>, 0x10
    float fScale;   // 0x28
    unsigned int uiVertCount;   // 0x2c
    unsigned int uiDestVertCount;   // 0x30
    unsigned int uiRunCount;   // 0x34
};   // 0x38
