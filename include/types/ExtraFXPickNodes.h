// ExtraFXPickNodes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"

class ExtraFXPickNodes : public BSExtraData
{
public:
    virtual ~ExtraFXPickNodes();

    BSTArray<NiAVObject *,BSTArrayHeapAllocator> kFXPickNodesA;   // 0x18
    BSTArray<bool,BSTArrayHeapAllocator> bHitWaterA;   // 0x30
    BSTArray<float,BSTArrayHeapAllocator> fHitFractionA;   // 0x48
    BSTArray<float,BSTArrayHeapAllocator> fPickDistance;   // 0x60
};   // 0x78
