// hclSkinOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclTransformSet;
class hclWorld;

class hclSkinOperator : public hclOperator
{
public:
    virtual ~hclSkinOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu_linear(const hclBuffer &, const hclTransformSet &, const hclBuffer &, const hclWorld *) const;
    void executeCpu_dual(const hclBuffer &, const hclTransformSet &, const hclBuffer &, const hclWorld *) const;

    __declspec(align(8)) uint8_t m_boneInfluences[0x10];   // hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_boneInfluenceStartPerVertex[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_boneFromSkinMeshTransforms[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_usedBoneGroupIds[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x50
    hkBool m_skinPositions;   // 0x60
    hkBool m_skinNormals;   // 0x61
    hkBool m_skinTangents;   // 0x62
    hkBool m_skinBiTangents;   // 0x63
    unsigned int m_inputBufferIndex;   // 0x64
    unsigned int m_outputBufferIndex;   // 0x68
    unsigned int m_transformSetIndex;   // 0x6c
    unsigned short m_startVertex;   // 0x70
    unsigned short m_endVertex;   // 0x72
    hkBool m_partialSkinning;   // 0x74
    hkBool m_dualQuaternionSkinning;   // 0x75
    unsigned char m_boneGroupSize;   // 0x76
};   // 0x78
