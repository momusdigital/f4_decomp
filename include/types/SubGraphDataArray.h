// SubGraphDataArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct SubGraphData;

class SubGraphDataArray : public BSTArray<SubGraphData,BSTArrayHeapAllocator>
{
public:
    BSTArray<unsigned int,BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;   // 0x18
};   // 0x30
