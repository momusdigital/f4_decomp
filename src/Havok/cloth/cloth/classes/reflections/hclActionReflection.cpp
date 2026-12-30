// Functions of Havok/cloth/cloth/classes/reflections/hclActionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a650  Havok/cloth/cloth/classes/reflections/hclActionReflection.cpp:53
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hclActionClass()
{
    hkClass_ctor(hclActionClass, "hclAction", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
