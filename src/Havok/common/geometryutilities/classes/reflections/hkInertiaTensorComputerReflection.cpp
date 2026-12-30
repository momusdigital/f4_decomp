// Functions of Havok/common/geometryutilities/classes/reflections/hkInertiaTensorComputerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1040  Havok/common/geometryutilities/classes/reflections/hkInertiaTensorComputerReflection.cpp:70
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMassProperties()
{
}

// @f4 0x141df1050  Havok/common/geometryutilities/classes/reflections/hkInertiaTensorComputerReflection.cpp:76
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMassProperties()
{
}

// @f4 0x141df1060  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.h:37
// Returns its argument unchanged.
void* hkMassProperties_ctor(void* object)
{
    return object;
}

// @f4 0x141df1070  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.h:30
// Returns its second argument unchanged.
void* hkMassProperties_operator_new(void* object, void* p)
{
    return p;
}

// @f4 0x142b06b80  Havok/common/geometryutilities/classes/reflections/hkInertiaTensorComputerReflection.cpp:60
extern unsigned char hkMassPropertiesClass_Members[];
extern unsigned char hkMassPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMassPropertiesClass()
{
    hkClass_ctor(hkMassPropertiesClass, "hkMassProperties", 0, 80, 0, 0, 0, 0, hkMassPropertiesClass_Members, 4, 0, 0, 0, 1);
}
