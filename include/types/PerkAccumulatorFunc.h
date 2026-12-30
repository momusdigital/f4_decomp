// PerkAccumulatorFunc: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSPerk;

class PerkAccumulatorFunc
{
public:
    void CreatePerkObject(const BGSPerk *, unsigned int, unsigned int, bool);
    void MarkPerkChainProcessed(const BGSPerk *);

    __declspec(align(8)) uint8_t rPerkObjArray[0x8];   // Scaleform::GFx::Value &, 0x0
    BSTArray<BGSPerk const *,BSTArrayHeapAllocator> ProcessedPerksA;   // 0x8
};   // 0x20
