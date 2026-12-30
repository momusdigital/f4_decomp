// Functions of Havok/behavior/behavior/classes/reflections/hkbContextReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8c30  Havok/behavior/behavior/classes/reflections/hkbContextReflection.cpp:82
extern unsigned char hkbContextClass[];

void* hkbContext_staticClass()
{
    return hkbContextClass;
}

// @f4 0x141de8c40  Havok/behavior/behavior/classes/reflections/hkbContextReflection.cpp:89
void hkbContext_dtor();

void cleanupLoadedObjecthkbContext(void)
{
    hkbContext_dtor();
    return;
}

// @f4 0x142b00a30  Havok/behavior/behavior/classes/reflections/hkbContextReflection.cpp:79
extern const char hkbContext_Members[];
extern unsigned char hkbContextClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbContextClass()
{
    hkClass_ctor(hkbContextClass, "hkbContext", 0, 96, 0, 0, 0, 0, hkbContext_Members, 12, 0, 0, 0, 2);
}
