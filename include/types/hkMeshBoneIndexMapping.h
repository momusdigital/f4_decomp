// hkMeshBoneIndexMapping: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkMeshBoneIndexMapping
{
public:
    __declspec(align(8)) uint8_t m_mapping[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x0
};   // 0x10
