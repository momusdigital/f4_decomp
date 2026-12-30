// Functions of Havok/common/base/classes/reflections/hkQTransformfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8bf0  Havok/common/base/classes/reflections/hkQTransformfReflection.cpp:59
extern unsigned char hkQTransformfClass[];

void* hkQTransformf_staticClass()
{
    return hkQTransformfClass;
}

// @f4 0x141de8c00  Havok/common/base/classes/reflections/hkQTransformfReflection.cpp:66
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransformf() {
}

// @f4 0x141de8c10  Havok/common/base/classes/reflections/hkQTransformfReflection.cpp:72
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransformf() {
}

// @f4 0x141de8c20  Havok/common/base/math/qtransform/hkQTransformf.h:24
class hkQTransformf {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransformf::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b009d0  Havok/common/base/classes/reflections/hkQTransformfReflection.cpp:56
extern unsigned char hkQTransformfClass_Members[];
extern unsigned char hkQTransformfClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkQTransformfClass()
{
    hkClass_ctor(hkQTransformfClass, "hkQTransformf", 0, 32, 0, 0, 0, 0, hkQTransformfClass_Members, 2, 0, 0, 0, 0);
}
