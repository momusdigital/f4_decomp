// BSRayCastPath: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSPathingNode;

struct BSRayCastPath
{
public:
    int eType;   // 0x0
    int eResult;   // 0x4
    BSTArray<BSPathingNode,BSTArrayHeapAllocator> Nodes;   // 0x8
};   // 0x20
