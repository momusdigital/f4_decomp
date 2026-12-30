// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableValueReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4c0  Havok/behavior/behavior/classes/reflections/hkbVariableValueReflection.cpp:68
void cleanupLoadedObjecthkbVariableBounds()
{
}

// @f4 0x141a6a4d0  Havok/behavior/behavior/classes/reflections/hkbVariableValueReflection.cpp:113
void cleanupLoadedObjecthkbVariableValue()
{
}

// @f4 0x142ae8100  Havok/behavior/behavior/classes/reflections/hkbVariableValueReflection.cpp:58
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbVariableBoundsClass;
extern hkClassMember const hkbVariableBoundsClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableBounds"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableBounds()
{
    hkClass_ctor(&hkbVariableBoundsClass, "hkbVariableBounds", 0, 8, 0, 0, 0, 0, hkbVariableBoundsClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae8160  Havok/behavior/behavior/classes/reflections/hkbVariableValueReflection.cpp:103
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbVariableValueClass;
extern hkClassMember const hkbVariableValue_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbVariableValue"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbVariableValue()
{
    hkClass_ctor(&hkbVariableValueClass, "hkbVariableValue", 0, 4, 0, 0, 0, 0, hkbVariableValue_Members, 1, 0, 0, 0, 0);
}
