// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "types/BSLookAtModifierUtils.h"

// @f4 0x14200a0c0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:1047
template <class T> struct MyArray
{
    T* data;
    uint32_t size;
    uint32_t capacity;
};

struct hkaSkeleton
{
    uint8_t pad00[0x18];
    MyArray<int16_t> m_parentIndices;   // +0x18
    MyArray<uint8_t> m_bones;           // +0x28
    MyArray<hkQsTransformf> m_referencePose;  // +0x38
};

struct BSLookAtModifierBoneData
{
    int16_t m_index;   // +0
};

// src: PC_PDB_2019 0x14200a0c0
void BSLookAtModifierUtils::ComputeRefPoseBoneModelSpaceTransform(const hkaSkeleton& arSkeletonC,
                   const BSLookAtModifierBoneData& arBoneC,
                   hkQsTransformf& arBoneMS)
{
    const hkQsTransformf* refPose = arSkeletonC.m_referencePose.data;
    int32_t idx = arBoneC.m_index;
    arBoneMS = refPose[idx];

    int32_t parent = arSkeletonC.m_parentIndices.data[arBoneC.m_index];
    if (parent > -1)
    {
        do
        {
            arBoneMS.setMul(refPose[parent], arBoneMS);
            parent = arSkeletonC.m_parentIndices.data[parent];
        } while (parent > -1);
    }
}
