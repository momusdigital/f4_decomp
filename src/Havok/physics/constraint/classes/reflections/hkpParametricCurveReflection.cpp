// Functions of Havok/physics/constraint/classes/reflections/hkpParametricCurveReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7680  Havok/physics/constraint/classes/reflections/hkpParametricCurveReflection.cpp:56
extern unsigned char hkpParametricCurveClass[];

void* hkpParametricCurve_staticClass()
{
    return hkpParametricCurveClass;
}

// @f4 0x142affc20  Havok/physics/constraint/classes/reflections/hkpParametricCurveReflection.cpp:53
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkpParametricCurveClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkpParametricCurveClass()
{
    hkClass_ctor(hkpParametricCurveClass, "hkpParametricCurve", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
