// BSMaterialObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class NiProperty;

class BSMaterialObject
{
public:
    virtual ~BSMaterialObject();
    virtual void EnsureLoaded();

    __declspec(align(8)) uint8_t DirectionalData[0x30];   // BSMaterialObject::DIRECTIONAL_DATA, 0x8
    BSTArray<NiPointer<NiProperty>,BSTArrayHeapAllocator> PropertyA;   // 0x38
};   // 0x50
