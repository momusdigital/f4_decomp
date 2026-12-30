// Functions of game/ai/combat/CombatAIFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123ba50  game/ai/combat/CombatAIFormulas.cpp:138
// Maps value from [inMin, inMax] onto [outMin, outMax], clamping to the output range.
// src: reasoned name (a clamped linear range remap)
float MapRangeClamped(float afValue, float afInputRangeMin, float afInputRangeMax, float afOutputRangeMin, float afOutputRangeMax)
{
    float t = (afValue - afInputRangeMin) / (afInputRangeMax - afInputRangeMin);
    if (t > 1.0f)
        t = 1.0f;
    else if (t < 0.0f)
        t = 0.0f;
    return (afOutputRangeMax - afOutputRangeMin) * t + afOutputRangeMin;
}

// @f4 0x14123bad0  game/ai/combat/CombatAIFormulas.cpp:169
extern float real_3f800000;

float CombatAIFormulas::Interpolate(float afValue, float afMinValue, float afMidValue, float afMaxValue,
                    float afOutputRangeMin, float afOutputRangeMid, float afOutputRangeMax)
{
    float factor;

    if (afValue > afMidValue)
    {
        factor = (afValue - afMidValue) / (afMaxValue - afMidValue);
        if (factor > real_3f800000)
            factor = real_3f800000;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (afOutputRangeMax - afOutputRangeMid) * factor + afOutputRangeMid;
    }
    else
    {
        factor = (afValue - afMinValue) / (afMidValue - afMinValue);
        if (factor > real_3f800000)
            factor = real_3f800000;
        else if (factor < 0.0f)
            factor = 0.0f;
        return (afOutputRangeMid - afOutputRangeMin) * factor + afOutputRangeMin;
    }
}
