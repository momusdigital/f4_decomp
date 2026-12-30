// Functions of gamebryo/corelibs/nimain/NiPoint3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>
#include "NiPoint3.h"


// @f4 0x141b8f6d0  gamebryo/corelibs/nimain/NiPoint3.cpp:149
extern float real_7f7fffff;
extern "C" __declspec(dllimport) int __cdecl _isnan(double);
extern "C" __declspec(dllimport) int __cdecl _finite(double);


// src: PC_PDB_2019 0x141b8f6d0
bool NiPoint3::IsOk() const
{
    if (x != real_7f7fffff && !_isnan((double)x) && _finite((double)x) &&
        y != real_7f7fffff && !_isnan((double)y) && _finite((double)y) &&
        z != real_7f7fffff && !_isnan((double)z) && _finite((double)z))
        return true;
    return false;
}

// @f4 0x141b8f780  gamebryo/corelibs/nimain/NiPoint3.cpp:99
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DEG_360_NiPoint3;


float NiPoint3::GetZAngleFromVector() const
{
    float angle = GetUnclampedZAngleFromVector();
    if (x != 0.0f || y != 0.0f) {
        angle = fmodf(angle, DEG_360_NiPoint3);
        if (angle < 0.0f)
            angle += DEG_360_NiPoint3;
    }
    return angle;
}

// @f4 0x141b8f7d0  gamebryo/corelibs/nimain/NiPoint3.cpp:113

extern float DEG_1_NiPoint3;
extern float DEG_90_NiPoint3;

// src: PC_PDB_2019 0x141b8f7d0
float NiPoint3::GetUnclampedZAngleFromVector() const
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    float v2;

    v2 = *(float *)self;
    v1 = *(float *)(self + 4);
    if (v1 != 0.0f) {
        v2 = (float)atanf(v2 / v1);
        if (!(0.0f <= v1)) {
            return v2 + 3.1415927f;
        }
    }
    else {
        if (0.0f < v2) {
            return DEG_90_NiPoint3;
        }
        if (v2 != 0.0f) {
            return DEG_1_NiPoint3 * 270.0f;
        }
        v2 = 3.402823466e+38f;
    }
    return v2;
}

// @f4 0x141b8fa80  gamebryo/corelibs/nimain/NiPoint3.cpp:65
extern void* NiMalloc_uint64(size_t bytes);

unsigned*NiPoint3::InitSqrtTable()
{
    unsigned* table = static_cast<unsigned*>(NiMalloc_uint64(256 * sizeof(unsigned)));
    float f;
    unsigned* bits = reinterpret_cast<unsigned*>(&f);
    for (unsigned index = 0; index < 128; ++index) {
        *bits = (index << 16) | 0x3f800000;
        f = sqrtf(f);
        table[index] = *bits & 0x007fffff;

        *bits = (index << 16) | 0x40000000;
        f = sqrtf(f);
        table[index + 128] = *bits & 0x007fffff;
    }
    return table;
}
