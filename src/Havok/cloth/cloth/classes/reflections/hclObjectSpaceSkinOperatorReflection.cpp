// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a890  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinOperatorReflection.cpp:65
extern unsigned char hclObjectSpaceSkinOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinOperatorClass, "hclObjectSpaceSkinOperator", hclOperatorClass, 160, 0, 0, 0, 0, hclObjectSpaceSkinOperatorClass_Members, 5, 0, 0, 0, 1);
}
