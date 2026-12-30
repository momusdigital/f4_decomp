// Functions of Havok/physics/physics/classes/reflections/hknpHeightFieldShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e2d0  Havok/physics/physics/classes/reflections/hknpHeightFieldShapeReflection.cpp:70
extern unsigned char hknpHeightFieldShapeClass_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpHeightFieldShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpHeightFieldShapeClass()
{
    hkClass_ctor(hknpHeightFieldShapeClass, "hknpHeightFieldShape", hknpCompositeShapeClass, 240, 0, 0, 0, 0, hknpHeightFieldShapeClass_Members, 10, 0, 0, 0, 2);
}
