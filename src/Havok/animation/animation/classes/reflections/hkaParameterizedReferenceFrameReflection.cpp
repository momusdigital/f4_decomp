// Functions of Havok/animation/animation/classes/reflections/hkaParameterizedReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12680  Havok/animation/animation/classes/reflections/hkaParameterizedReferenceFrameReflection.cpp:55
extern unsigned char hkaParameterizedReferenceFrameClass[];

void* hkaParameterizedReferenceFrame_staticClass()
{
    return hkaParameterizedReferenceFrameClass;
}

// @f4 0x142b13be0  Havok/animation/animation/classes/reflections/hkaParameterizedReferenceFrameReflection.cpp:52
extern unsigned char hkaParameterizedReferenceFrameClass[];
extern unsigned char hkaDefaultAnimatedReferenceFrameClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkaParameterizedReferenceFrameClass()
{
    hkClass_ctor(hkaParameterizedReferenceFrameClass, "hkaParameterizedReferenceFrame", hkaDefaultAnimatedReferenceFrameClass, 96, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
