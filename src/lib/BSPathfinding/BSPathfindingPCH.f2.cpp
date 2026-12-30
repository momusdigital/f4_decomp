// Functions of lib/BSPathfinding/BSPathfindingPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142b3ffa0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSPathfindingPCH;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSPathfindingPCH()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_BSPathfindingPCH = factor / sqrtf(divisor);
}

// @f4 0x142b3ffc0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_BSPathfindingPCH;

void init_ISQRT_FACTOR_BSPathfindingPCH()
{
    float value = real_3f758559;
    float numerator = real_bf000000;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_BSPathfindingPCH = (numerator / denominator) * real_3f800a31;
}
