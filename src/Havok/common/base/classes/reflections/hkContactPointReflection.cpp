// Functions of Havok/common/base/classes/reflections/hkContactPointReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7170  Havok/common/base/classes/reflections/hkContactPointReflection.cpp:66
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkContactPoint() {
}

// @f4 0x142aff400  Havok/common/base/classes/reflections/hkContactPointReflection.cpp:56
extern unsigned char hkContactPoint_Members[];
extern unsigned char hkContactPointClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkContactPointClass()
{
    hkClass_ctor(hkContactPointClass, "hkContactPoint", 0, 32, 0, 0, 0, 0, hkContactPoint_Members, 2, 0, 0, 0, 0);
}
