// hclUpdateSomeVertexFramesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclClothInstance;
class hkBool;

class hclBuffer;
class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    virtual ~hclUpdateSomeVertexFramesOperator();
    virtual hkBool spuSupported(const hclClothInstance *) const;

    __declspec(align(8)) uint8_t m_involvedTriangles[0x10];   // hkArray<hclUpdateSomeVertexFramesOperator::Triangle,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_involvedVertices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_selectionVertexToInvolvedVertex[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_involvedVertexToNormalID[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_triangleFlips[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_referenceVertices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x70
    __declspec(align(8)) uint8_t m_tangentEdgeCosAngle[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_tangentEdgeSinAngle[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_biTangentFlip[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0xa0
    unsigned int m_bufferIdx;   // 0xb0
    unsigned int m_numUniqueNormalIDs;   // 0xb4
    hkBool m_updateNormals;   // 0xb8
    hkBool m_updateTangents;   // 0xb9
    hkBool m_updateBiTangents;   // 0xba

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(hclBuffer &) const;
};   // 0xc0
