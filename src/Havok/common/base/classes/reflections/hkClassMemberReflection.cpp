// Functions of Havok/common/base/classes/reflections/hkClassMemberReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141935770  Havok/common/base/classes/reflections/hkClassMemberReflection.cpp:158
void cleanupLoadedObjecthkClassMember()
{
}

// @f4 0x142ae31a0  Havok/common/base/classes/reflections/hkClassMemberReflection.cpp:126
extern void* hkClassMemberFlagValuesEnum;
extern void* hkClassMemberTypeEnum;
extern void* hkClassMember_Members_3_m_enum;
extern void* hkClassMember_Members_4_m_enum;
extern void* hkClassMember_Members_6_m_enum;

void* init_hkClassMember_Members()
{
    hkClassMember_Members_3_m_enum = hkClassMemberTypeEnum;
    hkClassMember_Members_4_m_enum = hkClassMemberTypeEnum;
    hkClassMember_Members_6_m_enum = hkClassMemberFlagValuesEnum;
    return hkClassMemberFlagValuesEnum;
}

// @f4 0x142ae31d0  Havok/common/base/classes/reflections/hkClassMemberReflection.cpp:148
extern unsigned char hkClassMemberEnums[];
extern unsigned char hkClassMember_Members[];
extern unsigned char hkClassMemberClass_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberClass()
{
    hkClass_ctor(hkClassMemberClass_2, "hkClassMember", 0, 40, 0, 0, hkClassMemberEnums, 3, hkClassMember_Members, 9, 0, 0, 0, 0);
}
