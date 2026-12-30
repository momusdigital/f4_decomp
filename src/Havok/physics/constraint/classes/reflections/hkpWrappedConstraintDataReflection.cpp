// Functions of Havok/physics/constraint/classes/reflections/hkpWrappedConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b07a90  Havok/physics/constraint/classes/reflections/hkpWrappedConstraintDataReflection.cpp:59
extern unsigned char hkpWrappedConstraintData_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpWrappedConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWrappedConstraintDataClass()
{
    hkClass_ctor(hkpWrappedConstraintDataClass, "hkpWrappedConstraintData", hkpConstraintDataClass, 32, 0, 0, 0, 0, hkpWrappedConstraintData_Members, 1, 0, 0, 0, 0);
}
