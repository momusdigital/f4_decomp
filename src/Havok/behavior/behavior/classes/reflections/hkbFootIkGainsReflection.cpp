// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkGainsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8f60  Havok/behavior/behavior/classes/reflections/hkbFootIkGainsReflection.cpp:252
extern unsigned char hkbFootIkGainsClass[];

void* hkbFootIkGains_staticClass()
{
    return hkbFootIkGainsClass;
}

// @f4 0x141de8f70  Havok/behavior/behavior/classes/reflections/hkbFootIkGainsReflection.cpp:259
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkGains() {
}

// @f4 0x141de8f80  Havok/behavior/behavior/classes/reflections/hkbFootIkGainsReflection.cpp:265
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkGains() {
}

// @f4 0x141de8f90  Havok/behavior/behavior/modifier/footik/hkbFootIkGains.h:21
class hkbFootIkGains {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkGains::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b00ec0  Havok/behavior/behavior/classes/reflections/hkbFootIkGainsReflection.cpp:249
extern unsigned char hkbFootIkGainsClass_Members[];
extern const char hkbFootIkGains_Default[];
extern unsigned char hkbFootIkGainsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkGainsClass()
{
    hkClass_ctor(hkbFootIkGainsClass, "hkbFootIkGains", 0, 48, 0, 0, 0, 0, hkbFootIkGainsClass_Members, 12, hkbFootIkGains_Default, 0, 0, 1);
}
