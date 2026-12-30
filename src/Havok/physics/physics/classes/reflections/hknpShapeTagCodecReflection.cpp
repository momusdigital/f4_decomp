// Functions of Havok/physics/physics/classes/reflections/hknpShapeTagCodecReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0e470  Havok/physics/physics/classes/reflections/hknpShapeTagCodecReflection.cpp:75
extern unsigned char hknpShapeTagCodecEnums[];
extern unsigned char hknpShapeTagCodecClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpShapeTagCodecClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeTagCodecClass()
{
    hkClass_ctor(hknpShapeTagCodecClass, "hknpShapeTagCodec", hkReferencedObjectClass_2, 24, 0, 0, hknpShapeTagCodecEnums, 1, hknpShapeTagCodecClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142b0e4e0  Havok/physics/physics/classes/reflections/hknpShapeTagCodecReflection.cpp:58
extern uint64_t hknpShapeTagCodecTypeEnum;
extern uint64_t hknpShapeTagCodecClass_Members_0_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hknpShapeTagCodecClass_Members() {
    hknpShapeTagCodecClass_Members_0_m_enum = hknpShapeTagCodecTypeEnum;
}
