// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420078c0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:36
float GetClampedSourceWSCounterActAngle(float aDiff, float aMax)
{
    if (aMax > 0.0f)
    {
        if (aDiff < 0.0f)
            return 0.0f;
        if (aDiff > aMax)
            return aMax;
        return aDiff;
    }
    if (aDiff < aMax)
        return aMax;
    if (aDiff > 0.0f)
        return 0.0f;
    return aDiff;
}

// @f4 0x1420078f0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
float hkMath_clamp_float_int_float(float x, int mi, float ma)
{
    float minFloat = (float)mi;
    if (x < minFloat)
        return minFloat;
    if (x > ma)
        return ma;
    return x;
}

// @f4 0x142007910  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
float hkMath_clamp_float_float_int(float x, float mi, int ma)
{
    if (x < mi)
        return mi;
    float limit = static_cast<float>(ma);
    if (x > limit)
        return limit;
    return x;
}

// @f4 0x142007e20  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:152
class BSDirectAtModifier {
public:
    char modifierState[0xc4];
    float m_headingOffset;
};

extern hkBool HasHeadingLimits(const BSDirectAtModifier& arMod);
namespace BSCustomUtils { void Wrap(float& arVal, float aMinC, float aMaxC); }

// External linkage retains the standalone definition of the unit-local function.
// src: PC_PDB_2019 0x142007e20
hkBool WrapForNoYawLimit(BSDirectAtModifier& arMod, float& aYawTargetOffset)
{
    const float pi = 3.14159265358979323846f;
    hkBool adjusted = false;
    if (!HasHeadingLimits(arMod) &&
        (hkMath::fabs(aYawTargetOffset) > pi / 2 || hkMath::fabs(arMod.m_headingOffset) > pi / 2)) {
        float targetHeadingOffsetWrapped = aYawTargetOffset;
        float currentHeadingOffsetWrapped = arMod.m_headingOffset;
        BSCustomUtils::Wrap(targetHeadingOffsetWrapped, 0.0f, 2 * pi);
        BSCustomUtils::Wrap(currentHeadingOffsetWrapped, 0.0f, 2 * pi);
        if (hkMath::fabs(targetHeadingOffsetWrapped - currentHeadingOffsetWrapped) < pi) {
            aYawTargetOffset = targetHeadingOffsetWrapped;
            adjusted = true;
            arMod.m_headingOffset = currentHeadingOffsetWrapped;
        }
    }
    return adjusted;
}
