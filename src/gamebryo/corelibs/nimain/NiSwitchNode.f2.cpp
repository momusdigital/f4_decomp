// Functions of gamebryo/corelibs/nimain/NiSwitchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x142aeedd0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiSwitchNode;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiSwitchNode()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiSwitchNode = factor / sqrtf(divisor);
}

// @f4 0x142aeedf0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiSwitchNode;

void init_ISQRT_FACTOR_NiSwitchNode()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiSwitchNode = result;
}
