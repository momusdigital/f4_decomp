// StaticAvoidNodeArray: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct StaticAvoidNode;

struct StaticAvoidNodeArray
{
public:
    BSTArray<StaticAvoidNode,BSTArrayHeapAllocator> AvoidNodes;   // 0x0
    __declspec(align(8)) uint8_t rNavmeshInfo[0x8];   // const BSNavmeshInfo &, 0x18
};   // 0x20
