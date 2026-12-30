// Functions of Havok/cloth/cloth/classes/reflections/hclShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a970  Havok/cloth/cloth/classes/reflections/hclShapeReflection.cpp:83
extern unsigned char hclShapeClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclShapeClass()
{
    hkClass_ctor(hclShapeClass, "hclShape", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hclShapeClass_Members, 1, 0, 0, 0, 0);
}
