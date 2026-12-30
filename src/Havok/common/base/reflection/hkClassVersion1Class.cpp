// Functions of Havok/common/base/reflection/hkClassVersion1Class in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae6990  Havok/common/base/reflection/hkClassVersion1Class.cpp:571
extern void* hkClassMemberVersion3TypeEnum;
extern void* hkClassMemberVersion3FlagValuesEnum;
extern void* hkClassMemberVersion3_Members_3_m_enum;
extern void* hkClassMemberVersion3_Members_4_m_enum;
extern void* hkClassMemberVersion3_Members_6_m_enum;

void* init_hkClassMemberVersion3_Members()
{
    hkClassMemberVersion3_Members_3_m_enum = hkClassMemberVersion3TypeEnum;
    hkClassMemberVersion3_Members_4_m_enum = hkClassMemberVersion3TypeEnum;
    hkClassMemberVersion3_Members_6_m_enum = hkClassMemberVersion3FlagValuesEnum;
    return hkClassMemberVersion3FlagValuesEnum;
}

// @f4 0x142ae69c0  Havok/common/base/reflection/hkClassVersion1Class.cpp:706
extern uint64_t hkClassVersion3FlagValuesEnum;
extern uint64_t hkClassVersion3_Members_8_m_enum;

void init_hkClassVersion3_Members()
{
    hkClassVersion3_Members_8_m_enum = hkClassVersion3FlagValuesEnum;
}

// @f4 0x142ae69d0  Havok/common/base/reflection/hkClassVersion1Class.cpp:326
extern unsigned char hkClassEnumVersion1_Item_Members[];
extern unsigned char hkClassEnumItemVersion1Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumItemVersion1Class()
{
    hkClass_ctor(hkClassEnumItemVersion1Class, "hkClassEnumItem", 0, 16, 0, 0, 0, 0, hkClassEnumVersion1_Item_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae6a30  Havok/common/base/reflection/hkClassVersion1Class.cpp:343
namespace ns_init_hkClassEnumVersion1Class {
extern unsigned char hkClassEnumVersion1_Members[];
extern unsigned char hkClassEnumVersion1Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassEnumVersion1Class()
{
    hkClass_ctor(hkClassEnumVersion1Class, "hkClassEnum", 0, 24, 0, 0, 0, 0, hkClassEnumVersion1_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkClassEnumVersion1Class

// @f4 0x142ae6a90  Havok/common/base/reflection/hkClassVersion1Class.cpp:308
extern unsigned char hkClassMemberVersion1Enums[];
extern unsigned char hkClassMemberVersion1Class_Members[];
extern unsigned char hkClassMemberVersion1Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberVersion1Class()
{
    hkClass_ctor(hkClassMemberVersion1Class, "hkClassMember", 0, 32, 0, 0, hkClassMemberVersion1Enums, 3, hkClassMemberVersion1Class_Members, 8, 0, 0, 0, 0);
}

// @f4 0x142ae6b00  Havok/common/base/reflection/hkClassVersion1Class.cpp:290
extern void* hkClassMemberVersion1TypeEnum;
extern void* hkClassMemberVersion1Class_Members_3_m_enum;
extern void* hkClassMemberVersion1Class_Members_4_m_enum;

void* init_hkClassMemberVersion1Class_Members()
{
    hkClassMemberVersion1Class_Members_3_m_enum = hkClassMemberVersion1TypeEnum;
    hkClassMemberVersion1Class_Members_4_m_enum = hkClassMemberVersion1TypeEnum;
    return hkClassMemberVersion1TypeEnum;
}

// @f4 0x142ae6b20  Havok/common/base/reflection/hkClassVersion1Class.cpp:593
extern unsigned char hkClassMemberVersion3Enums[];
extern unsigned char hkClassMemberVersion3_Members[];
extern unsigned char hkClassMemberVersion3Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassMemberVersion3Class()
{
    hkClass_ctor(hkClassMemberVersion3Class, "hkClassMember", 0, 40, 0, 0, hkClassMemberVersion3Enums, 3, hkClassMemberVersion3_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142ae6b90  Havok/common/base/reflection/hkClassVersion1Class.cpp:195
namespace ns_init_hkClassVersion1Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkClassVersion1Class;
extern hkClassMember const hkClassVersion1_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkClass()
{
    hkClass_ctor(&hkClassVersion1Class, "hkClass", 0, 0x40, 0, 0, 0, 0, hkClassVersion1_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkClassVersion1Class

// @f4 0x142ae6bf0  Havok/common/base/reflection/hkClassVersion1Class.cpp:218
// Havok reflection types used by the hkClass constructor (forward declarations only).
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char str_hkClass[];       // "hkClass"
extern const unsigned char hkClassVersion2_Members[];
extern unsigned char hkClassVersion2Class[];

// hkClass::hkClass  // src: PDB 1.10.155
extern "C" hkClass* hkClass_ctor(
    hkClass* pThis,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    unsigned int flags,
    unsigned int version);

// Dynamic initializer for hkClassVersion2Class  // src: PDB 1.10.155
void init_hkClassVersion2Class()
{
    hkClass_ctor(
        (hkClass*)hkClassVersion2Class,
        str_hkClass,
        nullptr,
        64,
        nullptr,
        0,
        nullptr,
        0,
        (const hkClassMember*)hkClassVersion2_Members,
        7,
        nullptr,
        nullptr,
        0u,
        0u);
}

// @f4 0x142ae6c50  Havok/common/base/reflection/hkClassVersion1Class.cpp:723
namespace ns_init_hkClassVersion3Class {
extern unsigned char hkClassVersion3Enums[];
extern unsigned char hkClassVersion3_Members[];
extern unsigned char hkClassVersion3Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkClassVersion3Class()
{
    hkClass_ctor(hkClassVersion3Class, "hkClass", 0, 80, 0, 0, hkClassVersion3Enums, 2, hkClassVersion3_Members, 10, 0, 0, 0, 0);
}
}   // namespace ns_init_hkClassVersion3Class
