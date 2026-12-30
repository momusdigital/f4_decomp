// Functions of Havok/common/base/classes/reflections/hkAabb16Reflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89510  Havok/common/base/classes/reflections/hkAabb16Reflection.cpp:61
namespace ns_hkAabb16_staticClass {
extern unsigned char hkAabb16Class[];

void* hkAabb16_staticClass()
{
    return hkAabb16Class;
}
}   // namespace ns_hkAabb16_staticClass

// @f4 0x141a89520  Havok/common/base/classes/reflections/hkAabb16Reflection.cpp:68
void cleanupLoadedObjecthkAabb16()
{
}

// @f4 0x142ae9130  Havok/common/base/classes/reflections/hkAabb16Reflection.cpp:58
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkAabb16Class;
extern hkClassMember const hkAabb16Class_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkAabb16"); named like the bound hkClassInit_ siblings
void hkClassInit_hkAabb16()
{
    hkClass_ctor(&hkAabb16Class, "hkAabb16", 0, 0x10, 0, 0, 0, 0, hkAabb16Class_Members, 4, 0, 0, 0, 0);
}
