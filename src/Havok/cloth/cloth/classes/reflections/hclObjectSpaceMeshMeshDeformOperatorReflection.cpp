// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a810  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformOperatorReflection.cpp:81
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorEnums[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformOperatorClass, "hclObjectSpaceMeshMeshDeformOperator", hclOperatorClass, 168, 0, 0, hclObjectSpaceMeshMeshDeformOperatorEnums, 1, hclObjectSpaceMeshMeshDeformOperatorClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142b0a880  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformOperatorReflection.cpp:61
extern uint64_t hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t hclObjectSpaceMeshMeshDeformOperatorClass_Members_2_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclObjectSpaceMeshMeshDeformOperatorClass_Members() {
    hclObjectSpaceMeshMeshDeformOperatorClass_Members_2_m_enum = hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}
