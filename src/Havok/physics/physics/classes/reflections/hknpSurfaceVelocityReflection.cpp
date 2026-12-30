// Functions of Havok/physics/physics/classes/reflections/hknpSurfaceVelocityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a82ae0  Havok/physics/physics/classes/reflections/hknpSurfaceVelocityReflection.cpp:69
namespace ns_hknpSurfaceVelocity_staticClass {
extern unsigned char hknpSurfaceVelocityClass[];

void* hknpSurfaceVelocity_staticClass()
{
    return hknpSurfaceVelocityClass;
}
}   // namespace ns_hknpSurfaceVelocity_staticClass

// @f4 0x142ae8770  Havok/physics/physics/classes/reflections/hknpSurfaceVelocityReflection.cpp:66
extern char hknpSurfaceVelocityEnums[];
extern char hkReferencedObjectClass_2[];
extern char hknpSurfaceVelocityClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hknpSurfaceVelocity (hkClass_ctor).
void init_hknpSurfaceVelocityClass()
{
    hkClass_ctor(hknpSurfaceVelocityClass, "hknpSurfaceVelocity", hkReferencedObjectClass_2, 0x10, 0, 0, hknpSurfaceVelocityEnums, 1, 0, 0, 0, 0, 0, 0);
}
