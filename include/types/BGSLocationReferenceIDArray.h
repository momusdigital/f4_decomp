// BGSLocationReferenceIDArray: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSLocation;

struct BGSLocationReferenceIDArray
{
public:
    BGSLocation *pLocation;   // 0x0
    BSTArray<unsigned int,BSTArrayHeapAllocator> ReferenceIDArray;   // 0x8
};   // 0x20
