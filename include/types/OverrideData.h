// OverrideData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct UnloadedRefData;

struct OverrideData
{
public:
    BSTArray<UnloadedRefData,BSTArrayHeapAllocator> AddedDataA;   // 0x0
    __declspec(align(8)) uint8_t RemovedDataSet[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x18
};   // 0x48
