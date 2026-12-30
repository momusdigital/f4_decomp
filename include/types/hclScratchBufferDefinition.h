// hclScratchBufferDefinition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBufferDefinition.h"
#include "types/hkBool.h"

class hclBuffer;
class hkBool;

class hkClass;
class hclScratchBufferDefinition : public hclBufferDefinition
{
public:
    virtual ~hclScratchBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;

    __declspec(align(8)) uint8_t m_triangleIndices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x48
    hkBool m_storeNormals;   // 0x58
    hkBool m_storeTangentsAndBiTangents;   // 0x59

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x60
