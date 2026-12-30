// Functions of Havok/physics/physics/classes/reflections/hknpVehicleWheelCollideReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0ef30  Havok/physics/physics/classes/reflections/hknpVehicleWheelCollideReflection.cpp:83
extern unsigned char hknpVehicleWheelCollideEnums[];
extern unsigned char hknpVehicleWheelCollideClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleWheelCollideClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleWheelCollideClass()
{
    hkClass_ctor(hknpVehicleWheelCollideClass, "hknpVehicleWheelCollide", hkReferencedObjectClass_2, 24, 0, 0, hknpVehicleWheelCollideEnums, 1, hknpVehicleWheelCollideClass_Members, 3, 0, 0, 0, 0);
}
