// hclStaticShadowBufferDefinition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBufferDefinition.h"

class hclBuffer;
class hkBool;

class hclStaticShadowBufferDefinition : public hclBufferDefinition
{
public:
    virtual ~hclStaticShadowBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;

    __declspec(align(8)) uint8_t m_staticPositions[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_staticNormals[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_staticTangents[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_staticBiTangents[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_triangleIndices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x88
};   // 0x98
