// Functions of gamebryo/corelibs/nimain/BSLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142b51490  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSLines;

void init_ISQRT_ADDITIVE_CONSTANT_BSLines()
{
    const float scaleSquared = 0.9590659737586975f;
    const float reference = 1.000311017036438f;
    ISQRT_ADDITIVE_CONSTANT_BSLines = reference / sqrtf(scaleSquared);
}

// @f4 0x142b514b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSLines;

void init_ISQRT_FACTOR_BSLines()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSLines = result;
}
