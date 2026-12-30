// Functions of Havok/cloth/cloth/classes/reflections/hclOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a900  Havok/cloth/cloth/classes/reflections/hclOperatorReflection.cpp:58
extern unsigned char hclOperatorClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOperatorClass()
{
    hkClass_ctor(hclOperatorClass, "hclOperator", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hclOperatorClass_Members, 2, 0, 0, 0, 0);
}
