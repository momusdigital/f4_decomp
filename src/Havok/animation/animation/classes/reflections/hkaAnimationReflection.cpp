// Functions of Havok/animation/animation/classes/reflections/hkaAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae4960  Havok/animation/animation/classes/reflections/hkaAnimationReflection.cpp:63
extern uint64_t hkaAnimationAnimationTypeEnum;
extern uint64_t hkaAnimation_Members_0_m_enum;

void init_hkaAnimation_Members()
{
    hkaAnimation_Members_0_m_enum = hkaAnimationAnimationTypeEnum;
}

// @f4 0x142ae4970  Havok/animation/animation/classes/reflections/hkaAnimationReflection.cpp:85
extern unsigned char hkaAnimationEnums[];
extern unsigned char hkaAnimation_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaAnimationClass()
{
    hkClass_ctor(hkaAnimationClass, "hkaAnimation", hkReferencedObjectClass_2, 56, 0, 0, hkaAnimationEnums, 1, hkaAnimation_Members, 6, 0, 0, 0, 3);
}
