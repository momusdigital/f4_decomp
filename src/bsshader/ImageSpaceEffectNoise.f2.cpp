// Functions of bsshader/ImageSpaceEffectNoise in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/ImageSpaceEffectNoise.h"


// @f4 0x1428d6360  bsshader/ImageSpaceEffectNoise.cpp:266
// src: reasoned name — evaluates the transfer curve.
float ImageSpaceEffectNoise::Gain(float a, float b)
{
    if (a < 0.001f)
        return 0.0f;

    if (a > 0.999f)
        return 1.0f;

    float exponent = logf(1.0f - b) * -1.442695f;

    if (a < 0.5f)
    {
        a *= 2.0f;
        return powf(a, exponent) * 0.5f;
    }

    float base = (1.0f - a) * 2.0f;
    return 1.0f - powf(base, exponent) * 0.5f;
}
