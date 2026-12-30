// Functions of Havok/animation/animation/classes/reflections/hkaBoneReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a440  Havok/animation/animation/classes/reflections/hkaBoneReflection.cpp:65
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaBone(void* p)
{
    if (p != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p);
}

// @f4 0x141a6a460  Havok/animation/animation/classes/reflections/hkaBoneReflection.cpp:71
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaBone(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x141a6a470  Havok/animation/animation/rig/hkaBone.h:38
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaBone_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x142ae80a0  Havok/animation/animation/classes/reflections/hkaBoneReflection.cpp:55
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaBoneClass;
extern hkClassMember const hkaBoneClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaBone()
{
    hkClass_ctor(&hkaBoneClass, "hkaBone", 0, 0x10, 0, 0, 0, 0, hkaBoneClass_Members, 2, 0, 0, 0, 0);
}
