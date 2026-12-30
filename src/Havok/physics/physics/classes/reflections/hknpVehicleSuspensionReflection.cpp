// Functions of Havok/physics/physics/classes/reflections/hknpVehicleSuspensionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02140  Havok/physics/physics/classes/reflections/hknpVehicleSuspensionReflection.cpp:69
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters()
{
}

// @f4 0x142b0eae0  Havok/physics/physics/classes/reflections/hknpVehicleSuspensionReflection.cpp:107
extern unsigned char hknpVehicleSuspensionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleSuspensionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionClass()
{
    hkClass_ctor(hknpVehicleSuspensionClass, "hknpVehicleSuspension", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpVehicleSuspensionClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0eb50  Havok/physics/physics/classes/reflections/hknpVehicleSuspensionReflection.cpp:59
extern unsigned char hknpVehicleSuspension_SuspensionWheelParametersClass_Members[];
extern unsigned char hknpVehicleSuspensionSuspensionWheelParametersClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionSuspensionWheelParametersClass()
{
    hkClass_ctor(hknpVehicleSuspensionSuspensionWheelParametersClass, "hknpVehicleSuspensionSuspensionWheelParameters", 0, 48, 0, 0, 0, 0, hknpVehicleSuspension_SuspensionWheelParametersClass_Members, 3, 0, 0, 0, 0);
}
