// ExtraCombinedRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class ExtraCombinedRefs : public BSExtraData
{
public:
    virtual ~ExtraCombinedRefs();
    void Clear();

    __declspec(align(8)) uint8_t CombinedRefIDMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x18
    BSTArray<unsigned int,BSTArrayHeapAllocator> KeyA;   // 0x48
    __declspec(align(8)) uint8_t CombinedRefSet[0x30];   // BSTSet<TESObjectREFR *,BSTScatterTableDefaultHashPolicy>, 0x60
};   // 0x90
