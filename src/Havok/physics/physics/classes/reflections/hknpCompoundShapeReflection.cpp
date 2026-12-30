// Functions of Havok/physics/physics/classes/reflections/hknpCompoundShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1ff0  Havok/physics/physics/classes/reflections/hknpCompoundShapeReflection.cpp:68
extern unsigned char hknpCompoundShape_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpCompoundShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpCompoundShapeClass()
{
    hkClass_ctor(hknpCompoundShapeClass, "hknpCompoundShape", hknpCompositeShapeClass, 192, 0, 0, 0, 0, hknpCompoundShape_Members, 4, 0, 0, 0, 2);
}

// @f4 0x142ae2060  Havok/physics/physics/classes/reflections/hknpCompoundShapeReflection.cpp:96
extern unsigned char hknpCompoundShapeKeyMaskClass[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpCompoundShapeKeyMaskClass()
{
    hkClass_ctor(hknpCompoundShapeKeyMaskClass, "hknpCompoundShapeKeyMask", hknpShapeKeyMaskClass, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
