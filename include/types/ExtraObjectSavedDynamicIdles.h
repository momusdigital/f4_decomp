// ExtraObjectSavedDynamicIdles: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class ExtraObjectSavedDynamicIdles : public BSExtraData
{
public:
    virtual ~ExtraObjectSavedDynamicIdles();

    BSTArray<BSFixedString,BSTArrayHeapAllocator> SavedIdleA;   // 0x18
    BSFixedString ProjectName;   // 0x30
};   // 0x38
