// hkbBoneWeightArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbBindable.h"

class hkbBoneWeightArray : public hkbBindable
{
public:
    virtual ~hkbBoneWeightArray();

    __declspec(align(8)) uint8_t m_boneWeights[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x30
};   // 0x40
