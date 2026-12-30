// Functions of Havok/physics/physics/classes/reflections/hknpVehicleTransmissionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0ece0  Havok/physics/physics/classes/reflections/hknpVehicleTransmissionReflection.cpp:53
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleTransmissionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleTransmissionClass()
{
    hkClass_ctor(hknpVehicleTransmissionClass, "hknpVehicleTransmission", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
