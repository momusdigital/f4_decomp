// hclBoneSpaceDeformer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hclBufferUsageTracker;
class hclTransformSetUsageTracker;

class hclBoneSpaceDeformer
{
public:
    void flagVerticesWritten(hclBufferUsageTracker &, unsigned int, int) const;
    void flagTransformsRead(hclTransformSetUsageTracker &, unsigned int) const;

    __declspec(align(8)) uint8_t m_fourBlendEntries[0x10];   // hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_threeBlendEntries[0x10];   // hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_twoBlendEntries[0x10];   // hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_oneBlendEntries[0x10];   // hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_controlBytes[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x40
    unsigned short m_startVertexIndex;   // 0x50
    unsigned short m_endVertexIndex;   // 0x52
    unsigned short m_batchSizeSpu;   // 0x54
    hkBool m_partialWrite;   // 0x56
};   // 0x58
