// Functions of shared/formulas/MagicFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include "types/MagicFormulas.h"

// @f4 0x140665f20  shared/formulas/MagicFormulas.cpp:405
extern SettingT<GameSettingCollection> fWortcraftStrCostDenom;


// src: PC_PDB_2019 0x140665f20
int MagicFormulas::CalcWortcraftMagnitude(float afEffectStrength, int aiEffectCost)
{
    const float strengthCost = fWortcraftStrCostDenom.uValue.f;
    const float scale = strengthCost > 0.0f ? strengthCost : 1.0f;
    const float divisor = static_cast<float>(aiEffectCost) / scale;
    return static_cast<int>(afEffectStrength / (divisor != 0.0f ? divisor : 1.0f));
}

// @f4 0x140665f80  shared/formulas/MagicFormulas.cpp:427
extern float fMagicCEEnchantMagOffset_uValue_str;
extern float real_3f000000;
extern float real_3f800000;

float MagicFormulas_CalcConstantEffectMagnitude(float afEffectBaseCost, float afConstantEffectEnchantFactor)
{
    float v = afEffectBaseCost * afConstantEffectEnchantFactor;
    v = v + fMagicCEEnchantMagOffset_uValue_str;
    v = v + real_3f000000;
    int truncated = (int)v;
    float result = (float)truncated;
    float frac = v - result;
    if (frac < 0.0f)
        result = result - real_3f800000;
    return result;
}
