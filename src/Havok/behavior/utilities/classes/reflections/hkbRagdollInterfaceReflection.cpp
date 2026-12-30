// Functions of Havok/behavior/utilities/classes/reflections/hkbRagdollInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea460  Havok/behavior/utilities/classes/reflections/hkbRagdollInterfaceReflection.cpp:55
extern unsigned char hkbRagdollInterfaceClass[];

void* hkbRagdollInterface_staticClass()
{
    return hkbRagdollInterfaceClass;
}

// @f4 0x142b02450  Havok/behavior/utilities/classes/reflections/hkbRagdollInterfaceReflection.cpp:52
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbRagdollInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbRagdollInterfaceClass()
{
    hkClass_ctor(hkbRagdollInterfaceClass, "hkbRagdollInterface", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
