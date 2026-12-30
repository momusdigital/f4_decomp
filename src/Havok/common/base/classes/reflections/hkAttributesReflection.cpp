// Functions of Havok/common/base/classes/reflections/hkAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141994d70  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:86
namespace ns_cleanupLoadedObjecthkArrayTypeAttribute {
void cleanupLoadedObjecthkArrayTypeAttribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkArrayTypeAttribute

// @f4 0x141994d80  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:132
namespace ns_cleanupLoadedObjecthkDataObjectTypeAttribute {
void cleanupLoadedObjecthkDataObjectTypeAttribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkDataObjectTypeAttribute

// @f4 0x141994d90  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:178
namespace ns_cleanupLoadedObjecthkDescriptionAttribute {
void cleanupLoadedObjecthkDescriptionAttribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkDescriptionAttribute

// @f4 0x141994da0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:224
void cleanupLoadedObjecthkDocumentationAttribute()
{
}

// @f4 0x141994db0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:287
// Nothing to unload for a modeller node type attribute.
// src: PC_PDB_2019 0x141994db0
void cleanupLoadedObjecthkModelerNodeTypeAttribute()
{
}

// @f4 0x141994dc0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:350
namespace ns_cleanupLoadedObjecthkLinkAttribute {
// Nothing to unload for a link attribute.
// src: PC_PDB_2019 0x141994dc0
void cleanupLoadedObjecthkLinkAttribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkLinkAttribute

// @f4 0x141994dd0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:409
namespace ns_cleanupLoadedObjecthkModelerNodeTypeAttribute {
// Nothing to unload for an int32 range attribute.
// src: PC_PDB_2019 0x141994dd0
void cleanupLoadedObjecthkRangeInt32Attribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkModelerNodeTypeAttribute

// @f4 0x141994de0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:455
// Nothing to unload for a post-finish attribute.
// src: PC_PDB_2019 0x141994de0
void cleanupLoadedObjecthkPostFinishAttribute()
{
}

// @f4 0x141994df0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:504
namespace ns_cleanupLoadedObjecthkRangeInt32Attribute {
void cleanupLoadedObjecthkRangeInt32Attribute_hkAttributesReflection()
{
}
}   // namespace ns_cleanupLoadedObjecthkRangeInt32Attribute

// @f4 0x141994e00  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:553
void cleanupLoadedObjecthkRangeRealAttribute()
{
}

// @f4 0x141994e10  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:595
namespace ns_cleanupLoadedObjecthkScriptableAttribute {
void cleanupLoadedObjecthkScriptableAttribute()
{
}
}   // namespace ns_cleanupLoadedObjecthkScriptableAttribute

// @f4 0x141994e20  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:658
namespace ns_cleanupLoadedObjecthkSemanticsAttribute {
// src: PC_PDB_2019 0x141994e20
class hkBaseObject { public: virtual void cleanupLoadedObjecthkSemanticsAttribute(); };

void hkBaseObject::cleanupLoadedObjecthkSemanticsAttribute() {}
}   // namespace ns_cleanupLoadedObjecthkSemanticsAttribute

// @f4 0x141994e30  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:728
void cleanupLoadedObjecthkUiAttribute()
{
}

// @f4 0x142ae3e80  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:76
namespace ns_init_hkArrayTypeAttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkArrayTypeAttributeEnums[];
extern unsigned char hkArrayTypeAttributeClass_Members[];
extern unsigned char hkArrayTypeAttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkArrayTypeAttributeClass()
{
    hkClass_ctor(hkArrayTypeAttributeClass, "hkArrayTypeAttribute", 0, 1,
                  0, 0, hkArrayTypeAttributeEnums, 1, hkArrayTypeAttributeClass_Members, 1,
                  0, 0, 0, 0);
}
}   // namespace ns_init_hkArrayTypeAttributeClass

// @f4 0x142ae3ef0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:59
namespace ns_init_hkArrayTypeAttributeClass_Members {
extern uint64_t hkArrayTypeAttributeArrayTypeEnum;
extern uint64_t hkArrayTypeAttributeClass_Members_0_m_enum;

void init_hkArrayTypeAttributeClass_Members()
{
    hkArrayTypeAttributeClass_Members_0_m_enum = hkArrayTypeAttributeArrayTypeEnum;
}
}   // namespace ns_init_hkArrayTypeAttributeClass_Members

// @f4 0x142ae3f00  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:122
namespace ns_init_hkDataObjectTypeAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern char hkDataObjectTypeAttributeClass[];             // hkDataObjectTypeAttributeClass
extern const hkClassMember hkDataObjectTypeAttributeClass_Members[]; // hkDataObjectTypeAttribute class members

void hkClass_ctor(void* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, int describedVersion);

// src: STRING "hkDataObjectTypeAttribute" (dynamic initializer of its hkClass reflection object)
void InitHkDataObjectTypeAttributeClass()
{
    hkClass_ctor(hkDataObjectTypeAttributeClass, "hkDataObjectTypeAttribute", 0, 8, 0, 0, 0, 0, hkDataObjectTypeAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDataObjectTypeAttributeClass

// @f4 0x142ae3f60  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:168
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDescriptionAttributeClass;
extern hkClassMember const hkDescriptionAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDescriptionAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDescriptionAttribute()
{
    hkClass_ctor(&hkDescriptionAttributeClass, "hkDescriptionAttribute", 0, 8, 0, 0, 0, 0, hkDescriptionAttributeClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae3fc0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:214
namespace ns_init_hkDocumentationAttributeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkDocumentationAttributeClass;
extern hkClassMember const hkDocumentationAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkDocumentationAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkDocumentationAttribute()
{
    hkClass_ctor(&hkDocumentationAttributeClass, "hkDocumentationAttribute", 0, 8, 0, 0, 0, 0, hkDocumentationAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDocumentationAttributeClass

// @f4 0x142ae4020  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:277
namespace ns_init_hkGizmoAttributeClass {
extern unsigned char hkGizmoAttributeEnums[];
extern unsigned char hkGizmoAttributeClass_Members[];
extern unsigned char hkGizmoAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkGizmoAttributeClass()
{
    hkClass_ctor(hkGizmoAttributeClass, "hkGizmoAttribute", 0, 24, 0, 0, hkGizmoAttributeEnums, 1, hkGizmoAttributeClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkGizmoAttributeClass

// @f4 0x142ae4090  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:260
extern uint64_t hkGizmoAttributeGizmoTypeEnum;
extern uint64_t hkGizmoAttributeClass_Members_2_m_enum;

void init_hkGizmoAttributeClass_Members()
{
    hkGizmoAttributeClass_Members_2_m_enum = hkGizmoAttributeGizmoTypeEnum;
}

// @f4 0x142ae40a0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:340
extern unsigned char hkLinkAttributeEnums[];
extern unsigned char hkLinkAttributeClass_Members[];
extern unsigned char hkLinkAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkLinkAttributeClass()
{
    hkClass_ctor(hkLinkAttributeClass, "hkLinkAttribute", 0, 1, 0, 0, hkLinkAttributeEnums, 1, hkLinkAttributeClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae4110  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:323
namespace ns_init_hkLinkAttributeClass_Members {
extern uint64_t hkLinkAttributeLinkEnum;
extern uint64_t hkLinkAttributeClass_Members_0_m_enum;

void init_hkLinkAttributeClass_Members()
{
    hkLinkAttributeClass_Members_0_m_enum = hkLinkAttributeLinkEnum;
}
}   // namespace ns_init_hkLinkAttributeClass_Members

// @f4 0x142ae4120  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:399
namespace ns_init_hkModelerNodeTypeAttributeClass {
extern unsigned char hkModelerNodeTypeAttributeEnums[];
extern unsigned char hkModelerNodeTypeAttributeClass_Members[];
extern unsigned char hkModelerNodeTypeAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkModelerNodeTypeAttributeClass()
{
    hkClass_ctor(hkModelerNodeTypeAttributeClass, "hkModelerNodeTypeAttribute", 0, 1, 0, 0, hkModelerNodeTypeAttributeEnums, 1, hkModelerNodeTypeAttributeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkModelerNodeTypeAttributeClass

// @f4 0x142ae4190  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:382
namespace ns_init_hkModelerNodeTypeAttributeClass_Members {
extern uint64_t hkModelerNodeTypeAttributeModelerTypeEnum;
extern uint64_t hkModelerNodeTypeAttributeClass_Members_0_m_enum;

void init_hkModelerNodeTypeAttributeClass_Members()
{
    hkModelerNodeTypeAttributeClass_Members_0_m_enum = hkModelerNodeTypeAttributeModelerTypeEnum;
}
}   // namespace ns_init_hkModelerNodeTypeAttributeClass_Members

// @f4 0x142ae41a0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:445
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkPostFinishAttributeClass;
extern hkClassMember const hkPostFinishAttributeClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkPostFinishAttribute"); named like the bound hkClassInit_ siblings
void hkClassInit_hkPostFinishAttribute()
{
    hkClass_ctor(&hkPostFinishAttributeClass, "hkPostFinishAttribute", 0, 8, 0, 0, 0, 0, hkPostFinishAttributeClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae4200  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:494
namespace ns_init_hkRangeInt32AttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRangeInt32AttributeClass_Members[];
extern unsigned char hkRangeInt32AttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRangeInt32AttributeClass()
{
    hkClass_ctor(hkRangeInt32AttributeClass, "hkRangeInt32Attribute", 0, 16,
                  0, 0, 0, 0, hkRangeInt32AttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRangeInt32AttributeClass

// @f4 0x142ae4260  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:543
namespace ns_init_hkRangeRealAttributeClass {
extern "C" {
extern unsigned char hkRangeRealAttributeClass[];
extern unsigned char hkRangeRealAttributeClass_Members[];
void *hkClass_ctor(void *dst, const char *name, void *p3, int n4,
                    void *p5, int n6, void *p7, int n8, void *p9, int n10,
                    void *p11, void *p12, int n13, int n14);
}

void *init_hkRangeRealAttributeClass()
{
    return hkClass_ctor(hkRangeRealAttributeClass, "hkRangeRealAttribute", 0, 16,
                         0, 0, 0, 0, hkRangeRealAttributeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRangeRealAttributeClass

// @f4 0x142ae42c0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:585
namespace ns_init_hkScriptableAttributeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkScriptableAttributeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkScriptableAttributeClass()
{
    hkClass_ctor(hkScriptableAttributeClass, "hkScriptableAttribute", 0, 1,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkScriptableAttributeClass

// @f4 0x142ae4320  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:648
extern unsigned char hkSemanticsAttributeEnums[];
extern unsigned char hkSemanticsAttributeClass_Members[];
extern unsigned char hkSemanticsAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSemanticsAttributeClass()
{
    hkClass_ctor(hkSemanticsAttributeClass, "hkSemanticsAttribute", 0, 1, 0, 0, hkSemanticsAttributeEnums, 1, hkSemanticsAttributeClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae4390  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:631
extern uint64_t hkSemanticsAttributeSemanticsEnum;
extern uint64_t hkSemanticsAttributeClass_Members_0_m_enum;

void init_hkSemanticsAttributeClass_Members()
{
    hkSemanticsAttributeClass_Members_0_m_enum = hkSemanticsAttributeSemanticsEnum;
}

// @f4 0x142ae43a0  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:718
namespace ns_init_hkUiAttributeClass {
extern const char hkUiAttributeEnums[];
extern unsigned char hkUiAttributeClass_Members[];
extern unsigned char hkUiAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkUiAttributeClass()
{
    hkClass_ctor(hkUiAttributeClass, "hkUiAttribute", 0, 40, 0, 0, hkUiAttributeEnums, 1, hkUiAttributeClass_Members, 9, 0, 0, 0, 4);
}
}   // namespace ns_init_hkUiAttributeClass

// @f4 0x142ae4410  Havok/common/base/classes/reflections/hkAttributesReflection.cpp:695
namespace ns_init_hkUiAttributeClass_Members {
extern uint64_t hkUiAttributeHideCriteriaEnum;
extern uint64_t hkUiAttributeClass_Members_2_m_enum;

void init_hkUiAttributeClass_Members()
{
    hkUiAttributeClass_Members_2_m_enum = hkUiAttributeHideCriteriaEnum;
}
}   // namespace ns_init_hkUiAttributeClass_Members
