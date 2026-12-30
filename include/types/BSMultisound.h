// BSMultisound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct BSMultisoundComponent;

class BSMultisound
{
public:
    unsigned int QMasterID() const;
    bool Update(float);

    BSTArray<BSMultisoundComponent,BSTArrayHeapAllocator> ComponentA;   // 0x0
    unsigned int uiMasterIndex;   // 0x18
    unsigned int uiUsageFlags;   // 0x1c
};   // 0x20
