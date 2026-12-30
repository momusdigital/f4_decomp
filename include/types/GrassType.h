// GrassType: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSInstanceTriShape;

struct GrassType
{
public:
    BSInstanceTriShape *pTriShape;   // 0x0
    __declspec(align(8)) uint8_t hCellGrassModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x8
};   // 0x10
