// hclObjectSpaceSkinOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hclObjectSpaceDeformer.h"

class hclObjectSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclObjectSpaceSkinOperator();

    __declspec(align(8)) uint8_t m_boneFromSkinMeshTransforms[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_transformSubset[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x30
    unsigned int m_outputBufferIndex;   // 0x40
    unsigned int m_transformSetIndex;   // 0x44
    hclObjectSpaceDeformer m_objectSpaceDeformer;   // 0x48
};   // 0xa0
