// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>
#include "types/hkbGeneratorTransitionEffect.h"

// @f4 0x1419bec40  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils.cpp:91

void hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect& gen, float* blendInDuration, float* blendOutDuration)
{
    float first = gen.m_effectiveBlendInDuration;
    float sum = first + gen.m_effectiveBlendOutDuration;

    if (sum > gen.m_duration)
    {
        float scaled = gen.m_duration / sum * first;
        *blendInDuration = scaled;
        *blendOutDuration = gen.m_duration - scaled;
    }
    else
    {
        *blendInDuration = first;
        *blendOutDuration = gen.m_effectiveBlendOutDuration;
    }
}

// @f4 0x1419bec90  Havok/common/base/types/hkBaseTypes.h:759
// src: PC_PDB_2019 0x1419bec90  hkEnum<hkbGeneratorTransitionEffect::ChildState,signed char>::operator hkbGeneratorTransitionEffect::ChildState() const
struct hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState
{
    int8_t value;             // 0x00
    int get() const;
};

int hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState::get() const
{
    return value;
}
