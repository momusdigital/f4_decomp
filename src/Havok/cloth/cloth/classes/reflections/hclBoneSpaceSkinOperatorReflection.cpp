// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a730  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinOperatorReflection.cpp:63
extern unsigned char hclBoneSpaceSkinOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinOperatorClass, "hclBoneSpaceSkinOperator", hclOperatorClass, 144, 0, 0, 0, 0, hclBoneSpaceSkinOperatorClass_Members, 4, 0, 0, 0, 1);
}
