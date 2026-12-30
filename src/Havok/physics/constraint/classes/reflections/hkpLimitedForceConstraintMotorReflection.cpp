// Functions of Havok/physics/constraint/classes/reflections/hkpLimitedForceConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12670  Havok/physics/constraint/classes/reflections/hkpLimitedForceConstraintMotorReflection.cpp:61
extern unsigned char hkpLimitedForceConstraintMotorClass[];

void* hkpLimitedForceConstraintMotor_staticClass()
{
    return hkpLimitedForceConstraintMotorClass;
}

// @f4 0x142b13b70  Havok/physics/constraint/classes/reflections/hkpLimitedForceConstraintMotorReflection.cpp:58
extern unsigned char hkpLimitedForceConstraintMotorClass_Members[];
extern unsigned char hkpConstraintMotorClass[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLimitedForceConstraintMotorClass()
{
    hkClass_ctor(hkpLimitedForceConstraintMotorClass, "hkpLimitedForceConstraintMotor", hkpConstraintMotorClass, 32, 0, 0, 0, 0, hkpLimitedForceConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}
