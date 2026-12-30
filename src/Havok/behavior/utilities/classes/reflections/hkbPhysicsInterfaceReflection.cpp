// Functions of Havok/behavior/utilities/classes/reflections/hkbPhysicsInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea450  Havok/behavior/utilities/classes/reflections/hkbPhysicsInterfaceReflection.cpp:55
extern unsigned char hkbPhysicsInterfaceClass[];

void* hkbPhysicsInterface_staticClass()
{
    return hkbPhysicsInterfaceClass;
}

// @f4 0x142b023f0  Havok/behavior/utilities/classes/reflections/hkbPhysicsInterfaceReflection.cpp:52
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbPhysicsInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void init_hkbPhysicsInterfaceClass()
{
    hkClass_ctor(hkbPhysicsInterfaceClass, "hkbPhysicsInterface", hkReferencedObjectClass_2, 24, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0);
}
