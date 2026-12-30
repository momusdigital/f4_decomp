// hclShadowBufferDefinition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBufferDefinition.h"
#include "types/hkBool.h"

class hclBuffer;
class hkBool;

class hclShadowBufferDefinition : public hclBufferDefinition
{
public:
    virtual ~hclShadowBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;

    __declspec(align(8)) uint8_t m_triangleIndices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x48
    hkBool m_shadowPositions;   // 0x58
    hkBool m_shadowNormals;   // 0x59
    hkBool m_shadowTangents;   // 0x5a
    hkBool m_shadowBiTangents;   // 0x5b
};   // 0x60
