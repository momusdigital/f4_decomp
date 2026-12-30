// Functions of Havok/physics/constraint/classes/reflections/hkpConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89530  Havok/physics/constraint/classes/reflections/hkpConstraintDataReflection.cpp:121
extern unsigned char hkpConstraintDataClass[];

void* hkpConstraintData_staticClass()
{
    return hkpConstraintDataClass;
}

// @f4 0x142ae9190  Havok/physics/constraint/classes/reflections/hkpConstraintDataReflection.cpp:118
extern unsigned char hkpConstraintDataEnums[];
extern unsigned char hkpConstraintDataClass_Members[];
extern unsigned char hkpConstraintData_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkpConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpConstraintDataClass()
{
    hkClass_ctor(hkpConstraintDataClass, "hkpConstraintData", hkReferencedObjectClass_2, 24, 0, 0, hkpConstraintDataEnums, 1, hkpConstraintDataClass_Members, 1, hkpConstraintData_Default, 0, 0, 0);
}
