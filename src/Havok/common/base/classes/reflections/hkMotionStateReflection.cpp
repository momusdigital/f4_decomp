// Functions of Havok/common/base/classes/reflections/hkMotionStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8a30  Havok/common/base/classes/reflections/hkMotionStateReflection.cpp:78
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMotionState() {
}

// @f4 0x142b00690  Havok/common/base/classes/reflections/hkMotionStateReflection.cpp:68
extern unsigned char hkMotionState_Members[];
extern unsigned char hkMotionStateClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMotionStateClass()
{
    hkClass_ctor(hkMotionStateClass, "hkMotionState", 0, 176, 0, 0, 0, 0, hkMotionState_Members, 10, 0, 0, 0, 3);
}
