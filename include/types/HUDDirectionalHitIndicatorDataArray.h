// HUDDirectionalHitIndicatorDataArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct HUDDirectionalHitIndicatorData;

class HUDDirectionalHitIndicatorDataArray
{
public:
    BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator> ActiveDirectionalHitsA;   // 0x0
};   // 0x18
