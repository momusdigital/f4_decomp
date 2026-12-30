// Functions of Havok/physics/physics/classes/reflections/hknpConstraintReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89540  Havok/physics/physics/classes/reflections/hknpConstraintReflection.cpp:104
extern unsigned char hknpConstraintClass[];

void* hknpConstraint_staticClass()
{
    return hknpConstraintClass;
}

// @f4 0x141a89550  Havok/physics/physics/classes/reflections/hknpConstraintReflection.cpp:111
// The reflection cleanup callback frees a loaded hknpConstraint object.
// The scalar deleting destructor is reached as a tail call with flag 0
// (deallocate only), matching the original's last-millisecond jump.

extern "C" void* hknpConstraint_scalar_deleting_dtor(void* p, unsigned int flags);

// src: PC_PDB_2019 0x141a89550
void* cleanupLoadedObjecthknpConstraint(void* p)
{
    return hknpConstraint_scalar_deleting_dtor(p, 0);
}

// @f4 0x142ae9210  Havok/physics/physics/classes/reflections/hknpConstraintReflection.cpp:101
extern unsigned char hknpConstraintEnums[];
extern unsigned char hknpConstraintClass_Members[];
extern unsigned char hknpConstraintClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConstraintClass()
{
    hkClass_ctor(hknpConstraintClass, "hknpConstraint", 0, 56, 0, 0, hknpConstraintEnums, 1, hknpConstraintClass_Members, 15, 0, 0, 0, 0);
}

// @f4 0x142ae9280  Havok/physics/physics/classes/reflections/hknpConstraintReflection.cpp:75
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t hknpConstraintClass_Members_5_m_enum;
extern uint64_t hkpConstraintDataConstraintTypeEnum;
extern uint64_t hknpConstraintClass_Members_6_m_enum;

// src: REASONED; Copies two static values in order.
void init_hknpConstraintClass_Members() {
    hknpConstraintClass_Members_5_m_enum = hknpConstraintFlagsEnumEnum;
    hknpConstraintClass_Members_6_m_enum = hkpConstraintDataConstraintTypeEnum;
}
