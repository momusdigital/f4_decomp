// Functions of Havok/physics/physics/classes/reflections/hknpVehicleBrakeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e6f0  Havok/physics/physics/classes/reflections/hknpVehicleBrakeReflection.cpp:53
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleBrakeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleBrakeClass()
{
    hkClass_ctor(hknpVehicleBrakeClass, "hknpVehicleBrake", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
