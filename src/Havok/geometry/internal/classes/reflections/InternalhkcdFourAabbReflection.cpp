// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdFourAabbReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee310  Havok/geometry/internal/classes/reflections/InternalhkcdFourAabbReflection.cpp:98
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdFourAabb() {
}

// @f4 0x141dee320  Havok/geometry/internal/classes/reflections/InternalhkcdFourAabbReflection.cpp:104
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdFourAabb() {
}

// @f4 0x141dee330  Havok/geometry/internal/types/hkcdFourAabb.h:18
// src: PC_PDB_2019 0x141dee330
class hkcdFourAabb {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdFourAabb::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b046e0  Havok/geometry/internal/classes/reflections/InternalhkcdFourAabbReflection.cpp:88
extern unsigned char hkcdFourAabbEnums[];
extern unsigned char hkcdFourAabbClass_Members[];
extern unsigned char hkcdFourAabbClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdFourAabbClass()
{
    hkClass_ctor(hkcdFourAabbClass, "hkcdFourAabb", 0, 96, 0, 0, hkcdFourAabbEnums, 1, hkcdFourAabbClass_Members, 6, 0, 0, 0, 0);
}
