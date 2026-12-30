// Functions of Havok/cloth/cloth/classes/reflections/hclConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0a7a0  Havok/cloth/cloth/classes/reflections/hclConstraintSetReflection.cpp:70
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclConstraintSetClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hclConstraintSet_Members;
extern const hkClassEnum hclConstraintSetEnums;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hclConstraintSetClass()
{
    hkClass_ctor(&hclConstraintSetClass, "hclConstraintSet", &hkReferencedObjectClass_2,
                  0x20, 0, 0, &hclConstraintSetEnums, 1, &hclConstraintSet_Members, 2, 0, 0, 0, 0);
}
