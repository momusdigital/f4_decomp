// Functions of Havok/behavior/behavior/classes/reflections/hkbTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2f70  Havok/behavior/behavior/classes/reflections/hkbTransitionEffectReflection.cpp:94
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t hkbTransitionEffect_Members_0_m_enum;
extern uint64_t hkbTransitionEffectEventModeEnum;
extern uint64_t hkbTransitionEffect_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbTransitionEffect_Members() {
    hkbTransitionEffect_Members_0_m_enum = hkbTransitionEffectSelfTransitionModeEnum;
    hkbTransitionEffect_Members_1_m_enum = hkbTransitionEffectEventModeEnum;
}

// @f4 0x142ae2f90  Havok/behavior/behavior/classes/reflections/hkbTransitionEffectReflection.cpp:138
extern unsigned char hkbTransitionEffectEnums[];
extern unsigned char hkbTransitionEffect_Default[];
extern unsigned char hkbTransitionEffect_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbTransitionEffectClass()
{
    hkClass_ctor(hkbTransitionEffectClass, "hkbTransitionEffect", hkbGeneratorClass, 168, 0, 0, hkbTransitionEffectEnums, 2, hkbTransitionEffect_Members, 6, hkbTransitionEffect_Default, 0, 0, 0);
}
