// hclUpdateAllVertexFramesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;
class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
    virtual ~hclUpdateAllVertexFramesOperator();

    __declspec(align(8)) uint8_t m_vertToNormalID[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_triangleFlips[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_referenceVertices[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_tangentEdgeCosAngle[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_tangentEdgeSinAngle[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_biTangentFlip[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x70
    unsigned int m_bufferIdx;   // 0x80
    unsigned int m_numUniqueNormalIDs;   // 0x84
    hkBool m_updateNormals;   // 0x88
    hkBool m_updateTangents;   // 0x89
    hkBool m_updateBiTangents;   // 0x8a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(hclBuffer &) const;
};   // 0x90
