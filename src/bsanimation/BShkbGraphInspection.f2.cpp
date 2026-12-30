// Functions of bsanimation/BShkbGraphInspection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14172b300  bsanimation/BShkbGraphInspection.cpp:91
class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int blendCurve, float t);
};

namespace hkMath
{
    template <typename T1, typename T2, typename T3>
    inline T1 clamp(T1 x, T2 mi, T3 ma)
    {
        if (x < mi) return (T1)mi;
        if (x > ma) return (T1)ma;
        return x;
    }
    template <typename T> inline T max2(T x, T y) { return x > y ? x : y; }
    template <typename T> inline T min2(T x, T y) { return x < y ? x : y; }
}

class hkbNode
{
public:
    char pad00[0x43];
    uint8_t m_type;                 // 0x43
    char pad44[0x0c];
};

class hkbBlendingTransitionEffect : public hkbNode
{
public:
    char pad50[0xb0 - 0x50];
    int16_t m_flags;                // 0xb0
    char padb2;
    int8_t m_blendCurve;            // 0xb3
    char padb4[0x130 - 0xb4];
    float m_duration;               // 0x130
    float m_toGeneratorStartTimeFraction;   // 0x134
};

// `anonymous namespace'::GetRecursionInfoFromTransitionEffect (PC_PDB_2019 0x14172b300)
void GetRecursionInfoFromTransitionEffect(const hkbNode& arTransition, float afOffsetTime, float& arfBlendFraction, float& arfToWeightFraction)
{
    if (arTransition.m_type == 0x30)
    {
        const hkbBlendingTransitionEffect& effect = static_cast<const hkbBlendingTransitionEffect&>(arTransition);
        float total = effect.m_toGeneratorStartTimeFraction + effect.m_duration;
        float ratio = 0.0f;
        if (total != 0.0f)
            ratio = hkMath::min2(hkMath::max2((effect.m_toGeneratorStartTimeFraction + afOffsetTime) / total, 0.0f), 1.0f);
        float value = hkbBlendCurveUtils::evaluateBlendCurve(effect.m_blendCurve, ratio);
        arfBlendFraction = value;
        arfToWeightFraction = value;
        if (effect.m_flags & 1)
            arfToWeightFraction = 1.0f;
        else if (effect.m_flags & 4)
            arfToWeightFraction = 0.0f;
    }
    else if (arTransition.m_type == 0x31)
    {
        arfBlendFraction = 0.0f;
        arfToWeightFraction = 0.0f;
    }
}
