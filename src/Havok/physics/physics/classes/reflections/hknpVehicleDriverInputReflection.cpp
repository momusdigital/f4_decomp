// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDriverInputReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e750  Havok/physics/physics/classes/reflections/hknpVehicleDriverInputReflection.cpp:53
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleDriverInputClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputClass()
{
    hkClass_ctor(hknpVehicleDriverInputClass, "hknpVehicleDriverInput", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b0e7b0  Havok/physics/physics/classes/reflections/hknpVehicleDriverInputReflection.cpp:80
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleDriverInputStatusClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputStatusClass()
{
    hkClass_ctor(hknpVehicleDriverInputStatusClass, "hknpVehicleDriverInputStatus", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
