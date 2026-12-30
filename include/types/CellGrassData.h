// CellGrassData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BSInstanceTriShape;

struct CellGrassData
{
public:
    unsigned __int64 uiGrassTypeKey;   // 0x0
    BSFixedString GrassModelKey;   // 0x8
    NiPointer<BSInstanceTriShape> pTriShape;   // 0x10
    BSTArray<unsigned int,BSTArrayHeapAllocator> HandleA;   // 0x18
};   // 0x30
