// hclSkinningParameters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBuffer.h"

struct hclDualQuaternion;
class hkMatrix4f;

struct hclSkinningParameters
{
public:
    const hkMatrix4f *m_compositeMatrices;   // 0x0
    const hclDualQuaternion *m_dualQuaternions;   // 0x8
    void *m_boneInfluences;   // const hclSkinOperator::BoneInfluence *, 0x10
    const unsigned short *m_startInfluencePerVertex;   // 0x18
    hclBuffer m_bufferIn;   // 0x20
    hclBuffer m_bufferOut;   // 0x130
    int m_numBones;   // 0x240
};   // 0x250
