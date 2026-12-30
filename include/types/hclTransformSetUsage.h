// hclTransformSetUsage: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
struct hclTransformSetUsage
{
public:
    // src: PC_PDB_2019
    enum Component
    {
        COMPONENT_TRANSFORM,
        COMPONENT_INVTRANSPOSE,
        NUM_COMPONENTS,
    };

    unsigned char m_perComponentFlags[2];   // 0x0
    __declspec(align(8)) uint8_t m_perComponentTransformTrackers[0x10];   // hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void clear();
};   // 0x18
