// Functions of gamebryo/corelibs/nianimation/NiBezRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c4cc90  gamebryo/corelibs/nianimation/NiBezRotKey.cpp:37
extern "C" bool NiRotKey_Equal(const float* key0, const float* key1); // NiRotKey::Equal  // src: PDB 1.10.155

namespace NiBezRotKey // src: PDB 1.10.155
{
    bool Equal(const float* key0, const float* key1);
}

bool NiBezRotKey::Equal(const float* key0, const float* key1) // src: PDB 1.10.155
{
    if (!NiRotKey_Equal(key0, key1))
        return false;
    return key0[5] == key1[5] && key0[6] == key1[6] && key0[7] == key1[7] && key0[8] == key1[8];
}

// @f4 0x142af1f60  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBezRotKey;

void init_ISQRT_ADDITIVE_CONSTANT_NiBezRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBezRotKey = result;
}

// @f4 0x142af1f80  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBezRotKey;

void init_ISQRT_FACTOR_NiBezRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBezRotKey = result;
}
