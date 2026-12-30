// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a6b0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformOperatorReflection.cpp:79
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorEnums[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformOperatorClass, "hclBoneSpaceMeshMeshDeformOperator", hclOperatorClass, 152, 0, 0, hclBoneSpaceMeshMeshDeformOperatorEnums, 1, hclBoneSpaceMeshMeshDeformOperatorClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b0a720  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformOperatorReflection.cpp:60
extern uint64_t hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t hclBoneSpaceMeshMeshDeformOperatorClass_Members_2_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclBoneSpaceMeshMeshDeformOperatorClass_Members() {
    hclBoneSpaceMeshMeshDeformOperatorClass_Members_2_m_enum = hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}
