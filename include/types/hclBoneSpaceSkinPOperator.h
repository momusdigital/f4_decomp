// hclBoneSpaceSkinPOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceSkinOperator.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclTransformSet;

class hclBoneSpaceSkinPOperator : public hclBoneSpaceSkinOperator
{
public:
    virtual ~hclBoneSpaceSkinPOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_localUnpackedPs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>, 0xa0
};   // 0xb0
