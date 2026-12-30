// Functions of Havok/behavior/behavior/classes/reflections/hkbAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419bc100  Havok/behavior/behavior/classes/reflections/hkbAttributesReflection.cpp:107
namespace ns_cleanupLoadedObjecthkbRoleAttribute {
// A type whose only operation is the cleanup hook; the body has no work to do.
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkbRoleAttribute();
};

// src: PC_PDB_2019 0x1419bc100
void hkBaseObject::cleanupLoadedObjecthkbRoleAttribute() {}
}   // namespace ns_cleanupLoadedObjecthkbRoleAttribute

// @f4 0x142ae59d0  Havok/behavior/behavior/classes/reflections/hkbAttributesReflection.cpp:97
extern unsigned char hkbRoleAttributeEnums[];
extern unsigned char hkbRoleAttributeClass_Members[];
extern unsigned char hkbRoleAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRoleAttributeClass()
{
    hkClass_ctor(hkbRoleAttributeClass, "hkbRoleAttribute", 0, 4, 0, 0, hkbRoleAttributeEnums, 2, hkbRoleAttributeClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae5a40  Havok/behavior/behavior/classes/reflections/hkbAttributesReflection.cpp:79
extern uint64_t hkbRoleAttributeRoleEnum;
extern uint64_t hkbRoleAttributeClass_Members_0_m_enum;
extern uint64_t hkbRoleAttributeRoleFlagsEnum;
extern uint64_t hkbRoleAttributeClass_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbRoleAttributeClass_Members() {
    hkbRoleAttributeClass_Members_0_m_enum = hkbRoleAttributeRoleEnum;
    hkbRoleAttributeClass_Members_1_m_enum = hkbRoleAttributeRoleFlagsEnum;
}
