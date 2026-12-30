// Functions of Havok/common/base/classes/reflections/hkContactPointMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7180  Havok/common/base/classes/reflections/hkContactPointMaterialReflection.cpp:100
extern unsigned char hkContactPointMaterialClass[];

void* hkContactPointMaterial_staticClass()
{
    return hkContactPointMaterialClass;
}

// @f4 0x141de7190  Havok/common/base/classes/reflections/hkContactPointMaterialReflection.cpp:107
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkContactPointMaterial() {
}

// @f4 0x142aff460  Havok/common/base/classes/reflections/hkContactPointMaterialReflection.cpp:97
extern unsigned char hkContactPointMaterial_Members[];
extern unsigned char hkContactPointMaterialEnums[];
extern unsigned char hkContactPointMaterial_Default[];
extern unsigned char hkContactPointMaterialClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkContactPointMaterialClass()
{
    hkClass_ctor(hkContactPointMaterialClass, "hkContactPointMaterial", 0, 16, 0, 0, hkContactPointMaterialEnums, 1, hkContactPointMaterial_Members, 5, hkContactPointMaterial_Default, 0, 0, 1);
}
