// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea010  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesReflection.cpp:82
extern unsigned char hkcdPlanarGeometryPrimitivesPlaneClass[];

void* hkcdPlanarGeometryPrimitives_Plane_staticClass()
{
    return hkcdPlanarGeometryPrimitivesPlaneClass;
}

// @f4 0x141dea020  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesReflection.cpp:89
// src: PC_PDB_2019 0x141dea020
extern "C" void hkcdPlanarGeometryPrimitives_Plane_ctor(void* p);

extern "C" void finishLoadedObjecthkcdPlanarGeometryPrimitivesPlane(void* p) {
    if (p) hkcdPlanarGeometryPrimitives_Plane_ctor(p);
}

// @f4 0x141dea040  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesReflection.cpp:95
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesPlane() {
}

// @f4 0x141dea050  Havok/geometry/collide/datastructures/planar/primitives/hkcdPlanarGeometryPrimitives.h:62
namespace hkcdPlanarGeometryPrimitives {
class Plane {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkcdPlanarGeometryPrimitives::Plane::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b01ea0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesReflection.cpp:79
// src: reasoned
extern uint8_t hkcdPlanarGeometryPrimitivesPlaneClass[];
// src: reasoned
extern uint8_t hkcdPlanarGeometryPrimitives_Plane_Members[];

// src: reasoned
extern void* hkClass_ctor(
    void* outClass,
    const char* className,
    const void* parentClass,
    int32_t objectSize,
    const void* implementedInterfaces,
    int32_t numImplementedInterfaces,
    const void* declaredEnums,
    int32_t numDeclaredEnums,
    const void* declaredMembers,
    int32_t numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t flags,
    uint32_t describedVersion);

// hkcdPlanarGeometryPrimitivesPlane  // src: string in executable
void RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane() {
    hkClass_ctor(
        hkcdPlanarGeometryPrimitivesPlaneClass,
        "hkcdPlanarGeometryPrimitivesPlane",
        0,
        0x40,
        0,
        0,
        0,
        0,
        hkcdPlanarGeometryPrimitives_Plane_Members,
        2,
        0,
        0,
        0,
        0);
}
