// Functions of lib/TheGame/AppPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142a9e060  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_AppPCH;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_AppPCH()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_AppPCH = factor / sqrtf(divisor);
}

// @f4 0x142a9e080  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_AppPCH;

void init_ISQRT_FACTOR_AppPCH()
{
    float value = real_3f758559;
    float numerator = real_bf000000;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_AppPCH = (numerator / denominator) * real_3f800a31;
}
