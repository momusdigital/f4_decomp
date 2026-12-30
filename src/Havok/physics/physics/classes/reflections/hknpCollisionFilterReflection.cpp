// Functions of Havok/physics/physics/classes/reflections/hknpCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0dd00  Havok/physics/physics/classes/reflections/hknpCollisionFilterReflection.cpp:79
extern unsigned char hknpCollisionFilterEnums[];
extern unsigned char hknpCollisionFilterClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCollisionFilterClass()
{
    hkClass_ctor(hknpCollisionFilterClass, "hknpCollisionFilter", hkReferencedObjectClass_2, 24, 0, 0, hknpCollisionFilterEnums, 1, hknpCollisionFilterClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0dd70  Havok/physics/physics/classes/reflections/hknpCollisionFilterReflection.cpp:62
extern uint64_t hknpCollisionFilterTypeEnum;
extern uint64_t hknpCollisionFilterClass_Members_0_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hknpCollisionFilterClass_Members() {
    hknpCollisionFilterClass_Members_0_m_enum = hknpCollisionFilterTypeEnum;
}
