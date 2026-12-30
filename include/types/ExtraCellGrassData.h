// ExtraCellGrassData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class AddCellGrassTask;
struct CellGrassData;

class ExtraCellGrassData : public BSExtraData
{
public:
    virtual ~ExtraCellGrassData();

    BSTArray<CellGrassData *,BSTArrayHeapAllocator> GrassHandleA;   // 0x18
    NiPointer<AddCellGrassTask> spAddGrassTask;   // 0x30
};   // 0x38
